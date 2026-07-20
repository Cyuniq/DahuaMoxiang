//----------------------------------------------------------------------------------------------------
//  StallFindDlg   version:  1.0   ·  date: 03/31/2008
//
//  Copyright (C) 2008 - All Rights Reserved
//----------------------------------------------------------------------------------------------------
///	Index	Stiner(8)
///	@file	StallFindDlg.h
///	@author	李成民
///	@brief	用于搜索摊位的对话框
//----------------------------------------------------------------------------------------------------
#pragma once

#include "./Interface/cDialog.h"
#include "GameResourceStruct.h"

#define SEARCH_DELAY		3000	///< 搜索延迟时间
#define	ITEMVIEW_DELAY		1000	///< 物品查看延迟
#define MAX_RESULT_PAGE		5		///< 最大页数
#define MAX_LINE_PER_PAGE	6		///< 最大行数

class cListDialog;
class cEditBox;
class cButton;
class cPushupButton;
class cComboBox;
class cStatic;

class CMouse;
class CExchangeItem;

/// @class	摊位搜索对话框类
class CStallFindDlg : public cDialog
{
	/// @brief 物品大/小分类信息结构体
	struct TItemInfo
	{
		int		Type;		///< 物品大分类
		int		DetailType;	///< 物品小分类
		DWORD	ItemIdx;	///< 物品索引
	};

	/// @brief 物品大分类种类
	enum ITEM_TYPE
	{
		WEAPON,				///< 武器
		CLOTHES,			///< 衣服
		ACCESSORY,			///< 饰品
		POTION,				///< 恢复药
		MATERIAL,			///< 材料
		ETC,				///< 其他
		ITEM_MALL,			///< 物品商城
		TITAN_ITEM,			///< 泰坦物品
		ITEM_TYPE_COUNT,	///< 类型最大个数
	};

	BOOL		m_bSearchedAll;			///< 检查是否全搜索
	DWORD		m_dwSearchType;			///< 搜索类型

	cPtrList	m_ptrItemInfo;			///< 物品信息

	int						m_nStallCount;						///< 搜索到的摊位数
	STREETSTALL_PRICE_INFO	m_arrStallInfo[MAX_STALLITEM_NUM];	///< 摊位信息

	cComboBox*		m_pItemTypeCombo;							///< 物品大分类类型下拉框
	cComboBox*		m_arrItemDetailTypeCombo[ITEM_TYPE_COUNT];	///< 物品小分类类型下拉框

	cListDialog*	m_pItemList;		///< 物品列表
	cListDialog*	m_pClassList;		///< 等级列表

	cPushupButton*	m_pSellModeRadioBtn;	///< 出售搜索 单选按钮
	cPushupButton*	m_pBuyModeRadioBtn;		///< 购买搜索 单选按钮

	cStatic*		m_pNameStatic;		///< 摊位列表角色名标题
	cStatic*		m_pPriceStatic;		///< 摊位列表角色名标题

	cListDialog*	m_pStallList;					///< 摊位列表
	cPushupButton*	m_parrPageBtn[MAX_RESULT_PAGE];	///< 页码按钮
	cButton*		m_parrPageUpDownBtn[2];			///< 页面上/下按钮(0:上/1:下)

	int	m_nBasePage;				///< 当前基础页码
	int	m_nMaxPage;					///< 全部页码
	int	m_nCurrentPage;				///< 当前摊位列表页码

	int m_nItemType;				///< 已选大分类物品类型
	int m_nItemDetailType;			///< 已选小分类物品类型

	int	m_nSelectedItemListIdx;		///< 已选物品
	int	m_nSelectedClassListIdx;	///< 已选职业
	int	m_nSelectedStallListIdx;	///< 已选摊位

	DWORD	m_dwSelectedObjectIndex;	///< 摊位选中主人的索引值
	DWORD	m_dwPrevSelectedType;		///< 之前选择的搜索类型

	/// @brief	物品列表加载
	/// @return	void
	void	LoadItemList();

	/// @brief	物品列表更新
	/// @return	void
	void	UpdateItemList();

	/// @brief	商店列表更新
	/// @return	void
	void	UpdateStallList();

	/// @brief	商店排序
	/// @return	void
	/// @param	flag	- TRUE:升序, FALSE:降序
	void	SortStallList(BOOL flag);

