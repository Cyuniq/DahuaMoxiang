//////////////////////////////////////////////////////////////////////
// Coolwater.Fire version 2001.1.15
// Ultimate Database Gasoline Engine
// If it does not work correctly, plz enter www.coolwater.fire.com 
// 
// programed by Park Sung Jun 
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DB_H__1E9DC62E_BDF3_4845_B9CC_EE225C7914D5__INCLUDED_)
#define AFX_DB_H__1E9DC62E_BDF3_4845_B9CC_EE225C7914D5__INCLUDED_

#pragma once

#include "stdafx.h"
#include <sql.h>
#include <sqlext.h>
#include <initguid.h>

///////////////////////////////////////////////////////////////////////////////////////////////////////
/* 注意!!!!!!!!!!!!!!!!!!!!!!
	下面 define 的值，改变这个值并不会使实际值改变。
	实际值在 DLL 内部静态定义，因此不可更改。
	这是因为根据查询结果分配内存的部分同时包含静态的和动态的两种。
*/

#pragma pack(push, 1)



#define STR_LEN 256
#define MSG_BUF_SIZE 256
#define MAX_LENGTH_QUERY 3072
#define MAX_COL_LENGTH 17	//普通列内容的最大长度 
#define MAX_COL_NAME_LENGTH 24	//普通列名的最大长度 
#define	MAX_NUM_SQL_CONNECTION			5
#define MAX_COL_NUM 60 // 查询结果的最大列数 
#define MAX_ROW_NUM 100 // 一次查询中最大读取的记录数 

#define MAX_LARGECOL_LENGTH 6144	//普通列内容的最大长度 
#define MAX_LARGECOL_NUM 20 // 查询结果的最大列数 

#define MAX_MIDDLECOL_LENGTH 311	//普通列内容的最大长度 
#define MAX_MIDDLECOL_NUM 20 // 查询结果的最大列数
#define MAX_MIDDLEROW_NUM 20 // 一次查询中最大读取的记录数 



///////////////////////////////////////////////////////////////////////////////////////////////////////

typedef void (*VOIDFUNC)(void);

// 线程利用用结构体
typedef struct {
	DWORD				dwMessageID;		// 消息唯一ID，即处理编号。
	BOOL				bNotifyOnlyError;	// 若此值为真，则执行该函数后仅在发生错误时通知
	LPVOID				pData;				// 想要处理的输入数据指针
	BYTE				bFNNo;				// 函数编号..终究还是用了这种拙劣的方法..-_-;;
	DWORD				dwResult;			// 根据需要使用此值。

	DWORD				dwID;
} DBMESSAGE, *LPDBMESSAGE;

struct DESC_DBTHREAD
{
	BYTE		bUsingThread;
	BYTE		bUsingDLL;
	BYTE		bUsingEventObject;
	HWND		hWndToPostMessage;
    void		(*ReadDBResult)(DWORD ret,  LPDBMESSAGE pMessage);
	void		(*WriteMessage)(char* pmsg);
	
	DWORD		dwMessageMaxSize;		// DBMESSAGE 结构体的最大大小
	DWORD		dwNumofMessage;			// 最大同时查询数 
	DWORD		dwResultMaxSize;		// 查询结果的最大大小(select语句)
	DWORD		dwNumofResult;			// 查询结果的最大数量  (select语句)
	DWORD		dwSizeofStack;			// 查询时输入参数的内存大小 
	DWORD		dwDBMessageID;

	char		Default_User_table[128];
	char		Default_User_account[128];
	char		Default_User_pw[128];
	char		Default_User_guid[128];
	char		AdminID[128];
	char		ClientID[128];
	char		AdminPW[128];
	char		ClientPW[128];
	char		DBName[128];
	char		AdminCursor[128];
	char		ClientCursor[128];

};



typedef struct {
	LPDBMESSAGE	lpDBMessage;
	DWORD		Ret;
} DBRESULTMESSAGE, *LPDBRESULTMESSAGE;



