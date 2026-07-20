#ifndef _OPTIONDIALOG_H
#define _OPTIONDIALOG_H


#include "./Interface/cTabDialog.h"
#include "OptionManager.h"

//class cButton;
class cButton;
class cStatic;

class COptionDialog : public cTabDialog
{
protected:

	sGAMEOPTION		m_GameOption;
//	cButton*		m_pBtnPreview;
	cStatic*		m_pResolutionLabel;
	cStatic*		m_pResolutionValue;
	cButton*		m_pResolutionPrevBtn;
	cButton*		m_pResolutionNextBtn;
	int				m_nResolutionSelectIndex;

protected:

	void UpdateData( BOOL bSave );
	void EnsureResolutionControls();
	void UpdateResolutionDisplay();
	void ApplySelectedResolution();
public:

	COptionDialog();
	virtual ~COptionDialog();

	virtual void Add(cWindow * window);
	virtual void SetActive(BOOL val);

	void Linking();
	void OnActionEvent(LONG lId, void * p, DWORD we);

	void DisableGraphicTab(BOOL bDisable);

#ifndef _JAPAN_LOCAL_	
	// 2005.12.28�� �߰� �� On/Off
	int GetEffectSnow() { return m_GameOption.nEffectSnow;}
#endif
};





#endif
