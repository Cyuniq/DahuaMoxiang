#include "stdafx.h"
#include "PlayerAIManager.h"
#include "cWindowManager.h"
#include "WindowIDEnum.h"
#include <MMSystem.h>
#include "ObjectManager.h"
#include "QuickItem.h"
#include "QuickDialog.h"
#include "QuickManager.h"
#include "OptionDialog.h"
#include "./input/UserInput.h"
#include "SkillManager_client.h"
#include "ChatManager.h"
#include "MoveManager.h"
#include <time.h>
#include "ExitManager.h"
#include "GameIn.h"
#include "ItemManager.h"
#include "ReviveDialog.h"
#include "StatusIconDlg.h"
#include "MHMap.h"
#include "MHTimeManager.h"
#include "./interface/cEditBox.h"
#include "./Interface/cWindowManager.h" 
#include "./Interface/cPushupButton.h"
#include "./Interface/cGuageBar.h"
#include "./Interface/cCheckBox.h"
#include "./interface/cStatic.h"
#include "./interface/cCheckbox.h"      //liuwei for clear packet 2014-05-29 !
#include "./Interface/cListDialog.h"    //liuwei include for clearpacket 2014-10-12
#include "TileManager.h"
#include "ObjectStateManager.h"
#include "cSpin.h"
#include "MugongDialog.h"


//liuwei �ڹ��Ż� 2016-09-07 


extern HWND _g_hWnd;

BOOL CPlayerAIManager::IsFirstRun;

DWORD CPlayerAIManager::m_PlayerDealTime;

CPlayerAIManager::CPlayerAIManager()
{
	m_PlayerDealTime=0;

	IsFirstRun=TRUE;       //liuwei ��ʼ���״�����������̣�

	IsRun=TRUE;            //liuwei Ĭ�Ϲһ������� 2016-09-15

	mSkillUseIndex1=1;     //����ʹ�ñ�־1;
	mSkillUseIndex2=0;     //����ʹ�ñ�־2;
	mSkillUseFlag =FALSE;  //����ѭ���У�ʹ�ñ�־!
	m_TimeForLife = 0;
	m_TimeForActtact = 0;
	m_TimeForTuna = 0;
	m_TimeHeroDead = 0;
	ReadyForRelive = FALSE;
	m_playerstate = player_isin_idel;
	for (int i=0;i<7;i++)
	{
		m_TimeForNotMainSkill[i] = 0;
	}

}

CPlayerAIManager::~CPlayerAIManager()
{

}

CPlayerAIManager& CPlayerAIManager::getinstance()
{
	static CPlayerAIManager playerai;
	return playerai;
}

void CPlayerAIManager::InitSkillTime()
{
	for (int i=0;i<7;i++)
	{
		m_TimeForNotMainSkill[i] = 0;
	}
}

void CPlayerAIManager::HideObject()
{
	if (sCPlayerAI.m_OtherSet.hidepet)
	{
		OBJECTMGR->HideAllPet(TRUE);
	}
	else
	{
		OBJECTMGR->HideAllPet(FALSE);
	}

	if (sCPlayerAI.m_OtherSet.hidenpc )
	{
		OBJECTMGR->HideAllNpc(TRUE);
	}
	else
	{
		OBJECTMGR->HideAllNpc(FALSE);
	}

	if (sCPlayerAI.m_OtherSet.hidemonster)
	{
		OBJECTMGR->HideAllMonster(TRUE);
	}
	else
	{
		OBJECTMGR->HideAllMonster(FALSE);
	}
}

void CPlayerAIManager::Process()
{
	ProcessLifeProtect();    //liuwei ����������������Ϊ���һ�Ҳ��ʹ�� 2014-12-09

	if (sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto)
	{

		if(!IsRun)  //liuwei �һ����̹����־ 2016-09-15
		{
			return;
		}

		ProcessReBuild();   //liuwei �Զ������������ 2016-08-20

		if (HERO->IsDied())

			return;

		ProcessCheckArea();      //liuwei ���һ���Χ����ֹ��ɫ���� 2016-09-09

		ProcessNotMainSkill();   //liuwei �Զ��������� ���Զ����Ե������Ҳʹ�� 2016-09-14

		ProcessActtacMonster();

		ProcessDaZuo();

		//liuwei ���帨������  2014-09-16

		ProcessFz();

		if ( m_playerstate == player_isin_dazuo )
		{
			DOUBLE d1,d2;
			d1 = (DOUBLE)HERO->GetLife();
			d2 = (DOUBLE)HERO->DoGetMaxLife();
			if (d1 == d2)
			{
				CAbility* pAbility = HERO->GetAbilityGroup()->GetAbility( 401 );
				if( pAbility == NULL )
				{
					return ;
				}
				while (TRUE)
				{

					pAbility->Use();

					break;
				}

				m_playerstate = player_isin_idel;
			}
		}
	}
}


