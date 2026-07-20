// CharacterDoc.cpp : implementation file
//

#include "stdafx.h"
#include "DS_RMTool.h"
#include "CharacterDoc.h"
#include "Characterinfo.h"
#include "CharacterView.h"
#include "RMNetwork.h"
#include "MainFrm.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCharacterDoc

IMPLEMENT_DYNCREATE(CCharacterDoc, CBaseDoc)

CCharacterDoc::CCharacterDoc()
{
	m_dwLoadingFlag = eCL_None;
	m_dwSaveFlag = eCF_None;
	m_bReadOnly = FALSE;

	m_ItemOptionInfo_org.Initialize(100);
	m_ItemOptionInfo.Initialize(100);	

	m_OptionKeyGenerator.Init(2000, 101);

	m_dwUserIdx = m_dwCharIdx = 0;
}

BOOL CCharacterDoc::OnNewDocument()
{
	if (!CBaseDoc::OnNewDocument())
		return FALSE;
	return TRUE;
}

CCharacterDoc::~CCharacterDoc()
{
	ITEM_OPTION_INFO* pOptionInfo = NULL;

	m_ItemOptionInfo_org.SetPositionHead();
	while(pOptionInfo = m_ItemOptionInfo_org.GetData())
		delete pOptionInfo;
	m_ItemOptionInfo_org.RemoveAll();

	m_ItemOptionInfo.SetPositionHead();
	while(pOptionInfo = m_ItemOptionInfo.GetData())
		delete pOptionInfo;
	m_ItemOptionInfo.RemoveAll();

	m_OptionKeyGenerator.Release();
}


BEGIN_MESSAGE_MAP(CCharacterDoc, CBaseDoc)
	//{{AFX_MSG_MAP(CCharacterDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCharacterDoc diagnostics

#ifdef _DEBUG
void CCharacterDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CCharacterDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCharacterDoc serialization

void CCharacterDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CCharacterDoc commands

void CCharacterDoc::InitData()
{
	memset( &m_sBaseInfo, 0, sizeof(m_sBaseInfo) );
	memset( &m_sTotalInfo, 0, sizeof(m_sTotalInfo) );
	memset( &m_sHTotalInfo, 0, sizeof(m_sHTotalInfo) );
	memset( &m_sInven_org, 0, sizeof(m_sInven_org) );
	memset( &m_sMugong_org, 0, sizeof(m_sMugong_org) );
	memset( &m_sPyoguk_org, 0, sizeof(m_sPyoguk_org) );
	memset( &m_sAbility_org, 0, sizeof(m_sAbility_org) );
	memset( &m_sInven, 0, sizeof(m_sInven) );
	memset( &m_sMugong, 0, sizeof(m_sMugong) );
	memset( &m_sPyoguk, 0, sizeof(m_sPyoguk) );
	memset( &m_sAbility, 0, sizeof(m_sAbility) );
	
	memset( &m_InvenInfoError, 0, sizeof(TMSG_CHARACTER_INVENINFO2) );
	memset( &m_WareError, 0, sizeof(PHYOKUK_TOTALINFO) );
	memset( &m_MugongError, 0 , sizeof(TMSG_CHARACTER_MUGONGINFO2) );
}

void CCharacterDoc::OpenData()
{
	memcpy( &m_sInven, &m_sInven_org, sizeof(ITEM_TOTALINFO) );
	memcpy( &m_sMugong, &m_sMugong_org, sizeof(MUGONG_TOTALINFO) );
	memcpy( &m_sPyoguk, &m_sPyoguk_org, sizeof(PHYOKUK_TOTALINFO) );
	memcpy( &m_sAbility, &m_sAbility_org, sizeof(ABILITY_TOTALINFO) );

	// ��Ʈ�� �ʱ�ȭ ����..
	CCharacterView* pView = (CCharacterView*)GetView(0);
	// The view/page may not exist yet during some refresh paths; guard before touching UI.
	if( pView && pView->GetCharacterInfoPage() )
		pView->GetCharacterInfoPage()->InitControl(this);
}

