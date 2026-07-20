#include "stdafx.h"
#include "StreetStall.h"
#include "StreetStallManager.h"
#include "usertable.h"
#include "PackedData.h"
#include "ObjectStateManager.h"
#include "mapdbmsgparser.h"
#include "Player.h"
#include "itemmanager.h"
#include "CheckRoutine.h"
#include "..\[CC]Header\GameResourceStruct.h"
#include "..\[CC]Header\GameResourceManager.h"
#include "Battle.h"

GLOBALTON(cStreetStallManager)

cStreetStallManager::cStreetStallManager()
{
	m_mpStreetStall = new CMemoryPoolTempl<cStreetStall>;
	m_mpStreetStall->Init( 100, 50, "StreetStallPool" );

	m_StallTable.Initialize(128);

	// magi82 ³ëÁ¡»ó °Ë»ö
    InitStallData();
}

cStreetStallManager::~cStreetStallManager()
{
	cStreetStall* pStall;
	m_StallTable.SetPositionHead();
	while(pStall = m_StallTable.GetData())
	{
		m_mpStreetStall->Free(pStall);
	}
	m_StallTable.RemoveAll();

	SAFE_DELETE(m_mpStreetStall);

	// magi82 ³ëÁ¡»ó °Ë»ö
	ReleaseStallData();
}

cStreetStall* cStreetStallManager::CreateStreetStall( CPlayer* pOwner, WORD StallKind, char* title )
{
	// µ¿ÀÏ ÇÃ·¹ÀÌ¾î°¡ ¸¸µç »óÁ¡ÀÌ Á¸ÀçÇÏ´ÂÁö È®ÀÎÇØ¾ßÇÏ³ª ??
	ASSERT( !m_StallTable.GetData(pOwner->GetID()) );

	cStreetStall* pStall = m_mpStreetStall->Alloc();
	pStall->Init();

	ASSERT( pStall );
	if( pStall == NULL )
		return NULL;

	pStall->SetOwner( pOwner );
	pStall->SetStallKind( StallKind );
	pOwner->SetStreetStallTitle( title );
	
	m_StallTable.Add(pStall,pOwner->GetID());

	return pStall;
}

void cStreetStallManager::DeleteStreetStall( CPlayer* pOwner )
{
	ASSERT(m_StallTable.GetData(pOwner->GetID()));
	cStreetStall* pStall = m_StallTable.GetData(pOwner->GetID());
	
	if( pStall )
	{
		// magi82 ³ëÁ¡»ó °Ë»ö
		if( pStall->GetStallKind() == eSK_SELL )
            ResetStallData( pOwner->GetID(), eFind_Sell);
		else if( pStall->GetStallKind() == eSK_BUY )
			ResetStallData( pOwner->GetID(), eFind_Buy);

		pStall->EmptyCellAll();
		pStall->DeleteGuestAll();
		m_mpStreetStall->Free( pStall );
		m_StallTable.Remove(pOwner->GetID());
	}
}


BOOL cStreetStallManager::IsExist( cStreetStall* pStall )
{
	if( m_StallTable.GetData(pStall->GetOwner()->GetID()) == NULL ) 
		return FALSE;

	return TRUE;
}
/*
BOOL cStreetStallManager::GuestIn( CPlayer* pOwner, CPlayer* pGuest )
{
	cStreetStall* pStall = m_StallTable.GetData(pOwner->GetID());
	if( pStall )
	{
		pStall->AddGuest( pGuest );
		return TRUE;
	}

	return FALSE;
}

void cStreetStallManager::GuestOut( DWORD OwnerId, CPlayer* pGuest )
{
	CPlayer* pOwner = (CPlayer*)g_pUserTable->FindUser( OwnerId ); // ¿À³Ê°¡ ÀÖ´ÂÁö ¹°¾î º»´Ù.
	if( pOwner == NULL ) return;

	cStreetStall* pStall = m_StallTable.GetData(OwnerId);
	if( pStall )
		pStall->DeleteGuest( pGuest );
}
*/
cStreetStall* cStreetStallManager::FindStreetStall( CPlayer* pOwner )
{
	return m_StallTable.GetData(pOwner->GetID());
}


void cStreetStallManager::StreetStallMode( CPlayer* pPlayer, WORD StallKind, char* title, BOOL bMode )
{
	MSG_STREETSTALL_TITLE msg;
	msg.Category = MP_STREETSTALL;
	msg.dwObjectID = pPlayer->GetID();

	if(bMode ==  TRUE)
	{
		OBJECTSTATEMGR_OBJ->StartObjectState(pPlayer, eObjectState_StreetStall_Owner, 0);
		msg.Protocol = MP_STREETSTALL_START;
		//strcpy( msg.Title, title );
		msg.StallKind = StallKind;
		SafeStrCpy( msg.Title, title, MAX_STREETSTALL_TITLELEN+1 );
	}
	else
	{
		OBJECTSTATEMGR_OBJ->EndObjectState(pPlayer, eObjectState_StreetStall_Owner, 0);
		msg.Protocol = MP_STREETSTALL_END;
		msg.StallKind = StallKind;
	}

	PACKEDDATA_OBJ->QuickSendExceptObjectSelf(pPlayer,&msg,sizeof(msg));
}

void cStreetStallManager::UserLogOut( CPlayer* pPlayer )
{
	cStreetStall* pGestStall = pPlayer->GetGuestStall();
	cStreetStall* pOwnerStall = FindStreetStall( pPlayer );

//find
//m_StallTable.GetData(pOwner->GetID());
//m_StallTable.GetData(pStall->GetOwner()->GetID()

	if( pGestStall ) // »óÁ¡¿¡ ¼Õ´ÔÀ¸·Î Âü°¡ÇÑ °æ¿ì...
	{
		if( IsExist( pGestStall ) )
			pGestStall->DeleteGuest( pPlayer ); // ¼Õ´ÔÀ¸·Î ÀÖ´Â »óÁ¡¿¡¼­ ³ª¿Â´Ù.

		MSGBASE msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_CLOSE;
		msg.dwObjectID = pPlayer->GetID();
		pPlayer->SendMsg(&msg, sizeof(msg));
		return;
	}
	
	if( pOwnerStall ) // ¿î¿µÁßÀÎ »óÁ¡ÀÌ ÀÖ´Â °æ¿ì...
	{
		// ³ëÁ¡¸ðµåÁ¾·á¸¦ ¾Ë¸°´Ù.(ÀÚ±âÀÚ½ÅÀÇ »óÅÂº¯È­)
		MSG_STREETSTALL_TITLE msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_END;
		msg.StallKind = pOwnerStall->GetStallKind();
		msg.dwObjectID = pPlayer->GetID();
		pPlayer->SendMsg(&msg, sizeof(msg));

		// ¼Õ´Ôµé¿¡°Ô ³ëÁ¡ÀÌ Á¾·áµÇ¾úÀ½À» ¾Ë¸°´Ù.
		MSGBASE CloseSyn;
		CloseSyn.Category = MP_STREETSTALL;
		CloseSyn.Protocol = MP_STREETSTALL_CLOSE;
		CloseSyn.dwObjectID = pPlayer->GetID();
		pOwnerStall->SendMsgGuestAll( &CloseSyn, sizeof(MSGBASE), TRUE ); 
		StreetStallMode( pPlayer, pOwnerStall->GetStallKind(), NULL, FALSE );

		DeleteStreetStall(pPlayer);

		return;
	}
}

BOOL cStreetStallManager::BuyItem( CPlayer* pOwner, cStreetStall* pStall, CPlayer* pGuest, STREETSTALL_BUYINFO* pBuyInfo )
{
	POSTYPE pos = pBuyInfo->StallPos;		// ³ëÁ¡¿¡¼­ÀÇ À§Ä¡
	sCELLINFO* pItemInfo = pStall->GetCellInfo( pos );
	ITEMBASE ItemBase = pItemInfo->sItemBase;
	POSTYPE RealPos = ItemBase.Position;	// ½ÇÁ¦ ¾ÆÀÌÅÛ Æ÷Áö¼Ç
	MONEYTYPE money = pItemInfo->dwMoney;

	// RaMa - ShopItemInven
	CItemSlot* pGuestInventory;
	CItemSlot* pOwnerInventory;

	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;

	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind & eSHOP_ITEM )
	{
		pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		pOwnerInventory = (CShopInvenSlot*)pOwner->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
	}
	else
	{
		pGuestInventory	= (CInventorySlot*)pGuest->GetSlot( eItemTable_Inventory );
		pOwnerInventory = (CInventorySlot*)pOwner->GetSlot( eItemTable_Inventory );
	}

	//
	
	MSG_WORD		msgNack; // ¿À·ù ¸Þ¼¼Áö
	MSG_LINKITEM	DelSyn; // ³ëÁ¡»ó¿¡¼­ÀÇ »èÁ¦ ¸Þ¼¼Áö
	MSG_SELLITEM	sellMsg; // ÁÖÀÎ¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	//MSG_ITEMEX		buyMsg; // ¼Õ´Ô¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸®
	MSG_LINKITEMOPTIONS	buyMsg;
	MSG_STALLMSG	stallMsg;
	
	POSTYPE absPosOut;
	WORD EmptyCellPos[1];
	const ITEMBASE* pInvenItem;

	if(CanBuyItem(pOwner, pGuest, pItemInfo, EmptyCellPos, pBuyInfo, &ItemBase, 1) == FALSE)
		goto ITEMBUY_FAILED;

	absPosOut = EmptyCellPos[0]; // »õ·Î Ã¤¿ö ³ÖÀ» °÷

	pInvenItem = pOwnerInventory->GetItemInfoAbs(pItemInfo->sItemBase.Position);
	
	if(!CHKRT->ItemOf(pOwner, pInvenItem->Position, pInvenItem->wIconIdx,0,0,CB_EXIST|CB_ICONIDX))
	{
		goto ITEMBUY_FAILED;
	}

	if(!CHKRT->ItemOf(pGuest, absPosOut,0,0,0,CB_ICONIDX))
	{
		goto ITEMBUY_FAILED;
	}	

	ITEMBASE temp;

	if(pOwnerInventory->DeleteItemAbs(pOwner, RealPos, &temp, SS_LOCKOMIT) != EI_TRUE)
		goto ITEMBUY_FAILED;
	
	temp.Position = absPosOut;
	if(pGuestInventory->InsertItemAbs(pGuest, absPosOut, &temp, SS_LOCKOMIT) !=  EI_TRUE)
	{	
		//rollback
		temp.Position = RealPos;
		if(pOwnerInventory->InsertItemAbs(pOwner, RealPos, &temp) != EI_TRUE)
		{
			ASSERT(0);
			goto ITEMBUY_FAILED;
		}
		goto ITEMBUY_FAILED;
	}
	// ¿É¼Ç Á¤º¸ Ãß°¡ ¹× »èÁ¦
	if( ITEMMGR->IsOptionItem(ItemBase.wIconIdx, ItemBase.Durability ) )
	{
		pGuest->AddItemOption(pOwner->GetItemOption(ItemBase.Durability));
		if( FALSE == pOwner->RemoveItemOption(ItemBase.Durability) )
		{
			char szBuf[128];
			sprintf( szBuf, "StallOptItem_Error! PlayerID : %d\t ItemDBIdx : %d\n", pOwner->GetID()
				,ItemBase.wIconIdx );
			ASSERTMSG(0, szBuf);
		}
	}
	//SW050920 Rare
	if( ITEMMGR->IsRareOptionItem(ItemBase.wIconIdx, ItemBase.RareIdx) )
	{
		pGuest->AddItemRareOption(pOwner->GetItemRareOption(ItemBase.RareIdx));
		if( FALSE == pOwner->RemoveItemRareOption(ItemBase.RareIdx) )
		{
			char szBuf[128];
			sprintf( szBuf, "StallRareItem_Error! PlayerID : %d\t ItemDBIdx : %d\n", pOwner->GetID()
				,ItemBase.wIconIdx );
			ASSERTMSG(0, szBuf);
		}
	}
	//SW051129 Pet
	if( ITEMMGR->IsPetSummonItem(ItemBase.wIconIdx) )
	{
		BOOL bReduceFriendly = !(ItemBase.ItemParam & ITEM_PARAM_SEAL);	//ºÀÀÎ»óÅÂ¸é FALSE
		pOwner->GetPetManager()->ExchangePet(ItemBase.dwDBIdx, pGuest, bReduceFriendly);
	}

	//SW070127 Å¸ÀÌÅº
	if( ITEMMGR->IsTitanCallItem(ItemBase.wIconIdx) )
	{
		pOwner->GetTitanManager()->ExchangeTitan(ItemBase.dwDBIdx, pGuest);
	}

	if( ITEMMGR->IsTitanEquipItem(ItemBase.wIconIdx) )
	{
		pOwner->GetTitanManager()->ExchangeTitanEquipItem(ItemBase.dwDBIdx, pGuest);
	}

	// RaMa - ShopItem
	pOwner->SetMoney( pItemInfo->dwMoney, MONEY_ADDITION, 0, eItemTable_Inventory, eMoneyLog_GetStreetStall, pGuest->GetID());
	pGuest->SetMoney( pItemInfo->dwMoney, MONEY_SUBTRACTION, 0, eItemTable_Inventory, eMoneyLog_LoseStreetStall, pOwner->GetID());

	ItemUpdateToDB( pGuest->GetID(), ItemBase.dwDBIdx ,ItemBase.wIconIdx, ItemBase.Durability, absPosOut, 0, ItemBase.RareIdx );

	// Log ÁÖÀÎ
	LogItemMoney(pOwner->GetID(), pOwner->GetObjectName(), pGuest->GetID(), pGuest->GetObjectName(),
		eLog_StreetStallBuyAll, pOwner->GetMoney(), pGuest->GetMoney(), pItemInfo->dwMoney,
		temp.wIconIdx, temp.dwDBIdx, 0, temp.Position, temp.Durability, pOwner->GetPlayerExpPoint());

	// ³ëÁ¡»ó¿¡¼­ »èÁ¦ÇÑ´Ù.
	pStall->EmptyCell( &ItemBase, Table );

	// magi82 ³ëÁ¡»ó °Ë»ö
	DeleteStallData( pOwner->GetID(), ItemBase.wIconIdx, eFind_Sell );
	
	DelSyn.Category = MP_STREETSTALL;
	DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
	DelSyn.dwObjectID = pBuyInfo->dwObjectID;
	DelSyn.ItemInfo = ItemBase;
	DelSyn.wAbsPosition = pos;

	pStall->SendMsgGuestAll( &DelSyn, sizeof(DelSyn) );

	//////////////////////////////////////////////////////
	// ÁÖÀÎ¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù./////////////////
	sellMsg.Category = MP_STREETSTALL;
	sellMsg.Protocol = MP_STREETSTALL_SELLITEM;
	sellMsg.dwObjectID = pBuyInfo->StallOwnerID;
	sellMsg.ItemInfo = ItemBase;
	sellMsg.count = 0;
	sellMsg.dwData = pBuyInfo->dwObjectID;

	pOwner->SendMsg( &sellMsg, sizeof(sellMsg) );
	/////////////////////////////////////////////////////////////

	ItemBase.Position = absPosOut;
	
	// ¼Õ´Ô¿¡°Ô ¾ÆÀÌÅÛÀ» Ã·°¡ÇÏ°í µ·À» »«´Ù.////////////////////
	buyMsg.Category = MP_STREETSTALL;
	buyMsg.Protocol = MP_STREETSTALL_BUYITEM_ACK;
	buyMsg.dwObjectID = pBuyInfo->dwObjectID;
	buyMsg.ItemInfo = ItemBase;

	/*
	buyMsg.count = 0;

	if( ITEMMGR->IsOptionItem(ItemBase.wIconIdx, ItemBase.Durability) )
	{
		buyMsg.sOptionInfo = *(pGuest->GetItemOption(ItemBase.Durability));
		buyMsg.count = 1;
	}
	//SW050920 Rare
	if( ITEMMGR->IsRareOptionItem(ItemBase.wIconIdx, ItemBase.RareIdx) )
	{
		buyMsg.sRareOptionInfo = *(pGuest->GetItemRareOption(ItemBase.RareIdx));
		buyMsg.RareCount = 1;
	}
	//SW051129 Pet
	if( ITEMMGR->IsPetSummonItem(ItemBase.wIconIdx) )
	{
		buyMsg.sPetInfo = *(pGuest->GetPetManager()->GetPetTotalInfo(ItemBase.dwDBIdx));
		buyMsg.PetInfoCount = 1;
	}*/
	//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸®
	ITEMMGR->SetItemOptionsInfoMsg(pGuest, &ItemBase, (MSG_LINKITEMOPTIONS*)&buyMsg);

	pGuest->SendMsg( &buyMsg, buyMsg.GetSize() );
	/////////////////////////////////////////////////////////////

	stallMsg.Category = MP_STREETSTALL;
	stallMsg.Protocol = MP_STREETSTALL_MESSAGE;
	stallMsg.dwObjectID = pOwner->GetID();
	stallMsg.SellerID = pOwner->GetID();
	stallMsg.BuyerID = pGuest->GetID();
	stallMsg.ItemIdx = ItemBase.wIconIdx;
	stallMsg.count = 1;
	stallMsg.money = money;
	
	pOwner->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );
	pGuest->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );
	
	return TRUE;

