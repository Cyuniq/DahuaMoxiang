#include "stdafx.h"
#include "PlayerInfoDialog.h"
#include "CharacterDialog.h"
#include "ObjectManager.h"
#include "./Interface/CWindowManager.h"
#include "./Interface/cStatic.h"
#include "./Interface/cButton.h"
#include "WindowIDEnum.h"
#include "GuildManager.h"
#include "KyungGongManager.h"
#include "MunpaMarkDialog.h"
#include "SkillManager_Client.h"
#include "CheatMsgParser.h"
#include "StatsCalcManager.h"

#include "GameIn.h"
#include "MainBarDialog.h"
#include "ChatManager.h"
#include "itemManager.h"

#ifdef _JAPAN_LOCAL_
#include "Hero.h"
#endif


//liuwei 2016-09-06 查看属性系统开发


CPlayerInfoDialog::CPlayerInfoDialog()
{
	m_type =WT_PLAYERINFO_DLG;
}

CPlayerInfoDialog::~CPlayerInfoDialog()
{

}

void CPlayerInfoDialog::Linking()
{

	m_pMunpaMarkDlg = (CMunpaMarkDialog*)GetWindowForID(CI_TARGETMUNPAMARK);
	m_ppStatic.munpa = (cStatic *)GetWindowForID(CI_TARGETCHARMUNPA);
	m_ppStatic.jikwe = (cStatic *)GetWindowForID(CI_TARGETCHARJIKWE);
	m_ppStatic.fame = (cStatic *)GetWindowForID(CI_TARGETCHARFAME);	
	m_ppStatic.spname = (cStatic *)GetWindowForID(CI_TARGETSPCHARNAME);

	m_ppStatic.badfame = (cStatic *)GetWindowForID(CI_TARGETCHARBADFAME);
	m_ppStatic.name = (cStatic *)GetWindowForID(CI_TARGETCHARNAME);
	m_ppStatic.stage = (cStatic *)GetWindowForID(CI_TARGETCHARSTAGE);		

	
	m_ppStatic.genGoal = (cStatic *)GetWindowForID(CI_TARGETCHARGENGOAL);
	m_ppStatic.simmak = (cStatic *)GetWindowForID(CI_TARGETCHARSIMMAK);
	m_ppStatic.minchub = (cStatic *)GetWindowForID(CI_TARGETCHARDEX);
	m_ppStatic.cheryuk = (cStatic *)GetWindowForID(CI_TARGETCHARSTA);
	m_ppStatic.level = (cStatic *)GetWindowForID(CI_TARGETCHARLEVEL );
	//m_ppStatic.expPercent = (cStatic *)GetWindowForID(CI_TARGETCHARSIMMAK);
	//m_ppStatic.point = (cStatic *)GetWindowForID(CI_TARGETCHAREXPPERCENT);	
	
	m_ppStatic.meleeattack = (cStatic *)GetWindowForID(CI_TARGETCHARATTACK);	
	m_ppStatic.critical = (cStatic *)GetWindowForID(CI_TARGETCRITICAL);

	
	m_ppStatic.rangeattack = (cStatic *)GetWindowForID(CI_TARGETLONGATTACK);	
	//m_ppStatic.attackdistance = (cStatic *)GetWindowForID(CI_TARGETDISTANCE);	

	m_ppStatic.defense = (cStatic *)GetWindowForID(CI_TARGETCHARDEFENSE);
	m_ppStatic.life = (cStatic *)GetWindowForID(CI_TARGETCHARLIFE);
	m_ppStatic.Shield = (cStatic *)GetWindowForID(CI_TARGETHOSINDEFENSE);
	m_ppStatic.naeryuk = (cStatic *)GetWindowForID(CI_TARGETCHARNAERYUK);

    //liuwei 2014-02-26 查看属性显示ID和转生 

	m_ppStatic.idx=(cStatic *)GetWindowForID(CI_TARGETCHARIDX);

	m_ppStatic.reset=(cStatic *)GetWindowForID(CI_TARGETCHARRESTAGE);

	for(int n=0;n<ATTR_MAX;++n)
	{
		m_AttrDefComponent.pStatic.SetElement_Val(ATTR_FIRE+n,(cStatic *)GetWindowForID(CI_TARGETCHARHWA+n));
		m_AttrDefComponent.pGuage.SetElement_Val(ATTR_FIRE+n,(cGuagen *)GetWindowForID(CI_TARGET_DEFENCE_HWA+n));
	}

}
void CPlayerInfoDialog::Init(LONG x, LONG y, WORD wid, WORD hei, cImage * basicImage, LONG ID)
{
	cDialog::Init(x,y,wid,hei,basicImage,ID);
}