void CCharacterDoc::UpdateData(DWORD dwParam1, DWORD dwParam2)
{
	CCharacterView* pView = (CCharacterView*) GetView(0);

	WORD pos = HIWORD(dwParam1);
	WORD kind = LOWORD(dwParam1);

	switch(kind)
	{
	case eTK_CharacterInfo:
		{
			// Keep doc update idempotent when the property page is not live.
			if( pView && pView->GetCharacterInfoPage() )
				pView->GetCharacterInfoPage()->m_StatusEdit[pos].ResetData();
			SetSaveFlag(eCF_CharacterInfo);
		}
		break;
	case eTK_PyogukInfo:
		{
			// Same guard as above for the pyoguk page.
			if( pView && pView->GetCharacterInfoPage() )
				pView->GetCharacterInfoPage()->m_StatusEdit[pos].ResetData();
			SetSaveFlag(eCF_PyogukInfo);
		}
		break;
	case eTK_AbilityInfo:
		{
			SetSaveFlag(eCF_AbilityInfo);
		}
		break;
//	case eTK_InventoryItem:
//		{
//			SetSaveFlag(eCF_InventoryItem);
//		}
//		break;	
//	case eTK_PyogukItem:
//		{
//			SetSaveFlag(eCF_PyogukItem);
//		}
//		break;
//	case eTK_MugongInfo:
//		{
//			SetSaveFlag(eCF_MugongInfo);
//		}
//		break;
	}
}

void CCharacterDoc::SaveData()
{
	if( IsSetSaveFlag(eCF_CharacterInfo) )
	{
		CharacterInfoSaveDataSend();
	}

	if( IsSetSaveFlag(eCF_MugongInfo) )
	{
	}

	if( IsSetSaveFlag(eCF_PyogukInfo) )
	{
		PyogukInfoSaveDataSend();
	}

	if( IsSetSaveFlag(eCF_AbilityInfo) )
	{
		AbilitySaveDataSend();
	}

//	if( IsSetSaveFlag(eCF_InventoryItem) )
//	{
//	}

//	if( IsSetSaveFlag(eCF_PyogukItem) )
//	{
//	}

//	if( IsSetSaveFlag(eCF_PyogukAdd) )
//	{
//	}

	m_dwSaveFlag = eCF_None;
	InitData();
	OpenCharacterInfo( 0, m_dwUserIdx, m_dwCharIdx );
//	CCharacterView* pView = (CCharacterView*)GetView(0);
//	(pView->GetParentFrame())->SendMessage(WM_CLOSE);
}

void CCharacterDoc::CharacterInfoSaveDataSend()
{
	CCharacterView* pView = (CCharacterView*)GetView(0);
	TMSG_CHARACTER_UPDATEBASEINFO Msg;
	Msg.Category = MP_RMTOOL_CHARACTER;
	Msg.Protocol = MP_RMTOOL_CHARACTER_UPDATE_BASEINFO;
	Msg.dwTemplateIdx = GetDocumentIdx();
	Msg.CharIdx = m_sBaseInfo.dwObjectID;

	// Only collect edits from the live page; otherwise send the cached doc state.
	if( pView && pView->GetCharacterInfoPage() )
		pView->GetCharacterInfoPage()->GetChangeBaseInfo(&Msg);
	
	NETWORK->Send(&Msg, sizeof(Msg));
}

void CCharacterDoc::PyogukInfoSaveDataSend()
{
	CCharacterView* pView = (CCharacterView*)GetView(0);
	TMSG_CHARACTER_PYOGUKINFO Msg;
	Msg.Category = MP_RMTOOL_CHARACTER;
	Msg.Protocol = MP_RMTOOL_CHARACTER_UPDATE_PYOGUKINFO;
	Msg.dwTemplateIdx = GetDocumentIdx();
	Msg.m_dwUserIdx = m_sBaseInfo.dwUserID;
	strcpy( Msg.m_sUserName, m_sBaseInfo.ObjectName );

	// Same live-page guard for the pyoguk editor.
	if( pView && pView->GetCharacterInfoPage() )
		pView->GetCharacterInfoPage()->GetChangePyogukInfo(&Msg);

	NETWORK->Send(&Msg, sizeof(Msg));
}

void CCharacterDoc::AbilitySaveDataSend()
{
	TMSG_CHARACTER_UPDATE_ABILITY Msg;
	Msg.Category = MP_RMTOOL_CHARACTER;
	Msg.Protocol = MP_RMTOOL_CHARACTER_UPDATE_ABILLITYINFO;
	Msg.dwTemplateIdx = GetDocumentIdx();
	Msg.dwCharIdx = m_sBaseInfo.dwObjectID;
	strcpy( Msg.sName, m_sBaseInfo.ObjectName );
	memcpy(&Msg.sAbility, &m_sAbility, sizeof(ABILITY_TOTALINFO));

	NETWORK->Send(&Msg, sizeof(Msg));
}

