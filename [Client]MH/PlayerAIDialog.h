#ifndef _PLAYER_AI_DIALOG_H_
#define _PLAYER_AI_DIALOG_H_

#include "./Interface/cTabDialog.h"

//liuwei �ڹҿ��� 2016-03-15

class CPlayerAIDialog : public cTabDialog
{

public:

	 CPlayerAIDialog();
	 virtual ~CPlayerAIDialog();
	 virtual void Add(cWindow * window);
	 void Linking();
	 BOOL WriteString(LPCTSTR section, LPCTSTR key, char *stringtoadd, char *filename);
	 DWORD ReadString(char *section, char * key,  char stringtoread[],  char * filename);
	 void OnActionEvent(LONG lId, void * p, DWORD we);
	 void ReadConfigFromIni();
	 void WriteConfigToIni();
};

#endif