ITEMBUY_FAILED:
	msgNack.Category	= MP_STREETSTALL;
	msgNack.Protocol	= MP_STREETSTALL_BUYITEM_NACK;
	msgNack.dwObjectID	= pBuyInfo->dwObjectID;
	msgNack.wData		= 0;
	pGuest->SendMsg( &msgNack, sizeof(msgNack) );

	return FALSE;
}

BOOL cStreetStallManager::BuyDupItem( CPlayer* pOwner, cStreetStall* pStall, CPlayer* pGuest, STREETSTALL_BUYINFO* pBuyInfo )
{
	POSTYPE pos = pBuyInfo->StallPos;	// ³ëÁ¡Ã¢¿¡¼­ÀÇ À§Ä¡
	sCELLINFO* pItemInfo = pStall->GetCellInfo( pos );
	ITEMBASE ItemBase = pItemInfo->sItemBase;
	POSTYPE RealPos = ItemBase.Position; // ½ÇÁ¦ ¾ÆÀÌÅÛ Æ÷Áö¼Ç
	DURTYPE wBuyNum = pBuyInfo->ItemInfo.Durability;
	MONEYTYPE money = pItemInfo->dwMoney*wBuyNum;
	
	// RaMa - ShopItemInven
	CItemSlot* pGuestInventory;
	CItemSlot* pOwnerInventory;

	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;

	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind &eSHOP_ITEM )
	{
		pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		pOwnerInventory = (CShopInvenSlot*)pOwner->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
	}
	else
	{
		pGuestInventory	= (CInventorySlot*)pGuest->GetSlot( eItemTable_Inventory );
		pOwnerInventory = (CInventorySlot*)pOwner->GetSlot( eItemTable_Inventory );
	}
	
	WORD rt = NOT_ERROR;
	POSTYPE absPosOut;
	WORD EmptyCellPos[1];
	MSG_WORD msgNack; // ¿À·ù ¸Þ¼¼Áö
	MSG_LINKITEM DelSyn; // ³ëÁ¡»ó¿¡¼­ÀÇ »èÁ¦ ¸Þ¼¼Áö
	MSG_SELLITEM sellMsg; // ÁÖÀÎ¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	MSG_ITEMEX buyMsg; // ¼Õ´Ô¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	MSG_SELLITEM updateMsg; // °ãÄ¡±â ¾ÆÀÌÅÛÀ» »ç´Â °æ¿ì¿¡ ´ëÇÑ Ã³¸® 
	MSG_STALLMSG stallMsg;
	const ITEMBASE* pInvenItem;

	if( ItemBase.Durability < wBuyNum )
	{
		rt = NOT_EXIST;
		goto ITEMBUY_FAILED;
	}
	if(CanBuyItem(pOwner, pGuest, pItemInfo, EmptyCellPos, pBuyInfo, &ItemBase, wBuyNum) == FALSE)
		goto ITEMBUY_FAILED;

	absPosOut =  EmptyCellPos[0];

	pInvenItem = pOwnerInventory->GetItemInfoAbs(pItemInfo->sItemBase.Position);
	
	if(!CHKRT->ItemOf(pOwner, pInvenItem->Position, pInvenItem->wIconIdx,0,0,CB_EXIST|CB_ICONIDX))
	{
		goto ITEMBUY_FAILED;
	}
	if(!CHKRT->ItemOf(pGuest, absPosOut,0,0,0,CB_ICONIDX))
	{
		goto ITEMBUY_FAILED;
	}
	
	if( ItemBase.Durability == wBuyNum )
	{
		ITEMBASE temp;
		if(pOwnerInventory->DeleteItemAbs(pOwner, RealPos, &temp, SS_LOCKOMIT) != EI_TRUE)
			goto ITEMBUY_FAILED;
		temp.Position = absPosOut;
		if(pGuestInventory->InsertItemAbs(pGuest, absPosOut, &temp, SS_LOCKOMIT) !=  EI_TRUE)
		{
			//rollback
			temp.Position = RealPos;
			if(pOwnerInventory->InsertItemAbs(pOwner, RealPos, &temp) != EI_TRUE)
			{
				ASSERT(0);
				goto ITEMBUY_FAILED;
			}
			goto ITEMBUY_FAILED;
		}

		ItemUpdateToDB( pGuest->GetID(), temp.dwDBIdx ,temp.wIconIdx, temp.Durability, absPosOut, 0 );
		
		LogItemMoney(pOwner->GetID(), pOwner->GetObjectName(), pGuest->GetID(), pGuest->GetObjectName(),
			eLog_StreetStallBuyAll, pOwner->GetMoney(), pGuest->GetMoney(), money,
			temp.wIconIdx, temp.dwDBIdx, temp.Position, absPosOut, temp.Durability, pOwner->GetPlayerExpPoint());
		// ³ëÁ¡»ó¿¡¼­ »èÁ¦ÇÑ´Ù.
		pStall->EmptyCell( &ItemBase, Table );

		// magi82 ³ëÁ¡»ó °Ë»ö
		DeleteStallData( pOwner->GetID(), ItemBase.wIconIdx, eFind_Sell );
		
		DelSyn.Category = MP_STREETSTALL;
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
		DelSyn.dwObjectID = pBuyInfo->dwObjectID;
		DelSyn.ItemInfo = ItemBase;
		DelSyn.wAbsPosition = pos;

		pStall->SendMsgGuestAll( &DelSyn, sizeof(DelSyn) );
		////////////////////////////////////////////////////// 
		// ÁÖÀÎ¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù./////////////////
		sellMsg.Category = MP_STREETSTALL;
		sellMsg.Protocol = MP_STREETSTALL_SELLITEM;
		sellMsg.dwObjectID = pBuyInfo->StallOwnerID;
		sellMsg.ItemInfo = ItemBase;
		sellMsg.count = 0;
		sellMsg.dwData = pBuyInfo->dwObjectID;

		pOwner->SendMsg( &sellMsg, sizeof(sellMsg) );
		/////////////////////////////////////////////////////////////
		
		ItemBase.Position = absPosOut;
		
		// ¼Õ´Ô¿¡°Ô ¾ÆÀÌÅÛÀ» Ã·°¡ÇÏ°í µ·À» »«´Ù.////////////////////
		buyMsg.Category = MP_STREETSTALL;
		buyMsg.Protocol = MP_STREETSTALL_BUYITEM_ACK;
		buyMsg.dwObjectID = pBuyInfo->StallOwnerID;
		buyMsg.ItemInfo = ItemBase;
		buyMsg.count = 0;

		pGuest->SendMsg( &buyMsg, sizeof(buyMsg) );
	}
	else
	{
		// °ãÄ¡±â ¾ÆÀÌÅÛÀÇ °¹¼ö¸¦ ÁÙÀÎ´Ù. (»óÁ¡)
		DURTYPE LeftDurability = ItemBase.Durability - wBuyNum;
		if( EI_TRUE != pOwnerInventory->UpdateItemAbs(pOwner, RealPos, ItemBase.dwDBIdx, ItemBase.wIconIdx, 0, 0, LeftDurability, UB_DURA, SS_LOCKOMIT|SS_CHKDBIDX ) )
			goto ITEMBUY_FAILED;

		pStall->UpdateCell( pos,  LeftDurability);
		
		updateMsg.Category = MP_STREETSTALL;
		updateMsg.Protocol = MP_STREETSTALL_UPDATEITEM;
		updateMsg.dwObjectID = pBuyInfo->StallOwnerID;
		updateMsg.dwData = pos;
		updateMsg.ItemInfo = ItemBase;
		updateMsg.count = LeftDurability;
		
		pOwner->SendMsg( &updateMsg, sizeof(updateMsg) );
		
		pStall->SendMsgGuestAll( &updateMsg, sizeof(updateMsg) );
		
		//////////////////////////////////////////////////////
		// ÁÖÀÎ¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù./////////////////
		sellMsg.Category = MP_STREETSTALL;
		sellMsg.Protocol = MP_STREETSTALL_SELLITEM;
		sellMsg.dwObjectID = pBuyInfo->StallOwnerID;
		sellMsg.ItemInfo = ItemBase;
		sellMsg.count = LeftDurability;
		sellMsg.dwData = pBuyInfo->dwObjectID;

		pOwner->SendMsg( &sellMsg, sizeof(sellMsg) );
		
//		pOwnerInventory->UpdateItemAbs(pOwner, RealPos, ItemBase.dwDBIdx, ItemBase.wIconIdx, 0, 0, LeftDurability, UB_DURA, SS_LOCKOMIT );
		//copy: error check!

		pOwnerInventory->SetLock(RealPos, TRUE);
	
		ItemUpdateToDB( pOwner->GetID(), ItemBase.dwDBIdx ,ItemBase.wIconIdx, LeftDurability, RealPos, 0 );
		
		LogItemMoney(pOwner->GetID(), pOwner->GetObjectName(), pGuest->GetID(), pGuest->GetObjectName(),
			eLog_StreetStallSellDivide, pOwner->GetMoney(), pGuest->GetMoney(), money,
			ItemBase.wIconIdx, ItemBase.dwDBIdx, ItemBase.Position, absPosOut, LeftDurability, pOwner->GetPlayerExpPoint());

		/////////////////////////////////////////////////////////////
		
		/////////////////////////////////////////////////////////////
		// ¼Õ´Ô¿¡°Ô ¾ÆÀÌÅÛÀ» Ã·°¡ÇÏ°í µ·À» »«´Ù.////////////////////
		ITEMBASE NewItemBase;  /* ÀÏ´Ü ¾²·¹±â°ªÀ¸·Î ¼ÂÆÃ */
		NewItemBase.dwDBIdx			= 9;
		NewItemBase.wIconIdx		= 9;
		NewItemBase.Position		= absPosOut;
		NewItemBase.QuickPosition	= 9;
		NewItemBase.Durability		= 9;
		// magi82(28)
		NewItemBase.ItemParam		= 9;
		NewItemBase.RareIdx			= 9;
		NewItemBase.ItemGrow        = 9;  //liuwei 2015-01-16 ³É³¤Êý¾Ý³õÊ¼»¯
		pGuestInventory->InsertItemAbs(pGuest, absPosOut, &NewItemBase, SS_PREINSERT);
				
		SSItemInsert( pGuest->GetID(), ItemBase.wIconIdx, wBuyNum, absPosOut, pOwner->GetID(), (WORD)(pInvenItem->ItemParam & ITEM_PARAM_SEAL),(DWORD) (pInvenItem->ItemGrow)); //liuwei ²åÈëÎïÆ·³õÊ¼»¯³É³¤ÖµÎª0 2016-08-20
		/////////////////////////////////////////////////////////////
	}
	
	pOwner->SetMoney( money, MONEY_ADDITION, 0, eItemTable_Inventory, eMoneyLog_GetStreetStall, pGuest->GetID());
	pGuest->SetMoney( money, MONEY_SUBTRACTION, 0, eItemTable_Inventory, eMoneyLog_LoseStreetStall, pOwner->GetID());

	stallMsg.Category = MP_STREETSTALL;
	stallMsg.Protocol = MP_STREETSTALL_MESSAGE;
	stallMsg.dwObjectID = pOwner->GetID();
	stallMsg.SellerID = pOwner->GetID();
	stallMsg.BuyerID = pGuest->GetID();
	stallMsg.ItemIdx = ItemBase.wIconIdx;
	stallMsg.count = (WORD)wBuyNum;
	stallMsg.money = money;
	
	pOwner->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );
	pGuest->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );

	return TRUE;
	
ITEMBUY_FAILED:
	msgNack.Category	= MP_STREETSTALL;
	msgNack.Protocol	= MP_STREETSTALL_BUYITEM_NACK;
	msgNack.dwObjectID	= pBuyInfo->dwObjectID;
	msgNack.wData		= rt;
	pGuest->SendMsg( &msgNack, sizeof(MSG_WORD) );
	
	return FALSE;
}