void CCharacterDoc::NetworkMsgParse(BYTE Protocol, void* pMsg)
{
	switch(Protocol)
	{
	case MP_RMTOOL_CHARACTER_BASEINFO:
		{
			TMSG_CHARACTER_BASEINFO* msg = (TMSG_CHARACTER_BASEINFO*)pMsg;
			// Base info is the first block that makes the character page usable.
			SetCharacterBaseInfo(&msg->m_sObjinfo, &msg->m_sTotalinfo, &msg->m_sHeroinfo);
		}
		break;
	case MP_RMTOOL_CHARACTER_INVENINFO:
		{
			TMSG_CHARACTER_INVENINFO* msg = (TMSG_CHARACTER_INVENINFO*)pMsg;
			SetCharacterInvenInfo(&msg->m_sIteminfo);
		}
		break;
	case MP_RMTOOL_CHARACTER_INVENINFO2:
		{
			TMSG_CHARACTER_INVENINFO2* msg = (TMSG_CHARACTER_INVENINFO2*)pMsg;
			// Error inventory payload is cached and later rendered by CharacterInfo::SetInvenInfoError.
			SetCharacterInvenInfo2( msg );
		}
		break;
	case MP_RMTOOL_CHARACTER_PYOGUKINFO:
		{
			TMSG_CHARACTER_PYOGUKINFO* msg = (TMSG_CHARACTER_PYOGUKINFO*)pMsg;
			SetCharacterPyogukInfo(msg->m_wPyogukNum, msg->m_dwMoney);
		}
		break;
	case MP_RMTOOL_CHARACTER_PYOGUKITEMINFO:
		{
			TMSG_ITEMINFO_LARGECOUNT* msg = (TMSG_ITEMINFO_LARGECOUNT*)pMsg;
			// Normal pyoguk slots go to m_sPyoguk_org, collisions are redirected to m_WareError.
			SetCharacterPyogukItemInfo(msg->m_wCount, msg->m_Item, msg->m_bEnd );
		}
		break;
	case MP_RMTOOL_CHARACTER_MUGONGINFO:
		{
			TMSG_CHARACTER_MUGONGINFO* msg = (TMSG_CHARACTER_MUGONGINFO*)pMsg;
			SetCharacterMugongInfo(&msg->m_sMugongInfo);
		}
		break;
	case MP_RMTOOL_CHARACTER_MUGONGINFO2:
		{
			TMSG_CHARACTER_MUGONGINFO2* msg = (TMSG_CHARACTER_MUGONGINFO2*)pMsg;
			// Error mugong payload is cached and later rendered by CharacterInfo::SetMugongInfoError.
			SetCharacterMugongInfoError( msg );
		}
		break; 
	case MP_RMTOOL_CHARACTER_ABILLITYINFO:
		{
			TMSG_CHARACTER_ABILITYINFO* msg = (TMSG_CHARACTER_ABILITYINFO*)pMsg;
			SetCharacterAbillityInfo(&msg->sAbility);
		}
		break;
	case MP_RMTOOL_CHARACTERINFO_ITEMOPTIONINFO:
		{
			TMSG_ITEMOPTIONINFO* msg = (TMSG_ITEMOPTIONINFO*)pMsg;
			SetCharacterItemOptionInfo( msg->wCount, msg->OptionInfo, msg->bEnd );
		}
		break;
	case MP_RMTOOL_CHARACTERINFO_NACK:
		{
			// NACK 的 wData 含义未知，case 0/1 均为空实现，疑似遗留代码
			// 后续可加 enum 映射或移除
			TMSG_WORD* msg = (TMSG_WORD*)pMsg;
			switch(msg->wData)
			{
			case 0:
				break;
			case 1:
				break;
			default:
				break;
			}
		}
		break;
		
	case MP_RMTOOL_CHARACTER_MAINQUESTINFO_ACK:
		{
			TMSG_MAINQUESTINFO* pmsg = (TMSG_MAINQUESTINFO*)pMsg;
			CCharacterView* pView = (CCharacterView*)GetView(0);
			// 防御晚到的网络消息：视图可能已关闭
			if( pView )
				pView->UpdateMainQuestData( pmsg );
		}
		break;
	case MP_RMTOOL_CHARACTER_SUBQUESTINFO_ACK:
		{
			TMSG_SUBQUESTINFO* pmsg = (TMSG_SUBQUESTINFO*)pMsg;
			CCharacterView* pView = (CCharacterView*)GetView(0);
			// 防御晚到的网络消息：视图可能已关闭
			if( pView )
				pView->UpdateSubQuestData( pmsg );
		}
		break;

	case MP_RMTOOL_CHARACTER_CHANGE_LOGINPOINT_ACK:
		{
			TMSG_DWORD2* pmsg = (TMSG_DWORD2*)pMsg;
			CCharacterView* pView = (CCharacterView*)GetView(0);
			// 防御晚到的网络消息：视图可能已关闭
			if( pView )
				pView->ChangeLoginPoint( pmsg->dwData2 );
		}
		break;
	case MP_RMTOOL_CHARACTER_CHANGE_LOGINPOINT_NACK:
		break;
	}
}

