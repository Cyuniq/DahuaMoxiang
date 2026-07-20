#include "stdafx.h"
#include <MMSystem.h>
#include "WindowIDEnum.h"
#include "ControlDialog.h"
#include "ObjectManager.h"
#include "ChatManager.h"
#include "GameIn.h"
#include "MallShopDialog.h"
#include "GoldShopDialog.h"
#include "TopDialog.h"
#include "LuckerDialog.h" 


//liuwei ���ܽ��������ڶ��� 2016-03-08

CControlDialog::CControlDialog()
{
    m_LastTime=0;
}
CControlDialog::~CControlDialog()
{

}
void CControlDialog::Linking()
{
	
}

BOOL CControlDialog::OnActionEvent(LONG lId, void* p, DWORD we)
{
    switch(lId)
	{
		case CONTROL_HJ_BTN:  //liuwei ����תְ
			{

				DWORD Currtime=timeGetTime();

	            if(Currtime-m_LastTime<5000) //liuwei ����ʱ�䷧ 5����Ե��
				{
					CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1798));

					return FALSE;
				}

	            if( HERO->GetState() != eObjectState_Die)
		        {
					if (HERO->GetLevel() < 40)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1794));
						return FALSE;
					}
					if(HERO->GetStage()!=128 && HERO->GetStage()!=0)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1796));
						return FALSE;
					}

					MSG_DWORD msg;
					SetProtocol(&msg, MP_CHAR, MP_CHAR_CHANGESTAGE_SYN);
					msg.dwObjectID = HEROID;
					msg.dwData = 64;
					NETWORK->Send(&msg, sizeof(msg));
					m_LastTime=timeGetTime();
		        }
			}
			break;
		case CONTROL_JM_BTN: //liuwei ��ħתְ
			{
				DWORD Currtime=timeGetTime();

	            if(Currtime-m_LastTime<5000) //liuwei ����ʱ�䷧ 5����Ե��
				{
					CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1798));

					return FALSE;
				}
				if( HERO->GetState() != eObjectState_Die)
				{
						if (HERO->GetLevel() < 40)
						{
							CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1794));
							return FALSE;
						}
						if(HERO->GetStage()!=64 && HERO->GetStage()!=0)
						{
							CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1796));
							return FALSE;
						}
						MSG_DWORD msg;
						SetProtocol(&msg, MP_CHAR, MP_CHAR_CHANGESTAGE_SYN);
						msg.dwObjectID = HEROID;
						msg.dwData = 128;
						NETWORK->Send(&msg, sizeof(msg));
						m_LastTime=timeGetTime();
				}
			}
			break;
		case CONTROL_XJ_BTN:  //liuwei ����תְ
			{
				DWORD Currtime=timeGetTime();

				if(Currtime-m_LastTime<5000) //liuwei ����ʱ�䷧ 5����Ե��
				{
					CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1798));

					return FALSE;
				}
				if( HERO->GetState() != eObjectState_Die)
				{
					if (HERO->GetLevel() < 70)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1795));
						return FALSE;
					}
					if(HERO->GetStage()!=129 && HERO->GetStage()!=64)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1797));
						return FALSE;
					}
					MSG_DWORD msg;
					SetProtocol(&msg, MP_CHAR, MP_CHAR_CHANGESTAGE_SYN);
					msg.dwObjectID = HEROID;
					msg.dwData = 65;
					NETWORK->Send(&msg, sizeof(msg));
					m_LastTime=timeGetTime();
				}
			}
			break;
		case CONTROL_TM_BTN: //liuwei ��ħתְ
			{
			    DWORD Currtime=timeGetTime();

	            if(Currtime-m_LastTime<5000) //liuwei ����ʱ�䷧ 5����Ե��
				{
					CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1798));

					return FALSE;
				}
				if( HERO->GetState() != eObjectState_Die)
				{
					if (HERO->GetLevel() < 70)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1795));
						return FALSE;
					}
					if(HERO->GetStage()!=65 && HERO->GetStage()!=128)
					{
						CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1797));
						return FALSE;
					}
					MSG_DWORD msg;
					SetProtocol(&msg, MP_CHAR, MP_CHAR_CHANGESTAGE_SYN);
					msg.dwObjectID = HEROID;
					msg.dwData = 129;
					NETWORK->Send(&msg, sizeof(msg));
					m_LastTime=timeGetTime();
				}
			}
			break;
		case CONTROL_PDSHOP_BTN: //liuwei �ݵ��̳Ǵ�
			{
                    CMallShopDialog* pMallDialog = (CMallShopDialog*)GAMEIN->GetMallShopDialog();

					if( !pMallDialog ) return FALSE;

					if( pMallDialog->IsActive() )
					{
						pMallDialog->SetShopOpen(TRUE);
						pMallDialog->HideDealer();
						pMallDialog->SetActive( FALSE );
					}
					else
					{
						pMallDialog->SetShopOpen(FALSE);
						pMallDialog->ShowDealer();
						pMallDialog->SetActive( TRUE );
						this->SetActive(FALSE); //liuwei ���ݵ��̳ǹرչ������
					}
			}
			break;
		case CONTROL_GDSHOP_BTN: //liuwei Ԫ���̳Ǵ�
			{
                    CGoldShopDialog* pGoldDialog = (CGoldShopDialog*)GAMEIN->GetGoldShopDialog();

					if( !pGoldDialog ) return FALSE;

					if( pGoldDialog->IsActive() )
					{
						pGoldDialog->SetShopOpen(TRUE);
						pGoldDialog->HideDealer();
						pGoldDialog->SetActive( FALSE );
					}
					else
					{
						pGoldDialog->SetShopOpen(FALSE);
						pGoldDialog->ShowDealer();
						pGoldDialog->SetActive( TRUE );
						this->SetActive(FALSE); //liuwei ��Ԫ���̳ǹرչ������
					}

			}
			break;
		case CONTROL_RESET_BTN:
			{
				DWORD Currtime=timeGetTime();

			    if(Currtime-m_LastTime<5000) //liuwei ����ʱ�䷧ 5����Ե��
				{
					CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1798));

					return FALSE;
				}
				if( HERO->GetState() != eObjectState_Die )
				{
					MSG_DWORD msg;
					SetProtocol(&msg, MP_CHAR, MP_CHAR_CHANGERESET_SYN);
					msg.dwObjectID = HEROID;
					msg.dwData = 1986; //liuwei Э����֤��
					NETWORK->Send(&msg, sizeof(msg));
					m_LastTime=timeGetTime();
				}
			}
			break;
		case CONTROL_TOP_BTN:      //liuwei �����д����߼�  2016-03-20
			{
                    CTopDialog* pTopDialog = (CTopDialog*)GAMEIN->GetTopDialog();

					if( !pTopDialog ) return FALSE;

					if(pTopDialog->IsActive())
					{
						pTopDialog->SetActive(FALSE);
					}
					else
					{
						pTopDialog->SetActive(TRUE);
					}
					this->SetActive(FALSE); //liuwei �رչ������
			}
			break;
		case CONTROL_LUCKER_BTN:      //liuwei �򿪳齱�����߼�  2016-03-20
			{
                    CLuckerDialog* pLuckerDialog = (CLuckerDialog*)GAMEIN->GetLuckerDialog();

					if( !pLuckerDialog ) return FALSE;

					if(pLuckerDialog->IsActive())
					{
						pLuckerDialog->SetActive(FALSE);
					}
					else
					{
						pLuckerDialog->SetActive(TRUE);
					}

					this->SetActive(FALSE); //liuwei �رչ������
			}
			break;
		case CONTROL_PLAYAI_BTN:
			{
					cDialog * pHandler = (cDialog*)GAMEIN->GetPlayerAIDialog();  //liuwei ���ڹ����ô��� 2016-09-12

					if( !pHandler ) return FALSE;

					if( pHandler->IsActive() )
					{
						pHandler->SetActive( FALSE );
					}
					else
					{
						pHandler->SetActive( TRUE );
					}
					this->SetActive(FALSE); //liuwei �رչ������
			}
			break;
	}

	return TRUE;
}