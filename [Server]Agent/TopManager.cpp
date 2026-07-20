
#include "stdafx.h"
#include "TopManager.h"
#include "ServerSystem.h"
#include "Network.h"
#include "mmSystem.h"
#include "AgentDBMsgParser.h"

GLOBALTON(TopManager)

TopManager::TopManager()
{
   m_LastTime=timeGetTime();
}

TopManager::~TopManager()
{
  
}

void TopManager::Process()
{
    DWORD Currtime=timeGetTime();

	if(Currtime-m_LastTime>FlushTime)
	{
		GetMunpTopList(MAX_TOP_NUM);
		GetHeroTopList(MAX_TOP_NUM);
		GetMoneyTopList(MAX_TOP_NUM);
		GetWantTopList(MAX_TOP_NUM);
		m_LastTime=timeGetTime();
	}
}

void TopManager::SetMunpTopList(SEND_TOPLIST * m_MunpList)
{
	memset(&m_MunpTopList,0,sizeof(SEND_TOPLIST));
	memcpy(&m_MunpTopList,m_MunpList,sizeof(SEND_TOPLIST));
}

void TopManager::SetHeroTopList(SEND_TOPLIST * m_HeroList)
{
	memset(&m_HeroTopList,0,sizeof(SEND_TOPLIST));
	memcpy(&m_HeroTopList,m_HeroList,sizeof(SEND_TOPLIST));
}

void TopManager::SetMoneyTopList(SEND_TOPLIST * m_MoneyList)
{
	memset(&m_MoneyTopList,0,sizeof(SEND_TOPLIST));
	memcpy(&m_MoneyTopList,m_MoneyList,sizeof(SEND_TOPLIST));
}

void TopManager::SetWantTopList(SEND_TOPLIST * m_WantList)
{
	memset(&m_WantTopList,0,sizeof(SEND_TOPLIST));
	memcpy(&m_WantTopList,m_WantList,sizeof(SEND_TOPLIST));
}

void TopManager::SendTopListInfo(DWORD dwConnectionIdx,DWORD dwObjectID)
{
   g_Network.Send2User( dwConnectionIdx, (char*)&m_MunpTopList, sizeof(SEND_TOPLIST));
   g_Network.Send2User( dwConnectionIdx, (char*)&m_HeroTopList, sizeof(SEND_TOPLIST));
   g_Network.Send2User( dwConnectionIdx, (char*)&m_MoneyTopList,sizeof(SEND_TOPLIST));
   g_Network.Send2User( dwConnectionIdx, (char*)&m_WantTopList, sizeof(SEND_TOPLIST));
}