void CPlayerAIManager::ProcessLifeProtect()
{
	DWORD curtime = timeGetTime();

	COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );

	if (!pOptionDlg)
	{
		return;
	}

	if (HERO->IsDied())
	return;

	for (int i=0; i<Protected_Num;i++)
	{
		switch (i)
		{
		case protected_life_first:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{
					DOUBLE d1 = (DOUBLE)HERO->GetLife();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxLife();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break ;
		case protected_neo_first:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{

					DOUBLE d1 = (DOUBLE)HERO->GetNaeRyuk();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxNaeRyuk();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break;
		case protected_aco_first:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{
					DOUBLE d1 = (DOUBLE)HERO->GetShield();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxShield();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break;
		case protected_life_second:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{
					DOUBLE d1 = (DOUBLE)HERO->GetLife();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxLife();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break;
		case protected_neo_second:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{
					DOUBLE d1 = (DOUBLE)HERO->GetNaeRyuk();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxNaeRyuk();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break;
		case protected_aco_second:
			{
				if ( m_GameLiftPriSet[i].isopen && (curtime - m_TimeForLife) >= m_GameLiftPriSet[i].timelong*1000 )
				{
					DOUBLE d1 = (DOUBLE)HERO->GetShield();
					DOUBLE d2 = (DOUBLE)HERO->DoGetMaxShield();
					UseQuickItem(d1,d2,curtime,i);
				}
			}
			break;
		}

	}
}

void CPlayerAIManager::UseQuickItem( DOUBLE minValue,DOUBLE maxValue ,DWORD curtime,int type)
{
	COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );

	if (!pOptionDlg)
	{
		return;
	}

	int j = (minValue/maxValue)*100 ;
	if (  j <= m_GameLiftPriSet[type].ivalue	)
	{
		QUICKMGR->UseQuickItem( m_GameLiftPriSet[type].keyword-1 );
		m_TimeForLife = curtime;
	}
}
class CUserInput;
extern CUserInput g_UserInput;
void CPlayerAIManager::ProcessActtacMonster()
{
	COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );

	if (!pOptionDlg)
	{
		return;
	}
	if (HERO->IsDied())
	{
		return;
	}

	VECTOR3 herotmppos,monstertmppos;

	double distunce = 0;

	if( m_playerstate == player_isin_dazuo )
	{
		return;
	}

	if (HERO->GetState() == eObjectState_SkillUsing)
	{
		return;
	}

	if (sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto)
	{

		if (OBJECTMGR->GetSelectedObject() && OBJECTMGR->GetSelectedObject()->GetObjectKind() == eObjectKind_Monster && !OBJECTMGR->GetSelectedObject()->IsDied())
		{
			HERO->GetPosition(&herotmppos);
			OBJECTMGR->GetSelectedObject()->GetPosition(&monstertmppos);
			double distuncetmp =( (monstertmppos.x-herotmppos.x)*(monstertmppos.x-herotmppos.x) + (monstertmppos.z-herotmppos.z)*(monstertmppos.z-herotmppos.z));
			AttactMonster(OBJECTMGR->GetSelectedObject(),distuncetmp);
			return;
		}
	
		ObjectArray<LPOBJECT> oArray;
		OBJECTMGR->GetTargetInRange(&Heropos,sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r*100,&oArray,FALSE);
		oArray.SetPositionHead();
		LPOBJECT lptmpMons = NULL;

		bool bInit = false;
		for (int i=0;i<oArray.nObjectNum;i++)
		{
			LPOBJECT lpObj = oArray.GetNextObject();
			BYTE wJobMonsterKind = lpObj->GetObjectKind();

			if (wJobMonsterKind & eObjectKind_Monster)
			{

				HERO->GetPosition(&herotmppos);
				lpObj->GetPosition(&monstertmppos);
				double distuncetmp =( (monstertmppos.x-herotmppos.x)*(monstertmppos.x-herotmppos.x) + (monstertmppos.z-herotmppos.z)*(monstertmppos.z-herotmppos.z));/*(monstertmppos.y-herotmppos.y)*(monstertmppos.y-herotmppos.y) );*/// +(monstertmppos.z-herotmppos.z)*(monstertmppos.z-herotmppos.z));
				if (!bInit)
				{
					lptmpMons = lpObj;
					distunce = distuncetmp;
					bInit = true;
					continue;
				}

				if (distuncetmp < distunce)
				{
					distunce = distuncetmp;
					lptmpMons = lpObj;
				}
			}
		}

		AttactMonster(lptmpMons,distunce);

	}
}

void CPlayerAIManager::ProcessFz()
{

	DWORD curtime = timeGetTime()/*time(NULL)*/;

	if(sCPlayerAI.m_GameFzSkillSet[0].isopen && (curtime-  m_TimeForFzSkill[0])>sCPlayerAI.m_GameFzSkillSet[0].timelong*1000)
	{
		QUICKMGR->UseQuickItem( sCPlayerAI.m_GameFzSkillSet[0].keyword-1);

		m_TimeForFzSkill[0]=timeGetTime();

	}
	if(sCPlayerAI.m_GameFzSkillSet[1].isopen && (curtime-  m_TimeForFzSkill[1])>sCPlayerAI.m_GameFzSkillSet[1].timelong*1000)
	{
		QUICKMGR->UseQuickItem( sCPlayerAI.m_GameFzSkillSet[1].keyword-1);

		m_TimeForFzSkill[1]=timeGetTime();

	}

	if(sCPlayerAI.m_GameFzSkillSet[2].isopen && (curtime-  m_TimeForFzSkill[2])>sCPlayerAI.m_GameFzSkillSet[2].timelong*1000)
	{
		QUICKMGR->UseQuickItem( sCPlayerAI.m_GameFzSkillSet[2].keyword-1);

		m_TimeForFzSkill[2]=timeGetTime();

	}

	if(sCPlayerAI.m_GameFzSkillSet[3].isopen && (curtime-  m_TimeForFzSkill[3])>sCPlayerAI.m_GameFzSkillSet[3].timelong*1000)
	{
		QUICKMGR->UseQuickItem( sCPlayerAI.m_GameFzSkillSet[3].keyword-1);

		m_TimeForFzSkill[3]=timeGetTime();

	}

	if(sCPlayerAI.m_GameFzSkillSet[4].isopen && (curtime-  m_TimeForFzSkill[4])>sCPlayerAI.m_GameFzSkillSet[4].timelong*1000)
	{
		QUICKMGR->UseQuickItem( sCPlayerAI.m_GameFzSkillSet[4].keyword-1);

		m_TimeForFzSkill[4]=timeGetTime();

	}


}


void CPlayerAIManager::AttactMonster( LPOBJECT lpObj,double distance1 )
{
	if (!lpObj)
		return;

	BYTE wJobMonsterKind = lpObj->GetObjectKind();

	if (wJobMonsterKind & eObjectKind_Monster)
	{
		if ( lpObj->IsDied() == FALSE )
		{

			if (time(NULL) - m_TimeForActtact >= 1)
			{
				CMonster* pMonster = (CMonster*)lpObj;

				OBJECTMGR->SetSelectedObject(pMonster);

				if (sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill1) 
				{
					BOOL statusflg  = FindSkillStatusFLg(256,pMonster);
					if ( !statusflg/* !pMonster->IsAttacted() */)
					{
						CSkillInfo* pInfo = SKILLMGR->GetSkillInfo(1202);
						const double distance = sqrt(distance1);

						if ( distance > pInfo->GetSkillRange() )
						{

							VECTOR3 vMonsterPos;
							VECTOR3 vHeroPos;
							VECTOR3 vSestinationPos;
							VECTOR3 vDir;
							VECTOR3 vNormal;
							pMonster->GetPosition(&vMonsterPos);
							HERO->GetPosition(&vHeroPos);
							vDir = vMonsterPos - vHeroPos;
							Normalize(&vNormal, &vDir);
							float moveDistance = (float)(distance - pInfo->GetSkillRange() + 30.0f);
							if (moveDistance < 30.0f)
								moveDistance = 30.0f;
							VECTOR3_MULEQU_FLOAT(&vNormal, moveDistance);
							VECTOR3_ADD_VECTOR3(&vSestinationPos, &vHeroPos, &vNormal);
							MOVEMGR->SetHeroTarget(&vSestinationPos);
							HERO->DisableAutoAttack();
							HERO->SetCurComboNum(0);
							HERO->SetMovingAction(NULL);
							m_TimeForActtact = time(NULL);
						}
						else
						{				
							PlayerUseSkill(pInfo) ;

							m_TimeForActtact = time(NULL);
						}
						return;
					}
				}

				//OBJECTMGR->SetSelectedObject(pMonster);//OnClickMonster(9,pMonster);	

				if (HERO->GetLevel() < 5)
				{
					g_UserInput.GetHeroMove()->AttackSelectedObject();
				}
				else
				{
					if (!sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 && !sCPlayerAI.m_AttactedSet.AutoSkill.Auto2)
					{
						g_UserInput.GetHeroMove()->AttackSelectedObject();
					}
					else 	
					{

						if (sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 && sCPlayerAI.m_AttactedSet.AutoSkill.Auto2) 
						{
							//liuwei 2014-10-21 �жϼ���ʹ��!,�����������ͷţ��򲻰�����! �����������ʹ��Ȼ���������������

							int nRan = random(1,100);

							if (nRan < 50)
							{
								if(HERO->GetState() != eObjectState_SkillUsing)
								{
								   QUICKMGR->UseQuickItem( sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1-1 );
								}
							}
							else
							{
								if(!HERO->GetState() != eObjectState_SkillUsing)
								{
								  QUICKMGR->UseQuickItem( sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2-1 );
								}
							}


						}
					    if(sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 && !sCPlayerAI.m_AttactedSet.AutoSkill.Auto2)
						{
							if(HERO->GetState() != eObjectState_SkillUsing)
							{
							  QUICKMGR->UseQuickItem( sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1-1 );
							}
						}
			            if(!sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 && sCPlayerAI.m_AttactedSet.AutoSkill.Auto2)
						{
							if(HERO->GetState() != eObjectState_SkillUsing)
							{
							   QUICKMGR->UseQuickItem( sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2-1 );
							}
						}
					}
				}
				m_TimeForActtact = time(NULL);
			}
		}
	}
}

void CPlayerAIManager::ClcDazuo(DOUBLE d1,DOUBLE d2,int pecent)
{
	COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );

	if (!pOptionDlg)
	{
		return;
	}
	if( m_playerstate == player_isin_dazuo )
		return;

	DOUBLE tmtpmt = (d1/d2)*100 ;

	if (tmtpmt < pecent)
	{
		CAbility* pAbility = HERO->GetAbilityGroup()->GetAbility( 401 );

		if( pAbility == NULL )
			return ;
		while (TRUE)
		{
			if(HERO->GetState() != eObjectState_None && HERO->GetState() != eObjectState_Immortal)
			{

				return;
			}

			pAbility->Use();

			break;
		}

		m_playerstate = player_isin_dazuo;
	}
}

void CPlayerAIManager::ProcessDaZuo()
{
	COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );

	if (!pOptionDlg)
	{
		return;
	}

	if (sCPlayerAI.m_AttactedSet.AutoDaZuo.Auto)
	{
		//liuwei 2014-01-31 ����ʼ���� ��Ϊ����״̬ ���������

		if(HERO->GetState()==3)
		{
			 if(m_MonsterAttrTime>m_AttactedSet.AutoDaZuo.beActtactTimes) //2014-10-12 liuwei ��ִ�д��������ǹ��﹥��û�дﵽ���������������! 
			 {
				CAbility* pAbility = HERO->GetAbilityGroup()->GetAbility( 401 );

				if(pAbility)
				{
					pAbility->Use();
	
					m_MonsterAttrTime=0; 

					m_playerstate=player_isin_acttact_monster;
				}	
			}
		}

		DOUBLE d1,d2;
		d1 = (DOUBLE)HERO->GetLife();
		d2 = (DOUBLE)HERO->DoGetMaxLife();
		ClcDazuo(d1,d2,sCPlayerAI.m_AttactedSet.AutoDaZuo.lifePecent);

		d1 = (DOUBLE)HERO->GetNaeRyuk();
		d2 = (DOUBLE)HERO->DoGetMaxNaeRyuk();

		ClcDazuo(d1,d2,sCPlayerAI.m_AttactedSet.AutoDaZuo.NerPecent);

		d1 = (DOUBLE)HERO->GetShield();
		d2 = (DOUBLE)HERO->DoGetMaxShield();
		ClcDazuo(d1,d2,sCPlayerAI.m_AttactedSet.AutoDaZuo.HutiPecent);

	}
}

