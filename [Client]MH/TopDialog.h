
#include "./Interface/cTabDialog.h"
#include "./Interface/cDialog.h"
#include "./Interface/cListDialog.h"

//liuwei 游戏排行开发 2016-03-20

class CTopDialog : public cTabDialog
{
  
	cDialog  * pDlg;
	cListDialog * pMunpList;
	cListDialog * pHeroList;
	cListDialog * pMoneyList;
	cListDialog * pWantList;

public :

	CTopDialog();

	virtual ~CTopDialog();

	virtual void Add(cWindow * window);

	void Linking();

	void SetTopListInfo(SEND_TOPLIST* pListInfo);

};