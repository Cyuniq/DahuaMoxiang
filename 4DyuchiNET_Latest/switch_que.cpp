//#define _WIN32_WINNT 0x0500

#include "switch_que.h"
#include "quemanager.h"
#include <process.h>

// Added by chan78 at 2002/07/22
HANDLE	g_hSwitchQueueThread = NULL;
HANDLE	g_hProcessComplete;
HANDLE	g_hEventMustSwitch[2];
HANDLE	g_hSwitchHandle = NULL;
DWORD	g_dwSwitchQueCSNum = 0;
DWORD	g_dwSwitchEnable = 0;
CRITICAL_SECTION*	g_csSwitchQue = NULL;
UINT WINAPI			SwitchQueThread(LPVOID lpVoid);

BOOL EnterSwitchQue();
void LeaveSwitchQue();

// Modified by chan78 at 2002/07/22
BOOL StartSwitchQueThread(HANDLE hMsgHandle,DWORD dwWorkerThreadNum)
{
	g_dwSwitchQueCSNum = dwWorkerThreadNum;
	g_hSwitchHandle = hMsgHandle;

	UINT	ThreadID;

	g_hEventMustSwitch[0]	=	CreateEvent(NULL,FALSE,FALSE,NULL);
	g_hEventMustSwitch[1]	=	CreateEvent(NULL,FALSE,FALSE,NULL);
	g_hProcessComplete		=	CreateEvent(NULL,FALSE,FALSE,NULL);
	

	g_hSwitchQueueThread = (HANDLE)_beginthreadex(NULL,NULL,SwitchQueThread,(LPVOID)hMsgHandle,NULL,&ThreadID);

	if (0xffffffff == (DWORD)g_hSwitchQueueThread)
	{
		MessageBox(NULL,"Fail to Create SwitchThread","Error",NULL);
		return FALSE;
	}

	SetThreadPriority(g_hSwitchQueueThread,THREAD_PRIORITY_HIGHEST);

	g_csSwitchQue = new CRITICAL_SECTION[g_dwSwitchQueCSNum];
	if(g_csSwitchQue == NULL)
	{
		MessageBox(NULL,"Fail to alloc switch critical sections","Error",NULL);
		return FALSE;
	}

	for (DWORD i=0; i<g_dwSwitchQueCSNum; i++)
	{
		InitializeCriticalSectionAndSpinCount(&g_csSwitchQue[i],1000);

	}
	return TRUE;

}

// Modified by chan78 at 2002/07/22
void EndSwitchQueThread()
{
	SetEvent(g_hEventMustSwitch[1]);

	WaitForSingleObject(g_hSwitchQueueThread,INFINITE);

	CloseHandle(g_hEventMustSwitch[0]);
	CloseHandle(g_hEventMustSwitch[1]);
	CloseHandle(g_hProcessComplete);
	CloseHandle(g_hSwitchQueueThread);
	g_hSwitchQueueThread = NULL;

	for (DWORD i=0; i<g_dwSwitchQueCSNum; i++)
		DeleteCriticalSection(&g_csSwitchQue[i]);

	delete [] g_csSwitchQue;
	g_csSwitchQue = NULL;
}

UINT WINAPI SwitchQueThread(LPVOID lpVoid)
{
		
	DWORD				dwMsgNum;
	HANDLE*				pEvent;
	CRITICAL_SECTION*	pcsSwitchQue;
	DWORD	count;


	pEvent = g_hEventMustSwitch;
	while(TRUE)
	{
		DWORD waitResult = WaitForMultipleObjects(2, pEvent, FALSE, INFINITE);
		if(waitResult != WAIT_OBJECT_0)
			break;

		pcsSwitchQue = g_csSwitchQue;
		for(count = 0; count < g_dwSwitchQueCSNum; ++count)
		{
			EnterCriticalSection(&pcsSwitchQue[count]);
		}

		dwMsgNum = g_pQueManager->GetWritableQue()->GetMsgNum();
		if(dwMsgNum)
		{
			CMsgQue* pWritable = g_pQueManager->m_pWritableQue;
			g_pQueManager->m_pWritableQue = g_pQueManager->m_pReadableQue;
			g_pQueManager->m_pReadableQue = pWritable;
		}

		for(count = g_dwSwitchQueCSNum; count > 0; --count)
		{
			LeaveCriticalSection(&pcsSwitchQue[count - 1]);
		}

		if(dwMsgNum == 0)
			continue;

		SetEvent(g_hSwitchHandle);
		if(WaitForSingleObject(g_hProcessComplete, INFINITE) != WAIT_OBJECT_0)
			break;
	}
	_endthreadex(0);
	return 0;
}
