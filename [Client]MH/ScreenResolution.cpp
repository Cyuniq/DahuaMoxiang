#include "stdafx.h"
#include "MHFile.h"
#include "ScreenResolution.h"

//liuwei ��Ļ�ֱ�����غ������� 2016-08-20

GLOBALTON(CScreenResolution);


CScreenResolution::CScreenResolution()
{
	m_ScreenResolutionIndex=0;  

	m_ScreenResolution.Initialize(10);  //liuwei ���֧��10�ֱַ���
}

CScreenResolution::~CScreenResolution()
{
	ClearScreenResolution();
}

void CScreenResolution::ClearScreenResolution()
{
	SCREENRESOLUTION* pScreenResolution = NULL;

	m_ScreenResolution.SetPositionHead();

	while(pScreenResolution = m_ScreenResolution.GetData())
	{
		if(pScreenResolution)
		{
			delete pScreenResolution;
			pScreenResolution = NULL;
		}
	}

	m_ScreenResolution.RemoveAll();
}

BOOL CScreenResolution::LoadScreenResolution()
{
	char filename[64];
	CMHFile file;

	#ifdef _FILE_BIN_
		sprintf( filename, "INI/ScreenResolution.bin");
		if( !file.Init( filename, "rb" ) )
			return FALSE;
	#else
		sprintf( filename, "INI/ScreenResolution.txt");	
		if( !file.Init( filename, "rt" ) )
			return FALSE;
	#endif

	ClearScreenResolution();

	SCREENRESOLUTION * pScreenInfo=NULL;

	while( 1 )
	{
		if( file.IsEOF() )
			break;

        pScreenInfo =new SCREENRESOLUTION;

		pScreenInfo->Index=file.GetInt();

		pScreenInfo->sWidth=file.GetDword();

		pScreenInfo->sHeight=file.GetDword();

		SCREENRESOLUTION* pExisting = m_ScreenResolution.GetData(pScreenInfo->Index);
		if(pExisting)
		{
			char logBuffer[128];
			sprintf(logBuffer, "Duplicate screen resolution index %d ignored", pScreenInfo->Index);
			LOGFILE(logBuffer);
			delete pScreenInfo;
			pScreenInfo = NULL;
			continue;
		}

		m_ScreenResolution.Add(pScreenInfo,pScreenInfo->Index);

        pScreenInfo=NULL;

	}
	
	file.Release();

	return TRUE;
}

SCREENRESOLUTION *  CScreenResolution::GetScreenResolution(int Index)
{
	SCREENRESOLUTION * pInfo =  m_ScreenResolution.GetData(Index);
	static SCREENRESOLUTION defaultResolution = {0, 1024, 768};

	if(!pInfo)
	{
		defaultResolution.Index = 0;
		defaultResolution.sWidth = 1024;
		defaultResolution.sHeight = 768;
		pInfo = &defaultResolution;
	}

	return pInfo;
}