BOOL CPlayerAIManager::PlayerUseSkill(CSkillInfo* pInfo)
{
	if( HERO->GetCharacterTotalInfo()->bVisible == FALSE ) return FALSE;	//�ϲk�ѭq ���ĵ��q�P.

	CActionTarget Target;

	if( !pInfo )				return FALSE;

	WORD wSkillKind = pInfo->GetSkillKind();

	if( (HERO->InTitan()) && (SKILLMGR->CheckSkillKind(wSkillKind) == FALSE) )
	{
		pInfo = SKILLMGR->GetSkillInfo(pInfo->GetSkillIndex());
	}

	if( pInfo->GetSkillInfo()->TargetKind == 0)			// �b��
	{
		CObject * targetObj = OBJECTMGR->GetSelectedObject();

		if( targetObj )
		{
			if( targetObj->IsDied() || targetObj->GetState() == eObjectState_Die )
				return FALSE;

			Target.InitActionTarget(targetObj,NULL);

			HERO->DisableAutoAttack();		
		}
		else
		{
			CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(400) );
			return FALSE;
		}
	}
	else if(pInfo && pInfo->GetSkillInfo()->TargetKind == 1)		// �U�}
	{
		Target.InitActionTarget(HERO,NULL);		// �U�}�� �æ����
	}

	if(pInfo && !pInfo->GetSpecialState())
	{
		if(HERO->GetSingleSpecialState(eSingleSpecialState_Hide))
		{
			CHATMGR->AddMsg(CTC_SYSMSG, CHATMGR->GetChatMsg(1329));
			return FALSE;
		}
	}

	SKILLMGR->SetSkill(pInfo);

	return SKILLMGR->OnSkillCommand( HERO, &Target, TRUE );
}