	/// @brief	商店列表页码设置
	/// @return	void
	/// @param	index	- 0 ~ 4的 值
	void	SetPage(int index);

	/// @brief	基础页码设置
	/// @return	void
	/// @param	bNext	- TRUE : PageUp / FALSE : PageDown
	void	SetBasePage(BOOL bNext);

	/// @brief	时间延迟检查
	/// @return	BOOL	- TRUE : dwDelayTime 之后 / FALSE : dwDelayTime 之前
	/// @param	dwDelayTime	- 时间间隔(毫秒单位)
	/// @param	nID	- 延迟检查ID,每个ID单独检查 0~4为止可
	BOOL	CheckDelay(DWORD dwDelayTime, int nID);


public:
	CStallFindDlg(void);
	~CStallFindDlg(void);

	/// @brief	组件注册
	/// @return	void
	void	Linking();

	/// @brief	搜索类型设置
	/// @return	void
	/// @param	val		- eSK_SELL:购买摊位 / eSK_BUY:出售摊位
	void	SetSearchType(DWORD val);

	/// @brief	摊位搜索结果信息设置
	/// @return	void
	/// @param	pStallInfo	- 摊位信息结构体的指针
	void	SetStallPriceInfo(SEND_STREETSTALL_INFO * pStallInfo);

	/// @brief	物品查看数据包发送
	/// @return	void
	void	SendItemViewMsg();

	/// @brief	返回选中摊位的主人索引
	/// @return	DWORD	- 摊位主人索引(ID值)
	inline DWORD	GetSelectedObjectIndex()	{ return m_dwSelectedObjectIndex; };

	/// @brief	返回选中的搜索类型
	/// @return	DWORD	- eSK_BUY / eSK_SELL 值返回
	inline DWORD	GetPrevSelectedType()		{ return m_dwPrevSelectedType; };

	/// @brief	设置选中的摊位主人索引
	/// @return	void
	/// @param	dwIndex	- 要设置的索引值
	inline void		SetSelectedObjectIndex(DWORD dwIndex)	{ m_dwSelectedObjectIndex = dwIndex; };

	/// @brief	设置选中的搜索类型
	/// @return	void
	/// @param	dwType	- eSK_BUY / eSK_SELL
	inline void		SetPrevSelectedType(DWORD dwType)		{ m_dwPrevSelectedType = dwType; };

	/// @brief	对话框的事件处理器 \n 此方法中调用各自的事件处理方法(On方法)进行调用
	/// @return	void
	/// @param	lId	- 事件发生的ID值
	/// @param	p	- 事件发生对象的父对象指针
	/// @param	we	- 事件值
	void	OnActionEvent(LONG lId, void * p, DWORD we);

	/// @brief	对话框激活/禁用
	/// @return	void
	/// @param	val	- TRUE:激活 / FALSE:禁用
	virtual void	SetActive(BOOL val);

	/// @brief	事件接收 / 处理
	/// @return	DWORD	- 事件值
	/// @param	mouseInfo	- 鼠标控制信息
	virtual DWORD	ActionEvent(CMouse * mouseInfo);

protected:
	//--- 事件处理 ---//
	void	OnClickSearchBtn();										///< 搜索按钮
	void	OnClickSearchAllBtn();									///< 全搜索按钮
	void	OnClickFindTypeBtn(LONG lId, void * p, DWORD we);		///< 搜索类型单选按钮	void	OnClickPageBtn(LONG lId, void * p, DWORD we);			///< 页码按钮
	void	OnEventTypeCombo(LONG lId, void * p, DWORD we);			///< 大分类下拉框
	void	OnEventDetailTypeCombo(LONG lId, void * p, DWORD we);	///< 小分类下拉框
	void	OnEventItemList(LONG lId, void * p, DWORD we);			///< 物品列表
	void	OnEventClassList(LONG lId, void * p, DWORD we);			///< 等级列表
	void	OnEventStallList(LONG lId, void * p, DWORD we);			///< 搜索结果列表
	void	OnClickPageBtn(LONG lId);								///< 页码按钮
	void	OnClickPageUpDonwBtn(LONG lId);							///< 页面上/下按钮
	void	OnClose();												///< 关闭按钮
};
