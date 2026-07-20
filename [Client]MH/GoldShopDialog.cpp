#include "stdafx.h"
#include "GoldShopDialog.h"
#include "WindowIDEnum.h"
#include <shellapi.h.>
#include "stdafx.h"
#include "DealDialog.h"
#include "DealItem.h"
#include "ItemManager.h"
#include "ObjectManager.h"
#include "MoveManager.h"
#include "WindowIDEnum.h"
#include "./Interface/cWindowManager.h"
#include "./Interface/cIconGridDialog.h"
#include "./Interface/cStatic.h"
#include "./interface/cTabDialog.h"
#include "./interface/cPushupButton.h"
#include "GameIn.h"
#include "ObjectStateManager.h"
#include "cDivideBox.h"
#include "InventoryExDialog.h"
#include "mhFile.h"
#include "cMsgBox.h"
#include "ChatManager.h"
#include "MHMap.h"
#include "SiegeWarMgr.h"
#include "TitanManager.h"
#include "BobusangManager.h"
#include "NpcScriptDialog.h"
#include "FortWarManager.h"
//liuwei 2014-01-09 引用头文件
#include "hero.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CGoldShopDialog::CGoldShopDialog()
{
    m_GoldItemList.Initialize(896);  //liuwei 最大896个物品 16*7*8=896 2016-03-10

	m_bShopIsOpen = FALSE;
}

CGoldShopDialog::~CGoldShopDialog()
{
   	//liuwei 2016-03-10 清理元宝物品内存链表

	SHOP_ITEM_INFO * pShopItemInfo=NULL;
	m_GoldItemList.SetPositionHead();
	while(pShopItemInfo= m_GoldItemList.GetData())
	{
		delete pShopItemInfo;
		pShopItemInfo=NULL;
	}
	m_GoldItemList.RemoveAll();

   GoldMoney = NULL;

   MallMoney=NULL;

   Money=NULL;

}
//liuwei 绑定内商用户信息 2014-01-09

void CGoldShopDialog::Linking()
{
	m_Dlg=(cDialog *)GetWindowForID(ITEM_SHOPGOLD_DLG);

	GoldMoney=(cStatic *)GetWindowForID(ITEM_GGOLDEDIT);

	MallMoney=(cStatic *)GetWindowForID(ITEM_GOLDMOBAOEDIT);

	Money=(cStatic *)GetWindowForID(ITEM_GOLDMONEYEDIT);
}
void CGoldShopDialog::SetGoldMoney(long Val)
{
	GoldMoney->SetStaticText(AddComma(Val));

	GoldMoney->SetAlign(TXT_LEFT);
}
void CGoldShopDialog::SetMallMoney(long Val)
{
	MallMoney->SetStaticText(AddComma(Val));

	MallMoney->SetAlign(TXT_LEFT);
}
void CGoldShopDialog::SetMoney(long Val)
{
	Money->SetStaticText(AddComma(Val));

	Money->SetAlign(TXT_LEFT);
}

void CGoldShopDialog::Add(cWindow * window)
{
	if(window->GetType() == WT_PUSHUPBUTTON)
		AddTabBtn(curIdx1++, (cPushupButton * )window);
	else if(window->GetType() == WT_DIALOG)
		AddTabSheet(curIdx2++, window);
	else if(window->GetType() == WT_ICONGRIDDIALOG)
		AddTabSheet(curIdx2++, window);
	else 
		cTabDialog::Add(window);
}

void CGoldShopDialog::LoadGoldItemList()
{
//liuwei 元宝商城相关函数定义 2016-03-10

	  CMHFile file;
#ifdef _FILE_BIN_
	if(!file.Init("Resource/GoldItemList.bin", "rb"))
		return;
#else
	if(!file.Init("Resource/GoldItemList.txt", "rt"))
		return;
#endif	// _FILE_BIN_

	SHOP_ITEM_INFO * pInfo = NULL;

	while(1)
	{
		if(file.IsEOF())
			break;

		ASSERT(!pInfo);
		pInfo = new SHOP_ITEM_INFO;
		pInfo->TableIdx=file.GetWord();
		pInfo->PosIdx=file.GetInt();
		pInfo->ItemIdx=file.GetDword();
		pInfo->Money=file.GetDword();
		pInfo->SMoney=file.GetDword();
        ASSERT(m_GoldItemList.GetData(pInfo->ItemIdx) == FALSE);
		m_GoldItemList.Add(pInfo,pInfo->ItemIdx);

        pInfo=NULL;
	}

	file.Release();
}

