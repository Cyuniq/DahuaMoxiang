#ifndef _EXCHANGEITEM_H
#define _EXCHANGEITEM_H


#include "./interface/cIcon.h"

class CItem;

class CExchangeItem : public cIcon
{

protected:

	POSTYPE			m_Position;
	POSTYPE			m_LinkPos;
	CItem*			m_pLinkItem;

	cImage*			m_pLinkImage;
	
	DURTYPE			m_Durability; // LBS 03.09.22 肮荐啊 乐绰 酒捞袍锭巩俊...
	DWORD			m_dwRareIdx;
	DWORD			m_dwDBId;

	DWORD			m_dwParam;

    DWORD           m_Grow;         //liuwei 2016-08-20 成长定义 交易过程中显示成长 
	
public:

	CExchangeItem();
	~CExchangeItem();

	void	InitItem( CItem* pItem, POSTYPE Pos, LONG id );
	 
	void	SetPosition( POSTYPE Pos )				{ m_Position = Pos; }
	POSTYPE GetPosition()							{ return m_Position; }

	void	SetLinkPos( POSTYPE LinkPos )			{ m_LinkPos = LinkPos; }
	POSTYPE GetLinkPos()							{ return m_LinkPos; }

	void	SetLinkItem( CItem* pItem )				{ m_pLinkItem = pItem; }
	CItem*	GetLinkItem()							{ return m_pLinkItem; }
	virtual void SetLock( BOOL bLock );

	//SW050920 Rare
	inline DWORD	GetRareness()					{ return m_dwRareIdx; }
	inline void		SetRareness( DWORD RareIdx)		{ m_dwRareIdx = RareIdx; }

	inline DURTYPE	GetDurability()					{ return m_Durability; }
	inline void		SetDurability( DURTYPE dura )	{ m_Durability = dura; }
	
	void SetDBId( DWORD id )						{ m_dwDBId = id; }
	DWORD GetDBId()									{ return m_dwDBId; }

	inline DWORD    GetGrow()  {return  m_Grow;}              	//liuwei 2016-08-20 设置和获取成长数据
    inline void     SetGrow(DWORD Val)  {m_Grow=Val;}

	char* GetItemName();

	virtual void Render();

	void SetItemParam(ITEMPARAM Param) { m_dwParam = Param; }
	ITEMPARAM GetItemParam()			{ return m_dwParam; }
};



#endif