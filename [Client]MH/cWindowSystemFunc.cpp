#include "stdafx.h"
#include "cWindowSystemFunc.h"

#include "WindowIDEnum.h"
#include "interface/cWindowManager.h"
#include "globaleventfunc.h"
#include "GameIn.h"
#include "CharMake.h"
#include "./Audio/MHAudioManager.h"
#include "ChatManager.h"
#include "ObjectManager.h"
#include "InventoryExDialog.h"
#include "PyogukDialog.h"
#include "QuickDialog.h"
#include "MugongDialog.h"
#include "ExchangeDialog.h"
#include "StallKindSelectDlg.h"
#include "StreetStall.h"
#include "MonsterGuageDlg.h"
#include "DebugDlg.h"
#include "ChannelDialog.h"
#include "QuickManager.h"
#include "ItemManager.h"
#include "Item.h"
#include "MugongBase.h"
#include "ExchangeItem.h"
#include "cMsgBox.h"
#include "cImeEx.h"

#include "CharMakeDialog.h"
#include "MainTitle.h"
#include "ServerListDialog.h"

#include "MenuSlotDialog.h"
#include "PKManager.h"

#ifdef TAIWAN_LOCAL
#include "ChinaAdviceDlg.h"
#endif

#ifdef _CHINA_LOCAL_
#include "OptionManager.h"
#endif

// 
// Drag & drop Process callback Function
// 
void cbDragDropProcess(LONG curDragX, LONG curDragY, LONG id, LONG beforeDragX, LONG beforeDragY)
{
	cDialog * srcDlg = WINDOWMGR->GetWindowForID(id);
	if(!srcDlg) return;
	ASSERT(srcDlg);

	cDialog * ptDlg = WINDOWMGR->GetWindowForXYExceptIcon(beforeDragX,beforeDragY);
	cDialog * ptardlg = WINDOWMGR->GetWindowForXYExceptIcon(curDragX,curDragY);
	if(ptDlg && !ptardlg)
	{
		if( ptDlg->GetType() == WT_ITEMSHOPDIALOG )
		{
			srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);
//---烙矫 : 柳焙俊霸 拱绢焊扁
			if(!srcDlg->GetParent())
				return;
			if(!srcDlg->GetParent()->IsActive())
				srcDlg->SetActive(FALSE);

			srcDlg->SetDepend(TRUE);
			WINDOWMGR->SetMouseInputProcessed();
			return;
		}
	}

