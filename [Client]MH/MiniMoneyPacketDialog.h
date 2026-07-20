
#include "./interface/cDialog.h"

//liuwei 2016-03-09 查看自己钱包功能开发！

class CMoneyPacketDialog : public cDialog
{

  cDialog * p_Dlg;

  cStatic * p_Money;

  cStatic * p_PaoDian;

  cStatic * p_Gold;

public:

  CMoneyPacketDialog();

  virtual ~CMoneyPacketDialog();

  void Linking();

  void SetMoney(long Val);

  void SetGoldMoney(long Val);

  void SetMallMoney(long Val);

};