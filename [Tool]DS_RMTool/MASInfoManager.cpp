// MASInfoManager.cpp: implementation of the CMASInfoManager class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DS_RMTool.h"
#include "MASInfoManager.h"
#include "MHFile.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

GLOBALTON(CMASInfoManager)

CMASInfoManager::CMASInfoManager()
{
	memset( m_MASInfo, 0, sizeof(MASINFO)*10 );
	m_nCurMasInfo = -1;
	m_nMaxMasInfo = 0;
}

CMASInfoManager::~CMASInfoManager()
{
}

static void GetBaseDirectory(const char* path, char* outDir, int outDirLen)
{
	if(outDirLen <= 0)
		return;
	outDir[0] = 0;
	if(path == NULL)
		return;

	strncpy(outDir, path, outDirLen - 1);
	outDir[outDirLen - 1] = 0;

	char* slash = strrchr(outDir, '\\');
	char* slash2 = strrchr(outDir, '/');
	if(slash2 && (!slash || slash2 > slash))
		slash = slash2;

	if(slash)
		*(slash + 1) = 0;
	else
		strcpy(outDir, ".\\");
}

static BOOL IsAbsolutePath(const char* path)
{
	if(path == NULL || path[0] == 0)
		return FALSE;
	if((path[0] == '\\' && path[1] == '\\') || (path[0] == '/' && path[1] == '/'))
		return TRUE;
	if(strlen(path) >= 2 && path[1] == ':')
		return TRUE;
	return FALSE;
}

static void BuildPath(char* outPath, int outPathLen, const char* baseDir, const char* path)
{
	if(outPathLen <= 0)
		return;
	outPath[0] = 0;
	if(path == NULL)
		return;

	if(IsAbsolutePath(path))
	{
		strncpy(outPath, path, outPathLen - 1);
		outPath[outPathLen - 1] = 0;
	}
	else
	{
		_snprintf(outPath, outPathLen - 1, "%s%s", baseDir ? baseDir : "", path);
		outPath[outPathLen - 1] = 0;
	}
}

static BOOL ReadMasInfoFromMasListFile(const char* filename, MASINFO* outInfo, int* pOutCount)
{
	if(filename == NULL || outInfo == NULL || pOutCount == NULL)
		return FALSE;

	*pOutCount = 0;

	CMHFile file;
	if(!file.Init((char*)filename, "rt", MHFILE_FLAG_DONOTDISPLAY_NOTFOUNDERROR))
		return FALSE;

	int maxSet = file.GetInt();
	if(file.IsEOF() || maxSet <= 0)
	{
		file.Release();
		return FALSE;
	}

	char baseDir[512];
	GetBaseDirectory(filename, baseDir, sizeof(baseDir));

	for(int setIndex = 0; setIndex < maxSet; ++setIndex)
	{
		char setFileName[256] = {0,};
		char setName[256] = {0,};
		file.GetString(setFileName);
		file.GetString(setName);
		if(file.IsEOF())
			break;

		char serverListPath[512] = {0,};
		BuildPath(serverListPath, sizeof(serverListPath), baseDir, setFileName);

		char serverListTextPath[512] = {0,};
		_snprintf(serverListTextPath, sizeof(serverListTextPath) - 1, "%s.txt", serverListPath);
		serverListTextPath[sizeof(serverListTextPath) - 1] = 0;

		FILE* fp = fopen(serverListTextPath, "rt");
		if(fp == NULL)
			continue;

		char line[512];
		BOOL found = FALSE;
		while(fgets(line, sizeof(line), fp))
		{
			int kind = 0;
			int num = 0;
			int portForServer = 0;
			int portForUser = 0;
			int dummy1 = 0;
			int dummy2 = 0;
			char ipForServer[32] = {0,};
			char ipForUser[32] = {0,};

			int matched = sscanf(
				line,
				"%d %d %31s %d %31s %d %d %d",
				&kind,
				&num,
				ipForServer,
				&portForServer,
				ipForUser,
				&portForUser,
				&dummy1,
				&dummy2);
			if(matched < 6)
				continue;

			// MONITOR_AGENT_SERVER == 6 in serverlist format.
			// DS_RMTool should connect to RMToolServer(TYPE_RMS),
			// which listens on MAS user port + 1.
			if(kind == 6)
			{
				int idx = *pOutCount;
				if(idx >= 10)
					break;

				strcpy(outInfo[idx].strIP, ipForUser);
				outInfo[idx].nPort = portForUser + 1;
				outInfo[idx].nServerSet = setIndex;
				strcpy(outInfo[idx].strServerName, setName);
				++(*pOutCount);
				found = TRUE;
				break;
			}
		}

		fclose(fp);
		if(*pOutCount >= 10)
			break;
		if(found == FALSE)
			continue;
	}

	file.Release();
	return (*pOutCount > 0) ? TRUE : FALSE;
}

BOOL CMASInfoManager::ReadMasInfo( char* filename )
{
	memset( m_MASInfo, 0, sizeof(MASINFO)*10 );
	m_nCurMasInfo = -1;
	m_nMaxMasInfo = 0;

	CMHFile file;
	char temp[256];

	if( file.Init( filename, "rt", MHFILE_FLAG_DONOTDISPLAY_NOTFOUNDERROR ) )
	{
		while( !file.IsEOF() )
		{
			strcpy( temp, strupr(file.GetString()) );

			if( temp[0] == '/' ) 
			{
				file.GetLine( temp, 256 );
				continue;
			}
		
			if( strcmp( temp, "*MASINFO" ) == 0 )
			{
				int index = file.GetInt();
				file.GetString( m_MASInfo[index].strIP );
				m_MASInfo[index].nPort = file.GetInt();
				m_MASInfo[index].nServerSet = file.GetInt();
				file.GetStringInQuotation( m_MASInfo[index].strServerName );
				++m_nMaxMasInfo;
			}
		}
		file.Release();
	}

	if(m_nMaxMasInfo > 0)
	{
		m_nCurMasInfo = 0;
		return TRUE;
	}

	char fallbackMasList[512] = {0,};
	if(filename && strstr(filename, "MAS.ini"))
	{
		strncpy(fallbackMasList, filename, sizeof(fallbackMasList)-1);
		fallbackMasList[sizeof(fallbackMasList)-1] = 0;
		char* pos = strstr(fallbackMasList, "MAS.ini");
		if(pos)
			strcpy(pos, "MASList.ini");
	}
	else
	{
		strncpy(fallbackMasList, filename ? filename : ".\\Data\\MASList.ini", sizeof(fallbackMasList)-1);
		fallbackMasList[sizeof(fallbackMasList)-1] = 0;
	}

	int parsedCount = 0;
	if(ReadMasInfoFromMasListFile(fallbackMasList, m_MASInfo, &parsedCount))
	{
		m_nMaxMasInfo = parsedCount;
		m_nCurMasInfo = 0;
		return TRUE;
	}

	return FALSE;	
}