//	srcDlg->ExcuteCBFunc( WE_DRAGEND );
	
	if(srcDlg->GetType() & WT_ICON) // 酒捞能鸥涝捞促
	{
		//////////////////////////////////////////////////////////////////////////
		// YHEDIT [8/27/2003]
		WORD wtype = srcDlg->GetType();
		if( !(wtype == WT_ITEM ||
			wtype == WT_MUGONG ||
			wtype == WT_JINBUB ||
			wtype == WT_QUICKITEM ||
			wtype == WT_EXCHANGEITEM ||
			wtype == WT_STALLITEM ||
			wtype == WT_DEALITEM ||
			wtype == WT_ABILITYICON) )
		{
			ASSERT(0);
		}
		cIcon* pIcon = (cIcon*)srcDlg;
		cDialog * targetdlg = WINDOWMGR->GetWindowForXYExceptIcon(curDragX,curDragY);
		if(targetdlg)
		{
			// quest 东矫... jsd(2004.09.14)			
			if( pIcon->CanMoveToDialog(targetdlg) == FALSE )
			{
				WINDOWMGR->MsgBox(MBI_QUEST_NONE, MBT_OK, CHATMGR->GetChatMsg(652));
				srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘
			}
			else
			{				
				if(!targetdlg->FakeMoveIcon(curDragX,curDragY,(cIcon*)srcDlg))
				{
					//登倒覆
					//WINDOWMGR->BackDragWindow();
					srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘
					
				}
				switch(targetdlg->GetType())
				{
				case WT_QUICKDIALOG:
					{
						AUDIOMGR->Play(61, HERO);
					}
					break;
				case WT_INVENTORYDIALOG:
					break;
				default:
					{
						AUDIOMGR->Play(58, HERO);
					}
				}				
			}
		}
		else
		{
			// drop in GROUND
			// or dump icon and item, mugong icon
			if( pIcon->CanDelete() )
			{
				if(GAMEIN->GetGameInInitKind() != eGameInInitKind_SuryunEnter)
					SendDeleteIconMsg((cIcon*)srcDlg);
			}
			else
				WINDOWMGR->MsgBox(MBI_QUEST_NONE, MBT_OK, CHATMGR->GetChatMsg(652));

			srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘
		}
/*		if(targetdlg)
		{
			// jds quest item (2004.09.08)
			if( ((CItem*)srcDlg)->GetItemKind() != eQUEST_ITEM_EQUIP )
			{
				if(!targetdlg->FakeMoveIcon(curDragX,curDragY,(cIcon*)srcDlg))
				{
					//登倒覆
					//WINDOWMGR->BackDragWindow();
					srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘
					
				}
				switch(targetdlg->GetType())
				{
				case WT_QUICKDIALOG:
					{
						AUDIOMGR->Play(61, HERO);
					}
					break;
				case WT_INVENTORYDIALOG:
					break;
				default:
					{
						AUDIOMGR->Play(58, HERO);
					}
				}
			}
			else
			{
				if( targetdlg->GetType() == WT_INVENTORYDIALOG )
				{
					if(!targetdlg->FakeMoveIcon(curDragX,curDragY,(cIcon*)srcDlg))
					{
						srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);
					}					
				}
				else
				{
					srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);
					WINDOWMGR->MsgBox(MBI_QUEST_NONE, MBT_OK, CHATMGR->GetChatMsg(652));
				}
			}				
		}
		else
		{
			// jds quest item (2004.09.08)
			if( ((CItem*)srcDlg)->GetItemKind() != eQUEST_ITEM_EQUIP )
			{
				// drop in GROUND
				// or dump icon and item, mugong icon
				SendDeleteIconMsg((cIcon*)srcDlg);
				srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘
			}
			else
			{
				srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);
				WINDOWMGR->MsgBox(MBI_QUEST_NONE, MBT_OK, CHATMGR->GetChatMsg(652));
			}
		}
		*/
		//////////////////////////////////////////////////////////////////////////

		// NACK啊 吭阑 锭 盔贰 磊府肺 登倒覆
		//srcDlg->SetAbsXY((LONG)beforeDragX, (LONG)beforeDragY);	// SetDragEnd()啊 乐绰单 鞘夸茄啊???眉农鞘

		ASSERT(srcDlg->GetParent());
		if(srcDlg->GetParent())		//烙矫促!!! 狞酒捞捞袍 俊矾促. 捞繁版快 救积扁霸 荐沥窍矫坷!
		{
			if(!srcDlg->GetParent()->IsActive())
				srcDlg->SetActive(FALSE);

			srcDlg->SetDepend(TRUE);
		}
		else if( srcDlg->GetType() == WT_QUICKITEM )
		{
			QUICKMGR->ReleaseQuickItem( (CQuickItem*)srcDlg );
		}

		WINDOWMGR->SetMouseInputProcessed();
	}
}

