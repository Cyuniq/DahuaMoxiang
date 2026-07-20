#include "stdafx.h"
#include "PlayerAIDialog.h"
#include "PlayerAIManager.h"
#include "cWindowManager.h"
#include "WindowIDEnum.h"
#include "./interface/cEditBox.h"
#include "./Interface/cWindowManager.h" 
#include "./Interface/cPushupButton.h"
#include "./Interface/cGuageBar.h"
#include "./Interface/cCheckBox.h"
#include "./interface/cStatic.h"
#include "./interface/cCheckbox.h"     
#include "./Interface/cListDialog.h"    
#include "ObjectStateManager.h"
#include "ObjectManager.h"
#include "cSpin.h"
#include "MHMap.h"
#include "ChatManager.h"

#define  _PlayerAI_Config_ "./Ini/PlayerAI.ini"

extern HWND _g_hWnd;


CPlayerAIDialog::CPlayerAIDialog()
{

}

CPlayerAIDialog::~CPlayerAIDialog()
{

}

void CPlayerAIDialog::Add(cWindow * window)
{
	if(window->GetType() == WT_PUSHUPBUTTON)
		AddTabBtn(curIdx1++, (cPushupButton * )window);
	else if(window->GetType() == WT_DIALOG)
		AddTabSheet(curIdx2++, window);
	else 
		cTabDialog::Add(window);
}

void CPlayerAIDialog::Linking()
{
	
}

void CPlayerAIDialog::OnActionEvent(LONG lId, void * p, DWORD we)
{
	if( we & WE_BTNCLICK )
	{
	    if( lId == PLAYERAI_GET_POINT) //liuwei ��ȡ�һ�������
		{
			cDialog* pDlg = (cDialog*)GetTabSheet(1);

			if (pDlg)
			{	

				HERO->GetPosition(&sCPlayerAI.Heropos);	 //liuwei 2014-11-25 ���ڹҶ���д������

				sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x=(int)(sCPlayerAI.Heropos.x/100);

				sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y=(int)(sCPlayerAI.Heropos.z/100);

				sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.LastMap= MAP->GetMapNum();  //liuwei ����ǰ��¼���ڵ�ͼ 2016-08-25

				char TempPosX[10];

				char TempPosY[10];

				itoa(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x,TempPosX,10);

				itoa(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y,TempPosY,10);

				((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONX ))->SetEditText(TempPosX)  ;

				((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONZ ))->SetEditText(TempPosY) ;

				WriteConfigToIni();
				
			}
		}
		else if(lId == PLAYERAI_SAVE_BTN)  //liuwei �����ڹ����� 2016-03-15
		{
             WriteConfigToIni();           //liuwei ���������д��ini�����ļ� 2016-03-15
		}
		else if(lId==PLAYERAI_EXIT_BTN)    //liuwei �ر��ڹ����ô��� 2016-03-15
		{
            SetActive(FALSE);
		}
	}
}


BOOL CPlayerAIDialog::WriteString(LPCTSTR section, LPCTSTR key, char *stringtoadd, char *filename)
{
    CHAR FilePath[255]; 
    GetModuleFileName(NULL,FilePath,255); 
    (strrchr(FilePath,'\\'))[1] = 0; 
    strcat(FilePath,filename);
    return ::WritePrivateProfileString(section,key,stringtoadd,FilePath);
} 


DWORD CPlayerAIDialog::ReadString(char *section, char * key,  char stringtoread[],  char * filename)
{
    CHAR FilePath[255]; 
    GetModuleFileName(NULL,FilePath,255); 
    (strrchr(FilePath,'\\'))[1] = 0; 
    strcat(FilePath,filename);
    return ::GetPrivateProfileString(section, key,NULL,stringtoread,255,FilePath);
} 

