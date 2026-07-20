#include "stdafx.h"
#include "ReDisConnManager.h"
#include "CharSelect.h"
#include "MainTitle.h"
#include "MainGame.h"
#include "Gamein.h"
#include "GameState.h"
#include "MHCamera.h"
#include "ObjectManager.h"
#include "MoveManager.h"
#include "ObjectStateManager.h"
#include "GlobalEventFunc.h"
#include "ServerListDialog.h"
#include "NumberPadDialog.h"
#include "WindowIDEnum.h"
#include "cResourceManager.h"
#include "cDialog.h"
#include "./Interface/CButton.h"
#include "cMsgBox.h"
#include "cWindowManager.h"
#include "ChannelDialog.h"
#include "MHTimeManager.h"
#include "OptionManager.h"
#include "ChatManager.h"
#include "UserInfoManager.h"
#include "PlayerAIManager.h"     //liuwei 内挂头文件 2016-08-22


//liuwei 断线重连系统开发 2016-08-22

extern HWND _g_hWnd;           //liuwei 游戏主窗口进程句柄 2016-08-25

extern char g_szHeroIDName[];

extern char g_CLIENTVERSION[];


GLOBALTON(CReDisConnManager);


CReDisConnManager::CReDisConnManager()
{
    m_dwStartTime=0;

	m_Start=FALSE;

	m_ServerListStep=FALSE;

	m_MovePlayAIMap=FALSE;

	m_MovePlayAIMapStatic=FALSE;

	m_MovePlayAIPos=FALSE;

	m_MovePlayAIPosStatic=FALSE;

	m_ServerListIndex=0;

	m_CharIndex=0;        //liuwei ，默认选择第一个角色

	m_ChannelIndex=0;     //liuwei 默认选择第一个分流

	m_dwMoveTime=0;       //liuwei 重连后阻塞时间标志

	m_dwMovePosTime=0;    //liuwei 移动到挂机地点阻塞时间标志
}

CReDisConnManager::~CReDisConnManager()
{

}

void CReDisConnManager::Init()
{
    m_dwStartTime=0;

	m_Start=FALSE;

	m_ServerListStep=FALSE;

	m_MovePlayAIMap=FALSE;

	m_MovePlayAIMapStatic=FALSE;

	m_MovePlayAIPos=FALSE;

	m_MovePlayAIPosStatic=FALSE;

	m_ServerListIndex=0;

	m_CharIndex=0;     //liuwei ，默认选择第一个角色

	m_ChannelIndex=0;  //liuwei 默认选择第一个分流

	m_dwMoveTime=0;       //liuwei 重连后阻塞时间标志

	m_dwMovePosTime=0;    //liuwei 移动到挂机地点阻塞时间标志
}


void CReDisConnManager::StartProcess()
{
	m_Start=TRUE;
	m_ServerListStep=TRUE;
	DWORD dwCurTime = MHTIMEMGR->GetNewCalcCurTime();
	m_dwStartTime		= dwCurTime - 3000;	
}

