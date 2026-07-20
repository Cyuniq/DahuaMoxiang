#ifndef _LUCKERDIALOG_
#define _LUCKERDIALOG_

#include "./interface/cDialog.h"

class cStatic;
class CItem;
class cIconDialog;
class cIconGridDialog;

#define LUCKERMGR USINGTON(CLuckerDialog)

class CLuckerDialog : public cDialog
{
	cIconGridDialog *	m_pLuckerGridDlg;

	DWORD	m_dwStartTime;

	static BOOL    IsStart;

public:


	DWORD dwCurTime;

	CLuckerDialog();

	virtual ~CLuckerDialog();

     void Linking();

	 void AddItemToGrid();

	 void Process();

	 void StartProcess();

	 void EndProcess();

	 void SendNetWorkMessage();

	 void SetGridSelect(int Pos);


};
EXTERNGLOBALTON(CLuckerDialog)
#endif //