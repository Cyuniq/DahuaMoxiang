// DealItem.h: interface for the CDealItem class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DEALITEM_H__AAF8CAFA_E112_45C0_96E6_DD5FDBA39E1C__INCLUDED_)
#define AFX_DEALITEM_H__AAF8CAFA_E112_45C0_96E6_DD5FDBA39E1C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

//#include "./Interface/cIcon.h"
#include "./BaseItem.h"

class CDealItem : public CBaseItem  
{
public:

	WORD m_wIdx;   //Liuwei 商城需要 2016-03-10

	CDealItem();
	virtual ~CDealItem();

	void SetItemIdx(WORD itemIdx)
	{
		m_wItemIdx = itemIdx;
	}
	WORD GetItemIdx()
	{
		return m_wItemIdx;
	}
	DWORD GetSellPrice();
	DWORD GetBuyPrice();
	char* GetItemName();

	void SetCount(int count)
	{
		m_nItemCount = count;
	}
	int GetCount()	{	return m_nItemCount;	}
	void Render();

	//liuwei 定义类型设置函数 2016-03-02

	void SetTypeEx(DWORD Type){m_Type=Type;};

	DWORD GetTypeEx(){return m_Type;}

private:
	WORD m_wItemIdx;

	//SW070626 焊何惑NPC
	int m_nItemCount;

	DWORD m_Type;  //liuwei 设置物品类型默认为0  2016-03-1O

	//liuwei 成长函数接口 2016-08-20
	DWORD    GetGrow()  {return 0;}
	void     SetGrow(DWORD Val)  {}

};

#endif // !defined(AFX_DEALITEM_H__AAF8CAFA_E112_45C0_96E6_DD5FDBA39E1C__INCLUDED_)
