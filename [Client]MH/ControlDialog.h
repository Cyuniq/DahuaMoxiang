#include "./interface/cDialog.h"

class CControlDialog:public cDialog
{
	DWORD  m_LastTime;

public:

	CControlDialog();             //liuwei 功能界面主窗口定义 2016-03-08

    virtual  ~CControlDialog();

	void Linking();

	BOOL OnActionEvent(LONG lId, void* p, DWORD we);  //liuwei 事件驱动函数定义 2016-03-09

};