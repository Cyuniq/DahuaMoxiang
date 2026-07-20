// MHNetwork.cpp: implementation of the CMHNetwork class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MHNetwork.h"
#include "mmsystem.h"
#include "ServerToolDoc.h"
#include "ServerToolView.h"

extern CServerToolView*	g_ServerToolView;

CMHNetwork* gNetwork = NULL;
HMODULE g_hBaseNetworkHandle = NULL;

GLOBALTON(CMHNetwork)

static void GetModuleDirectory(char* outDir, size_t outDirSize)
{
	outDir[0] = 0;
	if( GetModuleFileName(NULL, outDir, (DWORD)outDirSize) == 0 )
		return;

	char* slash = strrchr(outDir, '\\');
	if( slash == NULL )
		slash = strrchr(outDir, '/');
	if( slash )
		*slash = 0;
}

static void GetParentDirectory(const char* inputDir, char* outDir, size_t outDirSize)
{
	strcpy_s(outDir, outDirSize, inputDir);

	char* slash = strrchr(outDir, '\\');
	if( slash == NULL )
		slash = strrchr(outDir, '/');
	if( slash )
		*slash = 0;
}

static BOOL TryLoadBaseNetwork(const char* dllPath, ISC_BaseNetwork** ppBaseNetwork, HMODULE* phModule)
{
	HMODULE hModule = LoadLibraryExA(dllPath, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
	if( hModule == NULL )
		hModule = LoadLibraryA(dllPath);
	if( hModule == NULL )
	{
		LOG("TryLoadBaseNetwork LoadLibrary failed path=%s error=%lu", dllPath, GetLastError());
		return FALSE;
	}

	DllGetClassObject_BaseNetwork pNetFunc =
		(DllGetClassObject_BaseNetwork)GetProcAddress(hModule, "DllGetClassObject");
	if( pNetFunc == NULL )
	{
		LOG("TryLoadBaseNetwork GetProcAddress failed path=%s error=%lu", dllPath, GetLastError());
		FreeLibrary(hModule);
		return FALSE;
	}

	IClassFactory* pClassFactory = NULL;
	HRESULT hr = pNetFunc(CLSID_SC_BASENETWORK_DLL, IID_IClassFactory, (void**)&pClassFactory);
	if( hr != S_OK || pClassFactory == NULL )
	{
		LOG("TryLoadBaseNetwork DllGetClassObject failed path=%s hr=0x%08lx", dllPath, hr);
		FreeLibrary(hModule);
		return FALSE;
	}

	ISC_BaseNetwork* pBaseNetwork = NULL;
	hr = pClassFactory->CreateInstance(NULL, IID_SC_BASENETWORK_DLL, (void**)&pBaseNetwork);
	pClassFactory->Release();
	if( hr != S_OK || pBaseNetwork == NULL )
	{
		LOG("TryLoadBaseNetwork CreateInstance failed path=%s hr=0x%08lx", dllPath, hr);
		SAFE_RELEASE(pBaseNetwork);
		FreeLibrary(hModule);
		return FALSE;
	}

	LOG("TryLoadBaseNetwork loaded path=%s", dllPath);
	*ppBaseNetwork = pBaseNetwork;
	*phModule = hModule;
	return TRUE;
}

CMHNetwork::CMHNetwork()
{
	gNetwork = this;

	m_pBaseNetwork = NULL;
	memset( m_dwConnectionIndex, 0, sizeof(DWORD)*MAX_SERVERSET );
	memset( m_CheckSum, 0, sizeof(BYTE)*MAX_SERVERSET );

	m_hMainWnd = NULL;
}

CMHNetwork::~CMHNetwork()
{
	Release();
}

BOOL CMHNetwork::Init( HWND hWnd )
{
	m_hMainWnd = hWnd;

	char currentDir[MAX_PATH] = {0,};
	char moduleDir[MAX_PATH] = {0,};
	char rootDir[MAX_PATH] = {0,};
	char candidate[MAX_PATH] = {0,};

	GetCurrentDirectory(MAX_PATH, currentDir);
	GetModuleDirectory(moduleDir, sizeof(moduleDir));
	GetParentDirectory(moduleDir, rootDir, sizeof(rootDir));

	sprintf_s(candidate, "%s\\Data\\BaseNetwork.dll", currentDir);
	if( !TryLoadBaseNetwork(candidate, &m_pBaseNetwork, &g_hBaseNetworkHandle) )
	{
		sprintf_s(candidate, "%s\\BaseNetwork.dll", currentDir);
		if( !TryLoadBaseNetwork(candidate, &m_pBaseNetwork, &g_hBaseNetworkHandle) )
		{
			sprintf_s(candidate, "%s\\Data\\BaseNetwork.dll", moduleDir);
			if( !TryLoadBaseNetwork(candidate, &m_pBaseNetwork, &g_hBaseNetworkHandle) )
			{
				sprintf_s(candidate, "%s\\BaseNetwork.dll", moduleDir);
				if( !TryLoadBaseNetwork(candidate, &m_pBaseNetwork, &g_hBaseNetworkHandle) )
				{
					sprintf_s(candidate, "%s\\Mx_Tools\\BaseNetwork.dll", rootDir);
					if( !TryLoadBaseNetwork(candidate, &m_pBaseNetwork, &g_hBaseNetworkHandle) )
					{
						MessageBox(
							NULL,
							"BaseNetwork.dll was not found in ServerTool runtime search paths.",
							"Error",
							MB_OK );
						return FALSE;
					}
				}
			}
		}
	}
	
	//Network �ʱ�ȭ 
	DESC_BASENETWORK Desc;	memset(&Desc,0,sizeof(Desc));
	Desc.wSockEventWinMsgID	= WM_SOCKEVENTMSG;	
	Desc.OnConnect			= OnCon;
	Desc.OnDisconnect		= OnDisCon;
	Desc.ReceivedMsg		= OnRecv;
	
	m_pBaseNetwork->InitNetwork( m_hMainWnd, MAX_SERVERSET, &Desc );

	if( m_pBaseNetwork == NULL )
		return FALSE;
	
	return TRUE;
}

void CMHNetwork::Release()
{
	AllDisconnect();
	SAFE_RELEASE( m_pBaseNetwork );

	if( g_hBaseNetworkHandle )
	{
		FreeLibrary( g_hBaseNetworkHandle );
		g_hBaseNetworkHandle = NULL;
	}
}

BOOL CMHNetwork::ConnectToServer( int serverset, char* ip, WORD port )
{	
	m_dwConnectionIndex[serverset] = m_pBaseNetwork->ConnectToServer(ip,port);
	if( !m_dwConnectionIndex[serverset] )
		return FALSE;

	return TRUE;
}

void CMHNetwork::Disconnect( int serverset )
{
	if( m_dwConnectionIndex[serverset] )
	{
		m_pBaseNetwork->CompulsiveDisconnect( m_dwConnectionIndex[serverset] );
		m_dwConnectionIndex[serverset] = 0;		
	}
}

void CMHNetwork::AllDisconnect()
{
	if( m_pBaseNetwork )
	{
		for( int i = 0; i < MAX_SERVERSET; ++i )
			Disconnect( i );
	}
}

void CMHNetwork::Send( int serverset, MSGROOT* pMsg, int MsgLen )
{
	pMsg->CheckSum = m_CheckSum[serverset]++;
	if( m_dwConnectionIndex[serverset] )
		m_pBaseNetwork->Send( m_dwConnectionIndex[serverset], (char*)pMsg, MsgLen );
}

void CMHNetwork::SendAll( MSGROOT* pMsg, int MsgLen )
{
	for( int i = 0; i < MAX_SERVERSET; ++i )
		Send( i, pMsg, MsgLen );
}

//-------------------------------------------------------------------------------------------------
void OnCon( DWORD dwConIndex )
{	
}

void OnDisCon( DWORD dwConIndex )
{
	for( int i = 0; i < MAX_SERVERSET; ++i )
	{
		if( gNetwork->m_dwConnectionIndex[i] == dwConIndex )
		{
			gNetwork->m_dwConnectionIndex[i] = 0;
			if( g_ServerToolView )
				g_ServerToolView->Disconnect( i );			
			break;
		}
	}
}

void OnRecv( DWORD dwConIndex, char* pMsg, DWORD msglen )
{
	MSGROOT* pTemp = (MSGROOT*)pMsg;

	BOOL bRecv = FALSE;
	for( int i = 0; i < MAX_SERVERSET; ++i )
	{
		if( gNetwork->m_dwConnectionIndex[i] == dwConIndex )
		{
			bRecv = TRUE;
			break;
		}		
	}

	if( g_ServerToolView && bRecv )
		g_ServerToolView->NetworkMsgParse( i, pTemp->Category, pTemp->Protocol, pMsg );
}
