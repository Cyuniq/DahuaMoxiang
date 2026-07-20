// DataBase.cpp: implementation of the CDataBase class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "DataBase.h"
#include "NoRegComLoader.h"

#include "Console.h"
#include "Network.h"
#include "CommonDBMsgParser.h"

#include <stdio.h>

BOOL g_bWriteQuery = FALSE;

typedef struct tagDBConnectionConfig
{
	char LoginDBName[64];
	char LoginDBID[64];
	char LoginDBPassword[128];
	char LogDBName[64];
	char LogDBID[64];
	char LogDBPassword[128];
} DBConnectionConfig;

static BOOL LoadDBConnectionConfig(DBConnectionConfig* pConfig);

void ReadDBResultMessage1(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(0,ret,pMessage);	}
void ReadDBResultMessage2(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(1,ret,pMessage);	}
void ReadDBResultMessage3(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(2,ret,pMessage);	}
void ReadDBResultMessage4(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(3,ret,pMessage);	}
void ReadDBResultMessage5(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(4,ret,pMessage);	}
void ReadDBResultMessage6(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(5,ret,pMessage);	}
void ReadDBResultMessage7(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(6,ret,pMessage);	}
void ReadDBResultMessage8(DWORD ret, LPDBMESSAGE pMessage){	ReadDBResultMessage(7,ret,pMessage);	}

void castingdelete(LPVOID pTarget1, LPVOID pTarget2, int nNum);
void WriteMessage(char* pmsg);

#define	WM_DB_MESSAGE  WM_USER+231
extern HWND g_hWnd;
#ifdef _CHINA_LOCAL_		// china
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"

	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"

#elif defined _JAPAN_LOCAL_	// japan
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"

	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"

#elif defined _HK_LOCAL_
#ifdef _TW_LOCAL_			// twaiwan
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"


	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"

#else						// hongkong
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"

	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"
#endif

#elif defined _TL_LOCAL_	// tailand
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"

	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"

#else						// korea
	#define LOGINDBNAME			"MHCMember"
	#define LOGINDBID			"GameSrv"

	#define LOGDBNAME			"MHLog"
	#define LOGDBID				"GameSrv"
#endif

static BOOL ParseDBConfigLine(char* pLine, char* pKey, size_t keyLen, char* pValue, size_t valueLen)
{
	char* pCursor = pLine;
	while(*pCursor == ' ' || *pCursor == '\t')
		++pCursor;

	if(*pCursor == 0 || *pCursor == '\n' || *pCursor == '\r')
		return FALSE;
	if(*pCursor == '#' || *pCursor == ';')
		return FALSE;
	if(*pCursor == '/' && *(pCursor + 1) == '/')
		return FALSE;

	if(sscanf(pCursor, " %63[^=]=%127[^\r\n]", pKey, pValue) != 2)
		return FALSE;

	char* pTrim = pKey;
	while(*pTrim)
	{
		if(*pTrim == ' ' || *pTrim == '\t')
		{
			*pTrim = 0;
			break;
		}
		++pTrim;
	}

	while(*pValue == ' ' || *pValue == '\t')
		++pValue;

	return TRUE;
}