void CGoldShopDialog::SetGoldItemList()
{
	cImage tmpImage;

	DWORD DealIdx = 0;

    CDealItem* pItem = NULL;

	SHOP_ITEM_INFO * pInfo=NULL;

	m_GoldItemList.SetPositionHead();

	while(pInfo=m_GoldItemList.GetData())
	{

		if(pInfo)
		{
			pItem = new CDealItem;
			pItem->Init(0,0,DEFAULT_ICONSIZE,DEFAULT_ICONSIZE, ITEMMGR->GetIconImage(pInfo->ItemIdx, &tmpImage),IG_GOLDITEM_START+DealIdx);
			pItem->SetData(pInfo->ItemIdx);
			pItem->SetItemIdx(pInfo->ItemIdx);
			pItem->m_wIdx=DealIdx;
			pItem->SetTypeEx(WT_SHOPGOLDITEM); //liuwei 标注为元宝物品
			ITEMMGR->SetMallAndGoldShopToolTipIcon(pItem);

			char bufPrice[32];
			char bufGoldPrice[32];
			wsprintf( bufPrice, CHATMGR->GetChatMsg(1814),AddComma(pInfo->Money) );
			wsprintf( bufGoldPrice, CHATMGR->GetChatMsg(1816),AddComma(pInfo->SMoney) );	
			pItem->AddToolTipLine( bufPrice, TTTC_BUYPRICE );
			pItem->AddToolTipLine(bufGoldPrice,TTTC_BUYPRICE);

			//liuwei 没进游戏之前 缺少Object 对象！
			if( !ITEMMGR->CanEquip(pInfo->ItemIdx) )
			{
				pItem->SetToolTipImageRGB( TTCLR_ITEM_CANNOTEQUIP );
			}
			WINDOWMGR->AddWindow(pItem);
			cIconGridDialog * dlg = (cIconGridDialog *)GetTabSheet(pInfo->TableIdx);
			dlg->AddIcon(pInfo->PosIdx, pItem);
			DealIdx=DealIdx+1;
		}
	}

}

void CGoldShopDialog::OnActionEvent( LONG lId, void * p, DWORD we )
{
	if( we & WE_BTNCLICK )
	{

	  if( lId == ITEM_GOLDBUYBTN) //购买按钮
		{

			ITEM_INFO* pItemInfo =  ITEMMGR->GetItemInfo(m_CurSelectedItemIdx);

			if(pItemInfo)
			{

				SHOP_ITEM_INFO * pInfo= m_GoldItemList.GetData(pItemInfo->ItemIdx);

                if(pInfo)
				{
					MSG_ITEM_BUY_SYN sMsg;
					sMsg.wDealerIdx = MALLGOLDSHOPIDX;
					sMsg.BuyItemNum = 1;
					sMsg.wBuyItemIdx = m_CurSelectedItemIdx;
					sMsg.wIdxPos=pInfo->PosIdx;
					sMsg.wBuyType=	2;
					sMsg.Category		= MP_ITEM;
					sMsg.Protocol		= MP_ITEM_BUY_SYN;
					sMsg.dwObjectID		= HEROID;
					NETWORK->Send( &sMsg, sMsg.GetSize() );
				}
			}
		}
	}
	if (we & WE_CLOSEWINDOW)//关闭商城
	{
		HideDealer();
	}
	if(we & WE_LBTNCLICK )//选中商品
	{
		if (lId != -1)
		{
			OnSelectedItem();
		}
	}
}

void CGoldShopDialog::ShowDealer()
{
	if(m_fShow) HideDealer();

	SelectTab(0);

	SetActive(TRUE);

 	for( int i = 0; i < m_bTabNum; ++i )
 	{
 		cPushupButton* Btn = GetTabBtn(i);

 		Btn->SetActive(FALSE);
 	}

	SetGoldItemList(); //liuwei 设置物品列表

	cPushupButton* Btn = GetTabBtn(1);

	if( !Btn->IsActive() )
	{
		Btn->SetActive(TRUE);
	}

	GAMEIN->GetInventoryDialog()->SetActive(TRUE);	
	m_CurSelectedItemIdx	= 0;
	m_lCurSelItemPos		= -1;
	m_wIdx=-1;
	m_fShow = TRUE;

}

