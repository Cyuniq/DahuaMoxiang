#include "stdafx.h"
#include "MiniMoneyPacketDialog.h"
#include "WindowIDEnum.h"
#include "cWindowManager.h"

//liuwei 2014-11-10 查看自己钱包功能开发！

CMoneyPacketDialog::CMoneyPacketDialog()
{
  p_Dlg=NULL;

  p_Money=NULL;

  p_PaoDian=NULL;

  p_Gold=NULL;
}
CMoneyPacketDialog::~CMoneyPacketDialog()
{
  p_Dlg=NULL;

  p_Money=NULL;

  p_PaoDian=NULL;

  p_Gold=NULL;
}

void CMoneyPacketDialog::Linking()
{
   
	p_Dlg = WINDOWMGR->GetWindowForID( MONEYPACKETDIALOG );

	p_Money=(cStatic*)GetWindowForID(MONEYPACKET_MONEY);

	p_PaoDian=(cStatic*)GetWindowForID(MONEYPACKET_PAODIAN);

	p_Gold=(cStatic*)GetWindowForID(MONEYPACKET_GOLD);

}

void CMoneyPacketDialog::SetGoldMoney(long Val)
{
	p_Gold->SetStaticText(AddComma(Val));

	p_Gold->SetAlign(TXT_RIGHT);
}
void CMoneyPacketDialog::SetMallMoney(long Val)
{
	p_PaoDian->SetStaticText(AddComma(Val));

	p_PaoDian->SetAlign(TXT_RIGHT);
}
void CMoneyPacketDialog::SetMoney(long Val)
{
	p_Money->SetStaticText(AddComma(Val));

	p_Money->SetAlign(TXT_RIGHT);
}