static BOOL LoadDBConnectionConfig(DBConnectionConfig* pConfig)
{
	ZeroMemory(pConfig, sizeof(DBConnectionConfig));

	SafeStrCpy(pConfig->LoginDBName, LOGINDBNAME, sizeof(pConfig->LoginDBName));
	SafeStrCpy(pConfig->LoginDBID, LOGINDBID, sizeof(pConfig->LoginDBID));
	SafeStrCpy(pConfig->LogDBName, LOGDBNAME, sizeof(pConfig->LogDBName));
	SafeStrCpy(pConfig->LogDBID, LOGDBID, sizeof(pConfig->LogDBID));

	FILE* fp = fopen("DBConnectionInfo.txt", "r");
	if(fp == NULL)
	{
		MessageBox(NULL, "DBConnectionInfo.txt is not exist. database initialize will be failed", "DB Config Error", MB_OK | MB_ICONERROR);
		return FALSE;
	}

	char line[256];
	while(fgets(line, sizeof(line), fp))
	{
		char key[64] = {0,};
		char value[128] = {0,};
		if(!ParseDBConfigLine(line, key, sizeof(key), value, sizeof(value)))
			continue;

		if(_stricmp(key, "LoginDBName") == 0)
			SafeStrCpy(pConfig->LoginDBName, value, sizeof(pConfig->LoginDBName));
		else if(_stricmp(key, "LoginDBUser") == 0)
			SafeStrCpy(pConfig->LoginDBID, value, sizeof(pConfig->LoginDBID));
		else if(_stricmp(key, "LoginDBPassword") == 0)
			SafeStrCpy(pConfig->LoginDBPassword, value, sizeof(pConfig->LoginDBPassword));
		else if(_stricmp(key, "LogDBName") == 0)
			SafeStrCpy(pConfig->LogDBName, value, sizeof(pConfig->LogDBName));
		else if(_stricmp(key, "LogDBUser") == 0)
			SafeStrCpy(pConfig->LogDBID, value, sizeof(pConfig->LogDBID));
		else if(_stricmp(key, "LogDBPassword") == 0)
			SafeStrCpy(pConfig->LogDBPassword, value, sizeof(pConfig->LogDBPassword));
	}

	fclose(fp);

	if(pConfig->LogDBID[0] == 0)
		SafeStrCpy(pConfig->LogDBID, pConfig->LoginDBID, sizeof(pConfig->LogDBID));
	if(pConfig->LogDBPassword[0] == 0)
		SafeStrCpy(pConfig->LogDBPassword, pConfig->LoginDBPassword, sizeof(pConfig->LogDBPassword));

	if(pConfig->LoginDBName[0] == 0 || pConfig->LoginDBID[0] == 0 || pConfig->LoginDBPassword[0] == 0)
	{
		MessageBox(NULL, "DBConnectionInfo.txt is missing login DB settings", "DB Config Error", MB_OK | MB_ICONERROR);
		return FALSE;
	}

	if(pConfig->LogDBName[0] == 0 || pConfig->LogDBID[0] == 0 || pConfig->LogDBPassword[0] == 0)
	{
		MessageBox(NULL, "DBConnectionInfo.txt is missing log DB settings", "DB Config Error", MB_OK | MB_ICONERROR);
		return FALSE;
	}

	return TRUE;
}


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////
CDataBase g_DB;

//extern HWND g_hWnd;

BOOL DBTH::Init(DESC_DBTHREAD* pDesc,BOOL bUsingLoginDB)
{
	DBConnectionConfig dbConfig;
	if(LoadDBConnectionConfig(&dbConfig) == FALSE)
		return FALSE;

	static const wchar_t* s_dbDllCandidates[] =
	{
		L".\\DLL\\DBTHREAD.dll",
		L".\\DBTHREAD.dll",
	};
	HRESULT hr = CreateComInstanceFromDllCandidates(
		s_dbDllCandidates,
		sizeof(s_dbDllCandidates) / sizeof(s_dbDllCandidates[0]),
		CLSID_DBTHREAD_DLL,
		IID_DBTHREAD_DLL,
		(void**)&m_pIDB);
	if (FAILED(hr))
	{
		MessageBox(NULL,"Cannot create IID_DBTHREAD_DLL from local DBTHREAD.dll","Error",MB_OK | MB_ICONERROR);
		return FALSE;
	}
	
	BOOL ret = m_pIDB->CreateDBThread(pDesc);
	if (!ret)
	{
		LPSTR pmsg = "can not init db class";
		WriteMessage(pmsg);
		return FALSE;
	} 
	// ����ó�� DBTH ���� ��� ó���� ���� �̺�Ʈ �����Ѵ�.
	// GetCustomEventHandle�� �ִ� ���ڴ� INETWORK ������ DBTH��������� ����
	// �����ߴ� �̺�Ʈ ��ȣ�� ��ġ�Ѵ�.
#ifndef _MONITORINGSERVER
	if (g_Network.GetINet())
		m_pIDB->SetDBMessageEvent( g_Network.GetINet()->GetCustomEventHandle(1) );
#endif
	
	/// �߰��� DBTH(�α���DBTH)
	/*
#ifdef _CHINA_LOCAL_
	if(bUsingLoginDB)
		m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, CHINA_LOGINDBPASSWORD);
	m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, CHINA_LOGDBPASSWORD); 
#else
	if(bUsingLoginDB)
		m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, LOGINDBPASSWORD);
	m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, LOGDBPASSWORD); 
#endif
	*/
	if(bUsingLoginDB)
		m_LoginDB = m_pIDB->MakeNewConnection(dbConfig.LoginDBName, dbConfig.LoginDBID, dbConfig.LoginDBPassword);
	m_LogDB = m_pIDB->MakeNewConnection(dbConfig.LogDBName, dbConfig.LogDBID, dbConfig.LogDBPassword); 

/*
#ifdef _MONITORINGSERVER	// ms, mas, rmtoolserver

#ifdef _CHINA
	if(bUsingLoginDB)
		m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, CHINA_LOGINDBPASSWORD);
	m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, CHINA_LOGDBPASSWORD); 
#else
	if(bUsingLoginDB)
		m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, LOGINDBPASSWORD);
	m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, LOGDBPASSWORD); 
#endif

#else						// server
	if(bUsingLoginDB)
	{
		if( g_pServerSystem->GetNation() == eNATION_CHINA )
			m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, CHINA_LOGINDBPASSWORD);
		else
			m_LoginDB = m_pIDB->MakeNewConnection(LOGINDBNAME, LOGINDBID, LOGINDBPASSWORD);

	}

	if( g_pServerSystem->GetNation() == eNATION_CHINA )
		m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, CHINA_LOGDBPASSWORD); 
	else
		m_LogDB = m_pIDB->MakeNewConnection(LOGDBNAME, LOGDBID, LOGDBPASSWORD); 
#endif
*/

	return TRUE;
}
void DBTH::Release()
{
	if(m_pIDB)
	{
		m_pIDB->Release();
		m_pIDB = NULL;
		m_LoginDB = NULL;
		m_LogDB = NULL;
	}
}

