
#if !defined(AFX_PLAYERINFODIALOG_H__DBA8F3D4_D724_47CC_AB85_FB6382D443FD__INCLUDED_)
#define AFX_PLAYERINFODIALOG_H__DBA8F3D4_D724_47CC_AB85_FB6382D443FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "CharacterDialog.h"
#include "WearedExDialog.h"
#include "Item.h"

class CPlayer;

class CPlayerInfoDialog: public cDialog
{
public:

	CHARSTATICCTRL		m_ppStatic;	

	CMunpaMarkDialog*	m_pMunpaMarkDlg;

	ATTRDEFENCE			m_AttrDefComponent;

public:
	CPlayerInfoDialog(void);

	virtual ~CPlayerInfoDialog(void);

	virtual void Init(LONG x, LONG y, WORD wid, WORD hei, cImage * basicImage, LONG ID=0);
	virtual void SetActive( BOOL val );
	void Linking();

	void SetLevel(LEVELTYPE level);
	void SetLife(CPlayer* pPlayer);
	void SetShield(DWORD Shield);
	void SetNaeRyuk(DWORD naeryuk);
	void SetGenGol(WORD resVal);
	void SetMinChub(WORD resVal);
	void SetCheRyuk(WORD resVal);
	void SetSimMek(WORD resVal);
	void SetExpPointPercent(float perc);
	void SetAttackRate();
	void SetDefenseRate(WORD value);

	void SetCritical(DWORD resVal1);
	void SetAttackRange(WORD val);
	void SetFame(FAMETYPE fame);
	void SetBadFame(FAMETYPE badfame);
	void SetStage( BYTE Stage );
	void SetReStage(BYTE ReStage);  //liuwei 2016-09-06 查看属性设置转生信息
	void SetIdx(DWORD Idx);         //liuwei 2014-09-06 查看属性设置Id信息
};

#endif