typedef struct
{
	char Data1[MAX_COL_LENGTH];
} DBDATA1, *LPDATA1;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
} DBDATA2, *LPDATA2;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
} DBDATA3, *LPDATA3;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
} DBDATA4, *LPDATA4;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
} DBDATA5, *LPDATA5;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
	char Data6[MAX_COL_LENGTH];
} DBDATA6, *LPDATA6;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
	char Data6[MAX_COL_LENGTH];
	char Data7[MAX_COL_LENGTH];
} DBDATA7, *LPDATA7;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
	char Data6[MAX_COL_LENGTH];
	char Data7[MAX_COL_LENGTH];
	char Data8[MAX_COL_LENGTH];
} DBDATA8, *LPDATA8;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
	char Data6[MAX_COL_LENGTH];
	char Data7[MAX_COL_LENGTH];
	char Data8[MAX_COL_LENGTH];
	char Data9[MAX_COL_LENGTH];
} DBDATA9, *LPDATA9;
typedef struct
{
	char Data1[MAX_COL_LENGTH];
	char Data2[MAX_COL_LENGTH];
	char Data3[MAX_COL_LENGTH];
	char Data4[MAX_COL_LENGTH];
	char Data5[MAX_COL_LENGTH];
	char Data6[MAX_COL_LENGTH];
	char Data7[MAX_COL_LENGTH];
	char Data8[MAX_COL_LENGTH];
	char Data9[MAX_COL_LENGTH];
	char Data10[MAX_COL_LENGTH];
} DBDATA10, *LPDATA10;

typedef struct
{
	TCHAR	szDBName[STR_LEN];			// data source name, configured through control panel
	TCHAR	szID[STR_LEN];				// Login user name
	TCHAR	szPW[STR_LEN];				// Login user password
	SQLHDBC	hDBC;						// handle to an ODBC database connection
	HSTMT	hStmt;						// an ODBC statement handle, for use with SQLExecDirect
	TCHAR	szCursorName[STR_LEN];		// 光标名 
	int		nCursorNum;					// 当前光标位置
	HSTMT	hScrollStmt;
} DBCON, *LPDBCON;

// 自由查询语句执行时返回的指针结构体 
typedef struct
{
	UCHAR   Data[MAX_COL_NUM][MAX_COL_LENGTH];  // Results Data Array
	SDWORD  Length[MAX_COL_NUM];			// Results Data Length Array
	int		nNum;							// 列数 
} QUERYST, *LPQUERY;
// 自由查询语句执行时返回的指针结构体 
typedef struct
{
	UCHAR   Data[MAX_LARGECOL_NUM][MAX_LARGECOL_LENGTH];  // Results Data Array
	SDWORD  Length[MAX_LARGECOL_NUM];			// Results Data Length Array
	int		nNum;							// 列数 
} LARGEQUERYST, *LPLARGEQUERY;
// 自由查询语句执行时返回的指针结构体 
typedef struct
{
	UCHAR   Data[MAX_MIDDLECOL_NUM][MAX_MIDDLECOL_LENGTH];  // Results Data Array
	SDWORD  Length[MAX_MIDDLECOL_NUM];			// Results Data Length Array
	int		nNum;							// 列数 
} MIDDLEQUERYST, *LPMIDDLEQUERY;
// 内存动态分配用查询结构体
typedef struct
{
	int		nNum;							// 列数 
	LPVOID	pData;
	LPVOID	pLength;
} QUERYDA, *LPQUERYDA;

typedef struct
{
	UCHAR	 szData[MAX_COL_LENGTH];
} DBSTRING, *LPDBSTRING;

typedef struct
{
	SDWORD	 pLeng;
} DBSDWORD, *LPDBSDWORD;

typedef struct
{
	int			nNumData;
	int			nColNum;
	LPVOID		pData[MAX_ROW_NUM];
	SQLSMALLINT QueryType[MAX_COL_NUM];
} BINDST, *LPBIND;