BOOL DBTH::Query(DBQUERY* pQuery)
{
	LPDBFreeQuery pData = (LPDBFreeQuery) m_pIDB->GetDBMessageStackMemory();
	if(!pData)
	{
		return FALSE;
	}
	if(pQuery->dbcontype == eDBCON_LOGIN)
		pData->pCon = m_LoginDB;
	else if(pQuery->dbcontype == eDBCON_LOG)
		pData->pCon = m_LogDB;
	else if(pQuery->dbcontype == eDBCON_ADMIN)
		pData->pCon = m_pIDB->GetAdMinCon();
	else
	{
		ASSERT(0);
	}
	
	sprintf(pData->szBuffer, "%s", 	pQuery->strQuery);
	
	LPDBMESSAGE pTemp = (LPDBMESSAGE) m_pIDB->GetDBMessageMemory();
	if(!pTemp)
	{
		m_pIDB->FreeThisMemory( NULL, pData );
		return FALSE;
	}
	
	pTemp->bFNNo = pQuery->QueryType;									// �������� ������ ����
	pTemp->bNotifyOnlyError = 0;
	pTemp->dwMessageID = pQuery->dwMessageID;							// � ������ ȣ��Ǿ��°� ����
	pTemp->dwID = pQuery->dwID;											// Ư���� ���ǵ��� �ʴ� ��
	pTemp->pData = (LPVOID) pData;
	
	
	m_pIDB->SendMessageDB(pTemp);	//���α׷� ����ÿ� ���⼭ ������

	return TRUE;
}

void DBTH::DeletePointer(LPDBMESSAGE pMessage,DWORD ret)
{			
	m_pIDB->DeleteThisPointer(pMessage->bFNNo,(LPVOID)ret);
	m_pIDB->FreeThisMemory(pMessage,pMessage->pData);
}

//////////////////////////////////////////////////////////////////////////
			
CDataBase::CDataBase()
{
	m_pDB = NULL;
}

CDataBase::~CDataBase()
{
	Release();
}
BOOL CDataBase::AllCleared()
{
	if(m_QueryQueue.GetCount() != 0)
		return FALSE;

	for(DWORD n=0;n<m_MaxDBThreadNum;++n)
	{
		if(m_pDB[n].m_pIDB->GetUnusedDBMemoryNum() != m_SameTimeQueryPerThread)
			return FALSE;
		if(m_pDB[n].m_pIDB->GetUnusedStackMemoryNum() != m_SameTimeQueryPerThread)
			return FALSE;
	}

	return TRUE;
}
void CDataBase::Release()
{
	if(m_pDB)
	{
		while(AllCleared() == FALSE)
		{
			ProcessingQueue();
			ProcessingDBMessage();
			Sleep(50);
		}

		for(DWORD n=0;n<m_MaxDBThreadNum;++n)
			m_pDB[n].Release();
		m_MaxDBThreadNum = 0;
		delete [] m_pDB;
		m_pDB = NULL;
	}
}