void CPlayerInfoDialog::SetActive( BOOL val )
{
	if( m_bDisable ) return;
	
	CObject* pLastSelectedObject = OBJECTMGR->GetSelectedObject();

	if(pLastSelectedObject && pLastSelectedObject->GetObjectKind() == eObjectKind_Player) 
	{
		CPlayer* pPlayer = (CPlayer*)pLastSelectedObject;
		BASEOBJECT_INFO ObjInfo;
		CHARACTER_TOTALINFO ChaInfo;
		pPlayer->GetBaseObjectInfo(&ObjInfo);
		pPlayer->GetCharacterTotalInfo(&ChaInfo);
		
		BYTE rank = pPlayer->GetGuildMemberRank();
		m_ppStatic.munpa->SetStaticText(pPlayer->GetGuildName());

		m_pMunpaMarkDlg->SetActive(FALSE); 
		m_ppStatic.jikwe->SetStaticText( GUILDMGR->GetRankName(pPlayer->GetGuildMemberRank()) );
		

		m_ppStatic.name->SetStaticText(ObjInfo.ObjectName);
		m_ppStatic.badfame->SetStaticValue(ChaInfo.BadFame);
		SetLevel(pPlayer->GetLevel());
		SetLife(pPlayer);
		SetShield(pPlayer->GetShield());
		SetNaeRyuk(pPlayer->GetNaeRyuk());
		SetGenGol(ChaInfo.genGoal);
		SetMinChub(ChaInfo.minchub);
		SetCheRyuk(ChaInfo.cheryuk);
		SetSimMek(ChaInfo.simmak);

		//liuwei 2014-02-26 设置查看属性转生和ID信息

		SetReStage(ChaInfo.ReStage);

		SetIdx(ObjInfo.dwObjectID);


		SetCritical(ChaInfo.critical);

		SetFame(ChaInfo.Fame);
		SetBadFame(pPlayer->GetBadFame());
		SetStage(pPlayer->GetStage());	  
		
		char buf1[66];
		DWORD minv,maxv;
		minv = ChaInfo.minAttack;
		maxv = ChaInfo.maxAttack;
		wsprintf(buf1, "%d ~ %d", minv, maxv);
		m_ppStatic.meleeattack->SetStaticText(buf1);
		
		WORD value = (WORD)ChaInfo.defenseRate;
		m_ppStatic.defense->SetStaticValue(value);
		m_ppStatic.defense->SetFGColor(RGB_HALF(221, 217, 158));

		//liuwei 2016-09-06 设置五行数据 2016-09-06

		for(int n=0;n<ATTR_MAX;++n)
	    {

			WORD value = (WORD)(pPlayer->GetAttDefense(ATTR_FIRE+n)*100.5);
			value += pPlayer->GetShopItemStats()->RegistAttr;
			
			float val = 1 + pPlayer->GetSkillStatsOption()->AttDef;

			if( val < 0 )
				val = 0.0f;

			value = (WORD)(value * val + 0.5);
		
			if(pPlayer->GetShopItemStats()->RegistAttr)
			{
				m_AttrDefComponent.SetValue(ATTR_FIRE+n, value, TTTC_SHOPITEMOPTION);	
			}
			else
			{
				m_AttrDefComponent.SetValue(ATTR_FIRE+n, value, RGB_HALF(221, 217, 158));
			}

		}
		
	}

	cDialog::SetActiveRecursive(val);
}