void CCharacterDoc::OpenCharacterInfo(DWORD dwServer, DWORD dwUserIdx, DWORD dwCharIdx, BOOL bReadOnly)
{
	m_dwUserIdx = dwUserIdx;
	m_dwCharIdx = dwCharIdx;

	m_bReadOnly = bReadOnly;

	// Request the server snapshot for this character before initializing pages.
	TMSG_DWORD3 Msg;
	Msg.Category = MP_RMTOOL_CHARACTER;
	Msg.Protocol = MP_RMTOOL_CHARACTERINFO_SYN;
	Msg.dwTemplateIdx = m_dwDocumentIdx;
	Msg.dwData1 = dwServer;			//���� ����
	Msg.dwData2 = dwUserIdx;		//���� �ε���
	Msg.dwData3 = dwCharIdx;		//ĳ���� �ε���

	NETWORK->Send(&Msg, sizeof(Msg));
}

//-------------------------------------------------------------------
// set fn
//-------------------------------------------------------------------
// 协议字段语义说明（P5 审计结果）：
// - BASEOBJECT_INFO.dwObjectID 实际是角色 DB idx，UI 用作 CharIdx
// - BASEOBJECT_INFO.ObjectName 实际是角色名
// - CHARACTER_TOTALINFO.Stage 在 UI 显示为 "Step"
// - CHARACTER_TOTALINFO.LoginMapNum 在 UI 显示为 "LoginPoint"
// - CHARACTER_TOTALINFO.LoginPoint_Index 未使用（与 LoginMapNum 语义重叠）
// - HERO_TOTALINFO.wNaeRyuk 类型是 DWORD 但 w 前缀暗示 WORD，UI 显示为 "Mana"
// - HERO_TOTALINFO.AbilityExp 在 UI 显示为 "Point"（语义不匹配）
// - HERO_TOTALINFO.ExpPoint 是 INT64，但 GetData() 可能截断为 DWORD
// - 函数名 SetCharacterAbillityInfo 有拼写错误（Abillity → Ability），协议宏也受影响
//-------------------------------------------------------------------
void CCharacterDoc::SetCharacterBaseInfo(BASEOBJECT_INFO* objInfo, CHARACTER_TOTALINFO* totalInfo, HERO_TOTALINFO* heroInfo)
{
	memcpy(&m_sBaseInfo, objInfo, sizeof(BASEOBJECT_INFO));
	memcpy(&m_sTotalInfo, totalInfo, sizeof(CHARACTER_TOTALINFO));
	memcpy(&m_sHTotalInfo, heroInfo, sizeof(HERO_TOTALINFO));

	SetLoadingFlag(eCL_BaseInfo);
}

void CCharacterDoc::SetCharacterInvenInfo(ITEM_TOTALINFO* info)
{
	memcpy(&m_sInven_org, info, sizeof(ITEM_TOTALINFO));
	
	SetLoadingFlag(eCL_InvenInfo);
}

// TMSG_CHARACTER_INVENINFO2 的 "2" 后缀表示"错误/冲突恢复"变体，不是版本号
// m_ItemInfo[10] 对应 IDC_BTNINVEN_ERROR1..10，10 是魔法数字，应定义为 MAX_INVEN_ERROR_SLOT
void CCharacterDoc::SetCharacterInvenInfo2(TMSG_CHARACTER_INVENINFO2* info)
{
	// Protocol mapping:
	// - info->m_dwCount / info->m_ItemInfo[] -> m_InvenInfoError (doc cache)
	// - CharacterInfo::SetInvenInfoError renders m_InvenItemError[]
	// - IDC_BTNINVEN_ERROR1..IDC_BTNINVEN_ERROR10 consumes same index for recovery.
	memcpy(&m_InvenInfoError, info, info->GetSize());
	
	SetLoadingFlag(eCL_InvenInfo);
}

