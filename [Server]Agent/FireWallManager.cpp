
#include "Stdafx.h"
#include "Network.h"
#include "FireWallManager.h"
#include "AgentDBMsgParser.h"

#define MAX_ATTR_TIME 20
#define RUNTIME_SECURITY_INFO_FILE "RuntimeSecurityInfo.txt"

GLOBALTON(CFireWallManager);

CFireWallManager::CFireWallManager()
{
	m_FireWallInfoList.Initialize(100); //liuwei 100����ͬ�Ĺ����� 2016-09-13
	m_bRuntimeConfigLoaded = FALSE;
	m_bDevMode = FALSE;
	m_nAllowIPCount = 0;
	ZeroMemory(m_AllowIPs, sizeof(m_AllowIPs));
}

CFireWallManager::~CFireWallManager()
{
    FIREWALLINFOLIST * pInfo=NULL;
	m_FireWallInfoList.SetPositionHead();
	while(pInfo=m_FireWallInfoList.GetData())
	{
		delete pInfo;
		pInfo=NULL;
	}
	m_FireWallInfoList.RemoveAll();
}

void CFireWallManager::Release()
{
    FIREWALLINFOLIST * pInfo=NULL;
	m_FireWallInfoList.SetPositionHead();
	while(pInfo=m_FireWallInfoList.GetData())
	{
		delete pInfo;
		pInfo=NULL;
	}
	m_FireWallInfoList.RemoveAll();
}

void CFireWallManager::AddFireWallInfo(FIREWALLINFOLIST * pInfo)
{
	FIREWALLINFOLIST * p_Info = GetFireWallInfo(pInfo->IpAddr);

	if(!p_Info)
	{
		m_FireWallInfoList.Add(pInfo,pInfo->Index);
	}
	else
	{
		m_FireWallInfoList.Remove(p_Info->Index);
		m_FireWallInfoList.Add(pInfo,pInfo->Index);
	}
}
FIREWALLINFOLIST * CFireWallManager::GetFireWallInfo(char * IpAddr)
{
	FIREWALLINFOLIST * pInfo=NULL;
	m_FireWallInfoList.SetPositionHead();
	while(pInfo=m_FireWallInfoList.GetData())
	{
		if(strcmp(pInfo->IpAddr,IpAddr)==0)
		{
			return pInfo;
		}
	}

	return NULL;
}

void CFireWallManager::LoadRuntimeConfig()
{
	if(m_bRuntimeConfigLoaded)
		return;

	m_bRuntimeConfigLoaded = TRUE;

	FILE* fp = fopen(RUNTIME_SECURITY_INFO_FILE, "r");
	if(fp == NULL)
		return;

	char line[256];
	while(fgets(line, sizeof(line), fp))
	{
		char* pLine = line;
		while(*pLine == ' ' || *pLine == '\t')
			++pLine;

		if(*pLine == 0 || *pLine == '\n' || *pLine == '\r')
			continue;
		if(*pLine == '#' || *pLine == ';')
			continue;
		if(*pLine == '/' && *(pLine + 1) == '/')
			continue;

		char key[64] = {0,};
		char value[128] = {0,};
		if(sscanf(pLine, "%63s %127s", key, value) != 2)
			continue;

		if(_stricmp(key, "mode") == 0)
		{
			m_bDevMode = (_stricmp(value, "dev") == 0);
		}
		else if(_stricmp(key, "allow") == 0)
		{
			if(m_nAllowIPCount < 32)
			{
				SafeStrCpy(m_AllowIPs[m_nAllowIPCount], value, MAX_IPADDRESS_SIZE);
				++m_nAllowIPCount;
			}
		}
	}

	fclose(fp);
}

BOOL CFireWallManager::IsAllowListedIP(const char* pIpAddr)
{
	for(int n = 0; n < m_nAllowIPCount; ++n)
	{
		if(strcmp(m_AllowIPs[n], pIpAddr) == 0)
			return TRUE;
	}

	return FALSE;
}

BOOL CFireWallManager::ShouldBypassIP(const char* pIpAddr)
{
	LoadRuntimeConfig();

	if(m_bDevMode)
		return TRUE;

	return IsAllowListedIP(pIpAddr);
}

void CFireWallManager::CheckIpAddr(DWORD dwConnectionIndex)
{
	char ip[16];
	WORD port;
	g_Network.GetUserAddress( dwConnectionIndex, ip, &port );
	if(ShouldBypassIP(ip))
	{
		return;
	}
    FIREWALLINFOLIST * pInfo=GetFireWallInfo(ip);
    if(pInfo!=NULL)
    {
		if(pInfo->AttrTime>MAX_ATTR_TIME)
		{
			OnDisconnectUser( dwConnectionIndex );
			DisconnectUser( dwConnectionIndex );
			return;
		}
	}
}

void CFireWallManager::AddFireWallInfoToDB(DWORD dwConnectionIndex)
{
	char ip[16];
	WORD port;
	g_Network.GetUserAddress( dwConnectionIndex, ip, &port );
	if(ShouldBypassIP(ip))
	{
		return;
	}
	FIREWALLINFOLIST * pInfo=GetFireWallInfo(ip);
	if(pInfo!=NULL)
	{
		if(pInfo->AttrTime>10)
		{
			OnDisconnectUser( dwConnectionIndex );
			DisconnectUser( dwConnectionIndex );
			return;
		}
		else
		{
			AddFireInfoToDB(pInfo->IpAddr,pInfo->AttrTime+1);
		}
	}
	else
	{
         AddFireInfoToDB(ip,1);
	}
    
}