BOOL cStreetStallManager::SellItem( CPlayer* pOwner, cStreetStall* pStall, CPlayer* pGuest, STREETSTALL_BUYINFO* pSellInfo )
{
	POSTYPE pos = pSellInfo->StallPos;					// ³ëÁ¡Ã¢¿¡¼­ÀÇ À§Ä¡
	sCELLINFO* pItemInfo = pStall->GetCellInfo( pos );
	
	POSTYPE RealPos = pSellInfo->ItemInfo.Position;		// ½ÇÁ¦ ¾ÆÀÌÅÛ Æ÷Áö¼Ç
	
	ITEMBASE ItemBase = pSellInfo->ItemInfo;			//ÆÇ¸ÅÇÒ ¾ÆÀÌÅÛÀÇ Á¤º¸
	ItemBase.Durability = 0;
	DURTYPE wSellNum = pSellInfo->ItemInfo.Durability;
	MONEYTYPE money = pItemInfo->dwMoney*wSellNum;
	
	// RaMa - ShopItemInven
	CItemSlot* pGuestInventory;
	CItemSlot* pOwnerInventory;

	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;

	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind & eSHOP_ITEM )
	{
		pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		pOwnerInventory = (CShopInvenSlot*)pOwner->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
	}
	else
	{
		pGuestInventory	= (CInventorySlot*)pGuest->GetSlot( eItemTable_Inventory );
		pOwnerInventory = (CInventorySlot*)pOwner->GetSlot( eItemTable_Inventory );
	}

	//

	WORD	rt = NOT_ERROR;
	MSG_WORD2		msgNack;	// ¿À·ù ¸Þ¼¼Áö
	MSG_LINKITEM	DelSyn;		// ³ëÁ¡»ó¿¡¼­ÀÇ »èÁ¦ ¸Þ¼¼Áö
	MSG_SELLITEM	sellMsg;	// ¼Õ´Ô¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	MSG_BUYITEM		buyMsg;		// ÁÖÀÎ¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	MSG_SELLITEM	updateMsg;	// ³ëÁ¡¿¡¼­ ¼ö·®ÀÌ Â÷°¨µÉ¶§
	MSG_STALLMSG	stallMsg;	// °Å·¡ ³»¿ë ¸Þ¼¼Áö
	
	POSTYPE absPosOut;
	WORD EmptyCellPos[1];
	const ITEMBASE* pInvenItem;

	if(CanSellItem(pOwner, pGuest, pItemInfo, EmptyCellPos, pSellInfo, &ItemBase, 1, rt) == FALSE)
		goto ITEMSELL_FAILED;

	absPosOut = EmptyCellPos[0]; // »õ·Î Ã¤¿ö ³ÖÀ» °÷

	pInvenItem = pGuestInventory->GetItemInfoAbs(RealPos);
	if( !pInvenItem ) goto ITEMSELL_FAILED;
	
	if(!pInvenItem)
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}
	
	if( !(pItemKindInfo->ItemKind & eSHOP_ITEM ) )
	{
		// °­È­/·¹¾î °Å·¡ ¹æÁö
		if( ITEMMGR->IsOptionItem(pInvenItem->wIconIdx, pInvenItem->Durability ) )
		{
			pItemInfo->bLock = FALSE;
			goto ITEMSELL_FAILED;
		}
		if( ITEMMGR->IsRareOptionItem(pInvenItem->wIconIdx, pInvenItem->RareIdx) )
		{
			pItemInfo->bLock = FALSE;
			goto ITEMSELL_FAILED;
		}
	}

	if(!CHKRT->ItemOf(pGuest, pInvenItem->Position, pInvenItem->wIconIdx,0,0,CB_EXIST|CB_ICONIDX))
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}

	if(!CHKRT->ItemOf(pOwner, absPosOut,0,0,0,CB_ICONIDX))
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}	

	ITEMBASE temp;
	
	if(pGuestInventory->DeleteItemAbs(pGuest, RealPos, &temp, SS_LOCKOMIT) != EI_TRUE)
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}
	
	temp.Position = absPosOut;
	if(pOwnerInventory->InsertItemAbs(pOwner, absPosOut, &temp, SS_LOCKOMIT) !=  EI_TRUE)
	{	
		//rollback
		temp.Position = RealPos;
		if(pGuestInventory->InsertItemAbs(pGuest, RealPos, &temp) != EI_TRUE)
		{
			ASSERT(0);
			pItemInfo->bLock = FALSE;
			goto ITEMSELL_FAILED;
		}
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}
	
	if( ITEMMGR->IsPetSummonItem(ItemBase.wIconIdx) )
	{
		PET_TOTALINFO* pPetInfo = pGuest->GetPetManager()->GetPetTotalInfo(ItemBase.dwDBIdx);
		if(NULL == pPetInfo)	return FALSE;

		pOwner->GetPetManager()->SendPetInfo(pPetInfo);
        
		BOOL bReduceFriendly = !(ItemBase.ItemParam & ITEM_PARAM_SEAL);	//ºÀÀÎ»óÅÂ¸é FALSE
		pGuest->GetPetManager()->ExchangePet(ItemBase.dwDBIdx, pOwner, bReduceFriendly);
	}

	//SW070127 Å¸ÀÌÅº
	if( ITEMMGR->IsTitanCallItem(ItemBase.wIconIdx) )
	{
		TITAN_TOTALINFO* pTitanInfo = pGuest->GetTitanManager()->GetTitanTotalInfo(ItemBase.dwDBIdx);
		if(NULL == pTitanInfo)	return FALSE;

		pGuest->GetTitanManager()->ExchangeTitan(ItemBase.dwDBIdx, pOwner);
	}

	if( ITEMMGR->IsTitanEquipItem(ItemBase.wIconIdx) )
	{
		TITAN_ENDURANCE_ITEMINFO* pTitanEnduranceInfo = pGuest->GetTitanManager()->GetTitanItemEnduranceInfo(ItemBase.dwDBIdx);
		if(NULL == pTitanEnduranceInfo)	return FALSE;

		pGuest->GetTitanManager()->ExchangeTitanEquipItem(ItemBase.dwDBIdx, pOwner);
	}

	// RaMa - ShopItem
	pGuest->SetMoney( pItemInfo->dwMoney, MONEY_ADDITION, 0, eItemTable_Inventory, eMoneyLog_GetStreetStall, pOwner->GetID());
	pOwner->SetMoney( pItemInfo->dwMoney, MONEY_SUBTRACTION, 0, eItemTable_Inventory, eMoneyLog_LoseStreetStall, pGuest->GetID());
	
	ItemUpdateToDB( pOwner->GetID(), ItemBase.dwDBIdx ,ItemBase.wIconIdx, ItemBase.Durability, absPosOut, 0, ItemBase.RareIdx );
	
	// Log ÁÖÀÎ
	LogItemMoney(pGuest->GetID(), pGuest->GetObjectName(), pOwner->GetID(), pOwner->GetObjectName(),
		eLog_StreetStallBuyAll, pGuest->GetMoney(), pOwner->GetMoney(), pItemInfo->dwMoney,
		temp.wIconIdx, temp.dwDBIdx, 0, temp.Position, temp.Durability, pGuest->GetPlayerExpPoint());
	
	if(pItemInfo->wVolume == 1)
	{
		// ³ëÁ¡»ó¿¡¼­ »èÁ¦ÇÑ´Ù.
		pStall->EmptyCell( pos );

		// magi82 ³ëÁ¡»ó °Ë»ö
		DeleteStallData( pOwner->GetID(), ItemBase.wIconIdx, eFind_Buy );
		
		DelSyn.Category = MP_STREETSTALL;
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
		DelSyn.dwObjectID = pSellInfo->dwObjectID;
		DelSyn.ItemInfo = ItemBase;
		DelSyn.wAbsPosition = pos;
		
		pStall->SendMsgGuestAll( &DelSyn, sizeof(DelSyn) );
		
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM_ACK;
		
		pOwner->SendMsg( &DelSyn, sizeof(DelSyn) );
	}
	else
	{	// ³ëÁ¡»ó¿¡¼­ °¹¼ö¸¦ ÁÙÀÎ´Ù.
		DURTYPE LeftDurability = pItemInfo->wVolume - wSellNum;
		pStall->UpdateCell( pos,  LeftDurability);
		pStall->GetCellInfo(pos)->bLock = FALSE;
		
		updateMsg.Category = MP_STREETSTALL;
		updateMsg.Protocol = MP_STREETSTALL_UPDATEITEM;
		updateMsg.dwObjectID = pSellInfo->StallOwnerID;
		updateMsg.dwData = pos;
		updateMsg.ItemInfo = ItemBase;
		updateMsg.count = LeftDurability;
		
		pOwner->SendMsg( &updateMsg, sizeof(updateMsg) );
		
		pStall->SendMsgGuestAll( &updateMsg, sizeof(updateMsg) );
	}
	
	//////////////////////////////////////////////////////
	// ¼Õ´Ô¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù./////////////////
	sellMsg.Category = MP_STREETSTALL;
	sellMsg.Protocol = MP_STREETSTALL_SELLITEM_ACK;
	sellMsg.dwObjectID = pOwner->GetID();
	sellMsg.ItemInfo = ItemBase;
	sellMsg.count = 0;
	sellMsg.dwData = pOwner->GetID();
	
	pGuest->SendMsg( &sellMsg, sizeof(sellMsg) );
	/////////////////////////////////////////////////////////////
	
	ItemBase.Position = absPosOut;
	
	// ÁÖÀÎ¿¡°Ô ¾ÆÀÌÅÛÀ» Ã·°¡ÇÏ°í µ·À» »«´Ù.////////////////////
	buyMsg.Category = MP_STREETSTALL;
	buyMsg.Protocol = MP_STREETSTALL_BUYITEM;
	buyMsg.dwObjectID = pGuest->GetID();
	buyMsg.ItemInfo = ItemBase;
	//buyMsg.count = 0;
	//buyMsg.dwData = pGuest->GetID();
	buyMsg.dwMoney = pGuest->GetID();	//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸® //buyMsg.dwData Å¬¶óÀÌ¾ðÆ®¿¡¼­ ¾²Áöµµ ¾Ê°í ÀÖ´Ù.
	
	/*
	if( ITEMMGR->IsOptionItem(ItemBase.wIconIdx, ItemBase.Durability) )
	{
		buyMsg.sOptionInfo = *(pOwner->GetItemOption(ItemBase.Durability));
		buyMsg.count = 1;
	}

	if( ITEMMGR->IsRareOptionItem(ItemBase.wIconIdx, ItemBase.RareIdx) )
	{
		buyMsg.sRareOptionInfo = *(pOwner->GetItemRareOption(ItemBase.RareIdx));
		buyMsg.RareCount = 1;
	}
	
	if( ITEMMGR->IsPetSummonItem(ItemBase.wIconIdx) )
	{
		buyMsg.sPetInfo = *(pOwner->GetPetManager()->GetPetTotalInfo(ItemBase.dwDBIdx));
		buyMsg.PetInfoCount = 1;
	}*/
	//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸®
	ITEMMGR->SetItemOptionsInfoMsg(pOwner, &buyMsg.ItemInfo, (MSG_LINKITEMOPTIONS*)&buyMsg);

	pOwner->SendMsg( &buyMsg, sizeof(buyMsg) );
	/////////////////////////////////////////////////////////////

	stallMsg.Category = MP_STREETSTALL;
	stallMsg.Protocol = MP_STREETSTALL_MESSAGE;
	stallMsg.dwObjectID = pOwner->GetID();
	stallMsg.SellerID = pGuest->GetID();
	stallMsg.BuyerID = pOwner->GetID();
	stallMsg.ItemIdx = ItemBase.wIconIdx;
	stallMsg.count = (WORD)wSellNum;
	stallMsg.money = money;

	pOwner->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );
	pGuest->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );

	return TRUE;
	
ITEMSELL_FAILED:
	msgNack.Category	= MP_STREETSTALL;
	msgNack.Protocol	= MP_STREETSTALL_SELLITEM_NACK;
	msgNack.dwObjectID	= pSellInfo->dwObjectID;
	msgNack.wData1		= rt;
	msgNack.wData2		= RealPos;
	pGuest->SendMsg( &msgNack, sizeof(MSG_WORD2) );

	return FALSE;
}

BOOL cStreetStallManager::SellDupItem( CPlayer* pOwner, cStreetStall* pStall, CPlayer* pGuest, STREETSTALL_BUYINFO* pSellInfo )
{
	POSTYPE pos = pSellInfo->StallPos;					// ³ëÁ¡Ã¢¿¡¼­ÀÇ À§Ä¡
	sCELLINFO* pItemInfo = pStall->GetCellInfo( pos );	// ³ëÁ¡Á¤º¸

	POSTYPE RealPos = pSellInfo->ItemInfo.Position;		// ½ÇÁ¦ ¾ÆÀÌÅÛ Æ÷Áö¼Ç

	ITEMBASE ItemBase = pSellInfo->ItemInfo;			// ÆÇ¸ÅÇÒ ¾ÆÀÌÅÛÀÇ Á¤º¸
	DURTYPE wSellNum = pSellInfo->ItemInfo.Durability;	// ÆÇ¸Å ¼ö·®
	DWORD	dwDBIdx = pSellInfo->ItemInfo.dwDBIdx;		// ÆÇ¸ÅÇÏ·Á´Â ¾ÆÀÌÅÛÀÇ DBÀÎµ¦½º
	MONEYTYPE money = pItemInfo->dwMoney;
	
	// RaMa - ShopItemInven
	CItemSlot* pGuestInventory;
	CItemSlot* pOwnerInventory;

	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;

	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind &eSHOP_ITEM )
	{
		pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		pOwnerInventory = (CShopInvenSlot*)pOwner->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
	}
	else
	{
		pGuestInventory	= (CInventorySlot*)pGuest->GetSlot( eItemTable_Inventory );
		pOwnerInventory = (CInventorySlot*)pOwner->GetSlot( eItemTable_Inventory );
	}
	
	WORD rt = NOT_ERROR;
	POSTYPE absPosOut;
	WORD EmptyCellPos[1];
	MSG_WORD2 msgNack;			// ¿À·ù ¸Þ¼¼Áö

	MSG_LINKITEM DelSyn;		// ³ëÁ¡¿¡¼­ »èÁ¦µÉ¶§
	MSG_SELLITEM updateMsg;		// ³ëÁ¡¿¡¼­ ¼ö·®ÀÌ Â÷°¨µÉ¶§
	
	MSG_SELLITEM sellMsg;		// ÆÇ¸ÅÀÚ(°Ô½ºÆ®)¿¡°Ô º¸³»´Â ¸Þ¼¼Áö
	MSG_BUYITEM buyMsg;			// ±¸¸ÅÀÚ(¿À³Ê)¿¡°Ô º¸³»´Â ¸Þ¼¼Áö

	MSG_STALLMSG stallMsg;
	
	const ITEMBASE* pInvenItem;	// ÆÇ¸ÅÀÚ(°Ô½ºÆ®)ÀÇ ÀÎº¥¿¡ ÀÖ´Â ½ÇÁ¦ ¾ÆÀÌÅÛ

	if(pItemInfo->wVolume == 0)	// ³ëÁ¡¿¡¼­ ÀÌ¹Ì »èÁ¦µÈ ¾ÆÀÌÅÛÀÌ¸é ½ÇÆÐ
	{
		rt = NOT_EXIST;
		goto ITEMSELL_FAILED;
	}

	if(CanSellItem(pOwner, pGuest, pItemInfo, EmptyCellPos, pSellInfo, &ItemBase, wSellNum, rt) == FALSE)
		goto ITEMSELL_FAILED;

	absPosOut =  EmptyCellPos[0];

	pInvenItem = pGuestInventory->GetItemInfoAbs(RealPos);

	// ÆÈ·Á´Â ¼ö·®ÀÌ ÀÎº¥¿¡ ÀÖ´Â ¼ö·®º¸´Ù Å©´Ù¸é
	// ÀÎº¥¿¡ ÀÖ´Â ¼ö·®À¸·Î ¼ÂÆÃ
	if(pInvenItem->Durability < wSellNum)
		wSellNum = pInvenItem->Durability;


	if(!pInvenItem)
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}

	if(!CHKRT->ItemOf(pGuest, pInvenItem->Position, pInvenItem->wIconIdx,0,0,CB_EXIST|CB_ICONIDX))
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}
	if(!CHKRT->ItemOf(pOwner, absPosOut,0,0,0,CB_ICONIDX))
	{
		pItemInfo->bLock = FALSE;
		goto ITEMSELL_FAILED;
	}
	
	if( pItemInfo->wVolume == wSellNum ) 
	{	//³ëÁ¡¿¡ ±¸ÀÔµî·ÏµÈ °¹¼ö¿Í ÆÈ·Á´Â ¾ÆÀÌÅÛ °¹¼ö°¡ ÀÏÄ¡ÇÏ¸é
		//³ëÁ¡¿¡¼­ »èÁ¦ ÇÑ´Ù
		pStall->EmptyCell( pos );

		// magi82 ³ëÁ¡»ó °Ë»ö
		DeleteStallData( pOwner->GetID(), ItemBase.wIconIdx, eFind_Buy );
		
		DelSyn.Category = MP_STREETSTALL;
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
		DelSyn.dwObjectID = pSellInfo->dwObjectID;
		DelSyn.ItemInfo = ItemBase;
		DelSyn.wAbsPosition = pos;
		
		pStall->SendMsgGuestAll( &DelSyn, sizeof(DelSyn) );
		
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM_ACK;
		
		pOwner->SendMsg( &DelSyn, sizeof(DelSyn) );
		
	}
	else if(pItemInfo->wVolume > wSellNum)
	{	//³ëÁ¡¿¡ ±¸ÀÔµî·ÏµÈ °¹¼öº¸´Ù ÆÈ·Á´Â ¾ÆÀÌÅÛ °¹¼ö°¡ ÀûÀ¸¸é
		//³ëÁ¡¿¡¼­ °¹¼ö¸¦ ÁÙÀÎ´Ù
		DURTYPE LeftDurability = pItemInfo->wVolume - wSellNum;
		pStall->UpdateCell( pos,  LeftDurability);
		pStall->GetCellInfo(pos)->bLock = FALSE;

		updateMsg.Category = MP_STREETSTALL;
		updateMsg.Protocol = MP_STREETSTALL_UPDATEITEM;
		updateMsg.dwObjectID = pSellInfo->StallOwnerID;
		updateMsg.dwData = pos;
		updateMsg.ItemInfo = ItemBase;
		updateMsg.count = LeftDurability;
		
		pOwner->SendMsg( &updateMsg, sizeof(updateMsg) );
		
		pStall->SendMsgGuestAll( &updateMsg, sizeof(updateMsg) );
	}
	else
	{	//³ëÁ¡¿¡ ±¸ÀÔ µî·ÏµÈ °¹¼öº¸´Ù ÆÈ·Á´Â °¹¼ö°¡ ¸¹À¸¸é
		//³ëÁ¡¿¡¼­ »èÁ¦ ÇÏ°í ÆÈ·Á´Â °¹¼ö¸¦ Á¶Á¤ÇÑ´Ù
		wSellNum = pItemInfo->wVolume;
		
		pStall->EmptyCell( pos );

		// magi82 ³ëÁ¡»ó °Ë»ö
		DeleteStallData( pOwner->GetID(), ItemBase.wIconIdx, eFind_Buy );
		
		DelSyn.Category = MP_STREETSTALL;
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
		DelSyn.dwObjectID = pSellInfo->dwObjectID;
		DelSyn.ItemInfo = ItemBase;
		DelSyn.wAbsPosition = pos;
		
		pStall->SendMsgGuestAll( &DelSyn, sizeof(DelSyn) );
		
		DelSyn.Protocol = MP_STREETSTALL_DELETEITEM_ACK;
		
		pOwner->SendMsg( &DelSyn, sizeof(DelSyn) );
	}

	money = money * wSellNum;		// ÆÇ¸Å °¡°Ý
	
	if( wSellNum == pInvenItem->Durability)
	{	//ÆÈ·Á´Â °¹¼ö¿Í ÀÎº¥ÀÇ °¹¼ö°¡ ÀÏÄ¡ÇÏ¸é
		//°Ô½ºÆ® ÀÎº¥¿¡¼­ »èÁ¦ÇÏ°í ¿À³ÊÀÇ ÀÎº¥¿¡ ³Ö´Â´Ù
		ITEMBASE temp;
		if(pGuestInventory->DeleteItemAbs(pGuest, RealPos, &temp, SS_LOCKOMIT) != EI_TRUE)
		{
			pItemInfo->bLock = FALSE;
			goto ITEMSELL_FAILED;
		}
	
		temp.Position = absPosOut;
		if(pOwnerInventory->InsertItemAbs(pGuest, absPosOut, &temp, SS_LOCKOMIT) !=  EI_TRUE)
		{
			//rollback
			temp.Position = RealPos;
			if(pGuestInventory->InsertItemAbs(pOwner, RealPos, &temp) != EI_TRUE)
			{
				ASSERT(0);
				pItemInfo->bLock = FALSE;
				goto ITEMSELL_FAILED;
			}
			pItemInfo->bLock = FALSE;
			goto ITEMSELL_FAILED;
		}
		
		ItemUpdateToDB( pOwner->GetID(), temp.dwDBIdx ,temp.wIconIdx, temp.Durability, absPosOut, 0 );
		
		LogItemMoney(pGuest->GetID(), pOwner->GetObjectName(), pGuest->GetID(), pGuest->GetObjectName(),
			eLog_StreetStallBuyAll, pOwner->GetMoney(), pGuest->GetMoney(), money,
			temp.wIconIdx, temp.dwDBIdx, temp.Position, absPosOut, temp.Durability, pOwner->GetPlayerExpPoint());
		
		//////////////////////////////////////////////////////
		// ¼Õ´Ô¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù./////////////////
		sellMsg.Category = MP_STREETSTALL;
		sellMsg.Protocol = MP_STREETSTALL_SELLITEM_ACK;
		sellMsg.dwObjectID = pOwner->GetID();
		sellMsg.ItemInfo = ItemBase;
		sellMsg.count = 0;
		sellMsg.dwData = pOwner->GetID();
		
		pGuest->SendMsg( &sellMsg, sizeof(sellMsg) );
		/////////////////////////////////////////////////////////////
		
		ItemBase.Position = absPosOut;
		
		// ÁÖÀÎ¿¡°Ô ¾ÆÀÌÅÛÀ» Ã·°¡ÇÏ°í µ·À» »«´Ù.////////////////////
		buyMsg.Category = MP_STREETSTALL;
		buyMsg.Protocol = MP_STREETSTALL_BUYITEM;
		buyMsg.dwObjectID = pGuest->GetID();
		buyMsg.ItemInfo = ItemBase;
		//buyMsg.count = 0;
		//buyMsg.dwData = pGuest->GetID();
		
		pOwner->SendMsg( &buyMsg, sizeof( buyMsg ) );
		/////////////////////////////////////////////////////////////
	}
	else
	{	//ÆÈ·Á´Â °¹¼ö°¡ ÀÎº¥ÀÇ °¹¼öº¸´Ù ÀûÀ¸¸é
		//°Ô½ºÆ® ÀÎº¥¿¡¼­ ¾ÆÀÌÅÛ °¹¼ö¸¦ ÁÙÀÌ°í ¿À³ÊÀÇ ÀÎº¥¿¡ ³Ö´Â´Ù
		DURTYPE LeftDurability = pInvenItem->Durability - wSellNum;
		if( EI_TRUE != pGuestInventory->UpdateItemAbs(pGuest, RealPos, ItemBase.dwDBIdx, ItemBase.wIconIdx, 0, 0, LeftDurability, UB_DURA, SS_LOCKOMIT|SS_CHKDBIDX ) )
			goto ITEMSELL_FAILED;
		

		//////////////////////////////////////////////////////////////////////////
		// DB¿¡ ¾ÆÀÌÅÛÀ» ³Ö¾îÁØ µÚ
		// CreateDupItem ÇÔ¼ö¿¡ ÀÇÇØ »óÁ¡ ÁÖÀÎ¿¡°Ô ¸Þ¼¼Áö°¡ ³¯¾Æ°£´Ù
		ITEMBASE NewItemBase;  /* ÀÏ´Ü ¾²·¹±â°ªÀ¸·Î ¼ÂÆÃ */
		NewItemBase.dwDBIdx			= 9;
		NewItemBase.wIconIdx		= 9;
		NewItemBase.Position		= absPosOut;
		NewItemBase.QuickPosition	= 9;
		NewItemBase.Durability		= 9;
		// magi82(28)
		NewItemBase.ItemParam		= 9;
		NewItemBase.RareIdx			= 9;
		
		pOwnerInventory->InsertItemAbs(pGuest, absPosOut, &NewItemBase, SS_PREINSERT);
		
		SSItemInsert( pOwner->GetID(), ItemBase.wIconIdx, wSellNum, absPosOut, pGuest->GetID(), (WORD)(pInvenItem->ItemParam & ITEM_PARAM_SEAL));
		//////////////////////////////////////////////////////////////////////////

		ItemBase.Position = RealPos;

		/////////////////////////////////////////////////////////////
		// ¼Õ´Ô¿¡°Ô¼­ ¾ÆÀÌÅÛÀ» »©°í µ·À» ³Ö¾î ÁØ´Ù.////////////////////
		sellMsg.Category = MP_STREETSTALL;
		sellMsg.Protocol = MP_STREETSTALL_SELLITEM_ACK;
		sellMsg.dwObjectID = pOwner->GetID();
		sellMsg.ItemInfo = ItemBase;
		sellMsg.count = LeftDurability;
		sellMsg.dwData = pOwner->GetID();
		
		pGuest->SendMsg( &sellMsg, sizeof(sellMsg) );
		
//		pGuestInventory->UpdateItemAbs(pGuest, RealPos, ItemBase.dwDBIdx, ItemBase.wIconIdx, 0, 0, LeftDurability, UB_DURA, SS_LOCKOMIT );
		//copy: error check!

		pGuestInventory->SetLock(RealPos, FALSE);
		
		ItemUpdateToDB( pGuest->GetID(), ItemBase.dwDBIdx ,ItemBase.wIconIdx, LeftDurability, RealPos, 0 );
		
		LogItemMoney(pGuest->GetID(), pGuest->GetObjectName(), pOwner->GetID(), pOwner->GetObjectName(),
			eLog_StreetStallSellDivide, pGuest->GetMoney(), pOwner->GetMoney(), money,
			ItemBase.wIconIdx, ItemBase.dwDBIdx, ItemBase.Position, absPosOut, LeftDurability, pGuest->GetPlayerExpPoint());
		
		/////////////////////////////////////////////////////////////
	}
	
	pGuest->SetMoney( money, MONEY_ADDITION, 0, eItemTable_Inventory, eMoneyLog_GetStreetStall, pOwner->GetID());
	pOwner->SetMoney( money, MONEY_SUBTRACTION, 0, eItemTable_Inventory, eMoneyLog_LoseStreetStall, pGuest->GetID());

	stallMsg.Category = MP_STREETSTALL;
	stallMsg.Protocol = MP_STREETSTALL_MESSAGE;
	stallMsg.dwObjectID = pOwner->GetID();
	stallMsg.SellerID = pGuest->GetID();
	stallMsg.BuyerID = pOwner->GetID();
	stallMsg.ItemIdx = ItemBase.wIconIdx;
	stallMsg.count = (WORD)wSellNum;
	stallMsg.money = money;
	
	pOwner->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );
	pGuest->SendMsg( &stallMsg, sizeof(MSG_STALLMSG) );

	return TRUE;
	