void CPlayerAIManager::ProcessNotMainSkill()
{
	if( m_playerstate == player_isin_dazuo )

		return;

	if (HERO->IsDied())
		return;

	DWORD cCurTime = time(NULL);

	CSkillInfo * pInfo=NULL;

	CSkillInfo * pInfo2=NULL;

	pInfo = SKILLMGR->GetSkillInfo(61);//liuwei ����һ��ʹ��״̬�ж� 2015-12-24 �@

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[6]) >120 ) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill9)
		   {
				UseMuGongSkill(pInfo->GetSkillIndex());
				m_TimeForNotMainSkill[6] = cCurTime;
		    }
	     }
	}

	pInfo = SKILLMGR->GetSkillInfo(1110);//liuwei �����ʹ��״̬�ж� 2015-12-24 �@

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[5]) > 120) //liuwei 120����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill8)
		   {   
			   UseMuGongSkill(pInfo->GetSkillIndex());
			   m_TimeForNotMainSkill[5] = cCurTime;
		    }
	     }

		
	}

	pInfo = SKILLMGR->GetSkillInfo(900);//liuwei ����ʹ�õ�������

	if (pInfo)
	{
	    if (cCurTime - m_TimeForTuna > 1)
		{
			if (sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa)
			{
				DOUBLE d1 = (DOUBLE)HERO->GetLife();
				DOUBLE d2 = (DOUBLE)HERO->DoGetMaxLife();
				DOUBLE tmpdouble = (d1/d2)*100;
				if ( tmpdouble < sCPlayerAI.m_AttactedSet.NotMainSkill.LifeLimitPecent)
				{
					pInfo2 = SKILLMGR->GetSkillInfo(910);

					if(pInfo2)
					{
						int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

						if(SkillLevel!=0)
						{
							pInfo=pInfo2;
						}
					}

					if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
					{
						PlayerUseSkill(pInfo);
					}

					m_TimeForTuna = time(NULL);
				}
			}
		}
	}

	pInfo = SKILLMGR->GetSkillInfo(702);//liuwei ʹ����ϼ���� 2016-09-08

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[0]) > 10) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill3)
		   {
                pInfo2 = SKILLMGR->GetSkillInfo(712);

				if(pInfo2)
				{
				     int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

					 if(SkillLevel!=0)
					 {
                        pInfo=pInfo2;
					 }
				}

			    if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
				{
					PlayerUseSkill(pInfo);
				}

				m_TimeForNotMainSkill[0] = time(NULL);

		    }
	     }
		

	}

	pInfo = SKILLMGR->GetSkillInfo(802);  //liuwei ��������ʹ��

    if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[1]) > 10 ) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill4)
		   {
                pInfo2 = SKILLMGR->GetSkillInfo(812);

				if(pInfo2)
				{
				     int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

					 if(SkillLevel!=0)
					 {
                        pInfo=pInfo2;
					 }
				}

			    if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
				{
					PlayerUseSkill(pInfo);
				}

				m_TimeForNotMainSkill[1] = time(NULL);

		    }
	     }
	}



	pInfo = SKILLMGR->GetSkillInfo(902);//liuwei �ƻ���ľʹ��

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[2]) > 10 ) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill5)
		   {
                pInfo2 = SKILLMGR->GetSkillInfo(911);

				if(pInfo2)
				{
				     int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

					 if(SkillLevel!=0)
					 {
                        pInfo=pInfo2;
					 }
				}

			    if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
				{
					PlayerUseSkill(pInfo);
				}

				m_TimeForNotMainSkill[2] = time(NULL);

		    }
	     }

	}


	pInfo = SKILLMGR->GetSkillInfo(1002);   //liuwei ��������ʹ��

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[3]) > 10 ) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill6)
		   {
                pInfo2 = SKILLMGR->GetSkillInfo(1012);

				if(pInfo2)
				{
				     int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

					 if(SkillLevel!=0)
					 {
                        pInfo=pInfo2;
					 }
				}

			    if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
				{
					PlayerUseSkill(pInfo);
				}

				m_TimeForNotMainSkill[3] = time(NULL);
		    }
	     }


	}

	pInfo = SKILLMGR->GetSkillInfo(1102);//liuwei ������ʯʹ��

	if (pInfo)
	{
		if ( (cCurTime-m_TimeForNotMainSkill[4]) > 10 ) //liuwei 10����һ�μ���״̬
	    {
		   if ( sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill7)
		   {
                pInfo2 = SKILLMGR->GetSkillInfo(1112);

				if(pInfo2)
				{
				     int SkillLevel = HERO->GetMugongLevel(pInfo2->GetSkillIndex());

					 if(SkillLevel!=0)
					 {
                        pInfo=pInfo2;
					 }
				}

			    if (m_SkillIdSet.find(pInfo->GetSkillInfo()->SkillIdx) == m_SkillIdSet.end())
				{
					PlayerUseSkill(pInfo);
				}

				m_TimeForNotMainSkill[4] = time(NULL);
		    }
	     }
	}
  
}


