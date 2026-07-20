#include "stdafx.h"
#include "TopDialog.h"
#include "cWindowManager.h"
#include "WindowIDEnum.h"
#include "ChatManager.h"
#include "./interface/cEditBox.h"
#include "./Interface/cWindowManager.h" 
#include "./Interface/cPushupButton.h"
#include "./Interface/cListDialog.h" 


//liuwei 创建排行窗口 2016-03-20


CTopDialog::CTopDialog()
{
  pDlg=NULL;
  pMunpList=NULL;
  pHeroList=NULL;
  pMoneyList=NULL;
  pWantList=NULL;
}

CTopDialog::~CTopDialog()
{
  pDlg=NULL;
  pMunpList=NULL;
  pHeroList=NULL;
  pMoneyList=NULL;
  pWantList=NULL;
}

void CTopDialog::Linking()
{
	pDlg=WINDOWMGR->GetWindowForID(TOP_LIST_DLG);
	cDialog * pDlg1= (cDialog*)GetTabSheet(0);
	cDialog * pDlg2= (cDialog*)GetTabSheet(1);
	cDialog * pDlg3= (cDialog*)GetTabSheet(2);
	cDialog * pDlg4= (cDialog*)GetTabSheet(3);
	pMunpList =((cListDialog*)pDlg1->GetWindowForID(TOPLIST_MUNP));
	pHeroList =((cListDialog*)pDlg2->GetWindowForID(TOPLIST_HERO));
	pMoneyList =((cListDialog*)pDlg3->GetWindowForID(TOPLIST_MONEY));
	pWantList =((cListDialog*)pDlg4->GetWindowForID(TOPLIST_WANT));
}
void CTopDialog::Add(cWindow * window)
{
	if(window->GetType() == WT_PUSHUPBUTTON)
	{
		AddTabBtn(curIdx1++, (cPushupButton * )window);
	}
	else if(window->GetType() == WT_DIALOG)
	{
		AddTabSheet(curIdx2++, window);
	}
	else
	{
		cTabDialog::Add(window);
	}
}

void CTopDialog::SetTopListInfo(SEND_TOPLIST * pListInfo)
{
	for(int i=0;i<pListInfo->wCount;i++)
	{
		char StrItem[128];
		if(pListInfo->nListType==1)
		{
			sprintf(StrItem,CHATMGR->GetChatMsg(1817),i+1,pListInfo->TopInfo[i].szName,pListInfo->TopInfo[i].nData1,pListInfo->TopInfo[i].nData2);
			pMunpList->AddItem(StrItem,RGBA_MAKE(0,255,0,255));
		}
		else if(pListInfo->nListType==2)
		{
			sprintf(StrItem,CHATMGR->GetChatMsg(1818),i+1,pListInfo->TopInfo[i].szName,pListInfo->TopInfo[i].nData1,pListInfo->TopInfo[i].nData2);
			pHeroList->AddItem(StrItem,RGBA_MAKE(0,255,0,255));
		}
		else if(pListInfo->nListType==3)
		{
			sprintf(StrItem,CHATMGR->GetChatMsg(1819),i+1,pListInfo->TopInfo[i].szName,(int)(pListInfo->TopInfo[i].nData1/10000),pListInfo->TopInfo[i].nData2);
			pMoneyList->AddItem(StrItem,RGBA_MAKE(0,255,0,255));
		}
		else if(pListInfo->nListType==4)
		{
			sprintf(StrItem,CHATMGR->GetChatMsg(1820),i+1,pListInfo->TopInfo[i].szName,pListInfo->TopInfo[i].nData1,pListInfo->TopInfo[i].nData2);
			pWantList->AddItem(StrItem,RGBA_MAKE(255,48,48,255));
		}	

	}

}