void CReDisConnManager::Process()
{


	if(sCPlayerAI.m_GameFzConfig.isReConnServer && m_Start)  //liuwei 是否断线重连 当游戏掉线时触发(需要辅助功能里面启用自动重连 2016-08-22
	{
		if(m_ServerListStep)
		{
            GoToGameLoginDialog();      //liuwei 跳转到登陆窗口 2016-08-22

			SetServerListStep(FALSE);   //liuwei 确保只返回到登陆界面一次 2016-08-25

		}
		if( gCurTime - m_dwStartTime >= 5000 )	//liuwei  间隔5秒检查网络状态
	    {
			m_dwStartTime = m_dwStartTime + 5000;  //liuwei 延迟5秒后继续检查进程 2016-08-25

			cDialog* m_ServerListDlg = WINDOWMGR->GetWindowForID( SL_SERVERLISTDLG); //liuwei  判断线路窗口是否已经弹出 2016-08-22
	
			if(m_ServerListDlg)
			{
				if(m_ServerListDlg->IsActive())
				{
                   LPARAM lParam = MAKEWPARAM((int)m_ServerListDlg->GetAbsX()+135,(int)m_ServerListDlg->GetAbsY()+65+m_ServerListIndex*10); //liuwei 这里依旧使用消息来实现点击服务器列表 2016-08-25

				   ::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam);

				   ::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam);

				   LPARAM lParam2 = MAKEWPARAM((int)m_ServerListDlg->GetAbsX()+75,(int)m_ServerListDlg->GetAbsY()+360);

				   ::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam2);

				   ::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam2);

				}
			}

			cDialog* m_LoginDlg = WINDOWMGR->GetWindowForID( MT_LOGINDLG );  //liuwei 登陆窗口 2016-08-22

			if(m_LoginDlg)
			{
				if(m_LoginDlg->IsActive())
				{
					ExecuteLogin(m_LoginDlg);  //liuwei 执行登陆过程
				
					cDialog* m_AgentErrorDlg = WINDOWMGR->GetWindowForID(MBI_LOGINERRORCLOSE);  //liuwei 检查是不是Agent正常

					if(m_AgentErrorDlg)
					{
						if(m_AgentErrorDlg->IsActive()) 
						{
							LPARAM lParam1 = MAKEWPARAM((int)m_AgentErrorDlg->GetAbsX()+100,(int)m_AgentErrorDlg->GetAbsY()+120);

							::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam1);

							::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam1);
						}
					}

					cDialog* m_LoginWait = WINDOWMGR->GetWindowForID(MBI_WAIT_LOGINCHECK);

					if(m_LoginWait)
					{
						if(m_LoginWait->IsActive())  
						{
							LPARAM lParam1 = MAKEWPARAM((int)m_LoginWait->GetAbsX()+100,(int)m_LoginWait->GetAbsY()+120);

							::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam1);

							::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam1);
						}
					}

					cDialog* m_LoginOnline=WINDOWMGR->GetWindowForID(MBI_OVERLAPPEDLOGIN);  

					if(m_LoginOnline)
					{
						if(m_LoginOnline->IsActive())
						{
							LPARAM lParam1 = MAKEWPARAM((int)m_LoginOnline->GetAbsX()+100,(int)m_LoginOnline->GetAbsY()+120);

							::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam1);

							::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam1);
						}

					}

					cDialog* m_LoginCheck = WINDOWMGR->GetWindowForID(MBI_LOGINEDITCHECK); 

					if(m_LoginCheck)
					{

						if(m_LoginCheck->IsActive())
						{
							LPARAM lParam1 = MAKEWPARAM((int)m_LoginCheck->GetAbsX()+100,(int)m_LoginCheck->GetAbsY()+120);

							::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam1);

							::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam1);
						}

					}
				
			     }

			}

			cDialog* m_CharSelectDlg = WINDOWMGR->GetWindowForID(CS_CHARSELECTDLG);  //liuwei 选择角色窗口 2016-08-20

			if(m_CharSelectDlg)
			{
			        if(m_CharSelectDlg->IsActive())
					{

						cPushupButton * pushButton=(cPushupButton*)m_CharSelectDlg->GetWindowForID( MT_FIRSTCHOSEBTN+m_CharIndex);

						LPARAM lParam = MAKEWPARAM((int)pushButton->GetAbsX()+20,(int)pushButton->GetAbsY()+5);

						::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam);

						::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam);

						LPARAM  lParam2 = MAKEWPARAM((int)m_CharSelectDlg->GetAbsX()+100,(int)m_CharSelectDlg->GetAbsY()+270);

						::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam2);

						::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam2);

						cDialog* m_MapClose = WINDOWMGR->GetWindowForID(MBI_MAPSERVER_CLOSE);

						if(m_MapClose)
						{
							if(m_MapClose->IsActive())
							{
								LPARAM lParam1 = MAKEWPARAM((int)m_MapClose->GetAbsX()+100,(int)m_MapClose->GetAbsY()+120);

								::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam1);

								::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam1);
							}

						}

						cDialog* m_ChannelDlg = WINDOWMGR->GetWindowForID(CHA_CHANNELDLG); 

						if(m_ChannelDlg)
						{
							if(m_ChannelDlg->IsActive())
							{
								if(MAINGAME->GetCurStateNum() == eGAMESTATE_CHARSELECT)
								{
									LPARAM  lParam = MAKEWPARAM((int)m_ChannelDlg->GetAbsX()+135,(int)m_ChannelDlg->GetAbsY()+365);

									::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam);

									::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam);
								}
					
		    				}
							else
							{
								LPARAM  lParam2 = MAKEWPARAM((int)m_ChannelDlg->GetAbsX()+100,(int)m_ChannelDlg->GetAbsY()+270);

								::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam2);
				
								::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam2);
							}


						}
			       }
			}

		}

	}

    if(m_MovePlayAIMap)
	{
		DWORD curtime1 = MHTIMEMGR->GetNewCalcCurTime() ;

		if( curtime1 -  m_dwMoveTime >= 10000 )	//liuwei  10秒进程阻塞 2016-08-22
	    {

			if(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto) //liuwei 如果在挂机状态 则进行第二次地图转换 
			{
				if(HERO->GetState() == eObjectState_Immortal || HERO->GetState() ==eObjectState_None )
				{
					MSG_NAME_DWORD2 msg;
					msg.Category	= MP_MOVE;
					msg.Protocol	= MP_MOVE_RECONN_SYN;
					msg.dwObjectID	= HEROID;
					msg.dwData1		= (DWORD)sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.LastMap;
					msg.dwData2		= 1;
					msg.Name[0]		= 0;	//hero
					NETWORK->Send( &msg, sizeof(msg) );
					m_MovePlayAIMap=FALSE;
					m_MovePlayAIMapStatic=TRUE;
				}

			}
			else
			{
				 m_Start=FALSE;
			}
            m_dwMoveTime=MHTIMEMGR->GetNewCalcCurTime();
		}
	}

	//liuwei 移动到挂机点 2016-08-30

	if(m_MovePlayAIPos)
	{
		DWORD curtime2 = MHTIMEMGR->GetNewCalcCurTime() ;

		if( curtime2 -  m_dwMovePosTime >= 10000 )	//liuwei 10 秒后移动到挂机地点
	    {
		    if(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto) //liuwei 如果在挂机状态 则进行第二次地图转换 
			{
				if(HERO->GetState() == eObjectState_Immortal || HERO->GetState() ==eObjectState_None )
				{
					MOVE_POS_USER msg;
					msg.Category	= MP_MOVE;
					msg.Protocol	= MP_MOVE_RECONN_POS_SYN;
					msg.dwObjectID	= HEROID;
					SafeStrCpy( msg.Name, HERO->GetObjectName(), MAX_NAME_LENGTH + 1 );
					msg.cpos.Compress(&sCPlayerAI.Heropos);
					NETWORK->Send(&msg,sizeof(msg));
					m_MovePlayAIPos=FALSE;
					m_MovePlayAIPosStatic=TRUE;
					m_Start=FALSE;                  
				}
			}
			else
			{
				m_Start=FALSE;
			}

		    m_dwMovePosTime= MHTIMEMGR->GetNewCalcCurTime() ;
		}
	}


}

