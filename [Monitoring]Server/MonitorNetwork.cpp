// MonitorNetwork.cpp: implementation of the CMonitorNetwork class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "MonitorNetwork.h"
#include "MSSystem.h"
#include "MonitorServerTable.h"
#include "NoRegComLoader.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
GLOBALTON(CMonitorNetwork)

namespace
{
	void BuildPathCandidate(wchar_t* buffer, size_t bufferCount, const wchar_t* basePath, const wchar_t* suffix)
	{
		if (buffer == NULL || bufferCount == 0)
			return;

		buffer[0] = 0;
		if (basePath == NULL || suffix == NULL)
			return;

		_snwprintf(buffer, bufferCount - 1, L"%s%s", basePath, suffix);
		buffer[bufferCount - 1] = 0;
	}

	void TrimFileName(wchar_t* path)
	{
		if (path == NULL)
			return;

		wchar_t* lastSlash = wcsrchr(path, L'\\');
		if (lastSlash != NULL)
			lastSlash[1] = 0;
	}
}

CMonitorNetwork::CMonitorNetwork()
{
	CoInitialize(NULL);
	m_pINet = NULL;
	m_hINetworkModule = NULL;
}

CMonitorNetwork::~CMonitorNetwork()
{
	CoUninitialize();
}
void CMonitorNetwork::Release()
{
	if(m_pINet)
	{
		m_pINet->Release();
		m_pINet = NULL;
	}

	if (m_hINetworkModule != NULL)
	{
		FreeLibrary(m_hINetworkModule);
		m_hINetworkModule = NULL;
	}
}


BOOL CMonitorNetwork::Init(DESC_NETWORK * desc)
{
	wchar_t currentDir[MAX_PATH] = {0,};
	wchar_t exeDir[MAX_PATH] = {0,};
	wchar_t dllCurrentDir[MAX_PATH] = {0,};
	wchar_t dllCurrentRoot[MAX_PATH] = {0,};
	wchar_t dllExeDir[MAX_PATH] = {0,};
	wchar_t dllExeRoot[MAX_PATH] = {0,};
	wchar_t dllExeSiblingMxServer[MAX_PATH] = {0,};

	GetCurrentDirectoryW(MAX_PATH, currentDir);
	GetModuleFileNameW(NULL, exeDir, MAX_PATH);
	TrimFileName(exeDir);

	BuildPathCandidate(dllCurrentDir, MAX_PATH, currentDir, L"\\DLL\\INetwork.dll");
	BuildPathCandidate(dllCurrentRoot, MAX_PATH, currentDir, L"\\INetwork.dll");
	BuildPathCandidate(dllExeDir, MAX_PATH, exeDir, L"INetwork.dll");
	BuildPathCandidate(dllExeRoot, MAX_PATH, exeDir, L"DLL\\INetwork.dll");
	BuildPathCandidate(dllExeSiblingMxServer, MAX_PATH, exeDir, L"..\\Mx_Server\\DLL\\INetwork.dll");

	const wchar_t* dllCandidates[] =
	{
		dllCurrentDir,
		dllCurrentRoot,
		dllExeRoot,
		dllExeDir,
		dllExeSiblingMxServer
	};

	HRESULT hr = CreateComInstanceFromDllCandidatesKeepModule(
		dllCandidates,
		sizeof(dllCandidates) / sizeof(dllCandidates[0]),
		CLSID_4DyuchiNET,
		IID_4DyuchiNET,
		(void**)&m_pINet,
		&m_hINetworkModule);
	if (FAILED(hr))
		return FALSE;
	if(!m_pINet->CreateNetwork(desc))
		return FALSE;

	return TRUE;
}

void CMonitorNetwork::ConnectToMAS()
{
	m_pINet->ConnectToServerWithServerSide(MServerTable->m_pMASInfo->szIPForServer,MServerTable->m_pMASInfo->wPortForServer, CMSSystem::OnConnectMASSuccess, CMSSystem::OnConnectMASFail,(void*)MServerTable->m_pMASInfo);
}

BOOL CMonitorNetwork::StartServer(WORD type)
{
	if(type == TYPE_MAS)
	{
		char *szServerIP = MServerTable->m_pMASInfo->szIPForServer;
		WORD ServerPort = MServerTable->m_pMASInfo->wPortForServer;

		char *szUserIP = MServerTable->m_pMASInfo->szIPForUser;
		WORD UserPort = MServerTable->m_pMASInfo->wPortForUser;

		if(!m_pINet->StartServerWithServerSide(szServerIP,ServerPort))
			return FALSE;

		if(!m_pINet->StartServerWithUserSide(szUserIP,UserPort))
			return FALSE;
	}
	else if( type == TYPE_MS )
	{
		char *szServerIP = MServerTable->m_pMSInfo->szIPForServer;
		WORD ServerPort = MServerTable->m_pMSInfo->wPortForServer;

		if(!m_pINet->StartServerWithServerSide(szServerIP,ServerPort))
			return FALSE;
	}
	else if( type == TYPE_RMS )
	{
		char *szUserIP = MServerTable->m_pMASInfo->szIPForUser;
		WORD UserPort = MServerTable->m_pMASInfo->wPortForUser+1;

		if(!m_pINet->StartServerWithUserSide(szUserIP,UserPort))
			return FALSE;

		//-------------------�ӽ� �ϵ� �ڵ�-------------
//		if(!m_pINet->StartServerWithUserSide("211.233.23.199", 14602))
//			return FALSE;

	}
	return TRUE;
}

//only ms
void CMonitorNetwork::SendToMapServer(DWORD dwConnectionIdx, char* msg, DWORD size)
{
	m_pINet->SendToServer(dwConnectionIdx, msg, size, FLAG_SEND_NOT_ENCRYPTION);
}
void CMonitorNetwork::SendToMapServerAll(char* msg, DWORD size)
{
	MServerTable->m_InfoTable.SetPositionHead();
	MSERVERINFO * info = NULL;
	while(info = (MSERVERINFO *)MServerTable->m_InfoTable.GetData())
	{
		if(MServerTable->GetMASInfo() != info)
		m_pINet->SendToServer(info->dwConnectionIndex, msg, size, FLAG_SEND_NOT_ENCRYPTION);
	}
}
void CMonitorNetwork::SendToMAS(char* msg, DWORD size)
{
	m_pINet->SendToServer(MServerTable->GetMASInfo()->dwConnectionIndex, msg, size, FLAG_SEND_NOT_ENCRYPTION);
}

//only mas
void CMonitorNetwork::SendToMC(DWORD dwConnectionIdx, char* msg, DWORD size)
{
	m_pINet->SendToUser(dwConnectionIdx, msg, size, FLAG_SEND_NOT_ENCRYPTION);
}
void CMonitorNetwork::SendToMS(DWORD dwConnectionIdx, char* msg, DWORD size)
{
	m_pINet->SendToServer(dwConnectionIdx, msg, size, FLAG_SEND_NOT_ENCRYPTION);
}
void CMonitorNetwork::SendToMSAll(char* msg, DWORD size)
{
	MServerTable->m_InfoTable.SetPositionHead();
	MSERVERINFO * info = NULL;
	while(info = (MSERVERINFO *)MServerTable->m_InfoTable.GetData())
	{
		m_pINet->SendToServer(info->dwConnectionIndex, msg, size, FLAG_SEND_NOT_ENCRYPTION);
	}
}

void CMonitorNetwork::GetUserAddress(DWORD dwConnectionIndex, char* ip, WORD * port)
{
	m_pINet->GetUserAddress(dwConnectionIndex, ip, port);
}