void SendDeleteIconMsg(cIcon * pIcon)
{
	if(pIcon->GetType() == WT_ITEM)
	{
		if( PKMGR->IsPKLooted() ) return;
		// 馒侩酒捞袍 滚府瘤 给窍霸...
        if( ITEMMGR->FakeDeleteItem((CItem *)pIcon) == FALSE )
			return;
		WINDOWMGR->MsgBox( MBI_DELETEICONCHECK, MBT_YESNO, CHATMGR->GetChatMsg(363), ((CItem *)pIcon)->GetItemInfo()->ItemName );
		GAMEIN->GetInventoryDialog()->SetDisable( TRUE );
		GAMEIN->GetPyogukDialog()->SetDisable( TRUE );
	//	GAMEIN->GetGuildDlg()->SetDisable( TRUE );
	}
	else if(pIcon->GetType() == WT_QUICKITEM)
	{
		GAMEIN->GetQuickDialog()->FakeDeleteQuickItem( (CQuickItem *)pIcon );
		AUDIOMGR->Play(67, HERO);
	}
	else if(pIcon->GetType() == WT_MUGONG || pIcon->GetType() == WT_JINBUB )
	{
		GAMEIN->GetMugongDialog()->FakeDeleteMugong(((CMugongBase*)pIcon));
		WINDOWMGR->MsgBox(MBI_MUGONGDELETE, MBT_YESNO, CHATMGR->GetChatMsg(190));
		GAMEIN->GetMugongDialog()->SetDisable( TRUE );
	}
	else if( pIcon->GetType() == WT_EXCHANGEITEM )
	{
		GAMEIN->GetExchangeDialog()->FakeDeleteItem(((CExchangeItem*)pIcon)->GetPosition());
		AUDIOMGR->Play(67, HERO);
	}
	else if( pIcon->GetType() == WT_STALLITEM )
	{
		GAMEIN->GetStreetStallDialog()->FakeDeleteItem( ((CExchangeItem*)pIcon)->GetPosition() );
		AUDIOMGR->Play(67, HERO);
	}
	else if( pIcon->GetType() == WT_MENUICON )
	{
		GAMEIN->GetMenuSlotDialog()->FakeDeleteIcon( (CMenuIcon*)pIcon );
		AUDIOMGR->Play(67, HERO);
	}
}

//
// Window Create and WindowSystem add Func
//
// 
void CreateMainTitle_m()
{
#ifdef _FILE_BIN_
//	cWindow* window = WINDOWMGR->GetDlgInfoFromFile("./image/IDDlg.bin", "rb");
	cWindow* window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/IDDlg.bin", "rb");
#else
	cWindow* window = WINDOWMGR->GetDlgInfoFromFile("./image/IDDlg.txt");
#endif

	//liuwei 此处对登陆窗口分辨率 进行处理 2016-08-20

	VECTOR2 Pos1;
	Pos1.x =window->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W)/2;
	Pos1.y =window->GetAbsY()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight-MIDRSLTN_H)/2; 
	window->SetAbsXY(Pos1.x,Pos1.y);
	WINDOWMGR->AddWindow(window);

	cEditBox* pEdit;
	pEdit = (cEditBox*)((cDialog*)window)->GetWindowForID( MT_IDEDITBOX );
	if(GAMERESRCMNGR->m_GameDesc.LimitDay != 0 && GAMERESRCMNGR->m_GameDesc.LimitDay >= GetCurTimeValue())
		pEdit->SetEditText(GAMERESRCMNGR->m_GameDesc.LimitID);

#ifdef _CHINA_LOCAL_
	pEdit->SetValidCheck( VCM_DEFAULT );
#else
	pEdit->SetValidCheck( VCM_ID );
#endif

	pEdit = (cEditBox*)((cDialog*)window)->GetWindowForID( MT_PWDEDITBOX );
	if(GAMERESRCMNGR->m_GameDesc.LimitDay != 0 && GAMERESRCMNGR->m_GameDesc.LimitDay >= GetCurTimeValue())
		pEdit->SetEditText(GAMERESRCMNGR->m_GameDesc.LimitPWD);
	pEdit->SetValidCheck( VCM_PASSWORD );	