ITEMSELL_FAILED:
	msgNack.Category	= MP_STREETSTALL;
	msgNack.Protocol	= MP_STREETSTALL_SELLITEM_NACK;
	msgNack.dwObjectID	= pSellInfo->dwObjectID;
	msgNack.wData1		= rt;
	msgNack.wData2		= RealPos;
	pGuest->SendMsg( &msgNack, sizeof(MSG_WORD2) );
	
	return FALSE;
}

void cStreetStallManager::CreateDupItem( DWORD dwObjectId, ITEMBASE* pItemBase, DWORD FromChrID )
{
	CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( dwObjectId );
	
	if( pPlayer == NULL )
	{
		ASSERT(0);
		return;
	}

	cStreetStall* pStall = FindStreetStall( pPlayer );
	
	if(!pStall)	// ³ëÁ¡ ¼Õ´ÔÀÏ °æ¿ì ÆÇ¸Å³ëÁ¡ÀÌ´Ù 
	{
		MSG_ITEMEX buyMsg;
		buyMsg.Category = MP_STREETSTALL;
		buyMsg.Protocol = MP_STREETSTALL_BUYITEM_ACK;
		buyMsg.dwObjectID = dwObjectId;
		buyMsg.ItemInfo = *pItemBase;
		buyMsg.count = 0;
		pPlayer->SendMsg( &buyMsg, sizeof(MSG_ITEMEX) );
	}
	else
	{
		MSG_BUYITEM buyMsg;
		buyMsg.Category = MP_STREETSTALL;
		buyMsg.Protocol = MP_STREETSTALL_BUYITEM;
		buyMsg.dwObjectID = dwObjectId;
		buyMsg.ItemInfo = *pItemBase;
		//buyMsg.count = 0;
		//buyMsg.dwData = FromChrID;
		
		pPlayer->SendMsg( &buyMsg, sizeof( buyMsg ) );
		
	}
	
	// RaMa - ShopItemInven
	CItemSlot* pInventory;
	
	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemBase->wIconIdx );
	if( !pItemKindInfo )	return;
	
	eITEMTABLE Table = eItemTable_Inventory;	
	if( pItemKindInfo->ItemKind &eSHOP_ITEM )
	{
		Table = eItemTable_ShopInven;
		pInventory	= (CShopInvenSlot*)pPlayer->GetSlot( eItemTable_ShopInven );		
	}
	else
	{
		pInventory	= (CInventorySlot*)pPlayer->GetSlot( eItemTable_Inventory );
	}	
	
	pInventory->InsertItemAbs( pPlayer, pItemBase->Position, pItemBase, SS_LOCKOMIT);
	
	char FromName[MAX_NAME_LENGTH+1] = {0,};
	MONEYTYPE FromMoney = 0;
	EXPTYPE FromExpPoint = 0;
	CPlayer* pFromPlayer = (CPlayer*)g_pUserTable->FindUser( FromChrID );
	if(pFromPlayer)
	{
		SafeStrCpy(FromName, pFromPlayer->GetObjectName(), MAX_NAME_LENGTH+1);
		FromMoney = pFromPlayer->GetMoney();
		FromExpPoint = pFromPlayer->GetPlayerExpPoint();
	}
	LogItemMoney(FromChrID, FromName, dwObjectId, pPlayer->GetObjectName(),
		eLog_StreetStallBuyDivide, FromMoney, pPlayer->GetMoney(), 0,
		pItemBase->wIconIdx, pItemBase->dwDBIdx, 0, pItemBase->Position, pItemBase->Durability, 
		FromExpPoint);
}

void cStreetStallManager::NetworkMsgParse( BYTE Protocol, void* pMsg )
{
	switch( Protocol )
	{
	case MP_STREETSTALL_OPEN_SYN:
		{
			MSG_STREETSTALL_TITLE* msg = (MSG_STREETSTALL_TITLE*)pMsg;
		// 1. »óÁ¡ µî·Ï
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) 
			{
				ASSERT(0);
				break;
			}

			/* State¿¡ ´ëÇÑ Check¸¦ ÇÑ´Ù. */
			//KES VIMU 031103 Ãß°¡ 
			//SW061019 ¼­¹ÙÀÌ¹ú¸ðµå °ü·Ã Ãß°¡
			if( pPlayer->IsVimuing() || pPlayer->GetExchangeContainer()->pRoom != NULL ||
				pPlayer->GetBattle()->GetBattleKind() == eBATTLE_KIND_GTOURNAMENT ||
				pPlayer->GetBattle()->GetBattleKind() == eBATTLE_KIND_SIEGEWAR ||
				//g_pServerSystem->CheckMapKindIs(eSurvival)	||
				g_pServerSystem->GetMap()->IsMapKind(eSurvivalMap) ||
				pPlayer->InTitan() )
			{
				MSGBASE CloseSyn;
				CloseSyn.Category = MP_STREETSTALL;
				CloseSyn.Protocol = MP_STREETSTALL_OPEN_NACK;
				pPlayer->SendMsg(&CloseSyn, sizeof(CloseSyn));
				return;
			}
			//
/*
#ifdef _HK_LOCAL_
			if( pPlayer->GetShopItemStats()->bStreetStall == 0 )
			{
				MSGBASE CloseSyn;
				CloseSyn.Category = MP_STREETSTALL;
				CloseSyn.Protocol = MP_STREETSTALL_OPEN_NACK;
				pPlayer->SendMsg(&CloseSyn, sizeof(CloseSyn));
				return;
			}
#endif
*/			
			// ±âÁ¸ »óÁ¡ÀÌ Á¸ÀçÇÏ¸é ¾ø¾Ø´Ù.
			cStreetStall* pStall = FindStreetStall( pPlayer );
			if( pStall )
			{
//				ASSERT(0);
				DeleteStreetStall( pPlayer );

				MSGBASE CloseSyn;
				CloseSyn.Category = MP_STREETSTALL;
				CloseSyn.Protocol = MP_STREETSTALL_OPEN_NACK;
				pPlayer->SendMsg(&CloseSyn, sizeof(CloseSyn));

				return;
			}
/*
			if(msg->StallKind == eSK_BUY)
			{
				MSGBASE CloseSyn;
				CloseSyn.Category = MP_STREETSTALL;
				CloseSyn.Protocol = MP_STREETSTALL_OPEN_NACK;
				pPlayer->SendMsg(&CloseSyn, sizeof(CloseSyn));
				
				return;
			}
*/
			pStall = CreateStreetStall( pPlayer, msg->StallKind, msg->Title );
/*		
			//////////////////////////////////////////////////////////////////////////
			// ±¸¸Å ³ëÁ¡ÀÏ °æ¿ì Ãß°¡ ÀÌ¿ë ÀÎº¥¼ö¸¦ °¡Á®¿Í¼­ ÇÒ´çÇØÁØ´Ù
			if(msg->StallKind == eSK_BUY)
			{
				pStall->SetDefaultUsable();

				SHOPITEMOPTION*	pShopItemOption = pPlayer->GetShopItemStats();
				pStall->SetExtraUsable( pShopItemOption->BuyStallInven );

				// ±¸¸Å ³ëÁ¡ÀÇ »ç¿ë ÀÎº¥¼ö°¡ ÃÖ´ë ÀÎº¥¼ö¸¦ ³ÑÀ¸¸é
				// ÃÖ´ë ÀÎº¥¼ö·Î ÇÒ´çÇÑ´Ù
				if(pStall->GetUsable() >  MAX_STREETSTALL_CELLNUM)
					pStall->SetMaxUsable();
			}
			//////////////////////////////////////////////////////////////////////////
*/			
		// 2. ¼º°ø Message¸¦ ³¯¸°´Ù.
			MSG_STREETSTALL_TITLE OpenSyn;
			OpenSyn = *msg;
			OpenSyn.StallKind = msg->StallKind;
			OpenSyn.Protocol = MP_STREETSTALL_OPEN_ACK;
		
			pPlayer->SendMsg( &OpenSyn, sizeof(MSG_STREETSTALL_TITLE) );

		// 3. Á¢¼Ó ÀÎ¿ø¿¡°Ô »óÅÂ¸¦ º¯°æÇÏµµ·Ï Áö½ÃÇÑ´Ù.
			StreetStallMode( pPlayer, msg->StallKind, msg->Title, TRUE );

			return;
		}
		break;
	case MP_STREETSTALL_CLOSE_SYN:
		{
			MSGBASE* msg = (MSGBASE*)pMsg;
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( pPlayer == NULL ) break;

			cStreetStall* pStall = FindStreetStall( pPlayer );
			if( pStall == NULL ) break;

			// 1. Á¢¼Ó ÀÎ¿ø¿¡°Ô »óÅÂ¸¦ º¯°æÇÏµµ·Ï Áö½ÃÇÑ´Ù.
			StreetStallMode( pPlayer, pStall->GetStallKind(), NULL, FALSE ); // Ani º¯°æ

			// 2. ¼Õ´Ôµé¿¡°Ô ¾Ë¸°´Ù. (¼Õ´ÔµéÀÇ »óÅÂ¸¦ º¯°æÇÏ¿©¾ß ÇÑ´Ù.)
			MSGBASE CloseSyn;
			CloseSyn.Category = MP_STREETSTALL;
			CloseSyn.Protocol = MP_STREETSTALL_CLOSE;
			CloseSyn.dwObjectID = msg->dwObjectID;

			pStall->SendMsgGuestAll( &CloseSyn, sizeof(MSGBASE), TRUE );

			// 3. »óÁ¡À» Á¦°Å ÇÑ´Ù.
			DeleteStreetStall( pPlayer );

			// 4. ¼º°ø Message¸¦ ³¯¸°´Ù.
			CloseSyn.Protocol = MP_STREETSTALL_CLOSE_ACK;

			//À§ÀÇ StreetStallMode¿¡¼­ ÀÌ¹Ì È£ÃâÇÑ´Ù.
			pPlayer->SendMsg( &CloseSyn, sizeof(MSGBASE) );
		}
		break;
	case MP_STREETSTALL_LOCKITEM_SYN:
		{
			MSG_STREETSTALL_ITEMSTATUS* msg = (MSG_STREETSTALL_ITEMSTATUS*)pMsg;

			CPlayer* pPlayer = NULL;
			cStreetStall* pStall = NULL;
			sCELLINFO* pInfo = NULL;

			MSGBASE Ftemp;
			MSG_STREETSTALL_ITEMSTATUS Stemp;

			// 1. »óÁ¡À» Ã£¾Æ¼­ ¾ÆÀÌÅÛÀ» Lock ÇÑ´Ù.
			pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer )
			{
				ASSERT(0);
				return;
			}

			if( msg->wAbsPosition >= MAX_STREETSTALL_CELLNUM ) goto ITEMLOCKFAIL;

			pStall = FindStreetStall( pPlayer );
			if( pStall == NULL ) goto ITEMLOCKFAIL;

			pInfo = pStall->GetCellInfo( msg->wAbsPosition );
			if( pInfo->sItemBase.dwDBIdx != msg->ItemInfo.dwDBIdx ) goto ITEMLOCKFAIL;

			pStall->SetMoney( msg->wAbsPosition, msg->dwMoney );
			pStall->SetVolume( msg->wAbsPosition, msg->wVolume );
			pStall->ChangeCellState( msg->wAbsPosition, TRUE );


			// magi82 ³ëÁ¡»ó °Ë»ö
			InsertStallData( msg->dwObjectID, pInfo->sItemBase.wIconIdx, eFind_Sell, msg->dwMoney );
            
			Stemp = *msg;
			Stemp.Protocol = MP_STREETSTALL_LOCKITEM_ACK;
			pPlayer->SendMsg( &Stemp, sizeof(MSG_STREETSTALL_ITEMSTATUS) );

			// ¼Õ´ÔÀÇ »óÅÂ¸¦ º¯°æÇÑ´Ù.
			Stemp.Protocol = MP_STREETSTALL_LOCKITEM;
			pStall->SendMsgGuestAll( &Stemp, sizeof(MSG_STREETSTALL_ITEMSTATUS) );

			return;

ITEMLOCKFAIL:
			Ftemp.Category = MP_STREETSTALL;
			Ftemp.Protocol = MP_STREETSTALL_LOCKITEM_NACK;
			Ftemp.dwObjectID = msg->dwObjectID;
			pPlayer->SendMsg( &Ftemp, sizeof(MSGBASE) );
		}
		break;
	case MP_STREETSTALL_UNLOCKITEM_SYN:
		{
			MSG_STREETSTALL_ITEMSTATUS* msg = (MSG_STREETSTALL_ITEMSTATUS*)pMsg;

			CPlayer* pPlayer = NULL;
			cStreetStall* pStall = NULL;
			sCELLINFO* pInfo = NULL;

			MSGBASE Ftemp;
			MSG_STREETSTALL_ITEMSTATUS Stemp;

			// 1. »óÁ¡À» Ã£¾Æ¼­ ¾ÆÀÌÅÛÀ» UnLock ÇÑ´Ù.
			pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) 
			{
				ASSERT(0);
				return;
			}

			if( msg->wAbsPosition >= MAX_STREETSTALL_CELLNUM ) goto ITEMUNLOCKFAIL;

			pStall = FindStreetStall( pPlayer );
			if( pStall == NULL )  goto ITEMUNLOCKFAIL;

			pInfo = pStall->GetCellInfo( msg->wAbsPosition );
			if( pInfo->sItemBase.dwDBIdx != msg->ItemInfo.dwDBIdx) goto ITEMUNLOCKFAIL;

			pStall->SetMoney( msg->wAbsPosition, 0 );
			pStall->SetVolume( msg->wAbsPosition, 0 );
			pStall->ChangeCellState( msg->wAbsPosition, FALSE );
				
			Stemp = *msg;
			Stemp.Protocol = MP_STREETSTALL_UNLOCKITEM_ACK;
			pPlayer->SendMsg( &Stemp, sizeof(MSG_STREETSTALL_ITEMSTATUS) );
				
			// ¼Õ´ÔÀÇ »óÅÂ¸¦ º¯°æÇÑ´Ù.
			Stemp.Protocol = MP_STREETSTALL_UNLOCKITEM;
			pStall->SendMsgGuestAll( &Stemp, sizeof(MSG_STREETSTALL_ITEMSTATUS) );

			return;