void CGoldShopDialog::HideDealer()
{
	if(!m_fShow) return;

	cIcon* pIcon;
	for(int tab=0;tab<m_bTabNum;++tab)
	{
		cIconGridDialog * dlg = (cIconGridDialog *)GetTabSheet(tab);
		for(int n=0;n<dlg->m_nCol*dlg->m_nRow;++n)
		{
			pIcon = dlg->GetIconForIdx(n);
			if(pIcon != NULL)
			{
				dlg->DeleteIcon(pIcon);
				pIcon->SetActive( FALSE );
				WINDOWMGR->AddListDestroyWindow( pIcon );
				pIcon = NULL;
			}

		}
	}
	m_DealerIdx = 0;

	m_fShow = FALSE;
}

void CGoldShopDialog::WindowClose()
{
	SetActive(FALSE);
}
void CGoldShopDialog::OnSelectedItem()
{	
	cIconGridDialog * gridDlg = (cIconGridDialog *)GetTabSheet(GetCurTabNum());
	CDealItem* pItem = (CDealItem*)gridDlg->GetIconForIdx((WORD)gridDlg->GetCurSelCellPos());
	if(!pItem)
	{
		m_CurSelectedItemIdx	= 0;
		m_lCurSelItemPos		= -1;
		m_wIdx=-1;

		return;
	}

	m_CurSelectedItemIdx	= pItem->GetItemIdx();
	m_lCurSelItemPos		= gridDlg->GetCurSelCellPos();
	m_wIdx					= pItem->m_wIdx;
	ITEM_INFO * pItemInfo = ITEMMGR->GetItemInfo(m_CurSelectedItemIdx);

	ASSERT(pItemInfo);

}

BOOL CGoldShopDialog::IsShopOpen()
{
	return m_bShopIsOpen;
}

VOID CGoldShopDialog::SetShopOpen( BOOL bVal )
{
	m_bShopIsOpen = bVal;
}

void CGoldShopDialog::FakeBuyItem(LONG x, LONG y, CDealItem* pItem)
{
	WORD itemIdx = pItem->GetItemIdx();
	if( itemIdx == 0 ) return;

	if( 0 == pItem->GetCount() )
	{
		CHATMGR->AddMsg( CTC_SYSMSG, CHATMGR->GetChatMsg(1641) );
		return;
	}

	SHOP_ITEM_INFO * pInfo= m_GoldItemList.GetData(itemIdx);

	if(!pInfo)
	{
		return;
	}

	memset(&m_buyMsg, 0, sizeof(m_buyMsg));

	m_buyMsg.Category		= MP_ITEM;
	m_buyMsg.Protocol		= MP_ITEM_BUY_SYN;
	m_buyMsg.dwObjectID		= HEROID;
	m_buyMsg.wBuyItemIdx	= itemIdx;
	m_buyMsg.wDealerIdx		= MALLGOLDSHOPIDX;
	m_buyMsg.wIdxPos		= pInfo->PosIdx;
	m_buyMsg.wBuyType		= 2;

	cDivideBox * pDivideBox = WINDOWMGR->DivideBox( DBOX_BUY, x, y, OnFakeBuyItem, OnCancelBuyItem,
														this, pItem, CHATMGR->GetChatMsg(187) );
	if( !pDivideBox )
		return;

	pDivideBox->SetMaxValue( MAX_ITEMBUY_NUM );
	pDivideBox->SetValue(1);
	GAMEIN->GetInventoryDialog()->SetDisable( TRUE );


}

BOOL CGoldShopDialog::FakeMoveIcon(LONG x, LONG y, cIcon * icon)
{
	return FALSE;
}
//liuwei 批量购买物品逻辑处理 2014-07-27
void CGoldShopDialog::OnFakeBuyItem( LONG iId, void* p, DWORD param1, void * vData1, void * vData2 )
{

	if( param1 == 0 )
	{
		ITEMMGR->SetDisableDialog(FALSE, eItemTable_Deal);
		ITEMMGR->SetDisableDialog(FALSE, eItemTable_Inventory);
		return;
	}

	CGoldShopDialog * tDlg = ( CGoldShopDialog * )vData1;

	CDealItem* pItem = (CDealItem*)vData2;

	ASSERT( pItem );

	tDlg->m_buyMsg.BuyItemNum	= (WORD)param1;

	tDlg->m_buyMsg.wDealerIdx=MALLGOLDSHOPIDX;

	NETWORK->Send( &tDlg->m_buyMsg, tDlg->m_buyMsg.GetSize() );
}

void CGoldShopDialog::OnCancelBuyItem( LONG iId, void* p, DWORD param1, void * vData1, void * vData2 )
{
	GAMEIN->GetInventoryDialog()->SetDisable( FALSE );
}