BOOL CPlayerAIManager::FindSkillStatusFLg( DWORD dwFlg , CMonster* pMonster)
{
	if (!pMonster)
		return FALSE;

	cPtrList& cPtrL = pMonster->GetSkillStatusList();
	PTRLISTPOS pos = cPtrL.GetHeadPosition();
	while( pos )
	{
		CStatus* pData = (CStatus*)cPtrL.GetNext( pos );
		if( pData->GetFlag() == dwFlg)
			return TRUE;
	}
	return FALSE;
}


//liuwei 2014-02-22 �����Զ��������  2014-06-10 �޸��Զ����

void CPlayerAIManager::StartReBulidProcess()
{

   DWORD dwCurTime = MHTIMEMGR->GetNewCalcCurTime();
	
   m_ReBuildTime   = dwCurTime - 30000;

   IsFirstRun=FALSE;
}


void  CPlayerAIManager::ProcessReBuild()   //liuwei �Զ�������� 2016-08-20
{  
	if(sCPlayerAI.m_GameFzConfig.isReBulid ==TRUE)
	{

		if(IsFirstRun==TRUE)
		{
            StartReBulidProcess(); //liuwei �״�ִ�и������������!
		}

		if(gCurTime - m_ReBuildTime >= 30000 )
		{
                  
			m_ReBuildTime  += 30000;


		    if(HERO->GetState()==eObjectState_Die)
		    {

				if(m_PlayerDealTime<sCPlayerAI.m_GameFzConfig.isReBulidTime)
				{
					cDialog* WantReg_Dialog = WINDOWMGR->GetWindowForID(WANTREG_DLG); //liuwei ����������ʹ��� ���Զ��ر�

					if(WantReg_Dialog)
					{
                          
						WantReg_Dialog->SetActive(FALSE); //liuwei �Զ���������в��������� 2018-08-20

					}

					cDialog* Re_Dialog = WINDOWMGR->GetWindowForID(CR_DIALOG); //liuwei �ж��Ƿ��Ѿ����������

					if(Re_Dialog)
					{

						if( EXITMGR->IsExitWaiting() )	//liuwei �����˳���Ϸ�����в��ܸ���
						{
							CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(643) );
							GAMEIN->GetReviveDialog()->SetActive( FALSE );
							return;
						}

						MSGBASE msg;
						msg.Category = MP_CHAR_REVIVE;
						msg.Protocol = MP_CHAR_REVIVE_PRESENTSPOT_SYN;
						msg.dwObjectID = HEROID;
						NETWORK->Send(&msg, sizeof(msg));

						cDialog* pDlg = WINDOWMGR->GetWindowForID( MBI_REVIVECONFIRM );
						if( pDlg )
						{
							WINDOWMGR->AddListDestroyWindow( pDlg );
							ITEMMGR->ReviveOtherConfirm( FALSE );
						}

					}
				}
				else
				{       //liuwei ����������������ƽ���Ҵ��ͻ�����1��!
					    DWORD wMapNum,gChannelNum;
						wMapNum=17;
						gChannelNum=1;
						MSG_NAME_DWORD2 msg;
						msg.Category	= MP_CHEAT;
						msg.Protocol	= MP_CHEAT_CHANGEMAP_SYN;
						msg.dwObjectID	= HEROID;
						msg.dwData1		= (DWORD)wMapNum;
						msg.dwData2		= (DWORD)gChannelNum;
						msg.Name[0]		= 0;	//hero
						NETWORK->Send( &msg, sizeof(msg) );
						m_PlayerDealTime=0;
				}
				
		    }
			
	     }

	}

}