ITEMUNLOCKFAIL:
			Ftemp.Category = MP_STREETSTALL;
			Ftemp.Protocol = MP_STREETSTALL_UNLOCKITEM_NACK;
			Ftemp.dwObjectID = msg->dwObjectID;
			pPlayer->SendMsg( &Ftemp, sizeof(MSGBASE) );
		}
		break;

	case MP_STREETSTALL_FAKEREGISTITEM_SYN:
		{
			MSG_REGISTITEMEX* msg = (MSG_REGISTITEMEX*)pMsg;
			cStreetStall* pStall = NULL;
			CPlayer* pPlayer = NULL;
			CItemSlot* pSlot = NULL;
			ITEMBASE pBase;
			sCELLINFO* pInfo = NULL;
			DWORD erroflag = 0;			
			// RaMa
			eITEMTABLE Table = eItemTable_Inventory;
			ITEM_INFO* pItemKindInfo = NULL;
			
			MSG_DWORD2 RegistFail;
			MSG_LINKITEMEX RegistSyn;
			SEND_LINKITEM_TOTALINFO RegistGuest;

			// 1. »óÁ¡À» Ã£¾Æ¼­ ¾ÆÀÌÅÛÀ» Ã·°¡ÇÑ´Ù.
			pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer )
			{
				ASSERT(0);
				return;
			}
			
			if( pPlayer->GetGuestStall() ) goto ITEMREGISTFAILEX; // Guest·Î Âü¿©ÇÑ °æ¿ì¿¡ ´ëÇÑ ¿¡·¯ Ã³¸®
			
			pStall = FindStreetStall( pPlayer );
			if( pStall == NULL ) goto ITEMREGISTFAILEX;
			if( pStall->IsFull() ) goto ITEMREGISTFAILEX; // ³ëÁ¡ÀÌ ²ËÂù°æ¿ì..

			if(pStall->GetStallKind() == eSK_BUY)	goto ITEMREGISTFAILEX;

			
			
			// RaMa - ShopItemInven
			pItemKindInfo = ITEMMGR->GetItemInfo( msg->ItemInfo.wIconIdx );
			if( !pItemKindInfo )	goto ITEMREGISTFAILEX;
			
			// magi82 - UniqueItem(070628) ³ëÁ¡»ó¿¡ À¯´ÏÅ©¾ÆÀÌÅÛ¿Ã¸±¶§ Ã¼Å©
			if(pItemKindInfo->ItemKind == eEQUIP_ITEM_UNIQUE && GAMERESRCMNGR->GetUniqueItemOptionList(msg->ItemInfo.wIconIdx)->ExchangeFlag == 0)
			{
				goto ITEMREGISTFAILEX;
			}

			// magi82(17) - Titan(07.11.01) °è¾àµÈ Å¸ÀÌÅºÀº ³ëÁ¡»ó¿¡¼­ ÆÇ¸Å°¡ ¾ÈµÇ°Ô ¼öÁ¤
			if(pItemKindInfo->ItemKind == eTITAN_ITEM_PAPER)
			{
				pSlot	= (CInventorySlot*)pPlayer->GetSlot( eItemTable_Inventory );
				ITEMBASE* pIBase = (ITEMBASE*)pSlot->GetItemInfoAbs( msg->ItemInfo.Position );
				if( pIBase )
				{
					if( pPlayer->GetTitanManager()->GetRegistTitanCallItemDBIdx() == pIBase->dwDBIdx )
						goto ITEMREGISTFAILEX;
				}
			}

			if( pItemKindInfo->ItemKind & eSHOP_ITEM )
			{
				pSlot	= (CShopInvenSlot*)pPlayer->GetSlot( eItemTable_ShopInven );
				Table = eItemTable_ShopInven;
				
				ITEM_INFO* pInfo = ITEMMGR->GetItemInfo( msg->ItemInfo.wIconIdx );
				if( pInfo && pInfo->ItemType == 11 )
				{
					ITEMBASE* pIBase = (ITEMBASE*)pSlot->GetItemInfoAbs( msg->ItemInfo.Position );
					if( !pIBase || !(pIBase->ItemParam & ITEM_PARAM_SEAL) )
						goto ITEMREGISTFAILEX;
				}

				// ±³È¯ºÒ°¡ ¾ÆÀÌÅÛÀº °Å·¡ ¾ÈµÇµµ·Ï
				if( pItemKindInfo->ItemKind == eSHOP_ITEM_EQUIP || pItemKindInfo->ItemKind == eSHOP_ITEM_PET_EQUIP )
				{
					if( pItemKindInfo->BuyPrice )
						goto ITEMREGISTFAILEX;
				}
				else if( pItemKindInfo->MeleeAttackMax )
					goto ITEMREGISTFAILEX;
			}
			else
				pSlot	= (CInventorySlot*)pPlayer->GetSlot( eItemTable_Inventory );
			//
			
			if( !pSlot ) goto ITEMREGISTFAILEX;
			if( Table==eItemTable_Inventory && pSlot->IsLock((POSTYPE)msg->ItemInfo.Position) ) goto ITEMREGISTFAILEX;
			
			if( !CHKRT->ItemOf( pPlayer, msg->ItemInfo.Position, msg->ItemInfo.wIconIdx,
				msg->ItemInfo.Durability, msg->ItemInfo.QuickPosition ) )
				goto ITEMREGISTFAILEX;
			
			//5°³ÀÌ»ó °ãÄ£ ¹ö±× ¾ÆÀÌÅÛÀº ¿Ã¸± ¼ö ¾ø´Ù
			if( ITEMMGR->IsDupItem(msg->ItemInfo.wIconIdx) && msg->ItemInfo.Durability > MAX_YOUNGYAKITEM_DUPNUM )
			{
				goto ITEMREGISTFAILEX;
			}
			
			if( GetItemKind( msg->ItemInfo.wIconIdx ) == eYOUNGYAK_ITEM )
			{
				if( pSlot->CheckQPosForItemIdx( msg->ItemInfo.wIconIdx ) == FALSE )
					goto ITEMREGISTFAILEX;
			}
			else
			{
				if( pSlot->GetItemInfoAbs( msg->ItemInfo.Position ) == NULL )
					goto ITEMREGISTFAILEX;
					
				if( pSlot->GetItemInfoAbs( msg->ItemInfo.Position )->QuickPosition != 0 )
					goto ITEMREGISTFAILEX;
			}
			
			pBase =  *pSlot->GetItemInfoAbs((POSTYPE)msg->ItemInfo.Position);
			if( !pStall->CheckItemDBIdx(pBase.dwDBIdx) ) 
			{
				erroflag = 1;
				goto ITEMREGISTFAILEX; // ÀÌ¹Ì µî·ÏµÇ¾î ÀÖ´Â ¾ÆÀÌÅÛÀÎÁö...
			}
			
			//			if( !pStall->FillCell( &pBase, msg->dwMoney, TRUE ) ) goto ITEMREGISTFAILEX;
			if( !pStall->FillCell( &pBase, msg->dwMoney, FALSE ) ) goto ITEMREGISTFAILEX;

			//SW051129 Pet
			//Æê ¼ÒÈ¯ ¾ÆÀÌÅÛÀÏ °æ¿ì °Å·¡°¡´É Ä£¹Ðµµ °Ë»ç
			ITEM_INFO* pItemInfo = ITEMMGR->GetItemInfo( msg->ItemInfo.wIconIdx );
			if( pItemInfo->ItemKind == eQUEST_ITEM_PET || pItemInfo->ItemKind == eSHOP_ITEM_PET )
			{
				if( FALSE == pPlayer->GetPetManager()->CheckPetDefaultFriendship(msg->ItemInfo.dwDBIdx) 
					|| TRUE == pPlayer->GetPetManager()->IsCurPetSummonItem(msg->ItemInfo.dwDBIdx) )
				{
					ASSERT(0);	//Æê ±âº» Ä£¹Ðµµ ¹Ì¸¸ÀÎµ¥ °Å·¡¸¦ ÇÏ¿´´Ù. ClientCheck
					goto ITEMREGISTFAILEX;
				}
			}

			//!!!ÀÓ½Ã ¹æ¾î ÄÚµå..·Î±× È®ÀÎ ÇÒ°Í
			if( eTITAN_ITEM_PAPER == pItemInfo->ItemKind )
			{
				TITAN_TOTALINFO* pCheckInfo = pPlayer->GetTitanManager()->GetTitanTotalInfo(msg->ItemInfo.dwDBIdx);

				if( NULL == pCheckInfo )
				{
					char buf[256] = {0,};
					sprintf(buf, "ownerID: %d, TitanPaperDBIdx: %d", pPlayer->GetID(), msg->ItemInfo.dwDBIdx);
					ASSERTMSG(0, buf);
					goto ITEMREGISTFAILEX;
				}
			}
			
			RegistSyn.Category = MP_STREETSTALL;
			RegistSyn.Protocol = MP_STREETSTALL_FAKEREGISTITEM_ACK;
			RegistSyn.dwObjectID = msg->dwObjectID;
			RegistSyn.ItemInfo = pBase;
			RegistSyn.dwMoney = msg->dwMoney;
			
			pPlayer->SendMsg( &RegistSyn, sizeof(MSG_LINKITEMEX) );
			
			// ¼Õ´Ô¿¡°Ô »óÇ°À» µî·ÏÇØÁØ´Ù.

			RegistGuest.Category = MP_STREETSTALL;
			RegistGuest.Protocol = MP_STREETSTALL_FAKEREGISTITEM;
			RegistGuest.dwObjectID = msg->dwObjectID;
			RegistGuest.ItemInfo = pBase;
			RegistGuest.dwMoney = msg->dwMoney;

			/*
			RegistGuest.PetInfoCount = 0;
			RegistGuest.count = 0;
			RegistGuest.RareCount = 0;

			if( ITEMMGR->IsOptionItem(pBase.wIconIdx, pBase.Durability) )
			{
				RegistGuest.count = 1;
				RegistGuest.sOptionInfo = *(pPlayer->GetItemOption(pBase.Durability));
			}
			//SW050920 Rare
			if( ITEMMGR->IsRareOptionItem(pBase.wIconIdx, pBase.RareIdx) )
			{
				RegistGuest.RareCount = 1;
				RegistGuest.sRareOptionInfo = *(pPlayer->GetItemRareOption(pBase.RareIdx));
			}
			if( ITEMMGR->IsPetSummonItem(pBase.wIconIdx) )
			{
				 RegistGuest.PetInfoCount = 1;
				 RegistGuest.sPetTotalInfo = *(pPlayer->GetPetManager()->GetPetTotalInfo(pBase.dwDBIdx));
			}*/
//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸®
			ITEMMGR->SetItemOptionsInfoMsg(pPlayer, &msg->ItemInfo, (MSG_LINKITEMOPTIONS*)&RegistGuest);

			pStall->SendMsgGuestAll( &RegistGuest, RegistGuest.GetSize() );
			
			return;
			
ITEMREGISTFAILEX:
			RegistFail.Category = MP_STREETSTALL;
			RegistFail.Protocol = MP_STREETSTALL_FAKEREGISTITEM_NACK;
			RegistFail.dwObjectID = msg->dwObjectID;
			RegistFail.dwData1 = msg->ItemInfo.Position;
			RegistFail.dwData2 = erroflag;
			
			pPlayer->SendMsg( &RegistFail, sizeof(MSG_DWORD2) );
			
			return;
		}
		break;
	case MP_STREETSTALL_FAKEREGISTBUYITEM_SYN:
		{
			MSG_REGISTBUYITEMEX* msg = (MSG_REGISTBUYITEMEX*)pMsg;
			cStreetStall* pStall = NULL;
			CPlayer* pPlayer = NULL;
			CItemSlot* pSlot = NULL;
			ITEMBASE pBase;
			sCELLINFO* pInfo = NULL;
			DWORD erroflag = 0;			
			// RaMa
			eITEMTABLE Table = eItemTable_Inventory;
			ITEM_INFO* pItemKindInfo = NULL;
			DWORD TotalMoney = 0;
			
			MSG_DWORD2 RegistFail;
			MSG_LINKBUYITEMEX RegistSyn;
			SEND_LINKBUYITEM_TOTALINFO RegistGuest;
			
			// 1. »óÁ¡À» Ã£¾Æ¼­ ¾ÆÀÌÅÛÀ» Ã·°¡ÇÑ´Ù.
			pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer )
			{
				ASSERT(0);
				return;
			}
			
			if( pPlayer->GetGuestStall() ) goto BUYITEMREGISTFAILEX; // Guest·Î Âü¿©ÇÑ °æ¿ì¿¡ ´ëÇÑ ¿¡·¯ Ã³¸®
			
			pStall = FindStreetStall( pPlayer );
			if( pStall == NULL ) goto BUYITEMREGISTFAILEX;
			if( pStall->IsFull() ) goto BUYITEMREGISTFAILEX; // ³ëÁ¡ÀÌ ²ËÂù°æ¿ì..
			
			if(pStall->GetStallKind() == eSK_SELL) goto BUYITEMREGISTFAILEX;

			//////////////////////////////////////////////////////////////////////////
			//µî·ÏÇÏ°íÀÚ ÇÏ´Â ±¸ÀÔ ³ëÁ¡ ÀÎº¥ÀÌ »ç¿ë ºÒ°¡´ÉÇÑ °÷ÀÏ¶§
