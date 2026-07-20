#if !defined(AFX_GOLDSHOPDIALOG_H__1ED31059_188E_416F_A390_B1FF5EDBCC0B__INCLUDED_)
#define AFX_GOLDSHOPDIALOG_H__1ED31059_188E_416F_A390_B1FF5EDBCC0B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "./Interface/cTabDialog.h"
#include "DealItem.h"
#include "..\[CC]Header\GameResourceStruct.h"

class CGoldShopDialog: public cTabDialog
{
public:

	cDialog * m_Dlg;

	cStatic * MallMoney;

	cStatic * GoldMoney;

	cStatic * Money;

	MSG_ITEM_BUY_SYN			    m_buyMsg;             //liuwei 购买多个物品消息定义 2014-07-27

	CYHHashTable<SHOP_ITEM_INFO>    m_GoldItemList;      //liuwei 定义元宝商城物品列表 2016-03-10

	CGoldShopDialog();

	virtual ~CGoldShopDialog();

	void LoadGoldItemList();     //读取元宝物品  liuwei

	void SetGoldItemList();      //设置元宝物品  liuwei 

	virtual void Add(cWindow * window);

	void OnActionEvent(LONG lId, void * p, DWORD we);

	void Linking();
	
	virtual void FakeBuyItem(LONG x, LONG y, CDealItem* pItem);  //liuwei 拖动物品定义

	virtual BOOL FakeMoveIcon(LONG x, LONG y, cIcon * icon);

	static void OnFakeBuyItem( LONG iId, void* p, DWORD param1, void * vData1, void* vData2 );  //liuwei 确认购买消息顶

	static void OnCancelBuyItem( LONG iId, void* p, DWORD param1, void * vData1, void* vData2 ); //liuwei 取消购买消息定义

	void SetGoldMoney(long Val);

	void SetMallMoney(long Val);

	void SetMoney(long Val);

	void ShowDealer();
	void HideDealer();
	void WindowClose();
	void OnSelectedItem();
	BOOL IsShopOpen();
	VOID SetShopOpen(BOOL bVal);
protected:
	BOOL						m_fShow;
	WORD						m_CurSelectedItemIdx;
	LONG						m_lCurSelItemPos;
	WORD						m_DealerIdx;
	WORD						m_wIdx;
	BOOL						m_bShopIsOpen;
};

#endif 