// magi82 - jjangfile login
#ifdef _CHINA_LOCAL_
	cComboBox* pCombo = (cComboBox*)WINDOWMGR->GetWindowForIDEx(MT_LISTCOMBOBOX);
	pCombo->SelectComboText(OPTIONMGR->GetGameOption()->nLoginCombo);
	pCombo->SetCurSelectedIdx(OPTIONMGR->GetGameOption()->nLoginCombo);	
#endif

#ifndef TAIWAN_LOCAL
#ifdef _FILE_BIN_
//	cWindow* window1 = WINDOWMGR->GetDlgInfoFromFile("./image/copyright.bin", "rb");
	cWindow* window1 = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/copyright.bin", "rb");
#else
	cWindow* window1 = WINDOWMGR->GetDlgInfoFromFile("./image/copyright.txt");
#endif
	WINDOWMGR->AddWindow(window1);

#else	//TAIWAN_LOCAL
#ifdef	_FILE_BIN_
	cWindow* window2 = WINDOWMGR->GetDlgInfoFromFile( "./image/CNAdviceDlg.bin", "rb" );
#else
	cWindow* window2 = WINDOWMGR->GetDlgInfoFromFile( "./image/CNAdviceDlg.txt" );
#endif

	((CChinaAdviceDlg*)window2)->Linking();
	WINDOWMGR->AddWindow( window2 );
#endif
	
#ifdef	_FILE_BIN_
//	cWindow* window3 = WINDOWMGR->GetDlgInfoFromFile( "./image/ServerListDlg.bin", "rb" );
	cWindow* window3 = WINDOWMGR->GetDlgInfoFromFile( "./image/InterfaceScript/ServerListDlg.bin", "rb" );
#else
	cWindow* window3 = WINDOWMGR->GetDlgInfoFromFile( "./image/ServerListDlg.txt" );
#endif
	
	//liuwei 此处对服务器选择窗口分辨率 进行处理 2016-08-20

	VECTOR2 Pos2;
	Pos2.x =window3->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W)/2;
	Pos2.y =window3->GetAbsY()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight-MIDRSLTN_H)/2; 
	window3->SetAbsXY(Pos2.x,Pos2.y);
	WINDOWMGR->AddWindow( window3 );

	// dynamic dlg
#ifdef TAIWAN_LOCAL
#ifdef	_FILE_BIN_
	cWindow* window4 = WINDOWMGR->GetDlgInfoFromFile( "./image/Dynamic.bin", "rb" );
#else
	cWindow* window4 = WINDOWMGR->GetDlgInfoFromFile( "./image/Dynamic.txt" );
#endif
	WINDOWMGR->AddWindow( window4 );
#elif defined _HK_LOCAL_
#ifdef	_FILE_BIN_
	cWindow* window4 = WINDOWMGR->GetDlgInfoFromFile( "./image/Dynamic.bin", "rb" );
#else
	cWindow* window4 = WINDOWMGR->GetDlgInfoFromFile( "./image/Dynamic.txt" );
#endif
	WINDOWMGR->AddWindow( window4 );
#endif

#ifdef	_FILE_BIN_
	cWindow* window5 = WINDOWMGR->GetDlgInfoFromFile( "./image/InterfaceScript/IntroReplay.bin", "rb" );
#else
	cWindow* window5 = WINDOWMGR->GetDlgInfoFromFile( "./image/IntroReplay.txt" );
#endif

	WINDOWMGR->AddWindow( window5 );

	// 2008. 3. 17. CBH - 焊救锅龋 促捞倔肺弊
	WINDOWMGR->CreateNumberPadDlg();
}