typedef struct
{
	UCHAR		Data[MAX_COL_NUM][MAX_COL_LENGTH];  // Results Data Array
	SDWORD		Length[MAX_COL_NUM];				// Results Data Length Array
	SDWORD		LengthRead[MAX_COL_NUM];			// Results Data Length Array
} ROWWISEBIND, *LPROWWISEBIND;


// 线程用参数结构体 
typedef struct
{
	LPDBCON pCon;
	char	szBuffer[MAX_LENGTH_QUERY];
	DWORD	dwNumRow;
} DBFreeQuery, *LPDBFreeQuery;
typedef struct
{
	LPDBCON pCon;
	char	szTable[MAX_COL_NAME_LENGTH];
	DWORD	dwValue;
	char	lpCol[MAX_COL_NAME_LENGTH];
	SQLSMALLINT	sqltype;
} DBSingleQuery, *LPDBSingleQuery;
typedef struct
{
	LPDBCON pCon;
	char	szBuffer[MAX_LENGTH_QUERY];
	LPBIND	lpBind;
	int		StSize;
	SQLSMALLINT	sqlType;
	int		rowset;
} DBGenerateResultSet, *LPDBGenerateResultSet;
typedef struct
{
	LPDBCON pCon;
	char	szQuery[MAX_LENGTH_QUERY];
} DBExcuteIUD, *LPDBExcuteIUD;
typedef struct
{
	LPDBCON pCon;
	char	szTableName[MAX_COL_NAME_LENGTH];
	char	lpCol[MAX_COL_NAME_LENGTH];
	char	lpValue[MAX_COL_LENGTH];
	char	DestCol[MAX_COL_NAME_LENGTH];
	char	DestValue[MAX_COL_LENGTH];
} DBUpdateRecord, *LPDBUpdateRecord;
typedef struct
{
	LPDBCON pCon;
	char	szTableName[MAX_COL_NAME_LENGTH];
	char	lpCol[MAX_COL_NAME_LENGTH];
	char	lpValue[MAX_COL_LENGTH];
} DBDeleteRecord, *LPDBDeleteRecord;
typedef struct
{
	LPDBCON pCon;
	char	szTableName[MAX_COL_NAME_LENGTH];
	LPVOID	lpCol;
	LPVOID	lpValue;
	BYTE	bNumData;
} DBInsertRecord, *LPDBInsertRecord;
typedef struct
{
	LPDBCON pCon;
	char	szTableName[MAX_COL_NAME_LENGTH];
	char	pColID[MAX_COL_NAME_LENGTH];
	char	pColPW[MAX_COL_NAME_LENGTH];
	char	pID[MAX_COL_NAME_LENGTH];
	char	pPW[MAX_COL_NAME_LENGTH];
	char	pRetCol[MAX_COL_NAME_LENGTH];
	LPVOID	pRetValue;
	int		iLength;
	SQLSMALLINT sqlType;
} DBLogin, *LPDBLogin;
typedef struct
{
	LPDBCON pCon;
	char	pID[MAX_COL_NAME_LENGTH];
	char	pPW[MAX_COL_NAME_LENGTH];
	LPVOID	pRetValue;
} DBSimpleLogin, *LPDBSimpleLogin;

typedef struct
{
	LPDBCON pCon;
	char	szQuery[MAX_LENGTH_QUERY];
	int		nSize;
	LPVOID	pPara;
	long	nBuffersize;
	LPVOID	pSettingData;
} DBSaveDataByPtr, *LPDBSaveDataByPtr;

typedef struct
{
	LPDBCON pCon;
	char	szQuery[MAX_LENGTH_QUERY];
	int		nSize;
	LPVOID	pData;
} DBLoadDataByPtr, *LPDBLoadDataByPtr;

#pragma pack(pop)


#endif // !defined(AFX_DB_H__1E9DC62E_BDF3_4845_B9CC_EE225C7914D5__INCLUDED_)