DBTH* CDataBase::GetCurDB()
{
	DWORD maxunusedMem = 0;
	DWORD unusedMem;
	int idleThread = -1;
	for(DWORD n=0;n<m_MaxDBThreadNum;++n)
	{
		unusedMem = m_pDB[n].m_pIDB->GetUnusedDBMemoryNum();
		if(unusedMem > maxunusedMem)
		{
			maxunusedMem = unusedMem;
			idleThread = n;
		}
	}

	if(idleThread == -1)
		return NULL;
	return &m_pDB[idleThread];
}

BOOL CDataBase::Init(DWORD MaxDBThread,DWORD MaxSameTimeQuery,BOOL bUsingLoginDB)
{
	DBConnectionConfig dbConfig;
	if(LoadDBConnectionConfig(&dbConfig) == FALSE)
		return FALSE;

	m_QueryPool.Init( MaxSameTimeQuery, MaxSameTimeQuery/4, "QueryPool" );

	DESC_DBTHREAD desc;
	desc.bUsingDLL = TRUE;							// ��Ʈ�� �ι��� DLL ����� ���°�
	desc.bUsingThread = TRUE;						// �����带 ����ϴ°�?
	desc.bUsingEventObject = TRUE;					// �̺�Ʈ ������Ʈ�� ���� ����� ���� �ǰ�..
	
	strcpy(desc.AdminCursor,"Cursor");
	strcpy(desc.AdminID,dbConfig.LoginDBID);
	
	strcpy(desc.ClientCursor ,"Cursor");
	strcpy(desc.ClientID ,dbConfig.LoginDBID);	
	strcpy(desc.AdminPW ,dbConfig.LoginDBPassword);
	strcpy(desc.ClientPW,dbConfig.LoginDBPassword);

	strcpy(desc.DBName,"MHGame");
	
	strcpy(desc.Default_User_account,"Test");
	strcpy(desc.Default_User_guid,"Test");
	strcpy(desc.Default_User_pw,"Test");
	strcpy(desc.Default_User_table,"Test");

	desc.dwDBMessageID =	WM_DB_MESSAGE;			// �޼����� ���� ����� ���� ��� �� �޼��� �Է�

#ifdef _RMTOOL_
	desc.hWndToPostMessage = AfxGetMainWnd()->m_hWnd;
#elif _MONITORINGSERVER
	desc.hWndToPostMessage = GetActiveWindow();
#else
	desc.hWndToPostMessage = g_hWnd;	//GetActiveWindow();	// �޼����� ���� ����� ���� ��� �޼����� ����Ʈ�� ���� �ڵ�
#endif
//	desc.ReadDBResult = ReadDBResultMessage;		// �̺�Ʈ ����� �̿��� ��� ��������ÿ� call�� �Լ�������
	desc.WriteMessage = WriteMessage;				// ���� �޼��� ��½ÿ� �̿��� �Լ�������
	
	desc.dwMessageMaxSize	= 30;		// DBMESSAGE ����ü�� �ִ� ũ�� 

#ifdef _HK_LOCAL_
	m_SameTimeQueryPerThread = 1024;//MaxSameTimeQuery/MaxDBThread;
#else
	m_SameTimeQueryPerThread = 1024;//MaxSameTimeQuery/MaxDBThread;
#endif


	desc.dwNumofMessage		= m_SameTimeQueryPerThread;				// �ִ� ���� ���� (���� )
	desc.dwNumofResult		= 100;//m_SameTimeQueryPerThread;		// select�� ����� �ִ� ���� 
	desc.dwResultMaxSize	= sizeof(QUERYST)*MAX_ROW_NUM;	// select �� �� �ִ� ��� ũ�� 
	desc.dwSizeofStack		= sizeof(DBFreeQuery);		// �Լ����ڸ� ��� ������ ũ��

//	ASSERT(MaxDBThread <= 4);

	m_MaxDBThreadNum = MaxDBThread;
	m_pDB = new DBTH[MaxDBThread];
	for(DWORD n=0;n<m_MaxDBThreadNum;++n)
	{
		if(n==0)	desc.ReadDBResult = ReadDBResultMessage1;
		else if(n==1)	desc.ReadDBResult = ReadDBResultMessage2;
		else if(n==2)	desc.ReadDBResult = ReadDBResultMessage3;
		else if(n==3)	desc.ReadDBResult = ReadDBResultMessage4;
		else if(n==4)	desc.ReadDBResult = ReadDBResultMessage5;
		else if(n==5)	desc.ReadDBResult = ReadDBResultMessage6;
		else if(n==6)	desc.ReadDBResult = ReadDBResultMessage7;
		else if(n==7)	desc.ReadDBResult = ReadDBResultMessage8;

		BOOL rt = m_pDB[n].Init(&desc,bUsingLoginDB);
		ASSERT(rt);
	}

	return TRUE;
}

