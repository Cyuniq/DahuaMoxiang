#include "Stdafx.h"
#include "LuckerDialog.h"
#include "INTERFACE\cStatic.h"
#include "INTERFACE\cIconDialog.h"
#include "INTERFACE\cIconGridDialog.h"
#include "WindowIDEnum.h"
#include "ItemManager.h"
#include "cScriptManager.h"
#include "DealItem.h"
#include "cWindowManager.h"
#include "MHTimeManager.h"
#include <time.h>

GLOBALTON(CLuckerDialog)

BOOL CLuckerDialog::IsStart;

CLuckerDialog::CLuckerDialog()
{
  IsStart=FALSE;

  m_dwStartTime=0;

  dwCurTime=0;
}
CLuckerDialog::~CLuckerDialog()
{
    m_pLuckerGridDlg=NULL;
}

void CLuckerDialog::Linking()
{
   m_pLuckerGridDlg	= (cIconGridDialog *)GetWindowForID(LUCKER_GRID_ITEM);

   AddItemToGrid();

}

void CLuckerDialog::AddItemToGrid()
{
	cImage tmpImage;

	cImage imgToolTip;
	
	SCRIPTMGR->GetImage( 63, &imgToolTip, PFT_HARDPATH );

	cIcon* pIcon = NULL;

	int LuckerItemIdx=0;

	for(int i=1;i<=ITEMMGR->GetItemLuckerNum();i++)
	{

		pIcon=new cIcon;

		ITEM_LUCKER_INFO* pItem=ITEMMGR->GetItemLuckerInfo(i);

		ITEM_INFO* pInfo = ITEMMGR->GetItemInfo(pItem->ItemIdx);

		if(pInfo)
		{
			pIcon->Init(0,0,DEFAULT_ICONSIZE,DEFAULT_ICONSIZE, ITEMMGR->GetIconImage(pInfo->ItemIdx, &tmpImage),IG_LUCKERITEM_STARTINDEX+LuckerItemIdx++);
			pIcon->SetData(pInfo->ItemIdx);
			pIcon->SetMovable(FALSE);
	        pIcon->SetToolTip( "", RGBA_MAKE(255, 255, 255, 255), &imgToolTip, TTCLR_ITEM_CANEQUIP );
			pIcon->AddToolTipLine(pInfo->ItemName,TTTC_BUYPRICE);	
			m_pLuckerGridDlg->AddIcon(i-1, pIcon);
			
		}

		pIcon=NULL;

		pItem=NULL;

		pInfo=NULL;
	}

}

void CLuckerDialog::Process()
{
	if(IsStart)
	{

	    if( gCurTime - m_dwStartTime >= 300 )	//liuwei  the 1 second run the process!
	    {
		    m_dwStartTime += 300;

			int Pos=random(0,20);

			cDialog * pDlg= WINDOWMGR->GetWindowForID(LUCKERDIALOG);

			if(pDlg)
			{
				cIconGridDialog * m_pGridDlg = (cIconGridDialog*)pDlg->GetWindowForID( LUCKER_GRID_ITEM );

				if(m_pGridDlg)
				{
				  m_pGridDlg->SetCurSelCellPos(Pos);
				}

			}

		}
	}
}
void CLuckerDialog::StartProcess()
{
	IsStart=TRUE;
	DWORD dwCurTime = MHTIMEMGR->GetNewCalcCurTime();
	m_dwStartTime		= dwCurTime - 300;	
}
void CLuckerDialog::EndProcess()
{
   	IsStart=FALSE;
	m_dwStartTime=0;
}
void CLuckerDialog::SendNetWorkMessage()
{
	MSG_DWORD	msg;
	msg.Category = MP_ITEM;
	msg.Protocol = MP_ITEM_LUCKER_SYN;
	msg.dwObjectID = HEROID;
	msg.dwData=1986; //liuwei AuthCode
	NETWORK->Send( &msg, sizeof(msg) );
}
void CLuckerDialog::SetGridSelect(int Pos)
{
   		cDialog * pDlg= WINDOWMGR->GetWindowForID(LUCKERDIALOG);

		if(pDlg)
		{
			cIconGridDialog * m_pGridDlg = (cIconGridDialog*)pDlg->GetWindowForID( LUCKER_GRID_ITEM );

			if(m_pGridDlg)
			{
				if(Pos>=0 && Pos<=19)
				{
				  m_pGridDlg->SetCurSelCellPos(Pos);
				}
			}

		}
}