// 仓库（Pyoguk/Pyokuk/PHYOKUK）命名不一致：
// - 协议结构体用 PHYOKUK_TOTALINFO / Pyokuk（字段）
// - 文档成员用 m_sPyoguk（不同拼写）
// - UI 标签用 "WareHouse"
// - m_sPyoguk_org.Money 是仓库金币，与 HERO_TOTALINFO.Money（背包金币）同名但语义不同
void CCharacterDoc::SetCharacterPyogukInfo(WORD wNum, MONEYTYPE money)
{
	m_sPyoguk_org.PyokukCount = wNum;
	m_sPyoguk_org.Money = money;

	if( wNum == 0 )
		SetLoadingFlag(eCL_PyogukInfo | eCL_PyogukItemInfo);
	else
		SetLoadingFlag(eCL_PyogukInfo);
}

void CCharacterDoc::SetCharacterPyogukItemInfo(WORD wCount, ITEMBASE* item, BOOL bEnd)
{
	// Protocol mapping:
	// - item[i].Position/wIconIdx/dwDBIdx/Durability/QuickPosition -> pyoguk doc caches
	// - normal slot: m_sPyoguk_org.Pyokuk[itempos]
	// - conflict slot: m_WareError.Pyokuk[count] (for IDC_BTN_WAREERROR1..IDC_BTN_WAREERROR5 recovery)
	WORD count = 0;
	for(WORD i=0;i<wCount;++i)
	{
		POSTYPE itempos = item[i].Position - TP_PYOGUK_START;

		if( m_sPyoguk_org.Pyokuk[itempos].dwDBIdx == 0 )
		{
			m_sPyoguk_org.Pyokuk[itempos].wIconIdx = item[i].wIconIdx;
			m_sPyoguk_org.Pyokuk[itempos].dwDBIdx = item[i].dwDBIdx;
			m_sPyoguk_org.Pyokuk[itempos].Position = item[i].Position;
			m_sPyoguk_org.Pyokuk[itempos].Durability = item[i].Durability;
			m_sPyoguk_org.Pyokuk[itempos].QuickPosition	= item[i].QuickPosition;
		}
		else
		{
			// Duplicate/conflicting pyoguk slots are diverted into m_WareError for manual recovery.
			m_WareError.Pyokuk[count].wIconIdx = item[i].wIconIdx;
			m_WareError.Pyokuk[count].dwDBIdx = item[i].dwDBIdx;
			m_WareError.Pyokuk[count].Position = item[i].Position;
			m_WareError.Pyokuk[count].Durability = item[i].Durability;
			m_WareError.Pyokuk[count].QuickPosition	= item[i].QuickPosition;

			++count;
			m_WareError.PyokukCount = count;
		}
	}

	if( bEnd )
		SetLoadingFlag(eCL_PyogukItemInfo);
}

void CCharacterDoc::SetCharacterMugongInfo(MUGONG_TOTALINFO* info)
{
	memcpy(&m_sMugong_org, info, sizeof(MUGONG_TOTALINFO));

	SetLoadingFlag(eCL_MugongInfo);
}

// TMSG_CHARACTER_MUGONGINFO2 的 "2" 后缀表示"错误/冲突恢复"变体
// m_MugongBase[5] 对应 IDC_BTN_SKILLERROR1..5，5 是魔法数字，应定义为 MAX_MUGONG_ERROR_SLOT
void CCharacterDoc::SetCharacterMugongInfoError( TMSG_CHARACTER_MUGONGINFO2* pinfo )
{
	// Protocol mapping:
	// - pinfo->m_dwCount / pinfo->m_MugongBase[] -> m_MugongError (doc cache)
	// - CharacterInfo::SetMugongInfoError renders m_MugongError[]
	// - IDC_BTN_SKILLERROR1..IDC_BTN_SKILLERROR5 consumes same index for recovery.
	memcpy(&m_MugongError, pinfo, sizeof(TMSG_CHARACTER_MUGONGINFO2));

	SetLoadingFlag(eCL_MugongInfo);
}

void CCharacterDoc::SetCharacterAbillityInfo(ABILITY_TOTALINFO* info)
{
	memcpy(&m_sAbility_org, info, sizeof(ABILITY_TOTALINFO));

	SetLoadingFlag(eCL_AbillityInfo);
}