BOOL CDataBase::AddQueryQueue(DBQUERY* pQuery, BOOL bAddQueueWhenFull)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���
#ifndef _MONITORINGSERVER
	if(g_bWriteQuery)
	{
		FILE* fp = fopen("DB_Query.txt","a+");
		if(fp)
		{
			fprintf(fp,"%s    %s",pQuery->strQuery,GetCurTimeToString());
			fclose(fp);
		}
	}
#endif

	DBTH* pDB = GetCurDB();	//�� �Ѱ��� DB

	if(pDB == NULL)
	{
		m_QueryQueue.AddTail(pQuery);
		return TRUE;
	}
	
	//ť�� ���� ó���� ����Ʈ�� ���� ������ ť�� �ִ´�.
	if( m_QueryQueue.GetCount() )
	{
		m_QueryQueue.AddTail(pQuery);
		return TRUE;
	}

	if(pDB->Query(pQuery) == FALSE)		// ť�� ����ִٸ� ������ ��û�غ���
	{
		if(bAddQueueWhenFull)
			m_QueryQueue.AddTail(pQuery);		// ó���� �ȵǸ� ť�� ����ִ´�.
		else
			return FALSE;
	}
	else
	{
		m_QueryPool.Free(pQuery);	// ������ ó�� �Ǿ��ٸ� Free��Ų��.
	}

	return TRUE;
}

BOOL CDataBase::LoginQuery(BYTE QueryType,DWORD dwMessageID,DWORD ID,char* strQuery, BOOL bAddQueueWhenFull)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���

	DBQUERY* pQuery = m_QueryPool.Alloc();	//
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_LOGIN,QueryType,dwMessageID,strQuery,ID);

	return AddQueryQueue(pQuery);
}

BOOL CDataBase::LoginMiddleQuery(void* pReturnFunc,DWORD ID,char* strQuery,...)
{
	static char temp[4096];
	va_list vl;
	va_start(vl, strQuery);
	vsprintf(temp, strQuery, vl);
	va_end(vl);
	
	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_LOGIN,eQueryType_FreeMiddleQuery,(DWORD)pReturnFunc,temp,ID);

	AddQueryQueue(pQuery);
	return TRUE;

}

BOOL CDataBase::Query(BYTE QueryType,DWORD dwMessageID,DWORD ID,char* strQuery)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���

	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_ADMIN,QueryType,dwMessageID,strQuery,ID);

	AddQueryQueue(pQuery);
	return TRUE;
}

BOOL CDataBase::LogQuery(BYTE QueryType,DWORD dwMessageID,DWORD ID,char* strQuery)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���

	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_LOG,QueryType,dwMessageID,strQuery,ID);

	AddQueryQueue(pQuery);
	return TRUE;
}

BOOL CDataBase::FreeQuery(DWORD dwMessageID, DWORD ID, char* strQuery,...)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���

	static char temp[4096];
	va_list vl;
	va_start(vl, strQuery);
	vsprintf(temp, strQuery, vl);
	va_end(vl);
	
	
	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_ADMIN,eQueryType_FreeQuery,dwMessageID,temp,ID);

	AddQueryQueue(pQuery);
	return TRUE;
}

BOOL CDataBase::FreeLargeQuery(void* pReturnFunc,DWORD ID,char* strQuery,...)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���

	static char temp[4096];
	va_list vl;
	va_start(vl, strQuery);
	vsprintf(temp, strQuery, vl);
	va_end(vl);
	
	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_ADMIN,eQueryType_FreeLargeQuery,(DWORD)pReturnFunc,temp,ID);

	AddQueryQueue(pQuery);
	return TRUE;
}