//			if(msg->wAbsPosition >= pStall->GetUsable()) goto BUYITEMREGISTFAILEX;
			//////////////////////////////////////////////////////////////////////////
			
			//±¸ÀÔ°¡°ÝÀÌ ¼ÒÁö±ÝÀ» ÃÊ°úÇÒ¶§

			pInfo = pStall->GetCellInfo(msg->wAbsPosition);

			if(!pInfo) goto BUYITEMREGISTFAILEX;

			TotalMoney = pStall->GetTotalMoney();

			if(pInfo->bFill)	// ¸¸¾à ¾ÆÀÌÅÛÀÌ µî·Ï µÇ¾îÀÖ´Ù¸é ÇöÀç µî·ÏµÈ °¡°ÝÀº Á¦¿Ü
				TotalMoney -= (pInfo->dwMoney * pInfo->wVolume);

			if(pPlayer->GetMoney() < TotalMoney + (msg->dwMoney * msg->wVolume)) 
			{
				erroflag = 1;
				goto BUYITEMREGISTFAILEX;
			}
			
			//////////////////////////////////////////////////////////////////////////
			// ±¸¸Åµî·ÏÇÑ ¾ÆÀÌÅÛ¿¡ ÇØ´çÇÏ´Â ÀÎº¥¿¡ ¿©À¯°¡ ÀÖ´ÂÁö ÆÇ´Ü
			WORD EmptyCellPos;

			pItemKindInfo = ITEMMGR->GetItemInfo( msg->ItemInfo.wIconIdx );
			
			if( !pItemKindInfo )	goto BUYITEMREGISTFAILEX;
			
			if( pItemKindInfo->ItemKind & eSHOP_ITEM )
				pSlot	= (CShopInvenSlot*)pPlayer->GetSlot( eItemTable_ShopInven );
			else
				pSlot = (CInventorySlot*)pPlayer->GetSlot( eItemTable_Inventory );
			
			if( pSlot->GetEmptyCell(&EmptyCellPos) == 0 ) 
			{
				erroflag = 2;
				goto BUYITEMREGISTFAILEX;
			}
			//////////////////////////////////////////////////////////////////////////

			
			pBase = msg->ItemInfo;
			
			if( !pStall->FillCell( &pBase, msg->dwMoney, FALSE, msg->wVolume, msg->wAbsPosition ) )  goto BUYITEMREGISTFAILEX;

			// magi82 ³ëÁ¡»ó °Ë»ö
			InsertStallData( msg->dwObjectID, pBase.wIconIdx, eFind_Buy, msg->dwMoney );

			RegistSyn.Category = MP_STREETSTALL;
			RegistSyn.Protocol = MP_STREETSTALL_FAKEREGISTBUYITEM_ACK;
			RegistSyn.dwObjectID = msg->dwObjectID;
			RegistSyn.ItemInfo = pBase;
			RegistSyn.dwMoney = msg->dwMoney;
			RegistSyn.wVolume = msg->wVolume;
			RegistSyn.wAbsPosition = msg->wAbsPosition;
			
			pPlayer->SendMsg( &RegistSyn, sizeof(MSG_LINKBUYITEMEX) );
			
			// ¼Õ´Ô¿¡°Ô »óÇ°À» µî·ÏÇØÁØ´Ù.
			
			RegistGuest.Category = MP_STREETSTALL;
			RegistGuest.Protocol = MP_STREETSTALL_FAKEREGISTBUYITEM;
			RegistGuest.dwObjectID = msg->dwObjectID;
			RegistGuest.ItemInfo = pBase;
			RegistGuest.dwMoney = msg->dwMoney;
			//RegistGuest.count = 0;;
			//RegistGuest.RareCount = 0;
			RegistGuest.wVolume = msg->wVolume;
			RegistGuest.wAbsPosition = msg->wAbsPosition;
			
			/*
			if( ITEMMGR->IsOptionItem(pBase.wIconIdx, pBase.Durability) )
			{
				RegistGuest.count = 1;
				RegistGuest.sOptionInfo = *(pPlayer->GetItemOption(pBase.Durability));
			}
			//SW050920 Rare
			if( ITEMMGR->IsRareOptionItem(pBase.wIconIdx, pBase.RareIdx) )
			{
				RegistGuest.RareCount = 1;
				RegistGuest.sRareOptionInfo = *(pPlayer->GetItemRareOption(pBase.RareIdx));
			}*/
			//SW070308 ¾ÆÀÌÅÛºÎ°¡¿É¼Çµé Á¤¸®
			ITEMMGR->SetItemOptionsInfoMsg(pPlayer, &RegistGuest.ItemInfo, (MSG_LINKITEMOPTIONS*)&RegistGuest);
			
			pStall->SendMsgGuestAll( &RegistGuest, sizeof(SEND_LINKBUYITEM_TOTALINFO) );

			return;