void NewCreateCharSelect_m()
{
#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/CharSelectDlg.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/CharSelectDlg.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/CharSelectDlg.txt");
#endif

	//liuwei 此处对角色选择窗口分辨率 进行处理 2016-08-20

	VECTOR2 Pos1;
	Pos1.x =window->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W);
	Pos1.y =window->GetAbsY();;   //liuwei 此处高度和原来位置保持一致！
	window->SetAbsXY(Pos1.x,Pos1.y);
	WINDOWMGR->AddWindow(window);

	// taiyo interface com
	//cWindow * window1 = WINDOWMGR->GetDlgInfoFromFile("./image/NewCharSelect/CharSelectMessage.txt");
	//WINDOWMGR->AddWindow(window1);

}
void CreateCharMakeDlg()
{

#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/CharMakeNewDlg.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/CharMakeNewDlg.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/CharMakeNewDlg.txt");
#endif

	//liuwei 此处对创建角色窗口分辨率 进行处理 2016-08-20

	VECTOR2 Pos1;
	Pos1.x =window->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W)+5; //liuwei 偏移量5px
	Pos1.y =window->GetAbsY();//liuwei 此处和原来高度保持一致
	window->SetAbsXY(Pos1.x,Pos1.y);
	WINDOWMGR->AddWindow(window);

	CHARMAKE->SetCharMakeDialog((cCharMakeDlg*)window);
	CHARMAKE->GetCharMakeDialog()->Linking();

	cEditBox* pEdit = (cEditBox*)CHARMAKE->GetCharMakeDialog()->GetWindowForID( CMID_IDEDITBOX );
	pEdit->SetValidCheck( VCM_CHARNAME );
}

void CharMessageDlg_m()
{
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/CharMessage.txt");
//	WINDOWMGR->AddWindow(window);

}
cWindow * CreateGameLoading_m()
{
#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/NewLoadDlg.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/NewLoadDlg.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/NewLoadDlg.txt");
#endif
	WINDOWMGR->AddWindow(window);

	return window;
}

//KES LOGO 031107
void CreateInitLogo_m()
{
#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InitDlg.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/InitDlg.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InitDlg.txt");
#endif

	//liuwei 此处对登陆Logo分辨率 进行处理 2016-08-20

	cImageScale scale;
	scale.x =(float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth/MIDRSLTN_W;
	scale.y =(float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight/MIDRSLTN_H; 
	window->SetScale(&scale);
	WINDOWMGR->AddWindow(window);
}



void CreateMoneyDlg()
{
#ifdef _FILE_BIN_
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/moneyDlg.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/moneyDlg.txt");
#endif
	//window->SetID();
	WINDOWMGR->AddWindow(window);
	//GAMEIN->SetMoneyDialog((CMoneyDlg * )window);
}

void CreateMonsterGuageDlg()
{
#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/51.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/51.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/51.txt");
#endif

	//liuwei 此处对怪物信息窗口 进行处理 2015-12-08 水平进行处理
	VECTOR2 Pos1;
	Pos1.x =window->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W)/2;
	Pos1.y =window->GetAbsY(); 
	window->SetAbsXY(Pos1.x,Pos1.y);

	WINDOWMGR->AddWindow(window);
	GAMEIN->SetMonsterGuageDlg((CMonsterGuageDlg * )window);
	GAMEIN->GetMonsterGuageDlg()->Linking();
}

void CreateChannelDlg()
{
#ifdef _FILE_BIN_
//	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/Channel.bin", "rb");
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/InterfaceScript/Channel.bin", "rb");
#else
	cWindow * window = WINDOWMGR->GetDlgInfoFromFile("./image/Channel.txt");
#endif
    
	//liuwei 此处对线路选择窗口分辨率 进行处理 2016-08-20
	VECTOR2 Pos1;
	Pos1.x =window->GetAbsX()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth-MIDRSLTN_W)/2;
	Pos1.y =window->GetAbsY()+((float)GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight-MIDRSLTN_H)/2; 
	window->SetAbsXY(Pos1.x,Pos1.y);
	WINDOWMGR->AddWindow(window);

#ifdef _CHINA_LOCAL_
	CChannelDialog* pChannelDlg = (CChannelDialog*)WINDOWMGR->GetWindowForID( CHA_CHANNELDLG );
	if(pChannelDlg)
	{
		pChannelDlg->Linking();
	}
#endif	
}
