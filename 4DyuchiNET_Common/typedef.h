#pragma once

//#include "stdafx.h"
#include "../4DyuchiNET_Common/stdafx.h"

typedef void (*ACCEPTFUNC)(DWORD);
typedef void (*RECVFUNC)(DWORD, char*, DWORD);
typedef void (*DISCONNECTFUNC)(DWORD);
typedef void (*VOIDFUNC)(void);
typedef void (*EVENTCALLBACK)(void);
typedef void (*CONNECTSUCCESSFUNC)(DWORD,void*);
typedef void (*CONNECTFAILFUNC)(void*);

#define	NETDDSC_ENCRYPTION			0x00000001
#define NETDDSC_DEBUG_LOG			0x00000010

typedef WSABUF INET_BUF;

struct PACKET_LIST
{
	char* pMsg;
	DWORD dwLen;
	PACKET_LIST* pNext;
};

enum FLAG_SEND
{
	FLAG_SEND_ENCRYPTION = 0x00000001,
	FLAG_SEND_NOT_ENCRYPTION = 0x00000000
};

struct CUSTOM_EVENT
{
    DWORD		dwPeriodicTime;
	EVENTCALLBACK	pEventFunc;
};

struct DESC_NETWORK
{
    DWORD		dwMaxUserNum;
    DWORD		dwMaxServerNum;
    void		(*OnRecvFromUserTCP)(DWORD dwConnectionIndex,char* pMsg,DWORD dwLength);
    void		(*OnRecvFromServerTCP)(DWORD dwConnectionIndex,char* pMsg,DWORD dwLength);
    void		(*OnAcceptUser)(DWORD dwConnectionIndex);
    void		(*OnAcceptServer)(DWORD dwConnectionIndex);
    void		(*OnDisconnectUser)(DWORD dwConnectionIndex);
    void		(*OnDisconnectServer)(DWORD dwConnectionIndex);
    DWORD		dwServerMaxTransferSize;
    DWORD		dwUserMaxTransferSize;
    DWORD		dwServerBufferSizePerConnection;
    DWORD		dwUserBufferSizePerConnection;
    DWORD		dwMainMsgQueMaxBufferSize;
	DWORD		dwConnectNumAtSameTime;
    DWORD		dwFlag;
    DWORD		dwCustomDefineEventNum;
	
    CUSTOM_EVENT*	pEvent;
};