BUYITEMREGISTFAILEX:
			RegistFail.Category = MP_STREETSTALL;
			RegistFail.Protocol = MP_STREETSTALL_FAKEREGISTBUYITEM_NACK;
			RegistFail.dwObjectID = msg->dwObjectID;
			RegistFail.dwData1 = msg->ItemInfo.Position;
			RegistFail.dwData2 = erroflag;
			
			pPlayer->SendMsg( &RegistFail, sizeof(MSG_DWORD2) );
			
			return;
			
		}
		break;
	case MP_STREETSTALL_DELETEITEM_SYN:
		{
			MSG_LINKITEM* msg = (MSG_LINKITEM*)pMsg;

			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;

			cStreetStall* pStall = FindStreetStall( pPlayer );
			if( pStall == NULL ) break;

			// RaMa - ShopItemInven
			ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( msg->ItemInfo.wIconIdx );
			if( !pItemKindInfo )	return;

			eITEMTABLE Table = eItemTable_Inventory;	
			if( pItemKindInfo->ItemKind &eSHOP_ITEM )
				Table = eItemTable_ShopInven;			
			//

			// magi82 ³ëÁ¡»ó °Ë»ö -> ÇØ´ç ¾ÆÀÌÅÛÀ» Áö¿ì¸é¼­ ³ëÁ¡»ó °Ë»ö Å×ÀÌºí¿¡¼­µµ Áö¿ì°Ô »óÅÂ°ªÀ» ¼¼ÆÃÇØ¾ßÇÑ´Ù.
			StreetStallFindState eFindState;

			if(pStall->GetStallKind() == eSK_SELL)
			{
				pStall->EmptyCell( &msg->ItemInfo, Table );
				eFindState = eFind_Sell;
			}
			else if(pStall->GetStallKind() == eSK_BUY)
			{
				pStall->EmptyCell( msg->wAbsPosition );
				eFindState = eFind_Buy;
			}

			// magi82 ³ëÁ¡»ó °Ë»ö
            DeleteStallData( msg->dwObjectID, msg->ItemInfo.wIconIdx, eFindState );            

			// ¸Þ¼¼Áö º¸³½´Ù.
			MSG_LINKITEM DelSyn;
			DelSyn.Category = MP_STREETSTALL;
			DelSyn.Protocol = MP_STREETSTALL_DELETEITEM_ACK;
			DelSyn.dwObjectID = msg->dwObjectID;
			DelSyn.ItemInfo = msg->ItemInfo;
			DelSyn.wAbsPosition = msg->wAbsPosition;
			pPlayer->SendMsg( &DelSyn, sizeof(MSG_LINKITEM) );

			// ¼Õ´Ô¿¡°Ô¼­ »óÇ°À» »èÁ¦ ÇÑ´Ù.
			DelSyn.Protocol = MP_STREETSTALL_DELETEITEM;
			pStall->SendMsgGuestAll( &DelSyn, sizeof(MSG_LINKITEM) );
		}
		break;
	case MP_STREETSTALL_BUYITEM_SYN:
		{
			STREETSTALL_BUYINFO* msg = (STREETSTALL_BUYINFO*)pMsg;
			CPlayer* pOwner = (CPlayer *)g_pUserTable->FindUser(msg->StallOwnerID);
			if(pOwner == NULL) return;

			CPlayer* pGuest = (CPlayer *)g_pUserTable->FindUser(msg->dwObjectID);
			if(pGuest == NULL) return;

			if( FindStreetStall(pGuest) != NULL )
			{
				goto BUYITEMFAILEX;
				//SendNackMsg(pGuest, MP_STREETSTALL_BUYITEM_NACK);
//				return;
			}

			cStreetStall* pStall = FindStreetStall( pOwner );
			if( pStall == NULL ) return;
			if( pGuest->GetGuestStall() == NULL ) 
			{
				char buf[128];
				sprintf(buf, "³ëÁ¡ÀÌ ¾ø´Âµ¥ ¾ÆÀÌÅÛÀ» »ç·Á°í ÇÑ´Ù. %d", pGuest->GetID());
				ASSERTMSG(0, buf);
				
				goto BUYITEMFAILEX;
				//SendNackMsg(pGuest, MP_STREETSTALL_BUYITEM_NACK);
//				return;
			}

			if(pGuest->GetGuestStall()->GetOwner()->GetID() != msg->StallOwnerID)
			{
				char buf[128];
				sprintf(buf, "µî·ÏµÈ ³ëÁ¡°ú´Â ´Ù¸¥ ³ëÁ¡¿¡¼­¾ÆÀÌÅÛÀ» »ç·Á°í ÇÑ´Ù: %d", pGuest->GetID());
				ASSERTMSG(0, buf);
				
				goto BUYITEMFAILEX;
//				SendNackMsg(pGuest, MP_STREETSTALL_BUYITEM_NACK);
//				return;
			}
			
			if( pStall->CheckItemDBIdx(msg->ItemInfo.dwDBIdx) ) // µî·Ï¾ÆÀÌÅÛÀÎÁö Ã¼Å©ÇÑ´Ù.
			{
				MSG_WORD msgNack;
				msgNack.Category	= MP_STREETSTALL;
				msgNack.Protocol	= MP_STREETSTALL_BUYITEM_NACK;
				msgNack.dwObjectID	= msg->dwObjectID;
				msgNack.wData		= NOT_EXIST;
				pGuest->SendMsg( &msgNack, sizeof(msgNack) );

				return;
			}

			if( ITEMMGR->IsDupItem( msg->ItemInfo.wIconIdx ) )
			{
				BuyDupItem( pOwner, pStall, pGuest, msg );
			}
			else
			{
				BuyItem( pOwner, pStall, pGuest, msg );
			}

			return;

BUYITEMFAILEX:
		MSG_WORD msgNack;
		msgNack.Category	= MP_STREETSTALL;
		msgNack.Protocol	= MP_STREETSTALL_BUYITEM_NACK;
		msgNack.dwObjectID	= msg->dwObjectID;
		msgNack.wData		= NOT_EXIST;
		pGuest->SendMsg( &msgNack, sizeof(msgNack) );
		return;

		}
		break;

	case MP_STREETSTALL_SELLITEM_SYN:
		{
			STREETSTALL_BUYINFO* msg = (STREETSTALL_BUYINFO*)pMsg;
			CPlayer* pOwner = NULL;
			CPlayer* pGuest = NULL;
			cStreetStall* pStall = NULL;

			pOwner = (CPlayer *)g_pUserTable->FindUser(msg->StallOwnerID);
			pGuest = (CPlayer *)g_pUserTable->FindUser(msg->dwObjectID);
			
			if( !pOwner || !pGuest ) goto SELLITEMFAILEX;

			//copy: check!
			if( FindStreetStall( pGuest ) != NULL ) 
				goto SELLITEMFAILEX;

			pStall = FindStreetStall( pOwner );		
			
			if( !pStall ) goto SELLITEMFAILEX;


			
			if( !pGuest->GetGuestStall() ) 	goto SELLITEMFAILEX;

			if(pGuest->GetGuestStall()->GetOwner()->GetID() != msg->StallOwnerID)
				goto SELLITEMFAILEX;
			
			if( !(pStall->GetCellInfo(msg->StallPos)->bFill)			// ³ëÁ¡¿¡ µî·ÏÀÌ ¾ÈµÈ ¾ÆÀÌÅÛ
				|| ( (pStall->GetCellInfo(msg->StallPos)->sItemBase.wIconIdx) != msg->ItemInfo.wIconIdx ) 
					// ¾ÆÀÌÅÛ ÀÎµ¦½º ºÒÀÏÄ¡
				|| (pStall->GetCellInfo(msg->StallPos)->wVolume < 1)	// ³ëÁ¡¿¡ µî·ÏµÈ ¼ö·®ÀÌ 0°³ ÀÌÇÏ
				|| (pStall->GetCellInfo(msg->StallPos)->bLock) )		// Àá°ÜÀÖ´Â ¾ÆÀÌÅÛ
				goto SELLITEMFAILEX;

			if( ITEMMGR->IsDupItem( msg->ItemInfo.wIconIdx ) )
				SellDupItem( pOwner, pStall, pGuest, msg );
			else
				SellItem( pOwner, pStall, pGuest, msg );

			return;

SELLITEMFAILEX:
			MSG_WORD2 msgNack;
			msgNack.Category	= MP_STREETSTALL;
			msgNack.Protocol	= MP_STREETSTALL_SELLITEM_NACK;
			msgNack.dwObjectID	= msg->dwObjectID;
			msgNack.wData1		= NOT_EXIST;
			msgNack.wData2		= msg->ItemInfo.Position;
			pGuest->SendMsg( &msgNack, sizeof(MSG_WORD2) );
			
			return;
		}
		break;

	case MP_STREETSTALL_GUESTIN_SYN:
		{
			MSG_DWORD* msg = (MSG_DWORD*)pMsg;
			BOOL bVal = TRUE;
			CPlayer* pOwner = (CPlayer*)g_pUserTable->FindUser( msg->dwData );

			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;
			
			/* State¿¡ ´ëÇÑ Check¸¦ ÇÑ´Ù. */
			//KES VIMU 031103 Ãß°¡
			if( pPlayer->IsVimuing() ) bVal = FALSE;	//ºñ¹«Áß
			if( pPlayer->GetExchangeContainer()->pRoom != NULL ) bVal = FALSE;	//±³È¯Áß
			if( (pPlayer->GetState() == eObjectState_StreetStall_Guest) || (pPlayer->GetState() == eObjectState_StreetStall_Owner))
			{
				char buf[128];
				sprintf(buf, "¼­¹ö¿¡¼­´Â ÀÌ¹Ì ³ëÁ¡ »óÅÂ: %d", pPlayer->GetID());
				ASSERTMSG(0, buf);
				SendNackMsg(pPlayer, MP_STREETSTALL_GUESTIN_NACK);
				return;
			}
				
			cStreetStall* pStall = NULL;

			if( !pOwner )
			{
				bVal = FALSE;
			}
			else if( bVal )
			{
				pStall = FindStreetStall( pOwner );
				if( !pStall ) 
				{
					bVal = FALSE;
				}
				else
				{
					ASSERT( pPlayer->GetGuestStall() == NULL );	// nullÀÌ¾î¾ßÇÑ´Ù.

					if( pPlayer->GetGuestStall() )
					{
						pPlayer->GetGuestStall()->DeleteGuest( pPlayer );
					}
					

					pStall->AddGuest( pPlayer );
				}
			}

			if( bVal )
			{
				STREETSTALL_INFO sInfo;
				memset(&sInfo, 0, sizeof(STREETSTALL_INFO));
				sInfo.count = 0;
				sInfo.RareCount = 0;
				pStall->GetStreetStallInfo( sInfo );
				sInfo.Category = MP_STREETSTALL;
				sInfo.Protocol = MP_STREETSTALL_GUESTIN_ACK;
				sInfo.StallKind = pStall->GetStallKind();
				sInfo.dwObjectID = msg->dwObjectID;
				sInfo.StallOwnerID = msg->dwData;

				OBJECTSTATEMGR_OBJ->StartObjectState(pPlayer, eObjectState_StreetStall_Guest, 0);

				pPlayer->SendMsg( &sInfo, sInfo.GetSize() );
			}
			else
			{
				SendNackMsg(pPlayer, MP_STREETSTALL_GUESTIN_NACK);
			}
		}
		break;
	case MP_STREETSTALL_GUESTOUT_SYN:
		{
			MSG_DWORD* msg = (MSG_DWORD*)pMsg;
			CPlayer* pOwner = (CPlayer*)g_pUserTable->FindUser( msg->dwData );
			if( !pOwner ) break;

			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;
			cStreetStall * pPlayerStall = pPlayer->GetGuestStall();
			if(!pPlayerStall)
			{
				char buf[128];
				sprintf(buf, "ÇÃ·¹ÀÌ¾î¿¡ gueststallÀÌ ¾ø´Âµ¥ ³ª°¡±â ¸Þ½ÃÁö ¿È: %d", pPlayer->GetID());
				ASSERTMSG(0, buf);
				SendNackMsg(pPlayer, MP_STREETSTALL_GUESTOUT_NACK);
				if(pPlayer->GetState() == eObjectState_StreetStall_Guest)
				{				
					char buf[128];
					sprintf(buf, "ÇÃ·¹ÀÌ¾î¿¡ gueststallÀÌ ¾ø´Âµ¥ »óÅÂ´Â ³ëÁ¡ »óÅÂ: %d", pPlayer->GetID());
					ASSERTMSG(0, buf);
				}
				return;
			}
			if(pPlayerStall->GetOwner()->GetID() != pOwner->GetID())
			{
				char buf[128];
				sprintf(buf, "¼­¹ö¿¡ ÀÖ´Â ³ëÁ¡°ú´Â ´Ù¸¥ ³ëÁ¡¿¡¼­ ³ª°£´Ù°í ¸Þ½ÃÁö ¿È: %d", pPlayer->GetID());
				ASSERTMSG(0, buf);
				return;
			}
			if( pPlayer->GetState() != eObjectState_StreetStall_Guest)
			{
				char buf[128];
				sprintf(buf, "¼­¹ö¿¡¼­ ¼Õ´Ô»óÅÂ°¡ ¾Æ´Ñµ¥ ³ª°¡±â ¸Þ½ÃÁö ¿È: %d", pPlayer->GetID());
				ASSERTMSG(0, buf);
				SendNackMsg(pPlayer, MP_STREETSTALL_GUESTOUT_NACK);
				return;
			}

			OBJECTSTATEMGR_OBJ->EndObjectState(pPlayer, eObjectState_StreetStall_Guest);
			cStreetStall* pStall = FindStreetStall( pOwner );
			if( pStall )
				pStall->DeleteGuest( pPlayer );

			MSGBASE OutSyn;
			OutSyn.Category = MP_STREETSTALL;
			OutSyn.Protocol = MP_STREETSTALL_GUESTOUT_ACK;
			OutSyn.dwObjectID = msg->dwObjectID;

			pPlayer->SendMsg( &OutSyn, sizeof(MSGBASE) );
		}
		break;
	case MP_STREETSTALL_EDITTITLE_SYN:
		{
			MSG_STREETSTALL_TITLE* msg = (MSG_STREETSTALL_TITLE*)pMsg;

			// 1. »óÁ¡À» Ã£¾Æ¼­ Å¸ÀÌÆ²À» ¼öÁ¤ÇÑ´Ù.
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;

			cStreetStall* pStall = FindStreetStall( pPlayer );

			if( pStall == NULL )
			{
				MSGBASE temp;
				temp.Category = MP_STREETSTALL;
				temp.dwObjectID = msg->dwObjectID;
				temp.Protocol = MP_STREETSTALL_EDITTITLE_NACK;

				pPlayer->SendMsg( &temp, sizeof(MSGBASE) );
			}
			else
			{
				pPlayer->SetStreetStallTitle( msg->Title );

				MSG_STREETSTALL_TITLE temp;
				temp.Category = MP_STREETSTALL;
				temp.dwObjectID = msg->dwObjectID;
				temp.StallKind = msg->StallKind;
				SafeStrCpy( temp.Title, msg->Title, MAX_STREETSTALL_TITLELEN+1 );
				temp.Protocol = MP_STREETSTALL_EDITTITLE_ACK;
				pPlayer->SendMsg( &temp, sizeof(MSG_STREETSTALL_TITLE) );

				// ¼Õ´Ô¿¡°Ô Å¸ÀÌÆ²À» ¾Ë¸°´Ù.
				temp.Protocol = MP_STREETSTALL_EDITTITLE;
				PACKEDDATA_OBJ->QuickSendExceptObjectSelf(pPlayer,&temp,sizeof(MSG_STREETSTALL_TITLE));
			}
		}
		break;
	case MP_STREETSTALL_UPDATE_SYN:
		{
			MSG_WORD* msg = (MSG_WORD*)pMsg;
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;
			
			cStreetStall* pStall = FindStreetStall( pPlayer );
			if( !pStall ) break;
			
			
			sCELLINFO* pCellInfo = pStall->GetCellInfo( msg->wData );
			
			if(( pCellInfo ) && ( pCellInfo->bFill ) && ( !pCellInfo->bLock ))
			{
				pCellInfo->bLock = TRUE;

				MSG_WORD success;

				success.Category = MP_STREETSTALL;
				success.Protocol = MP_STREETSTALL_UPDATE_ACK;
				success.dwObjectID = pPlayer->GetID();
				success.wData = msg->wData;
								
				pPlayer->SendMsg( &success, sizeof(MSG_WORD) );

				success.Protocol = MP_STREETSTALL_UPDATE;

				pStall->SendMsgGuestAll( &success, sizeof(MSG_WORD) );
			}
			else
			{
				MSG_WORD fail;

				fail.Category = MP_STREETSTALL;
				fail.Protocol = MP_STREETSTALL_UPDATE_NACK;
				fail.dwObjectID = pPlayer->GetID();
				fail.wData = msg->wData;

				pPlayer->SendMsg( &fail, sizeof(MSG_WORD) );
			}
		}
		break;
	case MP_STREETSTALL_UPDATEEND_SYN:
		{
			MSGBASE* msg = (MSGBASE*)pMsg;
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( msg->dwObjectID );
			if( !pPlayer ) break;
			
			cStreetStall* pStall = FindStreetStall( pPlayer );
			if( !pStall ) break;
			
			for(int i = 0; i < SLOT_STREETBUYSTALL_NUM; i++)
			{
				sCELLINFO* pCellInfo = pStall->GetCellInfo(i);
				
				if(pCellInfo)
					pCellInfo->bLock = FALSE;
			}
			
			MSGBASE success;

			success.Category = MP_STREETSTALL;
			success.dwObjectID = pPlayer->GetID();
			
			success.Protocol = MP_STREETSTALL_UPDATEEND;

			pStall->SendMsgGuestAll( &success, sizeof(MSGBASE) );

			success.Protocol = MP_STREETSTALL_UPDATEEND_ACK;

			pPlayer->SendMsg( &success, sizeof(MSGBASE) );
		}
		break;
		// magi82 ³ëÁ¡»ó °Ë»ö
	case MP_STREETSTALL_FINDITEM_SYN:
		{
			MSG_DWORD2* pmsg = (MSG_DWORD2*)pMsg;
			
			// °Ë»öÀ» ½ÃµµÇÏ´Â À¯Àú°¡ ÀÖ´ÂÁö Ã¼Å©
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( pmsg->dwObjectID );
			if( !pPlayer )
				break;

            if( FALSE == CheckDelayTime(STALL_SEARCH_DELAY_TIME, eDelay_StallSearch) )
			{
                MSG_DWORD msg;
				SetProtocol( &msg, MP_STREETSTALL, MP_STREETSTALL_FINDITEM_NACK );
				msg.dwObjectID = pmsg->dwObjectID;
				msg.dwData = 1;

				pPlayer->SendMsg( &msg, sizeof(MSG_DWORD) );
				return;
			}

			SEND_STREETSTALL_INFO msg;
			memset( &msg, 0, sizeof(SEND_STREETSTALL_INFO) );
			SetProtocol( &msg, MP_STREETSTALL, MP_STREETSTALL_FINDITEM_ACK );
			msg.dwObjectID = pPlayer->GetID();

			int nCount = 0;
			// ¾ÆÀÌÅÛ ÀÎµ¦½º°¡ ¾øÀ¸¸é ÀüÃ¼ °Ë»öÀÌ´Ù.
			if( 0 == pmsg->dwData1 )
			{
				// ÀüÃ¼ °Ë»öÇÒ¶§´Â ¾ÆÀÌÅÛ Ã¼Å©¸¦ ÇÏÁö ¾ÊÀ¸¹Ç·Î ±»ÀÌ ³ëÁ¡»ó ¾ÆÀÌÅÛ Å×ÀÌºíÀ» ÂüÁ¶ÇÒ ÇÊ¿ä¾øÀÌ
				// ±âÁ¸¿¡ ÀÖ´Â ÇØ´ç ¸ÊÀÇ ³ëÁ¡»ó Å×ÀÌºí¿¡¼­ ³ëÁ¡»óµéÀÇ Á¤º¸¸¦ °¡Á®¿À´Â°Ô ³´´Ù.
				CPlayer* pOwner = NULL;
				cStreetStall* pInfo;
				m_StallTable.SetPositionHead();
				while( pInfo = m_StallTable.GetData() )
				{
					pOwner = pInfo->GetOwner();
					if( pmsg->dwData2 == pInfo->GetStallKind() )
					{
						if( pPlayer->GetChannelID() == pOwner->GetChannelID() )
						{
							// ÇØ´ç ³ëÁ¡»óÀÌ °Ë»öÇÏ·Á´Â ³ëÁ¡»ó Å¸ÀÔ°ú °°¾Æ¾ß µÈ´Ù.(±¸¸Å ³ëÁ¡»óÀÎÁö.. ÆÇ¸Å ³ëÁ¡»óÀÎÁö..)
							// ³ëÁ¡»ó°úÀÇ Ã¤³Îµµ °°¾Æ¾ß ÇÑ´Ù.
							msg.sInfo[nCount].dwOwnerIdx = pOwner->GetID();
							msg.sInfo[nCount].dwPrice = 0;	// ÀüÃ¼ °Ë»öÇÒ¶§´Â °¡°ÝÀ» ¾Ë·ÁÁÙ ÇÊ¿ä°¡ ¾ø´Ù.
							SafeStrCpy( msg.sInfo[nCount].strName, pOwner->GetObjectName(), MAX_NAME_LENGTH );

							nCount++;
						}
					}
				}

				msg.wCount = nCount;
			}
			else
			{
				// ³ëÁ¡»óÀÇ »óÅÂ¿¡ µû¶ó »óÅÂ°ª ¼¼ÆÃ
				StreetStallFindState eFindState;
				if( pmsg->dwData2 == eSK_SELL )
					eFindState = eFind_Sell;
				else if( pmsg->dwData2 == eSK_BUY )
					eFindState = eFind_Buy;

				CPlayer* pOwner = NULL;
				STALL_DEALITEM_INFO* pDealItem = m_pDealItemTable[eFindState].GetData(pmsg->dwData1);
				if( pDealItem )
				{
					STALL_DEALER_INFO* pDealer;
					pDealItem->Info.SetPositionHead();
					while( pDealer = pDealItem->Info.GetData() )
					{
						pOwner = (CPlayer*)g_pUserTable->FindUser( pDealer->dwCharIdx );
						if( pOwner && pPlayer->GetChannelID() == pOwner->GetChannelID() )
						{
							// ³ëÁ¡»ó°ú Ã¤³ÎÀÌ °°À»¶§¸¸ °Ë»ö °á°ú ¸ñ·Ï¿¡ Ãß°¡ÇÑ´Ù.
							msg.sInfo[nCount].dwOwnerIdx = pDealer->dwCharIdx;
							msg.sInfo[nCount].dwPrice = pDealer->dwPrice;
							SafeStrCpy( msg.sInfo[nCount].strName, pOwner->GetObjectName(), MAX_NAME_LENGTH );

							nCount++;
						}
					}

					msg.wCount = nCount;
				}
			}

			pPlayer->SendMsg( &msg, msg.GetSize() );
		}
		break;
		// magi82 ³ëÁ¡»ó °Ë»ö
	case MP_STREETSTALL_ITEMVIEW_SYN:
		{
			MSG_DWORD* pmsg = (MSG_DWORD*)pMsg;
			CPlayer* pPlayer = (CPlayer*)g_pUserTable->FindUser( pmsg->dwObjectID );
			if( !pPlayer )
				break;

			if( FALSE == CheckDelayTime(ITEM_VIEW_DELAY_TIME, eDelay_ItemView) )
			{
				MSG_DWORD msg;
				SetProtocol( &msg, MP_STREETSTALL, MP_STREETSTALL_ITEMVIEW_NACK );
				msg.dwObjectID = pmsg->dwObjectID;
				msg.dwData = 1;

				pPlayer->SendMsg( &msg, sizeof(MSG_DWORD) );
				return;
			}


			ITEM_OPTION_INFO OptionInfo[SLOT_STREETSTALL_NUM];
			ITEM_RARE_OPTION_INFO RareOptionInfo[SLOT_STREETSTALL_NUM];
			PET_TOTALINFO PetInfo[SLOT_STREETSTALL_NUM];
			TITAN_TOTALINFO TitanInfo[SLOT_STREETSTALL_NUM];
			TITAN_ENDURANCE_ITEMINFO TitanEquipInfo[SLOT_STREETSTALL_NUM];
			WORD OptionNum = 0;
			WORD RareOptionNum = 0;
			WORD PetInfoNum = 0;
			WORD TitanInfoNum = 0;
			WORD TitanEquipNum = 0;


			MSG_STREETSTALL_ITEMVIEW msg;
			memset( &msg, 0, sizeof(MSG_STREETSTALL_ITEMVIEW) );
			SetProtocol( &msg, MP_STREETSTALL, MP_STREETSTALL_ITEMVIEW_ACK );

			cStreetStall* pInfo = m_StallTable.GetData(pmsg->dwData);
			if( pInfo )
			{
				int nMaxCount = 0;
				if( pInfo->GetStallKind() == eSK_SELL )
                    nMaxCount = pInfo->GetCurRegistItemNum();
				else if( pInfo->GetStallKind() == eSK_BUY )
					nMaxCount = SLOT_STREETBUYSTALL_NUM;

				for( int i = 0; i < nMaxCount; i++ )
				{
					sCELLINFO* pItemInfo = pInfo->GetCellInfo( i );
					if( pItemInfo )
					{
						msg.sInfo[i].dwItemIdx = pItemInfo->sItemBase.wIconIdx;
						msg.sInfo[i].dwPrice = pItemInfo->dwMoney;
						msg.sInfo[i].dwRareIdx = pItemInfo->sItemBase.RareIdx;
						msg.sInfo[i].dwDBIdx = pItemInfo->sItemBase.dwDBIdx;
						msg.sInfo[i].dwGrow  = pItemInfo->sItemBase.ItemGrow;    //liuwei 2016-08-20 ÉèÖÃ³É³¤Êý¾Ý
						if( eSK_SELL == pInfo->GetStallKind() )
							msg.sInfo[i].dwDur = (DWORD)(pItemInfo->sItemBase.Durability);
						else
						{
							// º¹¼ö°³ÀÇ ¾ÆÀÌÅÛÀÎÁö ¾Æ´ÑÁö Ã¼Å©
							if( FALSE == ITEMMGR->IsDupItem(msg.sInfo[i].dwItemIdx) )
								msg.sInfo[i].dwDur = (DWORD)(pItemInfo->sItemBase.Durability);
							else
								msg.sInfo[i].dwDur = pItemInfo->wVolume;
						}

						if( ITEMMGR->IsOptionItem(msg.sInfo[i].dwItemIdx, msg.sInfo[i].dwDur) )
						{
							memcpy(&OptionInfo[OptionNum], pInfo->GetOwner()->GetItemOption(msg.sInfo[i].dwDur), sizeof(ITEM_OPTION_INFO));
							++OptionNum;
						}
						if( ITEMMGR->IsRareOptionItem(msg.sInfo[i].dwItemIdx, msg.sInfo[i].dwRareIdx) )
						{
							memcpy(&RareOptionInfo[RareOptionNum], pInfo->GetOwner()->GetItemRareOption(msg.sInfo[i].dwRareIdx), sizeof(ITEM_RARE_OPTION_INFO));
							++RareOptionNum;
						}
						if( ITEMMGR->IsPetSummonItem((WORD)msg.sInfo[i].dwItemIdx))
						{
							memcpy(&PetInfo[PetInfoNum], pInfo->GetOwner()->GetPetManager()->GetPetTotalInfo(msg.sInfo[i].dwDBIdx), sizeof(PET_TOTALINFO));
							++PetInfoNum;
						}
						if( ITEMMGR->IsTitanCallItem(msg.sInfo[i].dwItemIdx))
						{
							memcpy(&TitanInfo[TitanInfoNum], pInfo->GetOwner()->GetTitanManager()->GetTitanTotalInfo(msg.sInfo[i].dwDBIdx), sizeof(TITAN_TOTALINFO));
							++TitanInfoNum;
						}
						if( ITEMMGR->IsTitanEquipItem(msg.sInfo[i].dwItemIdx))
						{
							TITAN_ENDURANCE_ITEMINFO* pTitanEnduranceInfo = pInfo->GetOwner()->GetTitanManager()->GetTitanItemEnduranceInfo(msg.sInfo[i].dwDBIdx);
							if( pInfo )
							{
								memcpy(&TitanEquipInfo[TitanEquipNum], pTitanEnduranceInfo, sizeof(TITAN_ENDURANCE_ITEMINFO));
								++TitanEquipNum;
							}
							else
							{
								char temp[256] = {0,};
								sprintf( temp, "GetTitanItemEnduranceInfo is NULL : %d", msg.sInfo[i].dwDBIdx );
								ASSERTMSG(0,temp);
							}
						}
					}
				}
				msg.wCount = nMaxCount;

				if( OptionNum )
				{
					msg.AddableInfo.AddInfo( CAddableInfoList::ItemOption, sizeof(ITEM_OPTION_INFO)*OptionNum, OptionInfo );
					msg.wOptioncount = OptionNum;
				}
				if( RareOptionNum )
				{
					msg.AddableInfo.AddInfo( CAddableInfoList::ItemRareOption, sizeof(ITEM_RARE_OPTION_INFO)*RareOptionNum, RareOptionInfo );
					msg.wRareCount = RareOptionNum;
				}
				if( PetInfoNum )
				{
					msg.AddableInfo.AddInfo( CAddableInfoList::PetTotalInfo, sizeof(PET_TOTALINFO)*PetInfoNum, PetInfo );
					msg.wPetItemCount = PetInfoNum;
				}
				if( TitanInfoNum )
				{
					msg.AddableInfo.AddInfo( CAddableInfoList::TitanTotalInfo, sizeof(TITAN_TOTALINFO)*TitanInfoNum, TitanInfo );
					msg.wTitanItemCount = TitanInfoNum;
				}
				if( TitanEquipNum )
				{
					msg.AddableInfo.AddInfo( CAddableInfoList::TitanEndrncInfo, sizeof(TITAN_ENDURANCE_ITEMINFO)*TitanEquipNum, TitanEquipInfo );
					msg.wTitanEquipItemCount = TitanEquipNum;
				}
			}

			pPlayer->SendMsg( &msg, msg.GetMsgSize() );
		}
		break;
	}
}

void cStreetStallManager::SendNackMsg(CPlayer* pPlayer, BYTE Protocol)
{
	MSGBASE nmsg;
	nmsg.Category = MP_STREETSTALL;
	nmsg.Protocol = Protocol;
	pPlayer->SendMsg(&nmsg, sizeof(nmsg));
}