void CPlayerAIDialog::ReadConfigFromIni()
{
	char stringtoread[200];
	memset(stringtoread,0,200);
	for (int i=0;i<Protected_Num;i++)
	{
		char buff[256];
		sprintf(buff,"Protect%d",i+1);
		ReadString(buff, "isopen", stringtoread, _PlayerAI_Config_);
		sCPlayerAI.m_GameLiftPriSet[i].isopen = atoi(stringtoread);
		memset(stringtoread,0,200);
		ReadString(buff, "keyword", stringtoread, _PlayerAI_Config_);
		sCPlayerAI.m_GameLiftPriSet[i].keyword = atoi(stringtoread);
		memset(stringtoread,0,200);
		ReadString(buff, "timelong", stringtoread, _PlayerAI_Config_);
		sCPlayerAI.m_GameLiftPriSet[i].timelong = atoi(stringtoread);
		memset(stringtoread,0,200);
		ReadString(buff, "ivalue", stringtoread, _PlayerAI_Config_);
		sCPlayerAI.m_GameLiftPriSet[i].ivalue = atoi(stringtoread);
	}
	memset(stringtoread,0,200);
	ReadString("Acttact", "autoacttact", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "x", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "y", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "r", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "LastMap", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.LastMap= atoi(stringtoread);       //liuwei ���һ���ͼ���뵽���� 2016-08-29

	//liuwei ������λ��д��һ����� 2014-11-26

	sCPlayerAI.Heropos.x=sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x*100;

	sCPlayerAI.Heropos.z=sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y*100;

	memset(stringtoread,0,200);
	ReadString("Acttact", "autodazuo", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoDaZuo.Auto = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "lifePecent", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoDaZuo.lifePecent = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "NerPecent", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoDaZuo.NerPecent = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "HutiPecent", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoDaZuo.HutiPecent = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "beActtactTimes", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoDaZuo.beActtactTimes = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "automainskill1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "automainskill2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoSkill.Auto2 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "mainkeypress1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "mainkeypress2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill1 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill2 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill3", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill3 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill4", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill4 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill5", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill5 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill6", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill6 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill7", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill7 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill8", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill8 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "Autoskill9", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill9 = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "AutoToNa", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "LifeLimitPecent", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.LifeLimitPecent = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "AutoAoeSkill", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoAoeSkill = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "ereaR", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.ereaR = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "MonsterNumLimit", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.MonsterNumLimit = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Acttact", "AoePressKey", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.PressKey = atoi(stringtoread);


	//liuwei 2014-07-22 ��ȡ�������� ��

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoReConn", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzConfig.isReConnServer = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoCallPet", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzConfig.isAutoCallPet = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoCloseKillWin", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzConfig.isAutoCloseGetItemWin = atoi(stringtoread);

	//liuwei �Զ�������Զ������ȡ��ϵͳ  2016-08-20

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoReBuild", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzConfig.isReBulid = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoReBuildTime", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzConfig.isReBulidTime = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillPower1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[0].isopen = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillKey1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[0].keyword = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillSecond1", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[0].timelong = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillPower2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[1].isopen = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillKey2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[1].keyword = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillSecond2", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[1].timelong = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillPower3", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[2].isopen = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillKey3", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[2].keyword = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillSecond3", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[2].timelong = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillPower4", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[3].isopen = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillKey4", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[3].keyword = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillSecond4", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[3].timelong = atoi(stringtoread);

	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillPower5", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[4].isopen = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillKey5", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[4].keyword = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("FzConfig", "AutoFzSkillSecond5", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_GameFzSkillSet[4].timelong = atoi(stringtoread);

	//liuwei ���Ƿ����ض���������� 2016-09-20
	memset(stringtoread,0,200);
	ReadString("Other", "HidePet", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_OtherSet.hidepet = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Other", "HideNpc", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_OtherSet.hidenpc = atoi(stringtoread);
	memset(stringtoread,0,200);
	ReadString("Other", "HideMonster", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_OtherSet.hidemonster = atoi(stringtoread);

	//liuwei ���������ݰ󶨵���� 2016-03-15

	cDialog* pDlg = (cDialog*)GetTabSheet(0);

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_LIFECHARGEGUARD ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[0].isopen);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MAGICCHARGEGUARD ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[1].isopen);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SHIELDCHARGEGUARD ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[2].isopen);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_LIFECHARGEGUARD2 ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[3].isopen);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MAGICCHARGEGUARD2 ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[4].isopen);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SHIELDCHARGEGUARD2 ))->SetChecked(sCPlayerAI.m_GameLiftPriSet[5].isopen);

	char tmp[10];
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[0].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_LIFEPERCENT ))->SetEditText(tmp)   ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[1].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_MAGICPERCENT ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[2].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_SHIELDPERCENT ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[3].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_LIFEPERCENT2 ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[4].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_MAGICPERCENT2 ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[5].ivalue,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_SHIELDPERCENT2 ))->SetEditText(tmp) ;
	
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[0].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEKEYCODE ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[1].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICKEYCODE ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[2].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDKEYCODE ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[3].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEKEYCODE2 ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[4].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICKEYCODE2 ))->SetEditText(tmp)   ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[5].keyword,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDKEYCODE2 ))->SetEditText(tmp)   ;
	
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[0].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEDELAY ))->SetEditText(tmp)  ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[1].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICDELAY ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[2].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDDELAY ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[3].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEDELAY2 ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[4].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICDELAY2 ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameLiftPriSet[5].timelong,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDDELAY2 ))->SetEditText(tmp) ;
    

	pDlg = (cDialog*)GetTabSheet(1);

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOHUNT ))->SetChecked(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto);
	memset(tmp,0,10);
	itoa( sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONX ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONZ ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_HUNTDISTANCE ))->SetEditText(tmp);

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOUNGI ))->SetChecked(sCPlayerAI.m_AttactedSet.AutoDaZuo.Auto);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoDaZuo.lifePecent ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEUNGI ))->SetEditText(tmp);
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoDaZuo.NerPecent ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICUNGI ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoDaZuo.HutiPecent ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDUNGI ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoDaZuo.beActtactTimes ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_ATTACKUNGI ))->SetEditText(tmp) ;

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKILL1 ))->SetChecked(sCPlayerAI.m_AttactedSet.AutoSkill.Auto1);
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1 ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLKEYCODE1 ))->SetEditText(tmp);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKILL2 ))->SetChecked(sCPlayerAI.m_AttactedSet.AutoSkill.Auto2);
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2 ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLKEYCODE2 ))->SetEditText(tmp) ;

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTODOWNDEFENCE ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill1);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTODOWNATTACK ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill2);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOFIRE ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill3);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOWATER ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill4);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOTREE ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill5);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOIRON ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill6);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOEARTH ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill7);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOEARTHGUARD ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill8);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKIPEFFECT ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill9);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOADDLIFESKILL ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa);
	
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.NotMainSkill.LifeLimitPecent ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLADDLIFEPERCENT ))->SetEditText(tmp) ;

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOMULTISKILL ))->SetChecked(sCPlayerAI.m_AttactedSet.NotMainSkill.AutoAoeSkill);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.NotMainSkill.ereaR ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLDISTANCE ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.NotMainSkill.MonsterNumLimit ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLNUM ))->SetEditText(tmp) ;
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_AttactedSet.NotMainSkill.PressKey ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLCODE ))->SetEditText(tmp);



	pDlg = (cDialog*)GetTabSheet(2);

    //liuwei  ��ȡ�ڹҸ������� 2014-02-24

	((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_RECONN_CHK ))->SetChecked(sCPlayerAI.m_GameFzConfig.isReConnServer);

	((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_PET_CHK ))->SetChecked(sCPlayerAI.m_GameFzConfig.isAutoCallPet);

	((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_KILL_CHK ))->SetChecked(sCPlayerAI.m_GameFzConfig.isAutoCloseGetItemWin);

	//liuwei the auto skill 1

	((cCheckBox*)pDlg->GetWindowForID(OTI_AUTO_SKILL_CHK1))->SetChecked(sCPlayerAI.m_GameFzSkillSet[0].isopen);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[0].keyword ,tmp,10);
	((cSpin*)pDlg->GetWindowForID( OTI_SPIN_AOTU_SKILL1))->SetEditText(tmp);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[0].timelong ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND1))->SetEditText(tmp);

	//liuwei the auto skill 2

	((cCheckBox*)pDlg->GetWindowForID(OTI_AUTO_SKILL_CHK2))->SetChecked(sCPlayerAI.m_GameFzSkillSet[1].isopen);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[1].keyword ,tmp,10);
	((cSpin*)pDlg->GetWindowForID( OTI_SPIN_AOTU_SKILL2))->SetEditText(tmp);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[1].timelong ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND2))->SetEditText(tmp);

	//liuwei the auto skill 3

	((cCheckBox*)pDlg->GetWindowForID(OTI_AUTO_SKILL_CHK3))->SetChecked(sCPlayerAI.m_GameFzSkillSet[2].isopen);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[2].keyword ,tmp,10);
	((cSpin*)pDlg->GetWindowForID( OTI_SPIN_AOTU_SKILL3))->SetEditText(tmp);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[2].timelong ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND3))->SetEditText(tmp);


	//liuwei the auto skill 4

	((cCheckBox*)pDlg->GetWindowForID(OTI_AUTO_SKILL_CHK4))->SetChecked(sCPlayerAI.m_GameFzSkillSet[3].isopen);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[3].keyword ,tmp,10);
	((cSpin*)pDlg->GetWindowForID( OTI_SPIN_AOTU_SKILL4))->SetEditText(tmp);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[3].timelong ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND4))->SetEditText(tmp);

	//liuwei the auto skill 5

	((cCheckBox*)pDlg->GetWindowForID(OTI_AUTO_SKILL_CHK5))->SetChecked(sCPlayerAI.m_GameFzSkillSet[4].isopen);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[4].keyword ,tmp,10);
	((cSpin*)pDlg->GetWindowForID( OTI_SPIN_AOTU_SKILL5))->SetEditText(tmp);

	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzSkillSet[4].timelong ,tmp,10);
	((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND5))->SetEditText(tmp);
	//liuwei �������������д�뵽��� 2016-08-20

	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOREBUILD))->SetChecked(sCPlayerAI.m_GameFzConfig.isReBulid);
	memset(tmp,0,10);
	itoa(sCPlayerAI.m_GameFzConfig.isReBulidTime,tmp,10);
	((cEditBox*)pDlg->GetWindowForID(  OTI_EDIT_AUTO_REBUILD ))->SetEditText(tmp) ;

	pDlg = (cDialog*)GetTabSheet(3);
	//liuwei ���س��� NPC ������ 2016-09-20 ��������
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDEPET ))->SetChecked(sCPlayerAI.m_OtherSet.hidepet);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDENPC ))->SetChecked(sCPlayerAI.m_OtherSet.hidenpc);
	((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDEMONSTER ))->SetChecked(sCPlayerAI.m_OtherSet.hidemonster);

}
void CPlayerAIDialog::WriteConfigToIni()
{
	cDialog* pDlg;

	pDlg = (cDialog*)GetTabSheet(0);

	//liuwei ���������д����� 2016-03-15

	sCPlayerAI.m_GameLiftPriSet[0].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_LIFECHARGEGUARD ))->IsChecked();
	sCPlayerAI.m_GameLiftPriSet[1].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MAGICCHARGEGUARD ))->IsChecked();
	sCPlayerAI.m_GameLiftPriSet[2].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SHIELDCHARGEGUARD ))->IsChecked();
	sCPlayerAI.m_GameLiftPriSet[3].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_LIFECHARGEGUARD2 ))->IsChecked();
	sCPlayerAI.m_GameLiftPriSet[4].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MAGICCHARGEGUARD2 ))->IsChecked();
	sCPlayerAI.m_GameLiftPriSet[5].isopen = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SHIELDCHARGEGUARD2 ))->IsChecked();

	sCPlayerAI.m_GameLiftPriSet[0].ivalue = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_LIFEPERCENT ))->GetEditText()  ) ;
	sCPlayerAI.m_GameLiftPriSet[1].ivalue = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_MAGICPERCENT ))->GetEditText() ) ;
	sCPlayerAI.m_GameLiftPriSet[2].ivalue = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_SHIELDPERCENT ))->GetEditText() ) ;
	sCPlayerAI.m_GameLiftPriSet[3].ivalue = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_LIFEPERCENT2 ))->GetEditText() ) ;
	sCPlayerAI.m_GameLiftPriSet[4].ivalue = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_MAGICPERCENT2 ))->GetEditText() ) ;
	sCPlayerAI.m_GameLiftPriSet[5].ivalue = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_EDIT_SHIELDPERCENT2 ))->GetEditText() ) ;

	sCPlayerAI.m_GameLiftPriSet[0].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEKEYCODE ))->GetEditText() )  ;
	sCPlayerAI.m_GameLiftPriSet[1].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICKEYCODE ))->GetEditText() )  ;
	sCPlayerAI.m_GameLiftPriSet[2].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDKEYCODE ))->GetEditText() )  ;
	sCPlayerAI.m_GameLiftPriSet[3].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEKEYCODE2 ))->GetEditText() )  ;
	sCPlayerAI.m_GameLiftPriSet[4].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICKEYCODE2 ))->GetEditText() )  ;
	sCPlayerAI.m_GameLiftPriSet[5].keyword = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDKEYCODE2 ))->GetEditText() )  ;

	sCPlayerAI.m_GameLiftPriSet[0].timelong = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEDELAY ))->GetEditText() ) ;
	sCPlayerAI.m_GameLiftPriSet[1].timelong = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICDELAY ))->GetEditText()) ;
	sCPlayerAI.m_GameLiftPriSet[2].timelong = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDDELAY ))->GetEditText()) ;
	sCPlayerAI.m_GameLiftPriSet[3].timelong = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEDELAY2 ))->GetEditText()) ;
	sCPlayerAI.m_GameLiftPriSet[4].timelong = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICDELAY2 ))->GetEditText()) ;
	sCPlayerAI.m_GameLiftPriSet[5].timelong = atoi(  ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDDELAY2 ))->GetEditText()) ;
	
	pDlg = (cDialog*)GetTabSheet(1);

	const BOOL bOldAutoHunt = sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto;
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOHUNT ))->IsChecked();
	if( bOldAutoHunt != sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto )
	{
		CHATMGR->AddMsg(
			CTC_SYSMSG,
			sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto ? "[\xE1\xF7\xC1\xD4]\xBF\xAA\xC6\xF4" : "[\xE1\xF7\xC1\xD4]\xB9\xD8\xB1\xD5");
	}
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONX ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_POSITIONZ ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_HUNTDISTANCE ))->GetEditText() );


	sCPlayerAI.m_AttactedSet.AutoDaZuo.Auto = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOUNGI ))->IsChecked();
	sCPlayerAI.m_AttactedSet.AutoDaZuo.lifePecent = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_LIFEUNGI ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoDaZuo.NerPecent = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MAGICUNGI ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoDaZuo.HutiPecent = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SHIELDUNGI ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoDaZuo.beActtactTimes = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_ATTACKUNGI ))->GetEditText() );

	sCPlayerAI.m_AttactedSet.AutoSkill.Auto1 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKILL1 ))->IsChecked();
	sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1 = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLKEYCODE1 ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.AutoSkill.Auto2 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKILL2 ))->IsChecked();
	sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2 = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLKEYCODE2 ))->GetEditText() );

	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill1 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTODOWNDEFENCE ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill2 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTODOWNATTACK ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill3 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOFIRE ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill4 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOWATER ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill5 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOTREE ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill6 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOIRON ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill7 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOEARTH ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill8 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOEARTHGUARD ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill9 = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOSKIPEFFECT ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOADDLIFESKILL ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.LifeLimitPecent = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_SKILLADDLIFEPERCENT ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoAoeSkill = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOMULTISKILL ))->IsChecked();
	sCPlayerAI.m_AttactedSet.NotMainSkill.ereaR = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLDISTANCE ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.NotMainSkill.MonsterNumLimit = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLNUM ))->GetEditText() );
	sCPlayerAI.m_AttactedSet.NotMainSkill.PressKey = atoi( ((cSpin*)pDlg->GetWindowForID(  OTI_SPIN_MULTISKILLCODE ))->GetEditText() );

    pDlg = (cDialog*)GetTabSheet(2);


	sCPlayerAI.m_GameFzConfig.isReConnServer=((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_RECONN_CHK ))->IsChecked();

	sCPlayerAI.m_GameFzConfig.isAutoCallPet=((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_PET_CHK))->IsChecked();

	sCPlayerAI.m_GameFzConfig.isAutoCloseGetItemWin=((cCheckBox*)pDlg->GetWindowForID( OTI_FZ_KILL_CHK))->IsChecked();

	sCPlayerAI.m_GameFzConfig.isReBulid=((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOREBUILD ))->IsChecked();  //liuwei ����д��ini

	sCPlayerAI.m_GameFzConfig.isReBulidTime=atoi(((cEditBox*)pDlg->GetWindowForID( OTI_EDIT_AUTO_REBUILD ))->GetEditText()); //liuwei �������д��ini

	sCPlayerAI.m_GameFzSkillSet[0].isopen=((cCheckBox*)pDlg->GetWindowForID( OTI_AUTO_SKILL_CHK1))->IsChecked();

	sCPlayerAI.m_GameFzSkillSet[0].keyword= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SKILL1))->GetEditText() );

	sCPlayerAI.m_GameFzSkillSet[0].timelong= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND1))->GetEditText());

	sCPlayerAI.m_GameFzSkillSet[1].isopen=((cCheckBox*)pDlg->GetWindowForID( OTI_AUTO_SKILL_CHK2))->IsChecked();

	sCPlayerAI.m_GameFzSkillSet[1].keyword= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SKILL2))->GetEditText() );

	sCPlayerAI.m_GameFzSkillSet[1].timelong= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND2))->GetEditText());

	sCPlayerAI.m_GameFzSkillSet[2].isopen=((cCheckBox*)pDlg->GetWindowForID( OTI_AUTO_SKILL_CHK3))->IsChecked();

	sCPlayerAI.m_GameFzSkillSet[2].keyword= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SKILL3))->GetEditText() );

	sCPlayerAI.m_GameFzSkillSet[2].timelong= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND3))->GetEditText());

	sCPlayerAI.m_GameFzSkillSet[3].isopen=((cCheckBox*)pDlg->GetWindowForID( OTI_AUTO_SKILL_CHK4))->IsChecked();

	sCPlayerAI.m_GameFzSkillSet[3].keyword= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SKILL4))->GetEditText() );

	sCPlayerAI.m_GameFzSkillSet[3].timelong= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND4))->GetEditText());

	sCPlayerAI.m_GameFzSkillSet[4].isopen=((cCheckBox*)pDlg->GetWindowForID( OTI_AUTO_SKILL_CHK5))->IsChecked();

	sCPlayerAI.m_GameFzSkillSet[4].keyword= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SKILL5))->GetEditText() );

	sCPlayerAI.m_GameFzSkillSet[4].timelong= atoi( ((cSpin*)pDlg->GetWindowForID(OTI_SPIN_AOTU_SECOND5))->GetEditText());

	pDlg = (cDialog*)GetTabSheet(3);

	//liuwei �����ض�������д��
	sCPlayerAI.m_OtherSet.hidepet=((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDEPET ))->IsChecked();
	sCPlayerAI.m_OtherSet.hidenpc=((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDENPC ))->IsChecked();
	sCPlayerAI.m_OtherSet.hidemonster=((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HIDEMONSTER ))->IsChecked();

	//liuwei ������д��ini 2016-03-15

	char stringtoread[200];
	memset(stringtoread,0,200);
	for (int i=0;i<Protected_Num;i++)
	{
		char buff[256];
		sprintf(buff,"Protect%d",i+1);
		sprintf(stringtoread,"%d",sCPlayerAI.m_GameLiftPriSet[i].isopen);
		WriteString(buff, "isopen", stringtoread, _PlayerAI_Config_);
		memset(stringtoread,0,200);
		sprintf(stringtoread,"%d",sCPlayerAI.m_GameLiftPriSet[i].keyword);
		WriteString(buff, "keyword", stringtoread, _PlayerAI_Config_);
		memset(stringtoread,0,200);
		sprintf(stringtoread,"%d",sCPlayerAI.m_GameLiftPriSet[i].timelong);
		WriteString(buff, "timelong", stringtoread, _PlayerAI_Config_);
		memset(stringtoread,0,200);
		sprintf(stringtoread,"%d",sCPlayerAI.m_GameLiftPriSet[i].ivalue);
		WriteString(buff, "ivalue", stringtoread, _PlayerAI_Config_);
	}
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.Auto);
	WriteString("Acttact", "autoacttact", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.x);
	WriteString("Acttact", "x", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.y);
	WriteString("Acttact", "y", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.r);
	WriteString("Acttact", "r", stringtoread, _PlayerAI_Config_);
    memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoActtactMonsterSet.LastMap);  //liuwei ���һ���ͼд��ini 2016-08-29
	WriteString("Acttact", "LastMap", stringtoread, _PlayerAI_Config_);

    //liuwei 2016-03-15 ������д��ini/PlayerAI.ini �ļ� 

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoDaZuo.Auto);
	WriteString("Acttact", "autodazuo", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoDaZuo.lifePecent);
	WriteString("Acttact", "lifePecent", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoDaZuo.NerPecent);
	WriteString("Acttact", "NerPecent", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoDaZuo.HutiPecent);
	WriteString("Acttact", "HutiPecent", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoDaZuo.beActtactTimes);
	WriteString("Acttact", "beActtactTimes", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoSkill.Auto1);
	WriteString("Acttact", "automainskill1", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoSkill.Auto2);
	WriteString("Acttact", "automainskill2", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoSkill.PressKey1);
	WriteString("Acttact", "mainkeypress1", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.AutoSkill.PressKey2);
	WriteString("Acttact", "mainkeypress2", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill1);
	WriteString("Acttact", "Autoskill1", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill2);
	WriteString("Acttact", "Autoskill2", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill3);
	WriteString("Acttact", "Autoskill3", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill4);
	WriteString("Acttact", "Autoskill4", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill5);
	WriteString("Acttact", "Autoskill5", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill6);
	WriteString("Acttact", "Autoskill6", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill7);
	WriteString("Acttact", "Autoskill7", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill8);
	WriteString("Acttact", "Autoskill8", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoSkill9);
	WriteString("Acttact", "Autoskill9", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa);
	WriteString("Acttact", "AutoToNa", stringtoread, _PlayerAI_Config_);
	sCPlayerAI.m_AttactedSet.NotMainSkill.AutoToNa = atoi(stringtoread);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.LifeLimitPecent);
	WriteString("Acttact", "LifeLimitPecent", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.AutoAoeSkill);
	WriteString("Acttact", "AutoAoeSkill", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.ereaR);
	WriteString("Acttact", "ereaR", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.MonsterNumLimit);
	WriteString("Acttact", "MonsterNumLimit", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_AttactedSet.NotMainSkill.PressKey);
	WriteString("Acttact", "AoePressKey", stringtoread, _PlayerAI_Config_);

	//liuwei 2016-03-15 д��������

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzConfig.isReConnServer);
	WriteString("FzConfig", "AutoReConn", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzConfig.isAutoCallPet);
	WriteString("FzConfig", "AutoCallPet", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzConfig.isAutoCloseGetItemWin);
	WriteString("FzConfig", "AutoCloseKillWin", stringtoread, _PlayerAI_Config_);


    //liuwei read fz skill 1

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[0].isopen);
	WriteString("FzConfig", "AutoFzSkillPower1", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[0].keyword);
	WriteString("FzConfig", "AutoFzSkillKey1", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[0].timelong);
	WriteString("FzConfig", "AutoFzSkillSecond1", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzConfig.isReBulid);
	WriteString("FzConfig", "AutoReBuild", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzConfig.isReBulidTime);
	WriteString("FzConfig", "AutoReBuildTime", stringtoread, _PlayerAI_Config_);

    //liuwei read fz skill 2

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[1].isopen);
	WriteString("FzConfig", "AutoFzSkillPower2", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[1].keyword);
	WriteString("FzConfig", "AutoFzSkillKey2", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[1].timelong);
	WriteString("FzConfig", "AutoFzSkillSecond2", stringtoread, _PlayerAI_Config_);

    //liuwei read fz skill 3

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[2].isopen);
	WriteString("FzConfig", "AutoFzSkillPower3", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[2].keyword);
	WriteString("FzConfig", "AutoFzSkillKey3", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[2].timelong);
	WriteString("FzConfig", "AutoFzSkillSecond3", stringtoread, _PlayerAI_Config_);

    //liuwei read fz skill 4

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[3].isopen);
	WriteString("FzConfig", "AutoFzSkillPower4", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[3].keyword);
	WriteString("FzConfig", "AutoFzSkillKey4", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[3].timelong);
	WriteString("FzConfig", "AutoFzSkillSecond4", stringtoread, _PlayerAI_Config_);

    //liuwei read fz skill 5

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[4].isopen);
	WriteString("FzConfig", "AutoFzSkillPower5", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[4].keyword);
	WriteString("FzConfig", "AutoFzSkillKey5", stringtoread, _PlayerAI_Config_);

	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_GameFzSkillSet[4].timelong);
	WriteString("FzConfig", "AutoFzSkillSecond5", stringtoread, _PlayerAI_Config_);

	//liuwei ����������д��ini 2016-09-20
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_OtherSet.hidepet);
	WriteString("Other", "HidePet", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_OtherSet.hidenpc);
	WriteString("Other", "HideNpc", stringtoread, _PlayerAI_Config_);
	memset(stringtoread,0,200);
	sprintf(stringtoread,"%d",sCPlayerAI.m_OtherSet.hidemonster);
	WriteString("Other", "HideMonster", stringtoread, _PlayerAI_Config_);
}