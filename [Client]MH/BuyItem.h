// BuyItem.h: interface for the CBuyItem class.
// 备概侩 啊惑 酒捞袍
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BUYITEM_H__3002E03D_BE93_4267_B015_37BB522D150A__INCLUDED_)
#define AFX_BUYITEM_H__3002E03D_BE93_4267_B015_37BB522D150A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "./Interface/cIcon.h"

class CItem;

class CBuyItem : public cIcon  
{
	WORD		m_ItemIdx;
	WORD		m_nVolume;
	DWORD		m_nMoney;
	ITEMPARAM	m_dwParam;
	BOOL		m_bVolume;
	DWORD       m_bGrow;        //liuwei 武器成长定义 此处为接口实现成长值显示!
		
public:
	CBuyItem();
	virtual ~CBuyItem();

	void InitItem(ITEMBASE ItemInfo, WORD Volume, DWORD Money);
	
	WORD GetVolume() { return m_nVolume; }
	void SetVolume(WORD Volume) { m_nVolume = Volume; }
	
	DWORD GetMoney() { return m_nMoney; }
	void SetMoney(DWORD Money) { m_nMoney = Money; }

	WORD GetItemIdx() { return m_ItemIdx; }

	virtual DWORD   GetGrow()  {return  m_bGrow;}           	  //liuwei 2016-08-20  设置和获取成长数据
    virtual void    SetGrow(DWORD Val)  {m_bGrow=Val;}

	virtual void Render();
};

#endif // !defined(AFX_BUYITEM_H__3002E03D_BE93_4267_B015_37BB522D150A__INCLUDED_)