BOOL CDataBase::FreeMiddleQuery(void* pReturnFunc,DWORD ID,char* strQuery,...)
{
	if(m_pDB == NULL)	return FALSE; // �̹� Release�� ���
	
	static char temp[4096];
	va_list vl;
	va_start(vl, strQuery);
	vsprintf(temp, strQuery, vl);
	va_end(vl);
	
	DBQUERY* pQuery = m_QueryPool.Alloc();
	ASSERT(pQuery);
	pQuery->SetQuery(DBTH::eDBCON_ADMIN,eQueryType_FreeMiddleQuery,(DWORD)pReturnFunc,temp,ID);

	AddQueryQueue(pQuery);
	return TRUE;
}
// �׻� ȣ��Ǿ�� �ϴ� ��
void CDataBase::ProcessingDBMessage()
{
	for(DWORD n=0;n<m_MaxDBThreadNum;++n)
	{
		if( m_pDB[n].m_pIDB )
			m_pDB[n].m_pIDB->ProcessingDBMessage();
	}

//---KES �и��� ó���� �׻� �õ��� ����.
	ProcessingQueue();
/*	
	while(m_QueryQueue.GetCount() != 0)
	{		
		DBQUERY* pQuery = (DBQUERY*)m_QueryQueue.GetHead();
		DBTH* pDB = GetCurDB();		// �� �Ѱ��� DB
		if(pDB == NULL)
			break;

		if(pDB->Query(pQuery))
		{
			m_QueryQueue.RemoveHead();
			m_QueryPool.Free(pQuery);
		}
		else
		{
			break;
		}
	}
*/
}

void CDataBase::ProcessingQueue()
{
	while(m_QueryQueue.GetCount() != 0)
	{	

		DBQUERY* pQuery = (DBQUERY*)m_QueryQueue.GetHead();
		DBTH* pDB = GetCurDB();		// �� �Ѱ��� DB
		if( pDB == NULL ) break;

		if( pDB->Query(pQuery) )
		{
			m_QueryQueue.RemoveHead();
			m_QueryPool.Free(pQuery);
		}
		else
		{
			break;
		}
	}
}

void ReadDBResultMessage(int ThreadNum,DWORD ret, LPDBMESSAGE pMessage)
{
	switch(pMessage->bFNNo)
	{
	case eQueryType_FreeQuery:
		{
			if( ret && g_DBMsgFunc[pMessage->dwMessageID])
				g_DBMsgFunc[pMessage->dwMessageID]((LPQUERY)ret, pMessage);
			g_DB.m_pDB[ThreadNum].DeletePointer(pMessage,ret);
		}
		break;
	case eQueryType_FreeMiddleQuery:
		{
			if( ret && pMessage->dwMessageID)
				((DBMiddleMsgFunc)pMessage->dwMessageID)((LPMIDDLEQUERY)ret, pMessage);
			g_DB.m_pDB[ThreadNum].DeletePointer(pMessage,ret);
		}
		break;
	case eQueryType_FreeLargeQuery:
		{
			if( ret && pMessage->dwMessageID)
				((DBLargeMsgFunc)pMessage->dwMessageID)((LPLARGEQUERY)ret, pMessage);
			g_DB.m_pDB[ThreadNum].DeletePointer(pMessage,ret);
		}
		break;
	default:
		{
			ASSERT(0);
		}
	}
}

#ifdef _MONITORINGSERVER
char* GetCurTimeToString()
{
	static char t[2] = {0,};
	return t;
}
#endif

enum DB_LOG_LEVEL
{
	DB_LOG_LEVEL_INFO = 0,
	DB_LOG_LEVEL_WARN,
	DB_LOG_LEVEL_ERROR
};

static DB_LOG_LEVEL GetDBLogLevel(const char* pmsg)
{
	if( pmsg == NULL )
		return DB_LOG_LEVEL_INFO;

	char lowerMsg[2048] = {0,};
	strncpy(lowerMsg, pmsg, sizeof(lowerMsg)-1);
	_strlwr(lowerMsg);

	if( strstr(lowerMsg, "sqlstate: 08s01") ||
		strstr(lowerMsg, "error") ||
		strstr(lowerMsg, "fail") ||
		strstr(lowerMsg, "invalid") )
	{
		return DB_LOG_LEVEL_ERROR;
	}

	if( strstr(lowerMsg, "warn") ||
		strstr(lowerMsg, "no data") ||
		strstr(lowerMsg, "close error") )
	{
		return DB_LOG_LEVEL_WARN;
	}

	return DB_LOG_LEVEL_INFO;
}