void CReDisConnManager::GoToGameLoginDialog()
{
	HERO->DisableAutoAttack();					
	HERO->SetNextAction(NULL);	
    HERO->RemoveAllObjectEffect();  //liuwei 防止重新连接后卡技能 2016-08-22
	MOVEMGR->HeroMoveStop();	
	OBJECTSTATEMGR->StartObjectState( HERO, eObjectState_Exit );
	OBJECTMGR->RemoveAllObject();
    MAINGAME->SetGameState( eGAMESTATE_TITLE );
	NETWORK->ReleaseKey();
	TITLE->NoDisconMsg();
	TITLE->SetServerList();
}

void CReDisConnManager::ExecuteLogin(cDialog * p)
{
	cDialog * dlg = (cDialog *)p;
	cEditBox * editboxId = (cEditBox *)dlg->GetWindowForID(MT_IDEDITBOX);
	cEditBox * editboxPwd = (cEditBox *)dlg->GetWindowForID(MT_PWDEDITBOX);
	cEditBox * editboxPin=(cEditBox *)dlg->GetWindowForID(MT_PNSTATIC);

	editboxId->SetEditText(UserName);
	editboxPwd->SetEditText(UserPwd);
	editboxPin->SetEditText(UserPin);

	GAMEIN->GetNumberPadDlg()->SetProtectionStr(UserPin);
    
    LPARAM lParam = MAKEWPARAM((int)p->GetAbsX()+65,(int)p->GetAbsY()+160);
	::PostMessage(_g_hWnd,WM_LBUTTONDOWN,1,lParam);
	::PostMessage(_g_hWnd,WM_LBUTTONUP,0,lParam);
}