void CCharacterDoc::SetCharacterItemOptionInfo(WORD wCount, ITEM_OPTION_INFO* info, BOOL bEnd)
{
	ITEM_OPTION_INFO* pOption = NULL;
	// forScope 확장 제거: i를 루프 밖에서도 사용하므로 외부 선언
	int i;
	for(i=0;i<wCount;++i)
	{
		pOption = new ITEM_OPTION_INFO;
		memcpy(pOption, &info[i], sizeof(ITEM_OPTION_INFO));
		m_ItemOptionInfo_org.Add(pOption, pOption->dwOptionIdx);
	}

	for(i=0;i<wCount;++i)
	{
		pOption = new ITEM_OPTION_INFO;
		memcpy(pOption, &info[i], sizeof(ITEM_OPTION_INFO));
		m_ItemOptionInfo.Add(pOption, pOption->dwOptionIdx);
	}

	if( bEnd )
		SetLoadingFlag(eCL_ItemOptionInfo);
}

//-------------------------------------------------------------------
BYTE CCharacterDoc::GetCharacterAbillityLevel(BYTE kind, WORD Index)
{
	BYTE Level;
	char* pLevels;

	pLevels = m_sAbility.AbilityDataArray[kind];

	WORD n = Index - (ABILITY_STARTINDEX_BATTLE + ABILITY_STARTINDEX_INTERVAL*kind);
	ASSERT(n<MAX_ABILITY_NUM_PER_GROUP);

	Level = GetAbilityLevel_WithDBValue(pLevels[n]);

	return Level;
}

void CCharacterDoc::SetAbilityLevel(BYTE kind, WORD Index, char level)
{
	char* pLevels;
	pLevels = m_sAbility.AbilityDataArray[kind];

	WORD n = Index - (ABILITY_STARTINDEX_BATTLE + ABILITY_STARTINDEX_INTERVAL*kind);
	ASSERT(n<MAX_ABILITY_NUM_PER_GROUP);

	pLevels[n] = level;
}

ITEM_OPTION_INFO* CCharacterDoc::GetItemOptionInfo(WORD wOptionIdx)
{
	return m_ItemOptionInfo.GetData(wOptionIdx);
}

ITEM_OPTION_INFO* CCharacterDoc::GetItemOptionInfoOrigin(WORD wOptionIdx)
{
	return m_ItemOptionInfo_org.GetData(wOptionIdx);
}

WORD CCharacterDoc::CreateLocalOptionIndex()
{
	WORD wIndex = (WORD)m_OptionKeyGenerator.GenerateIndex();

	while( m_ItemOptionInfo.GetData(wIndex) )
	{
		wIndex = (WORD)m_OptionKeyGenerator.GenerateIndex();
		if( wIndex == 0 )
		{
			ASSERT(0);
			return 0;
		}
	}
	
	return wIndex;
}

WORD CCharacterDoc::AddLocalOptionInfo( ITEM_OPTION_INFO* pLocalOption, BOOL bNew )
{
	ITEM_OPTION_INFO* pOption = NULL;
	WORD Index = 0;

	pOption = new ITEM_OPTION_INFO;
	memcpy(pOption, pLocalOption, sizeof(ITEM_OPTION_INFO));

	if( bNew )
		Index = CreateLocalOptionIndex();
	else
		Index = (WORD)pLocalOption->dwOptionIdx;

	if( Index == 0 )
	{
		delete pOption;
		return 0;
	}

	pOption->dwOptionIdx = Index;

	m_ItemOptionInfo.Add(pOption, Index);

	return Index;
}

void CCharacterDoc::DelLocalOptionInfo(WORD wIndex)
{
	ITEM_OPTION_INFO* pOption = m_ItemOptionInfo.GetData(wIndex);

	if( pOption )
	{
		delete pOption;

		m_ItemOptionInfo.Remove(wIndex);
		m_OptionKeyGenerator.ReleaseIndex(wIndex);
	}
}

void CCharacterDoc::ChangeLoginPoint( DWORD dwLoginPoint )
{
	TMSG_NAME_DWORD Msg;
	Msg.Category = MP_RMTOOL_CHARACTER;
	Msg.Protocol = MP_RMTOOL_CHARACTER_CHANGE_LOGINPOINT_SYN;
	Msg.dwTemplateIdx = GetDocumentIdx();
	Msg.dwChrIdx = m_sBaseInfo.dwObjectID;
	strcpy( Msg.sName, m_sBaseInfo.ObjectName );
	Msg.dwData = dwLoginPoint;
	
	NETWORK->Send( &Msg, sizeof(Msg) );
}