static const char* GetDBLogLevelText(DB_LOG_LEVEL level)
{
	switch(level)
	{
	case DB_LOG_LEVEL_ERROR: return "ERROR";
	case DB_LOG_LEVEL_WARN:  return "WARN";
	default:                 return "INFO";
	}
}

static int GetConsoleLogLevel(DB_LOG_LEVEL level)
{
	switch(level)
	{
	case DB_LOG_LEVEL_ERROR: return 1;
	case DB_LOG_LEVEL_WARN:  return 2;
	default:                 return 4;
	}
}

static void BuildDBLogFilePath(char* outPath, int outPathSize, DB_LOG_LEVEL level, const SYSTEMTIME& time)
{
	const char* levelText = GetDBLogLevelText(level);
#ifdef _MAPSERVER_
	sprintf(outPath, "./Log/DB_%s_LOG_%02d_%4d%02d%02d.txt", levelText, g_pServerSystem->GetMapNum(), time.wYear, time.wMonth, time.wDay);
#else
	sprintf(outPath, "./Log/DB_%s_LOG_%4d%02d%02d.txt", levelText, time.wYear, time.wMonth, time.wDay);
#endif
	outPath[outPathSize - 1] = 0;
}

void  WriteMessage(char* pmsg)
{
	SYSTEMTIME time;
	char szFile[256] = {0,};
	GetLocalTime( &time );

	if( pmsg == NULL )
		return;

	if( strstr(pmsg, "DB INIT OK") )
	{
#ifndef _RMTOOL_
		g_Console.LOG(4, pmsg);
#endif
		return;
	}

	DB_LOG_LEVEL level = GetDBLogLevel(pmsg);
	const char* levelText = GetDBLogLevelText(level);

#ifndef _RMTOOL_
	g_Console.LOG(GetConsoleLogLevel(level), pmsg);
	BuildDBLogFilePath(szFile, sizeof(szFile), level, time);

	FILE* fp = fopen(szFile,"a+");
	if(fp)
	{
		fprintf(fp,"[%s] %s | %s\n", levelText, GetCurTimeToString(), pmsg);
		fclose(fp);
	}
#else
	sprintf( szFile, "./Log/DB_%s_LOG_FORTOOL_%02d_%4d%02d%02d.txt", levelText, g_pServerSystem->GetMapNum(), time.wYear, time.wMonth, time.wDay );
	FILE* fp = fopen(szFile,"a+");
	if(fp)
	{
		fprintf(fp,"[%s | %s | %s] %s\n", __DATE__, __TIME__, levelText, pmsg);
		fclose(fp);
	}
#endif

	char cmp[64] = "SqlState: 08S01";
	if( strstr( pmsg, cmp ) )
	{
#ifndef _MONITORINGSERVER
		SendMessage( g_hWnd, WM_CLOSE, 0, 0 );
//		g_bCloseWindow = TRUE;
#endif
		return;
	}
}



void castingdelete(LPVOID pTarget1, LPVOID pTarget2, int nNum)
{
	switch(nNum)
	{
	case 1:
		delete (DBDATA1*) pTarget1;
		delete (DBDATA1*) pTarget2;
		return;
	case 2:
		delete (DBDATA2*) pTarget1;
		delete (DBDATA2*) pTarget2;
		return;
	case 3:
		delete (DBDATA3*) pTarget1;
		delete (DBDATA3*) pTarget2;
		return;
	case 4:
		delete (DBDATA4*) pTarget1;
		delete (DBDATA4*) pTarget2;
		return;
	case 5:
		delete (DBDATA5*) pTarget1;
		delete (DBDATA5*) pTarget2;
		return;
	case 6:
		delete (DBDATA6*) pTarget1;
		delete (DBDATA6*) pTarget2;
		return;
	case 7:
		delete (DBDATA7*) pTarget1;
		delete (DBDATA7*) pTarget2;
		return;
	case 8:
		delete (DBDATA8*) pTarget1;
		delete (DBDATA8*) pTarget2;
		return;
	case 9:
		delete (DBDATA9*) pTarget1;
		delete (DBDATA9*) pTarget2;
		return;
	case 10:
		delete (DBDATA10*) pTarget1;
		delete (DBDATA10*) pTarget2;
		return;
		
	}
}
