
#if !defined(AFX_PLAYEREQUIPDIALOG_H__DBA8F3D4_D724_47CC_AB85_FB6382D443FD__INCLUDED_)
#define AFX_PLAYEREQUIPDIALOG_H__DBA8F3D4_D724_47CC_AB85_FB6382D443FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000



#pragma once
#include "CharacterDialog.h"
#include "WearedExDialog.h"
#include "Item.h"
class CPlayer;
class CPlayerEquipDialog: public cIconDialog
{
public:
	CPlayerEquipDialog();
	virtual ~CPlayerEquipDialog();
	virtual void Init(LONG x, LONG y, WORD wid, WORD hei, cImage * basicImage, LONG ID=0);
	virtual void SetActive( BOOL val );
	void Linking();
	BOOL AddItem(CItem* pItem);
	BOOL DeleteItem(CItem** ppItem);
private:
	CWearedExDialog* m_pHeroWearDlg;
};

#endif