void CPlayerAIManager::ProcessCheckArea()
{
     DWORD curtime = timeGetTime();

     if(curtime-m_CheckAreaTime>20000)  //liuwei  20������һ�ν�ɫ�һ���Χ
	 {
		 VECTOR3 vHeroPos;

		 HERO->GetPosition(&vHeroPos);

		 double distuncetmp =( (vHeroPos.x-Heropos.x)*(vHeroPos.x-Heropos.x) + (vHeroPos.z-Heropos.z)*(vHeroPos.z-Heropos.z));

		 if(sqrt(distuncetmp)> (sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r*100))//liuwei ��ɫ��ǰλ����һ���λ�ó����һ���Χ�����������
		 {
			MOVEMGR->SetHeroTarget(&Heropos);
			HERO->DisableAutoAttack();
			HERO->SetCurComboNum(0);
			HERO->SetMovingAction(NULL);
		 }

		 m_CheckAreaTime=timeGetTime();
			
	 }
}

void CPlayerAIManager::UseMuGongSkill(DWORD MugongIdx)
{
	CMugongDialog * p_MuGongDialog = GAMEIN->GetMugongDialog();

	if(p_MuGongDialog)
	{
		CMugongBase * p_Base=NULL;

		for(int i=600;i<620;i++)  
		{
			p_Base=p_MuGongDialog->GetMugongAbs(i);

			if(p_Base)
			{
				if(p_Base->GetItemIdx()==MugongIdx)
				{
					p_MuGongDialog->ExcuteMugong(i);
					break;
				}
			}
		}
	}
}

void CPlayerAIManager::SetSkillTime(DWORD skillIndex)
{
	if(skillIndex==61)
	{
        m_TimeForNotMainSkill[6] = time(NULL);
	}
	else if(skillIndex==1110)
	{
        m_TimeForNotMainSkill[5] = time(NULL);
	}
}