BOOL cStreetStallManager::CanBuyItem(CPlayer* pOwner, CPlayer *pGuest, sCELLINFO* pItemInfo, WORD* EmptyCellPos, STREETSTALL_BUYINFO* pBuyInfo, ITEMBASE* pStallItem, DWORD dwBuyNum )
{
	//KES: ¾ÆÀÌÅÛÀÇ °¡°Ý º¯È­
	if( pItemInfo->dwMoney != pBuyInfo->dwBuyPrice )
	{
		AssertBuyErr(NOT_SAMEPRICE);
		return FALSE;
	}

	// ¾ÆÀÌÅÛÀÇ »óÅÂ Ã¼Å©
	if( !pItemInfo || !pItemInfo->bFill || !pItemInfo->bLock || pStallItem->dwDBIdx != pBuyInfo->ItemInfo.dwDBIdx )
	{
		AssertBuyErr(NOT_EXIST);
		return FALSE;
	}

	// HAVE MONEY ?
	if( pGuest->GetMoney() < pItemInfo->dwMoney * dwBuyNum )
	{
		AssertBuyErr(NOT_MONEY);
		return FALSE;
	}

	// RaMa - ShopItemInven
	CItemSlot* pGuestInventory;

	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;

	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind &eSHOP_ITEM )
	{
		pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
	}
	else
	{
		pGuestInventory	= (CInventorySlot*)pGuest->GetSlot( eItemTable_Inventory );
	}	
	//

	// ÀÎº¥Åä¸®°ø°£ Ã¼Å©
	if( pGuestInventory->GetEmptyCell(EmptyCellPos) == 0 ) 
	{
		AssertBuyErr(NOT_SPACE);
		return FALSE;
	}
	if( !pOwner->IsEnoughAdditionMoney(pItemInfo->dwMoney) )
	{
		AssertBuyErr(NOT_OWNERMONEY);
		
		MSG_WORD msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_SELLITEM_ERROR;
		msg.wData = pBuyInfo->StallPos;
		pOwner->SendMsg(&msg, sizeof(msg));

		return FALSE;
	}

	return TRUE;
}

BOOL cStreetStallManager::CanSellItem(CPlayer* pOwner, CPlayer *pGuest, sCELLINFO* pItemInfo, WORD* EmptyCellPos, STREETSTALL_BUYINFO* pSellInfo, ITEMBASE* pSellItem, DWORD dwSellNum, WORD& result )
{
	//KES: ¾ÆÀÌÅÛÀÇ °¡°Ý º¯È­
	if( pItemInfo->dwMoney != pSellInfo->dwBuyPrice )
	{
		AssertSellErr(NOT_SAMEPRICE);
		return FALSE;
	}
	
	// ¾ÆÀÌÅÛÀÇ »óÅÂ Ã¼Å©
	if( !pItemInfo || !pItemInfo->bFill || pItemInfo->bLock || pSellItem->wIconIdx != pItemInfo->sItemBase.wIconIdx || pItemInfo->wVolume < 1)
	{
		AssertSellErr(NOT_EXIST);
		result = NOT_EXIST;

		return FALSE;
	}
	
	// HAVE MONEY ?
	if( pOwner->GetMoney() < pItemInfo->dwMoney * dwSellNum )
	{
		AssertSellErr(NOT_MONEY);
		result = NOT_MONEY;

		MSG_WORD msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_BUYITEM_ERROR;
		msg.wData = NOT_MONEY;
		pOwner->SendMsg(&msg, sizeof(msg));
			
		return FALSE;
	}

	//2007. 8. 30. CBH - ÆÄ´Â »ç¶÷ÀÇ ±Ý¾× ÃÖ´ëÄ¡ °ü·Ã Ã¼Å© Ãß°¡
	if(pGuest->IsEnoughAdditionMoney(pItemInfo->dwMoney) == FALSE)
	{
		return FALSE;
	}
	
	
	// RaMa - ShopItemInven
	CItemSlot* pOwnerInventory;
	
	ITEM_INFO* pItemKindInfo = ITEMMGR->GetItemInfo( pItemInfo->sItemBase.wIconIdx );
	if( !pItemKindInfo )	return FALSE;
	
	eITEMTABLE Table = eItemTable_Inventory;
	if( pItemKindInfo->ItemKind & eSHOP_ITEM )
	{
		pOwnerInventory	= (CInventorySlot*)pOwner->GetSlot( eItemTable_ShopInven );
		Table = eItemTable_ShopInven;
		
		// ±³È¯°¡´É Ã¼Å©
		CShopInvenSlot* pGuestInventory	= (CShopInvenSlot*)pGuest->GetSlot( eItemTable_ShopInven );
		if( pItemKindInfo && pItemKindInfo->ItemType == 11 )
		{
			ITEMBASE* pIBase = (ITEMBASE*)pGuestInventory->GetItemInfoAbs( pSellItem->Position );
			if( !pIBase || !(pIBase->ItemParam & ITEM_PARAM_SEAL) )
				return FALSE;
		}
		// ±³È¯ºÒ°¡ ¾ÆÀÌÅÛÀº °Å·¡ ¾ÈµÇµµ·Ï
		if( pItemKindInfo->ItemKind == eSHOP_ITEM_EQUIP || pItemKindInfo->ItemKind == eSHOP_ITEM_PET_EQUIP )
		{
			if( pItemKindInfo->BuyPrice )
				return FALSE;
		}
		else if( pItemKindInfo->MeleeAttackMax )
			return FALSE;
	}
	else
	{
		pOwnerInventory	= (CInventorySlot*)pOwner->GetSlot( eItemTable_Inventory );
	}	
	//
	
	// ÀÎº¥Åä¸®°ø°£ Ã¼Å©
	if( pOwnerInventory->GetEmptyCell(EmptyCellPos) == 0 ) 
	{
		AssertSellErr(NOT_SPACE);
		result = NOT_SPACE;

		MSG_WORD msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_BUYITEM_ERROR;
		msg.wData = NOT_SPACE;
		pOwner->SendMsg(&msg, sizeof(msg));
		
		return FALSE;
	}
/*	if( !pGuest->IsEnoughAdditionMoney(pItemInfo->dwMoney) )
	{
		AssertSellErr(NOT_OWNERMONEY);
		
		MSG_WORD msg;
		msg.Category = MP_STREETSTALL;
		msg.Protocol = MP_STREETSTALL_SELLITEM_NACK;
		msg.wData = pSellInfo->StallPos;
		pGuest->SendMsg(&msg, sizeof(msg));
		
		return FALSE;
	}
*/	

	pItemInfo->bLock = TRUE;
	
	return TRUE;
}

void cStreetStallManager::AssertBuyErr(WORD Err)
{
	char buf[128];
	sprintf(buf, "³ëÁ¡ »ç±â ¹ö±×: %d", Err);
	ASSERTMSG(0, buf);
}

void cStreetStallManager::AssertSellErr(WORD Err)
{
	char buf[128];
	sprintf(buf, "³ëÁ¡ ÆÈ±â ¹ö±×: %d", Err);
	ASSERTMSG(0, buf);
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö ¸Þ¸ð¸®Ç®, Å×ÀÌºí ÃÊ±âÈ­
void cStreetStallManager::InitStallData()
{
	memset( &m_dwSearchDelayTime, 0, sizeof(m_dwSearchDelayTime) );

	// ÆÇ¸Å ³ëÁ¡»ó
	m_pDealItemPool[eFind_Sell] = new CMemoryPoolTempl<STALL_DEALITEM_INFO>;
	m_pDealItemPool[eFind_Sell]->Init( 100, 50, "SellStallDealerPool" );
	m_pDealerPool[eFind_Sell] = new CMemoryPoolTempl<STALL_DEALER_INFO>;
	m_pDealerPool[eFind_Sell]->Init( 100, 50, "SellStallDealItemPool" );
	m_pDealItemTable[eFind_Sell].Initialize(1000);

	// ±¸¸Å ³ëÁ¡»ó
	m_pDealItemPool[eFind_Buy] = new CMemoryPoolTempl<STALL_DEALITEM_INFO>;
	m_pDealItemPool[eFind_Buy]->Init( 100, 50, "BuyStallDealerPool" );
	m_pDealerPool[eFind_Buy] = new CMemoryPoolTempl<STALL_DEALER_INFO>;
	m_pDealerPool[eFind_Buy]->Init( 100, 50, "BuyStallDealItemPool" );
	m_pDealItemTable[eFind_Buy].Initialize(1000);
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö ¸Þ¸ð¸®Ç®, Å×ÀÌºí ÇØÁ¦
void cStreetStallManager::ReleaseStallData()
{
	for( int i = 0; i < eFind_Max; i++ )
	{
		STALL_DEALITEM_INFO* pDealItem;
		m_pDealItemTable[i].SetPositionHead();
		while( pDealItem = m_pDealItemTable[i].GetData() )
		{
			// ³ëÁ¡»óµéÀÌ ÆÄ´Â ¾ÆÀÌÅÛ »èÁ¦
			if( pDealItem->Info.GetDataNum() )
			{
				// ÇØ´ç ¾ÆÀÌÅÛÀ» ÆÄ´Â ³ëÁ¡»ó µô·¯ »èÁ¦
				STALL_DEALER_INFO* pDealer;
				pDealItem->Info.SetPositionHead();
				while( pDealer = pDealItem->Info.GetData() )
				{
					m_pDealerPool[i]->Free(pDealer);
				}
				pDealItem->Info.RemoveAll();
			}

			m_pDealItemPool[i]->Free(pDealItem);
		}
		m_pDealItemTable[i].RemoveAll();

		SAFE_DELETE(m_pDealerPool[i]);
		SAFE_DELETE(m_pDealItemPool[i]);
	}
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö Á¤º¸ ¸®¼Â
void cStreetStallManager::ResetStallData( DWORD dwOwnerIdx, StreetStallFindState State )
{
	cStreetStall* pStall = m_StallTable.GetData(dwOwnerIdx);
	if( !pStall )
		return;

	int nCount = 0;
	if( pStall->GetStallKind() == eSK_SELL )
		nCount = pStall->GetCurRegistItemNum();
	else if( pStall->GetStallKind() == eSK_BUY )
		nCount = MAX_STREETBUYSTALL_CELLNUM;

	STALL_DEALITEM_INFO* pDealItem;
	STALL_DEALER_INFO* pDealer;
	// ÇØ´ç À¯Àú°¡ °¡Áö°í ÀÖ´Â ¸ðµç ¾ÆÀÌÅÛÀÇ Á¤º¸¸¦ Å×ÀÌºí¿¡¼­ »èÁ¦ÇØ¾ß ÇÑ´Ù.
	for( int i = 0; i < nCount; i++ )
	{
		sCELLINFO* pCell = pStall->GetCellInfo(i);
		// ÇØ´ç ¾ÆÀÌÅÛÀÌ Å×ÀÌºí¿¡ ÀÖ´Â°¡?
		pDealItem = m_pDealItemTable[State].GetData( pCell->sItemBase.wIconIdx );
		if( pDealItem )
		{
			// ÇØ´ç À¯Àú°¡ ¾ÆÀÌÅÛÀ» °¡Áö°í ÀÖ´Â°¡?
			pDealer = pDealItem->Info.GetData( dwOwnerIdx );
			if( pDealer )
			{
				// °¡Áö°í ÀÖ´Â ¾ÆÀÌÅÛÀ» ÇØÁ¦ ÇØÁÖ°í Å×ÀÌºí¿¡¼­ »èÁ¦
				m_pDealerPool[State]->Free(pDealer);
				pDealItem->Info.Remove(pDealer->dwCharIdx);
				pDealer = NULL;

				// ¾ÆÀÌÅÛÅ×ÀÌºí¿¡¼­ »èÁ¦ÈÄ Ã¼Å©ÇØ¼­ ¾ÆÀÌÅÛÅ×ÀÌºí¿¡ °ªÀÌ ¾øÀ¸¸é ´õÀÌ»ó ÇØ´ç ¾ÆÀÌÅÛÀ» ÆÄ´Â ³ëÁ¡»óÀÌ ¾ø´Â°ÍÀÌ¹Ç·Î ³ëÁ¡»óµµ Å×ÀÌºí¿¡¼­ »èÁ¦ÇØÁØ´Ù.
				if( 0 == pDealItem->Info.GetDataNum() )
				{
					m_pDealItemPool[State]->Free(pDealItem);
					m_pDealItemTable[State].Remove(pDealItem->ItemIdx);
					pDealItem = NULL;
				}
			}
		}
	}
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö¿¡ Á¤º¸ Ãß°¡
void cStreetStallManager::InsertStallData( DWORD dwOwnerIdx, DWORD dwItemIdx, StreetStallFindState State, DWORD dwMoney )
{
	StreetStallPriceState ePriceState;
	// ÆÇ¸Å ³ëÁ¡»óÀÌ¸é ÃÖ°í°¡, ±¸¸Å ³ëÁ¡»óÀÌ¸é ÃÖÀú°¡
	if( State == eFind_Sell )
	{
		ePriceState = ePrice_Max;
	}
	else if( State == eFind_Buy )
	{
		ePriceState = ePrice_Min;
	}

	STALL_DEALITEM_INFO* pDealItem = m_pDealItemTable[State].GetData(dwItemIdx);
	if( pDealItem )
	{
		STALL_DEALER_INFO* pDealer = pDealItem->Info.GetData(dwOwnerIdx);
		if( pDealer )
		{
			DWORD dwPrice = GetPrice( dwOwnerIdx, dwItemIdx, ePriceState );

			if( dwPrice > 0 )
			{
				pDealer->dwPrice = dwPrice;
			}
		}
		else
		{
			pDealer = m_pDealerPool[State]->Alloc();
			pDealer->dwCharIdx = dwOwnerIdx;
			pDealer->dwPrice = dwMoney;
			pDealItem->Info.Add( pDealer, pDealer->dwCharIdx );
		}   
	}
	else
	{
		pDealItem = m_pDealItemPool[State]->Alloc();
		pDealItem->ItemIdx = dwItemIdx;
		pDealItem->Info.Initialize(100);

		STALL_DEALER_INFO* pDealer = m_pDealerPool[State]->Alloc();
		pDealer->dwCharIdx = dwOwnerIdx;
		pDealer->dwPrice = dwMoney;
		pDealItem->Info.Add( pDealer, pDealer->dwCharIdx );

		m_pDealItemTable[State].Add( pDealItem, pDealItem->ItemIdx );
	}

}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö¿¡ Á¤º¸ »èÁ¦
void cStreetStallManager::DeleteStallData( DWORD dwOwnerIdx, DWORD dwItemIdx, StreetStallFindState State )
{
	StreetStallPriceState ePriceState;
	// ÆÇ¸Å ³ëÁ¡»óÀÌ¸é ÃÖ°í°¡, ±¸¸Å ³ëÁ¡»óÀÌ¸é ÃÖÀú°¡
	if( State == eFind_Sell )
	{
		ePriceState = ePrice_Max;
	}
	else if( State == eFind_Buy )
	{
		ePriceState = ePrice_Min;
	}

	STALL_DEALITEM_INFO* pDealItem = m_pDealItemTable[State].GetData(dwItemIdx);
	if( pDealItem )
	{
		STALL_DEALER_INFO* pDealer = pDealItem->Info.GetData(dwOwnerIdx);
		if( pDealer )
		{
			DWORD dwPrice = GetPrice( dwOwnerIdx, dwItemIdx, ePriceState );

			if( dwPrice > 0 )
			{
				pDealer->dwPrice = dwPrice;
			}
			else
			{
				m_pDealerPool[State]->Free(pDealer);
				pDealItem->Info.Remove(pDealer->dwCharIdx);
				pDealer = NULL;
			}

			if( 0 == pDealItem->Info.GetDataNum() )
			{
				m_pDealItemPool[State]->Free(pDealItem);
				m_pDealItemTable[State].Remove(pDealItem->ItemIdx);
				pDealItem = NULL;
			}
		}
	}
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ÇØ´ç ³ëÁ¡»óÀÇ ÃÖ°í°¡, ÃÖÀú°¡ ¸®ÅÏ
DWORD cStreetStallManager::GetPrice( DWORD dwOwnerIdx, DWORD dwItemIdx, StreetStallPriceState State )
{
	cStreetStall* pStall = m_StallTable.GetData(dwOwnerIdx);
	if( !pStall )
		return 0;

	DWORD dwPrice = 0;
	if( State == ePrice_Max )
	{
		for( int i = 0; i < pStall->GetCurRegistItemNum(); i++ )
		{
			sCELLINFO* pCell = pStall->GetCellInfo(i);
			if( pCell->sItemBase.wIconIdx == dwItemIdx && pCell->dwMoney > dwPrice )
			{
				dwPrice = pCell->dwMoney;
			}
		}
	}
	else if( State == ePrice_Min )
	{
		for( int i = 0; i < MAX_STREETBUYSTALL_CELLNUM; i++ )
		{
			sCELLINFO* pCell = pStall->GetCellInfo(i);
			if( pCell->sItemBase.wIconIdx == dwItemIdx && ( dwPrice == 0 || pCell->dwMoney < dwPrice ) )
			{
				dwPrice = pCell->dwMoney;
			}
		}
	}

    return dwPrice;    
}

// magi82 ³ëÁ¡»ó °Ë»ö -> ³ëÁ¡»ó °Ë»ö°ü·Ã µô·¹ÀÌ Ã¼Å©
BOOL cStreetStallManager::CheckDelayTime( DWORD dwTime, StreetStallDelayState State )
{
	if( m_dwSearchDelayTime[State] > gCurTime )
		return FALSE;

	m_dwSearchDelayTime[State] = gCurTime + dwTime;
    return TRUE;
}
