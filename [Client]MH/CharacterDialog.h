// CharacterDialog.h: interface for the CCharacterDialog class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHARACTERDIALOG_H__EF27ABB3_EA18_4466_88E9_4035E3807912__INCLUDED_)
#define AFX_CHARACTERDIALOG_H__EF27ABB3_EA18_4466_88E9_4035E3807912__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "./Interface/cDialog.h"
#include "./Interface/cStatic.h"
#include "./Interface/cGuagen.h"

class CMunpaMarkDialog;
class cStatic;


struct CHARSTATICCTRL
{
	cStatic* munpa;
	cStatic* jikwe;
	cStatic* fame;
	cStatic* badfame;
	cStatic* name;
	cStatic* stage;		// °æÁö
#ifdef _JAPAN_LOCAL_
	cStatic* attrib;
#endif
//	cStatic* job;		// Á÷¾÷
//	cStatic* ideology;	// °¡Ä¡°ü

	cStatic* genGoal;
	cStatic* simmak;
	cStatic* minchub;
	cStatic* cheryuk;
	cStatic* level;
	cStatic* expPercent;		// °ÔÀÌÁö·Î Ç¥½Ã
	cStatic* point;		// ÀÜ¿©Æ÷ÀÎÆ®

	cStatic* meleeattack;	// °ø°Ý·Â
	cStatic* rangeattack;	// °ø°Ý·Â
	cStatic* defense;
//	cStatic* kyeongkong;
//	cStatic* move;
	cStatic* life;
	cStatic* Shield;
	cStatic* naeryuk;
//	cStatic* dok;

	cStatic* spname;
	cStatic* critical;
	cStatic* attackdistance;

	cStatic* reset;       //liuwei ¶¨Òå×ªÉí¿ò 2016-03-10
	cStatic* idx;         //liuwei ¶¨ÒåID¿ò   2016-03-10
	
};

#ifdef _JAPAN_LOCAL_
struct ATTRDEFENCE
{
	ATTRIBUTE_VAL<cStatic*> pStatic;

	void SetValue(WORD attrib,WORD value,DWORD color=0)
	{
		char temp[32];
		sprintf(temp,"%d",value);
		pStatic.GetElement_Val(attrib)->SetStaticText(temp);
		if( color )
			pStatic.GetElement_Val(attrib)->SetFGColor(color);
	}
};

struct ATTROFFENCE
{
	ATTRIBUTE_VAL<cStatic*> pStatic;

	void SetValue(WORD attrib,DWORD valueMin, DWORD valueMax, DWORD color=0)	//SW050920 ¼öÁ¤
	{
		char temp[32];
		sprintf(temp,"%d ~ %d",valueMin, valueMax);
		pStatic.GetElement_Val(attrib)->SetStaticText(temp);
		if( color )
			pStatic.GetElement_Val(attrib)->SetFGColor(color);
	}
};

#else
struct ATTRDEFENCE
{
	ATTRIBUTE_VAL<cStatic*> pStatic;
	ATTRIBUTE_VAL<cGuagen*> pGuage;

	void SetValue(WORD attrib,WORD value,DWORD color=0)
	{
		char temp[32];
		sprintf(temp,"%d%%",value);
		pStatic.GetElement_Val(attrib)->SetStaticText(temp);
		pGuage.GetElement_Val(attrib)->SetValue(value*0.01f);
		if( color )
			pStatic.GetElement_Val(attrib)->SetFGColor(color);
	}
};
#endif


class cGuagen;

class CCharacterDialog  : public cDialog
{
	CHARSTATICCTRL		m_ppStatic;			// °ªÀÌ Ãâ·ÂµÉ º¯¼öµé
	cButton *			m_pPointBtn[MAX_BTN_POINT];
	cButton*			m_pPointMinusBtn[MAX_BTN_POINT];
	int					m_nocoriPoint;
	CMunpaMarkDialog*	m_pMunpaMarkDlg;

	ATTRDEFENCE			m_AttrDefComponent;

#ifdef _JAPAN_LOCAL_
	ATTROFFENCE			m_AttrOffComponent;
#endif

	int					m_MinusPoint;

public:
	CCharacterDialog();
	virtual ~CCharacterDialog();
	virtual void Init(LONG x, LONG y, WORD wid, WORD hei, cImage * basicImage, LONG ID=0);
	void Linking();
	virtual void SetActive( BOOL val );	

	void UpdateData();				// °ÅÀÇ º¯ÇÏÁö ¾Ê´Â°Í
	void UpdateForStageAbility();
	CHARSTATICCTRL * GetCharacterData(){return &m_ppStatic;}
	void RefreshGuildInfo();

	void SetLevel(LEVELTYPE level);
	void SetLife(DWORD life);
	void SetShield(DWORD Shield);
	void SetNaeRyuk(DWORD naeryuk);
	void SetGenGol();
	void SetMinChub();
	void SetCheRyuk();
	void SetSimMek();
	void SetExpPointPercent(float perc);
	void SetAttackRate();
	void SetDefenseRate();
	
	void SetCritical();
	void SetAttackRange();
	void SetFame(FAMETYPE fame);
	void SetBadFame(FAMETYPE badfame);

	void SetPointLeveling(BOOL val, WORD point=0);	
	void OnAddPoint(BYTE whatsPoint);
	void RefreshPointInfo();
	void OnMinusPoint(BYTE whatsPoint);
	
	// RaMa
	void SetMinusPointValue( WORD point )		{	m_MinusPoint = point;	}
	void SetPointLevelingHide();
	void RefreshInfo();

	void SetStage( BYTE Stage );

	void SetReSet(WORD Val); //liuwei 2016-03-10 ÉèÖÃ×ªÉúº¯Êý
	void SetIdx();   //liuwei 2016-03-10 ÉèÖÃIDº¯Êý
};

#endif // !defined(AFX_CHARACTERDIALOG_H__EF27ABB3_EA18_4466_88E9_4035E3807912__INCLUDED_)
