
#pragma once

#define FlushTime 300000   //liuwei 设置5min 刷新一次排名

#define TOPMGR	USINGTON(TopManager)

class TopManager
{

	SEND_TOPLIST m_MunpTopList;
	SEND_TOPLIST m_HeroTopList;
	SEND_TOPLIST m_MoneyTopList;
	SEND_TOPLIST m_WantTopList;

	DWORD  m_LastTime;

public:

	TopManager();

	virtual ~TopManager();

	void SetMunpTopList(SEND_TOPLIST * m_MunpList);

	void SetHeroTopList(SEND_TOPLIST * m_HeroList);

	void SetMoneyTopList(SEND_TOPLIST * m_MoneyList);

	void SetWantTopList(SEND_TOPLIST * m_WantList);

	void Process();

	void SendTopListInfo(DWORD dwConnectionIdx,DWORD dwObjectID);

};

EXTERNGLOBALTON(TopManager)