void CPlayerInfoDialog::SetStage( BYTE Stage )
{
	switch( Stage )
	{
	case eStage_Normal:		m_ppStatic.stage->SetStaticText( CHATMGR->GetChatMsg(889) );		break;
	case eStage_Hwa:		m_ppStatic.stage->SetStaticText( CHATMGR->GetChatMsg(890) );		break;
	case eStage_Hyun:		m_ppStatic.stage->SetStaticText( CHATMGR->GetChatMsg(891) );		break;
	case eStage_Geuk:		m_ppStatic.stage->SetStaticText( CHATMGR->GetChatMsg(892) );		break;
	case eStage_Tal:		m_ppStatic.stage->SetStaticText( CHATMGR->GetChatMsg(893) );		break;
	}
}

void CPlayerInfoDialog::SetLevel(WORD level)
{
	m_ppStatic.level->SetStaticValue(level);
}
void CPlayerInfoDialog::SetLife(CPlayer* pPlayer)
{

	char buf1[66];
	wsprintf(buf1, "%d/%d", pPlayer->GetLife(), pPlayer->GetMaxLife());
	m_ppStatic.life->SetStaticText(buf1);
  
  //m_ppStatic.life->SetStaticValue(pPlayer->GetLife());


}
void CPlayerInfoDialog::SetShield(DWORD Shield)
{

	m_ppStatic.Shield->SetStaticValue(Shield);

}
void CPlayerInfoDialog::SetNaeRyuk(DWORD naeryuk)
{

	m_ppStatic.naeryuk->SetStaticValue(naeryuk);

}

void CPlayerInfoDialog::SetGenGol(WORD resVal)
{
	m_ppStatic.genGoal->SetStaticValue(resVal);

    m_ppStatic.genGoal->SetFGColor(RGB_HALF(221, 217, 158));
}
void CPlayerInfoDialog::SetMinChub(WORD resVal)
{
	m_ppStatic.minchub->SetStaticValue(resVal);

	m_ppStatic.minchub->SetFGColor(RGB_HALF(221, 217, 158));
}
void CPlayerInfoDialog::SetCheRyuk(WORD resVal)
{

	m_ppStatic.cheryuk->SetStaticValue(resVal);


		m_ppStatic.cheryuk->SetFGColor(RGB_HALF(221, 217, 158));
}
void CPlayerInfoDialog::SetSimMek(WORD resVal)
{
	
	m_ppStatic.simmak->SetStaticValue(resVal);


		m_ppStatic.simmak->SetFGColor(RGB_HALF(221, 217, 158));
}
void CPlayerInfoDialog::SetFame(FAMETYPE fame)
{
	m_ppStatic.fame->SetStaticValue(fame); 
}
void CPlayerInfoDialog::SetBadFame(FAMETYPE badfame)
{
	m_ppStatic.badfame->SetStaticValue(badfame); 
}

void CPlayerInfoDialog::SetAttackRate()
{

}
void CPlayerInfoDialog::SetDefenseRate(WORD value)
{

	m_ppStatic.defense->SetStaticValue(value);

	m_ppStatic.defense->SetFGColor(RGB_HALF(221, 217, 158));
}
//liuwei 设置转生信息 查看属性 2016-09-06

void CPlayerInfoDialog::SetReStage(BYTE ReStage)
{
	m_ppStatic.reset->SetStaticValue(ReStage);
}
void CPlayerInfoDialog::SetIdx(DWORD Idx)
{
	m_ppStatic.idx->SetStaticValue(Idx);
}

void CPlayerInfoDialog::SetCritical(DWORD resVal1)
{

 	char buf1[66];

	wsprintf(buf1, "%d", resVal1);

	m_ppStatic.critical->SetStaticText(buf1);

	m_ppStatic.critical->SetFGColor(RGB_HALF(221, 217, 158));
}
void CPlayerInfoDialog::SetAttackRange(WORD val)
{
	m_ppStatic.attackdistance->SetStaticValue((LONG)(val));
}