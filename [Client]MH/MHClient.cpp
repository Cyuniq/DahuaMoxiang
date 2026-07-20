// test.cpp : Defines the entry point for the application.
//


#include "stdafx.h"
#include <crtdbg.h>

//#define _NO_NPROTECT_START

//liuwei 2014-02-12 全局钩子使用类定�?(隐藏窗口)

#include "HideWindowHook.h"

#include "MainGame.h"
#include "WindowIDEnum.h"
#include "./Interface/cWindowManager.h"
#include "./Interface/cEditBox.h"
#include "./Interface/cTextArea.h"
#include "./Interface/cFont.h"
#include "cMsgBox.h"

#include "./Input/UserInput.h"
#include "./Input/cIMEWnd.h"

#include "ChatManager.h"
#include "../[CC]Header/GameResourceManager.h"
#include "MouseCursor.h"

#include "mhFile.h"

#include "OptionManager.h"
#include "MHAudioManager.h"
#include "ObjectManager.h"
#include "MHMap.h"

#include "ExitManager.h"
#include "QuestManager.h"

#include "ServerConnect.h"
#include <vfw.h>

#ifdef _GMTOOL_
#include "GMToolManager.h"
#include "CommCtrl.h"
#endif

#ifdef TAIWAN_LOCAL
#include <shellapi.h>
#endif

#ifdef _HACK_SHIELD_
#include "HShield.h"
#include "HackShieldManager.h"
#include <dbghelp.h>
#endif
#ifdef _NPROTECT_
// nProtect
//#define NO_GAMEGUARD
#include "NPGameLib.h"
#include "NProtectManager.h"
#include <dbghelp.h>
DWORD g_dwHU;
#endif

#include "cScriptManager.h"

#include "ScreenResolution.h"  //liuwei 屏幕分辨率　2016-08-20


#define _LOGOWINDOW_

//////////////////////////////////////////////////////////////////////////
// Version ½ÇÇàÆÄÀÏ ¹öÁ¯
// ÀÌ°É ¹Ù²Ù¸é ¼­¹öÅø(¸ð´ÏÅÍ¸µÅø)¿¡¼­µµ ¹öÁ¯À» ¹Ù²ãÁà¾ßÇÑ´Ù.
/////////////////////////////////////////////////////////////////////////



char g_CLIENTVERSION[32] = "NDSC08070301";   //liuwei 2016-03-08 定义客户端版本号


/////////////////////////////////////////////////////////////////////////	

#define MAX_LOADSTRING 100

// Global Variables:
HANDLE g_hMap = NULL;
HINSTANCE g_hInst;								// current instance
HWND _g_hWnd;
TCHAR szTitle[MAX_LOADSTRING];								// The title bar text
TCHAR szWindowClass[MAX_LOADSTRING];								// The title bar text
BOOL g_bActiveApp = FALSE;
char g_DistributeAddr[16];
WORD g_DistributePort;
char g_AgentAddr[16];
WORD g_AgentPort;
char g_PATCHVERSION[256];
char g_szHeroIDName[17];
int	g_nServerSetNum;

HIMC g_hIMC = NULL;




///for test //KES
//DEVMODE g_CurDisplayMode;
//DEVMODE g_GameDisplayMode;
//BOOL	g_bWindowMode = FALSE;
/////

// Foward declarations of functions included in this code module:
ATOM				MyRegisterClass(HINSTANCE hInstance);
BOOL				InitInstance(HINSTANCE, int);
LRESULT CALLBACK	WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK	About(HWND, UINT, WPARAM, LPARAM);
void LeaveClientApplication();
BOOL EnterClientApplication();

//BOOL CheckParameter(LPSTR parameter);
BOOL	GetPatchVersion();
BOOL	CheckResourceFile();
void	ChangeVerInfo();
BOOL	SaveFileList();

#ifdef _HACK_SHIELD_
BOOL HS_Init();
BOOL HS_StartService();
BOOL HS_StopService();
BOOL HS_UnInit();
int __stdcall HS_CallbackProc (long lCode, long lParamSize, void* pParam );
BOOL HS_PauseService();
BOOL HS_ResumeService();
void HS_SaveFuncAddress();

LONG WINAPI TopLevelFilter(struct _EXCEPTION_POINTERS* pExPtr)
{
	HS_StopService();
	HS_UnInit();
	return EXCEPTION_EXECUTE_HANDLER;
}

#endif

#ifdef _NPROTECT_

BOOL CALLBACK NPGameMonCallback(DWORD dwMsg, DWORD dwArg);

LONG WINAPI TopLevelFilter(struct _EXCEPTION_POINTERS* pExPtr)
{
	NPROTECTMGR->Release();
	return EXCEPTION_EXECUTE_HANDLER;
}

#endif

void ClearDirectory( LPCTSTR pStrName )
{
	WIN32_FIND_DATA FindFileData;
	char buf[MAX_PATH];
	wsprintf( buf, "%s\\*", pStrName );

	HANDLE hFind = FindFirstFile( buf, &FindFileData);

	if( hFind == INVALID_HANDLE_VALUE ) return;

	while( 1 )
	{
		if( FindFileData.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY )
		{
			if( strcmp( FindFileData.cFileName, "." ) != 0 &&
				strcmp( FindFileData.cFileName, ".." ) != 0 )
			{
				wsprintf( buf, "%s\\%s", pStrName, FindFileData.cFileName );
				ClearDirectory( buf );
				RemoveDirectory( buf );
			}
		}
		else
		{
			wsprintf( buf, "%s\\%s", pStrName, FindFileData.cFileName );
			DeleteFile( buf );
		}
		if( FindNextFile( hFind, &FindFileData ) == FALSE )
			break;
	}
	FindClose( hFind );	
}

static BOOL IsRegularFilePath(const char* path)
{
	DWORD attr = GetFileAttributesA(path);
	return (attr != INVALID_FILE_ATTRIBUTES) && ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0);
}

static BOOL ResolveLauncherConfigPath(char* outPath, int outPathLen)
{
	if( outPath == NULL || outPathLen <= 0 )
		return FALSE;

	outPath[0] = 0;

	char modulePath[MAX_PATH] = {0};
	if( GetModuleFileNameA(NULL, modulePath, MAX_PATH) > 0 )
	{
		char* fileName = strrchr(modulePath, '\\');
		if( fileName )
		{
			*fileName = 0;

			char candidate[MAX_PATH] = {0};

			sprintf(candidate, "%s\\INI\\LauncherConfig.ini", modulePath);
			if( IsRegularFilePath(candidate) )
			{
				lstrcpynA(outPath, candidate, outPathLen);
				return TRUE;
			}

			sprintf(candidate, "%s\\Ini\\LauncherConfig.ini", modulePath);
			if( IsRegularFilePath(candidate) )
			{
				lstrcpynA(outPath, candidate, outPathLen);
				return TRUE;
			}
		}
	}

	if( IsRegularFilePath("INI/LauncherConfig.ini") )
	{
		lstrcpynA(outPath, "INI/LauncherConfig.ini", outPathLen);
		return TRUE;
	}

	if( IsRegularFilePath("Ini/LauncherConfig.ini") )
	{
		lstrcpynA(outPath, "Ini/LauncherConfig.ini", outPathLen);
		return TRUE;
	}

	return FALSE;
}

static void NormalizeWorkingDirectoryToModulePath()
{
	char modulePath[MAX_PATH] = {0};
	if( GetModuleFileNameA(NULL, modulePath, MAX_PATH) <= 0 )
		return;

	char* fileName = strrchr(modulePath, '\\');
	if( fileName == NULL )
		return;

	*fileName = 0;
	SetCurrentDirectoryA(modulePath);
}

static int FindNearestResolutionPresetIndex(DWORD width, DWORD height)
{
	static const int kPreset[][2] = {
		{ 1024, 768 },
		{ 1280, 720 },
		{ 1366, 768 },
		{ 1600, 900 },
		{ 1920, 1080 },
	};

	int bestIndex = 0;
	DWORD bestDistance = 0xffffffff;
	for( int i = 0; i < (int)(sizeof(kPreset) / sizeof(kPreset[0])); ++i )
	{
		int dw = (int)width - kPreset[i][0];
		int dh = (int)height - kPreset[i][1];
		DWORD distance = (DWORD)(dw * dw + dh * dh);
		if( distance < bestDistance )
		{
			bestDistance = distance;
			bestIndex = i;
		}
	}

	return bestIndex;
}

static BOOL SaveLauncherConfigForRuntime(DWORD width, DWORD height, BOOL bWindowed)
{
	char modulePath[MAX_PATH] = {0};
	if( GetModuleFileNameA(NULL, modulePath, MAX_PATH) <= 0 )
		return FALSE;

	char* fileName = strrchr(modulePath, '\\');
	if( fileName == NULL )
		return FALSE;
	*fileName = 0;

	char iniDir[MAX_PATH] = {0};
	sprintf(iniDir, "%s\\INI", modulePath);
	CreateDirectoryA(iniDir, NULL);

	char iniPath[MAX_PATH] = {0};
	sprintf(iniPath, "%s\\LauncherConfig.ini", iniDir);
	FILE* fp = fopen(iniPath, "wt");
	if( fp == NULL )
		return FALSE;

	fprintf(fp, "*DISPWIDTH %u\n", width);
	fprintf(fp, "*DISPHEIGHT %u\n", height);
	fprintf(fp, "*WINDOWMODE %d\n", bWindowed ? 1 : 0);
	fclose(fp);
	return TRUE;
}

static void ApplyWindowedResolutionRuntime(HWND hWnd, DWORD width, DWORD height)
{
	if( width < 800 || height < 600 )
		return;

	GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = width;
	GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = height;
	GAMERESRCMNGR->m_GameDesc.dispInfo.dispType = WINDOW_WITH_BLT;

	DWORD dwStyle = (DWORD)GetWindowLong(hWnd, GWL_STYLE);
	DWORD dwExStyle = (DWORD)GetWindowLong(hWnd, GWL_EXSTYLE);
	RECT rcClient = { 0, 0, (LONG)width, (LONG)height };
	AdjustWindowRectEx(&rcClient, dwStyle, FALSE, dwExStyle);

	// 将窗口居中到主显示器工作区，避免分辨率变大后被任务栏/屏幕边缘裁剪�?
	RECT rcWork;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);
	int winW = rcClient.right - rcClient.left;
	int winH = rcClient.bottom - rcClient.top;
	int x = rcWork.left + ((rcWork.right - rcWork.left) - winW) / 2;
	int y = rcWork.top + ((rcWork.bottom - rcWork.top) - winH) / 2;

	SetWindowPos(hWnd, NULL, x, y,
		winW, winH,
		SWP_NOZORDER | SWP_NOACTIVATE);

	if( g_pExecutive )
	{
		I4DyuchiGXRenderer* pRenderer = g_pExecutive->GetRenderer();
		if( pRenderer )
			pRenderer->UpdateWindowSize();

		I4DyuchiGXGeometry* pGeometry = g_pExecutive->GetGeometry();
		if( pGeometry )
			pGeometry->UpdateWindowSize();
	}

	// 以实际客户区大小为准，修正内部记录的分辨率，确保 UI 和渲染没有留白�?
	RECT rcActual;
	GetClientRect(hWnd, &rcActual);
	DWORD actualWidth = (DWORD)(rcActual.right - rcActual.left);
	DWORD actualHeight = (DWORD)(rcActual.bottom - rcActual.top);
	if( actualWidth != width || actualHeight != height )
	{
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = actualWidth;
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = actualHeight;
	}

	WINDOWMGR->RefreshGameInUILayout();

	SaveLauncherConfigForRuntime(width, height, TRUE);
	// GBK-encoded "[系统]修改分辨率为�?u*%u".
	CHATMGR->AddMsg(CTC_SYSMSG, "[\xCF\xB5\xCD\xB3]\xD0\xDE\xB8\xC4\xB7\xD6\xB1\xE6\xC2\xCA\xCE\xAA\xA3\xBA%u*%u", width, height);
}

static void CycleWindowedResolutionRuntime(HWND hWnd)
{
	static const int kPreset[][2] = {
		{ 1024, 768 },
		{ 1280, 720 },
		{ 1366, 768 },
		{ 1600, 900 },
		{ 1920, 1080 },
	};

	if( GAMERESRCMNGR->m_GameDesc.dispInfo.dispType != WINDOW_WITH_BLT )
	{
		CHATMGR->AddMsg(CTC_SYSMSG, "Please switch to window mode first, then use Ctrl+F11.");
		return;
	}

	int current = FindNearestResolutionPresetIndex(
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth,
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight);
	int next = (current + 1) % (int)(sizeof(kPreset) / sizeof(kPreset[0]));

	ApplyWindowedResolutionRuntime(hWnd, (DWORD)kPreset[next][0], (DWORD)kPreset[next][1]);
}

static void ApplyCommandLineDisplayConfig(LPSTR lpCmdLine)
{
	// 支持启动器通过命令行覆盖分辨率：DarkOnline <width> <height> <windowed>
	int cmdWidth = 0, cmdHeight = 0, cmdWindowed = -1;
	if( sscanf(lpCmdLine, "DarkOnline %d %d %d", &cmdWidth, &cmdHeight, &cmdWindowed) >= 2 )
	{
		if( cmdWidth >= 800 && cmdHeight >= 600 )
		{
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = (DWORD)cmdWidth;
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = (DWORD)cmdHeight;
		}
		if( cmdWindowed == 0 )
			GAMERESRCMNGR->m_GameDesc.dispInfo.dispType = FULLSCREEN_WITH_BLT;
		else if( cmdWindowed == 1 )
			GAMERESRCMNGR->m_GameDesc.dispInfo.dispType = WINDOW_WITH_BLT;
	}
}

// 读取 LauncherConfig.ini 并覆盖游戏分辨率/窗口模式�?
// 文件格式为无节头�?key value 形式，例如：*DISPWIDTH 1280
static void ApplyLauncherConfig(LPSTR lpCmdLine)
{
	// 若命令行已带分辨率参数，则优先使用命令行
	int cmdWidth = 0, cmdHeight = 0, cmdWindowed = -1;
	if( sscanf(lpCmdLine, "DarkOnline %d %d %d", &cmdWidth, &cmdHeight, &cmdWindowed) >= 2 )
	{
		LOGFILE("[LauncherConfig] Command line resolution provided, skip LauncherConfig.ini");
		return;
	}

	char iniPath[MAX_PATH] = {0};
	if( !ResolveLauncherConfigPath(iniPath, MAX_PATH) )
	{
		LOGFILE("[LauncherConfig] LauncherConfig.ini not found, keep current display settings");
	}
	else
	{
		char pathLogBuf[MAX_PATH + 64] = {0};
		sprintf(pathLogBuf, "[LauncherConfig] Loading %s ...", iniPath);
		LOGFILE(pathLogBuf);
	}

	char bufWidth[32] = {0};
	char bufHeight[32] = {0};
	char bufWindow[32] = {0};

	// 使用 CMHFile 稳定读取无节头的 INI（key value 格式�?
	CMHFile file;
	if( iniPath[0] != 0 && file.Init(iniPath, "rt", MHFILE_FLAG_DONOTDISPLAY_NOTFOUNDERROR) )
	{
		while( !file.IsEOF() )
		{
			char token[64] = {0};
			int rt = file.GetString(token);
			if( rt == EOF || token[0] == 0 )
				break;

			// 兼容 UTF-8 BOM，避免首个键名比较失败（例如 "�?DISPWIDTH"�?
			if( (BYTE)token[0] == 0xEF && (BYTE)token[1] == 0xBB && (BYTE)token[2] == 0xBF )
			{
				memmove(token, token + 3, strlen(token + 3) + 1);
			}

			char value[64] = {0};
			strcpy(value, strupr(token));

			if( strcmp(value, "*DISPWIDTH") == 0 )
			{
				if( !file.IsEOF() )
					strcpy(bufWidth, file.GetString());
			}
			else if( strcmp(value, "*DISPHEIGHT") == 0 )
			{
				if( !file.IsEOF() )
					strcpy(bufHeight, file.GetString());
			}
			else if( strcmp(value, "*WINDOWMODE") == 0 )
			{
				if( !file.IsEOF() )
					strcpy(bufWindow, file.GetString());
			}
		}
		file.Release();
	}

	int width = atoi(bufWidth);
	int height = atoi(bufHeight);

	LOGFILE("[LauncherConfig] Raw values: DISPWIDTH=%s, DISPHEIGHT=%s, WINDOWMODE=%s",
		bufWidth[0] ? bufWidth : "(not set)",
		bufHeight[0] ? bufHeight : "(not set)",
		bufWindow[0] ? bufWindow : "(not set)");

	if( width >= 800 && height >= 600 )
	{
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = (DWORD)width;
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = (DWORD)height;
	}

	// 只有明确设置�?WINDOWMODE 才覆盖，避免空值导致意外全�?
	if( bufWindow[0] != 0 )
	{
		int windowed = atoi(bufWindow);
		if( windowed == 0 )
			GAMERESRCMNGR->m_GameDesc.dispInfo.dispType = FULLSCREEN_WITH_BLT;
		else
			GAMERESRCMNGR->m_GameDesc.dispInfo.dispType = WINDOW_WITH_BLT;
	}

	char logBuf[128];
	sprintf(logBuf, "[LauncherConfig] Final resolution: %dx%d, dispType=%d",
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth,
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight,
		GAMERESRCMNGR->m_GameDesc.dispInfo.dispType);
	LOGFILE(logBuf);
}

int APIENTRY WinMain(HINSTANCE hInstance,
                     HINSTANCE hPrevInstance,
                     LPSTR     lpCmdLine,
                     int       nCmdShow)
{

	FILE* fp = NULL;

	

	// 支持启动器通过命令行覆盖分辨率：DarkOnline <width> <height> <windowed>
	// 兼容原始 "DarkOnline" 以及带参数的扩展形式
	if( strncmp( lpCmdLine, "DarkOnline", 10 ) != 0)
	{
		MessageBox( NULL, "You should not execute directly this file!!", "Error!!", MB_OK );
		return 0;
	}

	// 强制以客户端 EXE 所在目录作为工作目录，避免从外部目录启动时相对路径失效
	NormalizeWorkingDirectoryToModulePath();


	if(!EnterClientApplication()) return 0;                  //liuwei 双开检�?2016-08-20

	//liuwei 2016-08-20 注册全局热键 Alt + Q 隐藏窗口

	::InstallHookEv(hInstance);


#ifdef _HACK_SHIELD_

	DIRECTORYMGR->Init();

	if( !HS_Init() )
	{
		HS_UnInit();
		MessageBox( NULL, "HackShield Init Failed.", "ERROR", MB_OK );	
		return 0;
	}
	if( !HS_StartService() )
	{
		HS_StopService();
		HS_UnInit();
		MessageBox( NULL, "HackShield Init Failed.", "ERROR", MB_OK );
		return 0;
	}
	HS_SaveFuncAddress();

	::SetUnhandledExceptionFilter(TopLevelFilter);

#endif

	// 임시... 클라이언트에 서버 패치 폴더가..???
	ClearDirectory("08061202_Server");

	RemoveDirectory("08061202_Server");
	//////////////////////////////////////////////////////////////////////////

	DeleteFile("./Log/Debug.txt");

#ifdef _HK_LOCAL_	//홍콩에서 클라이언트에 serverset�?패치했다~ OTL
#ifndef _TW_LOCAL_
	DeleteFile("ServerSet/4/ChannelInfo.bin");
	DeleteFile("ServerSet/4/DistributeDesc.txt");
	DeleteFile("ServerSet/4/MapServerDesc.txt");
	DeleteFile("ServerSet/4/mhodbc.ini");
	DeleteFile("ServerSet/4/serverlist.msl");
	RemoveDirectory("ServerSet/4");
	RemoveDirectory("ServerSet");

	ClearDirectory("User");
	RemoveDirectory("User");
#else
	DeleteFile("GMTOOL_TW_TESTSERVER.exe");
#endif
#endif
#ifdef _TL_LOCAL_	//태국에서�?클라이언트에 serverset�?패치했다~ OTL
	RemoveDirectory("ServerSet");
	DeleteFile("AgentServer.exe");
#endif

	CreateDirectory("Log",NULL);

	LOGFILE("///////////////////////////////////////////////////////");
	LOGFILE("///////////////////  Client Start  ////////////////////");
	LOGFILE("///////////////////////////////////////////////////////");
	
	//_CrtSetBreakAlloc(2940);
 	// TODO: Place code here.
	//_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF | _CRTDBG_DELAY_FREE_MEM_DF);
	//_CrtMemDumpAllObjectsSince(0);
	
	fp = fopen("../DeveloperWorking/_DONOTUSEENGINEPACK","r");
	if(fp)
	{
		g_bUsingEnginePack = FALSE;
		fclose(fp);
	}
 
	// Initialize global strings
	GetPatchVersion();

	GAMERESRCMNGR->LoadGameDesc();

	SCRRESOLUMGR->LoadScreenResolution(); //liuwei 读取所有窗口分辨率　2016-08-20

	//liuwei 2016-03-02 修改窗口标题显示方式 

#ifdef _GMTOOL_
	sprintf(szTitle,"%s [GM_TOOL] %s %s ExeVer:%s PatchVer:%s", GAMERESRCMNGR->m_GameDesc.strWindowTitle,__DATE__,__TIME__,g_CLIENTVERSION,g_PATCHVERSION);
	sprintf(szWindowClass,"%s [GM_TOOL] %s %s ExeVer:%s PatchVer:%s", GAMERESRCMNGR->m_GameDesc.strWindowTitle,__DATE__,__TIME__, g_CLIENTVERSION,g_PATCHVERSION);
#else
	sprintf(szTitle, GAMERESRCMNGR->m_GameDesc.strWindowTitle);
	sprintf(szWindowClass, GAMERESRCMNGR->m_GameDesc.strWindowTitle);
#endif



	MyRegisterClass(hInstance);

	//LOGEX(lpCmdLine, PT_MESSAGEBOX);

	GAMERESRCMNGR->LoadDeveloperInfo();

	// 最终显示配置优先级�?
	// 命令行参�?> LauncherConfig.ini > (LoadDeveloperInfo / 历史 AutopatchOption / GameDesc)
	ApplyCommandLineDisplayConfig(lpCmdLine);
	ApplyLauncherConfig(lpCmdLine);

	QUESTMGR->LoadQuestString( "./Resource/QuestScript/QuestString.bin" );
	QUESTMGR->LoadQuestScript( "./Resource/QuestScript/QuestScript.bin" );
	QUESTMGR->LoadNewbieGuide( "./Resource/QuestScript/NewbieGuide.bin" );
	QUESTMGR->LoadQuestNpc( "./Resource/QuestScript/QuestNpcList.bin" );
	//
	SCRIPTMGR->InitScriptManager();


	// Perform application initialization:
	if (!InitInstance (hInstance, nCmdShow)) 
	{
		LeaveClientApplication();
		return FALSE;
	}

//	HACCEL hAccelTable;
//	hAccelTable = LoadAccelerators(hInstance, (LPCTSTR)IDC_TEST);

	// Main message loop:
	MSG msg;
	while (1) //GetMessage(&msg, NULL, NULL, NULL));
    {
		if(PeekMessage(&msg,NULL,0,0,PM_REMOVE))
		{
//			if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg)) 
//			{
#ifdef _GMTOOL_
			if( !GMTOOLMGR->IsGMDialogMessage(&msg) )
#endif
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg); 
			}
//			}
		}
		else
		{
			if(MAINGAME->Process() == -1)
				break;
		}
	}

//	DeleteFile("recv.txt");

	LeaveClientApplication();

//	_ASSERTE( _CrtCheckMemory( ) );

//#ifdef TAIWAN_LOCAL
//	ShellExecute( NULL, NULL, "Iexplore.exe", "http://www.moxiang.com.cn", NULL, SW_SHOWNORMAL );
//#endif

#ifdef _HACK_SHIELD_
	HS_StopService();
	HS_UnInit();
#endif
#ifdef _NPROTECT_	
	NPROTECTMGR->Release();
#endif
	return msg.wParam;
}


ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX); 

	wcex.style			= CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS | CS_NOCLOSE;  //liuwei 禁止强制关闭游戏 最后一个参数加�?2016-08-20

	wcex.lpfnWndProc	= (WNDPROC)WndProc;
	wcex.cbClsExtra		= 0;
	wcex.cbWndExtra		= 0;
	wcex.hInstance		= hInstance;
//	wcex.hIcon			= LoadIcon(hInstance, (LPCTSTR)IDI_TEST);
//	wcex.hIcon			= NULL;

#ifdef _CHINA_LOCAL_ 
	wcex.hIcon			= LoadIcon( hInstance, MAKEINTRESOURCE(IDI_GAMEICON) );
#else
	wcex.hIcon			= LoadIcon( hInstance, MAKEINTRESOURCE(IDI_TAITANICON) );
#endif	
	

	wcex.hCursor		= NULL;
//	wcex.hbrBackground	= (HBRUSH)(COLOR_WINDOW+1);
	wcex.hbrBackground	= (HBRUSH)GetStockObject(BLACK_BRUSH);
	wcex.lpszMenuName	= NULL;
	wcex.lpszClassName	= szWindowClass;
//	wcex.hIconSm		= LoadIcon(wcex.hInstance, (LPCTSTR)IDI_SMALL);
	wcex.hIconSm		= NULL;

	return RegisterClassEx(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
	//if(!EnterClientApplication()) return FALSE;	//A¨Ï©ª=8¢®¢´I ¡Ë?A¢®¨¡a¡Ë¡ÍU. //KES

	CURSOR->Init( hInstance );
	
	HWND hWnd;
	g_hInst = hInstance; // Store instance handle in our global variable
#ifdef _SEMIRELEASE
	DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_CLIPCHILDREN |
		WS_SYSMENU/* | WS_THICKFRAME*/;
#else
	DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_CLIPCHILDREN |
		WS_SYSMENU |
		/*WS_THICKFRAME |*/ WS_MINIMIZEBOX;
#endif

    //liuwei 创建游戏主窗口　屏幕分辨率　2016-08-15
	// 使用 AdjustWindowRectEx 根据样式精确计算包含边框的窗口尺寸，
	// 保证客户区大小严格等于配置分辨率�?
	RECT rcClient = { 0, 0, (LONG)GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth, (LONG)GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight };
	AdjustWindowRectEx(&rcClient, dwStyle, FALSE, 0);

	_g_hWnd = hWnd = CreateWindow(szWindowClass, szTitle, dwStyle, 0, 0, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top, NULL, NULL, hInstance, NULL);	//WINDOW SIZE

	{
		RECT rcWindow, rcClient;
		::GetWindowRect(hWnd, &rcWindow);
		::GetClientRect(hWnd, &rcClient);
		char szDebug[256];
		sprintf(szDebug, "[InitInstance] After CreateWindow: dispInfo=%dx%d, window=%dx%d, client=%dx%d",
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth,
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight,
			rcWindow.right - rcWindow.left,
			rcWindow.bottom - rcWindow.top,
			rcClient.right - rcClient.left,
			rcClient.bottom - rcClient.top);
		LOGFILE(szDebug);
	}

	if (!hWnd)
	{
		return FALSE;
	}
#ifndef _NO_NPROTECT_START
#ifdef _NPROTECT_
	if(!NPROTECTMGR->Init(_g_hWnd))
	{
		return FALSE;
	}

	::SetUnhandledExceptionFilter(TopLevelFilter);
#endif
#endif

//	gMp3 = new CBGMLoader(hInstance,hWnd);

	ShowWindow(hWnd, nCmdShow);
	
//	if( g_bWindowMode )
//		ShowWindow(hWnd, nCmdShow);
//	else
//		ShowWindow(hWnd, SW_HIDE);

	UpdateWindow(hWnd);
	ShowCursor(TRUE);

	CoInitialize(NULL);

#ifndef _LOGOWINDOW_
	PlayCutscene("logo.avi",g_hInst);
#endif

	//////////////////////////////////////////////////////////////////////////
	// MAININIT
	MAINGAME->Init(hWnd);
		
#ifndef _TESTCLIENT_
	// magi82 - Intro(070713)
	if( OPTIONMGR->GetGameOption()->bIntroFlag == FALSE )
        MAINGAME->SetGameState(eGAMESTATE_INTRO);
	else
		MAINGAME->SetGameState(eGAMESTATE_CONNECT);
#else
	int initKind = eGameInInitKind_Login;
	MAINGAME->SetGameState(eGAMESTATE_GAMEIN,&initKind,sizeof(int));
#endif                 

#ifdef _GMTOOL_
		GMTOOLMGR->CreateGMDialog();
#endif
	
	
	return TRUE;
}



LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	MOUSE->GetWindowMessage(hWnd, message, wParam, lParam);
	CHATMGR->MsgProc( message, wParam );//¨ÏoY¡Íia¡§oA CIMEWND->OnMsg()¡§¡þ¡Ë¡þ¡Ë¡ÍU ¡Ë¡þOAu ¡§oCCa¡ÍiC¡§ui¡§u¨Ï¡þCN¡Ë¡ÍU. A¡Ë¢¥¡§¢®A¡Ë?¡Ë¢ç¡Íi¨Ï¡Ì¡§¢®¡Ëc¨ÏoU¡§i©ö¡Ëi¨ù¡Ë?¡Ë¢ç ¡§¢®¢®AA¡Ë?¡§i©ö¡Ëi¨ù¡Ë¡þ| ¡Ë¡þOAu AO¢®¨úa 'C¡§¨£¡§u¢®¨Ï.
	CIMEWND->OnMsg(hWnd, message, wParam, lParam);
	
	switch (message) 
	{
	case WM_CHAR:
	case WM_IME_CHAR:
		return 0;
//	case WM_IME_COMPOSITION:
#ifndef TAIWAN_LOCAL
#ifndef _HK_LOCAL_
	case WM_IME_STARTCOMPOSITION:
		{
#ifdef _JAPAN_LOCAL_

			if( WINDOWMGR->GetFocusedEdit() )
			{
				HIMC hIMC = ImmGetContext( _g_hWnd );

				LONG X = 0, Y = 0;

				if( WINDOWMGR->GetFocusedEdit()->GetType() == WT_EDITBOX ||
					WINDOWMGR->GetFocusedEdit()->GetType() == WT_SPIN )
				{
					((cEditBox*)WINDOWMGR->GetFocusedEdit())->GetCaretPos( &X, &Y );
				}
				else if( WINDOWMGR->GetFocusedEdit()->GetType() == WT_TEXTAREA )
				{
					((cTextArea*)WINDOWMGR->GetFocusedEdit())->GetCaretPos( &X, &Y );
				}


				ImmSetCompositionFont( hIMC,
					&CFONT_OBJ->m_LogFont[WINDOWMGR->GetFocusedEdit()->GetFontIdx()] );

				COMPOSITIONFORM cf;
				cf.dwStyle = CFS_RECT;
				cf.ptCurrentPos.x = X;
				cf.ptCurrentPos.y = Y;
				cf.rcArea.left = X;
				cf.rcArea.top = Y;
				cf.rcArea.right = X+512;
				cf.rcArea.bottom = Y+20;
				ImmSetCompositionWindow( hIMC, &cf );


				ImmReleaseContext( _g_hWnd, hIMC );
			}

			break;

#endif
			return 0;
		}
#endif
#endif

	case WM_ACTIVATEAPP:
		{
			g_bActiveApp = (BOOL)wParam;

			if( !g_bActiveApp )
			{
				AUDIOMGR->StopAll();
				AUDIOMGR->StopBGM();

				CIMEWND->SetCtrlPushed( FALSE );

#ifdef _GMTOOL_
				
				
#endif

	//KES T_T ¡§uE¡ÍiC¨Ï©ª¢®¢¯.
	//			if( !g_bWindowMode )
	//			{
	//				ShowWindow( _g_hWnd, SW_MINIMIZE );
	//				MAP->Invalidate();
	//				ChangeDisplaySettings( &g_CurDisplayMode, 0 );
	//			}
			}
			else
			{
				if( OPTIONMGR->GetGameOption()->bSoundBGM )
					AUDIOMGR->PlayLastBGM();

#ifdef _GMTOOL_
				
#endif

	//			if( !g_bWindowMode )
	//			{
	//				ShowWindow( _g_hWnd, SW_NORMAL );				
	//				ChangeDisplaySettings( &g_GameDisplayMode, 0 );				
	//			}
			}
		}
		break;

	case WM_ACTIVATE:
		
		if( g_UserInput.GetKeyboard()->GetDirectInput() )
		{
			if( WA_INACTIVE != wParam )
			{
				// Make sure the device is acquired, if we are gaining focus.
				g_UserInput.GetKeyboard()->ClearKeyState();
				g_UserInput.GetKeyboard()->UpdateKeyboardState();
				//g_UserInput.SetInputFocus( TRUE );
				OBJECTMGR->SetAllNameShow( FALSE );
			}
//			else
//			{
				//g_UserInput.SetInputFocus( FALSE );
//			}
		}
		break;

	case WM_KEYDOWN:
		{
			// 登录后支持快捷切换窗口分辨率（Ctrl + F11�?
			if( wParam == VK_F11 && (GetKeyState(VK_CONTROL) & 0x8000) )
			{
				if( MAINGAME->GetCurStateNum() == eGAMESTATE_GAMEIN && (lParam & 0x40000000) == 0 )
				{
					CycleWindowedResolutionRuntime(hWnd);
				}
				return 0;
			}
		}
		break;

	case WM_USER+155:
		{
			ISC_BaseNetwork* lpNet = NETWORK->GetBaseNetwork();
			if(lpNet)
				lpNet->SocketEventProc();
		}
		return TRUE;		
		
	case WM_CLOSE:
		{
			MAINGAME->SetGameState( eGAMESTATE_END );

			//liuwei 结束游戏时卸掉全局钩子 2016-09-08

			::UninstallHookEv();

#ifdef _NPROTECT_
			if(NPROTECTMGR->GetMsg())
			{
				MessageBox(hWnd, NPROTECTMGR->GetMsg(), "nProtect GameGuard", MB_OK);
			}
#endif
		}
		break;

	case WM_SETFOCUS:
		{ 
			CURSOR->Process();
		}
		return 0;

//KES 030826
	case WM_SETCURSOR:
		{ 
			CURSOR->Process();			
		}
		break;	//DefWindowProc¢®¨¡¡Ë¢ç caption'¡Ë?¡Ë¢ç¡§u¢®¨ú default cursor¢®¢´I ¨ÏoU¨Ï¡ÀaA¡§¨£¡Ë¡ÍU.
		//return TRUE;

//KES 030826

	case WM_SYSKEYDOWN:		//Alt + F4 ¨Ïo¨Ï¢®Ao
		{
			if( wParam == VK_F4 )
			{
				if( MAINGAME->GetCurStateNum() == eGAMESTATE_TITLE )
				{
					break;		// ¢®¨¡OAO E¡ËcAI ¡§uE¢®¨¡i ~¢®¢´a
				}
				else if( MAINGAME->GetCurStateNum() == eGAMESTATE_CHARSELECT ||
					MAINGAME->GetCurStateNum() == eGAMESTATE_CHARMAKE ||
					MAINGAME->GetCurStateNum() == eGAMESTATE_GAMEIN )
				{
					WINDOWMGR->MsgBox( MBI_EXIT, MBT_YESNO, CHATMGR->GetChatMsg( 280 ) );
					return 0;
				}
			}
		}
		return 0;

	case WM_SYSCOMMAND:
		{
			if( wParam == SC_KEYMENU )
				return 0;
		}
		break;

	case WM_SYSKEYUP:		//AltA¢®¨¡, F10A¢®¨¡ ¡Ë¡þ¡§¨£A¨Ï¡þ¡Ë¡ÍA¢®¨¡I ¨Ïo¨Ï¢®Ao
		{
		}
		return 0;
/*
	case MCIWNDM_NOTIFYMODE:
		switch(lParam)
		{
		case MCI_MODE_PLAY:
			//MessageBox( hWnd, "Play", "MCI", MB_OK );
			break;
		case MCI_MODE_STOP:
			//MessageBox( hWnd, "Stop", "MCI", MB_OK );
			SERVERCONNECT->EndShowLogoAVI();
			break;
		}
		return 0;
*/
#ifdef _GMTOOL_
	case WM_MOVE:
		//xPos = (int)(short) LOWORD(lParam);   // horizontal position 
		//yPos = (int)(short) HIWORD(lParam);   // vertical position
		GMTOOLMGR->SetPositionByMainWindow();
		break;
#endif

	case WM_CREATE:
		{
#ifdef _GMTOOL_
			INITCOMMONCONTROLSEX icex;
			icex.dwSize = sizeof( icex );
			icex.dwICC	= ICC_DATE_CLASSES;
			InitCommonControlsEx( &icex );
#endif
/*
#ifdef TAIWAN_LOCAL
			HWND hWndIme = ImmGetDefaultIMEWnd( hWnd );
			SendMessage( hWndIme, WM_IME_CONTROL, IMC_CLOSESTATUSWINDOW, 0 );
			//HIMC hImc = ImmGetContext( hWnd );
			//DWORD dwConversion, dwSentence;
			//ImmGetConversionStatus( hImc, &dwConversion, &dwSentence );
			//dwConversion |= IME_CMODE_NOCONVERSION;
			//dwSentence |= IME_SMODE_SINGLECONVERT;
			//ImmSetConversionStatus( hImc, dwConversion, dwSentence );
			//ImmReleaseContext( hWnd, hImc );
#endif
*/
#ifdef _JAPAN_LOCAL_
//			HWND hWndIme = ImmGetDefaultIMEWnd( hWnd );
//			SendMessage( hWndIme, WM_IME_CONTROL, IMC_CLOSESTATUSWINDOW, 0 );
			HIMC hImc = ImmGetContext( hWnd );
			DWORD dwConversion, dwSentence;
			ImmGetConversionStatus( hImc, &dwConversion, &dwSentence );
			//dwConversion |= IME_CMODE_NOCONVERSION;			
			dwSentence |= IME_SMODE_SINGLECONVERT;
			//dwSentence |= IME_SMODE_CONVERSATION;
			//ImmSetConversionStatus( hImc, dwConversion, dwSentence );
			ImmSetConversionStatus( hImc, dwConversion, dwSentence );
			ImmReleaseContext( hWnd, hImc );
/*
			HIMC hIMC = ImmGetContext( _g_hWnd );
			ImmSetOpenStatus( hIMC, FALSE );
			ImmNotifyIME( hIMC, NI_COMPOSITIONSTR, CPS_CANCEL, 0 );
			ImmNotifyIME( hIMC, NI_CLOSECANDIDATE, 0, 0 );
			ImmReleaseContext( _g_hWnd, hIMC );

			HWND hWndIme = ImmGetDefaultIMEWnd( _g_hWnd );
			SendMessage( hWndIme, WM_IME_CONTROL, IMC_CLOSESTATUSWINDOW, 0 );
*/
#endif
		}
		break;
	}
	
	return DefWindowProc(hWnd, message, wParam, lParam);
}



// Mesage handler for about box.
LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
		case WM_INITDIALOG:
				return TRUE;

		case WM_COMMAND:
			if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) 
			{
				EndDialog(hDlg, LOWORD(wParam));
				return TRUE;
			}
			break;
	}
    return FALSE;
}


BOOL GetPatchVersion()
{
	CMHFile file;
	if(!file.Init("MHVerInfo.ver", "r"))
		return FALSE;
	strcpy(g_PATCHVERSION, file.GetString());

	return TRUE;
}

/*
BOOL CheckParameter(LPSTR parameter)
{
	char * token = strtok(parameter, " ");
	if(token == NULL) return FALSE;
	strcpy(g_DistributeAddr, token);
	token = strtok(NULL, " ");
	if(token == NULL) return FALSE;
	g_DistributePort = atoi(token);
	token = strtok(NULL, " ");
	if(token == NULL) return TRUE;
	GAMERESRCMNGR->m_GameDesc.dispInfo.bWindowed = atoi(token);
	
	return TRUE;
}
*/

BOOL EnterClientApplication()
{
//taiyo
    g_hMap = CreateFileMapping((HANDLE)0xFFFFFFFF, NULL, PAGE_READWRITE, 0, 1024, "MHOnline Client Application");
    if(g_hMap != NULL && GetLastError() == ERROR_ALREADY_EXISTS) 
    { 
		CloseHandle(g_hMap); 
		g_hMap = NULL;
		return FALSE;
    }

/*
	HANDLE hMutex = CreateMutex( NULL, FALSE, "MHOnline Client Application" );	<--- AI¢®¢´¡Ë¡þ¢®¨¡O CI¡Ë¡ÍA¢®¨¡IAI ¡Ë¡Ío ¢®¨¡¢®I¡Ë¡ÍUCIAo ¡§uE:¢®¨¡¡Ë¢ç? KES

	if( GetLastError() == ERROR_ALREADY_EXISTS )
		return FALSE;
*/

	
	return TRUE;
}


void LeaveClientApplication()
{//taiyo
	if(g_hMap)
	{
		CloseHandle(g_hMap);
		g_hMap = NULL;
	}	
}


//pjslocal
#ifdef TAIWAN_LOCAL
int is_big5(BYTE *str)
{
	if( str[0] & 0x80 )
	{
		if ( str[0] == 0xa2)
		{
			if( str[1]>= 0xaf && str[1]<= 0xb8 )
				return 1;
			else if( str[1] >= 0xcf && str[1] <= 0xff )
				return 1;
		} 
		if ( str[0] == 0xa3)
		{
			if( str[1]>=0x43 && str[1]<=0xff )
				return 1;
		}

		if ( str[0] == 0xa4)
		{
			if( str[1] >= 0x40 && str[1] <= 0xff )
				return 1;
		}

		if ( str[0] >= 0xa5 && str[0] <= 0xc5 )
			return 1;

		if ( str[0] == 0xc6 )
		{
			if( str[1] >= 0x00 && str[1] <= 0x7e )
				return 1;
		}
	}
	else
	{
		return 1;
	}
	return 0;
}
/*
#else
//////////////
int is_hangul(BYTE *str)
{
	if( str[0] & 0x80)// 1000 0000 //b0 = 1011 0000//c8=1100 1000// a1=1010 0001 // fe=1111 1110 //
	{
		if (str[0] >= 0xb0 && str[0] <= 0xc8 && str[1] >= 0xa1 && str[1] <= 0xfe)  
			return 1;
	}
	else
		return 1;

	return 0;
}
*/
#endif

////////////////////////////////////////////////////////////////////////////////////////
// resource ¡§¢®u¡Ë¡Ío¡§uEAC ¡§¢®AAI ¢®¨¡E¢®ic(jsd)
///////////////////////////////////////////////////////////////////////////////////////
BOOL CheckResourceFile()
{
	HANDLE hSrch;
	WIN32_FIND_DATA wfd;
	SYSTEMTIME time;
	char Dir[MAX_PATH];
	char filename[MAX_PATH];
	BOOL bResult = TRUE;
	CMHFile file;
	char temp[256];
	WORD year, month, day, hour, min;	

	GetWindowsDirectory( Dir, MAX_PATH );
	strcat( Dir, "\\mfl.dat" );
		
	GetCurrentDirectory( MAX_PATH, filename );
	strcat( filename, "\\Resource\\*.bin" );
	hSrch = FindFirstFile( filename, &wfd );
	while( bResult )
	{
		FileTimeToSystemTime( &wfd.ftLastWriteTime, &time );

		///
		if( !file.Init( Dir, "rt", MHFILE_FLAG_DONOTDISPLAY_NOTFOUNDERROR ) )
		{
			file.Release();
			goto filesave;
		}
		while( !file.IsEOF() )
		{
			file.GetString( temp );
			if( strcmp( wfd.cFileName, temp ) == 0 )
			{
				year = file.GetWord();
				month = file.GetWord();
				day = file.GetWord();
				hour = file.GetWord();
				min = file.GetWord();
				
				if( year != time.wYear || month != time.wMonth || day != time.wDay ||
					hour != time.wHour || min != time.wMinute )
				{
					file.Release();
					return FALSE;
				}
				else
					break;
			}
		}
		file.Release();
		///		

		bResult = FindNextFile( hSrch, &wfd );
	}

	bResult = TRUE;
	GetCurrentDirectory( MAX_PATH, filename );
	strcat( filename, "\\Resource\\SkillArea\\*.bsad" );
	hSrch = FindFirstFile( filename, &wfd );
	while( bResult )
	{
		FileTimeToSystemTime( &wfd.ftLastWriteTime, &time );

		///
		if( !file.Init( Dir, "rt", MHFILE_FLAG_DONOTDISPLAY_NOTFOUNDERROR ) )
		{
			file.Release();
			goto filesave;
		}
		while( !file.IsEOF() )
		{
			file.GetString( temp );
			if( strcmp( wfd.cFileName, temp ) == 0 )
			{
				year = file.GetWord();
				month = file.GetWord();
				day = file.GetWord();
				hour = file.GetWord();
				min = file.GetWord();
				
				if( year != time.wYear || month != time.wMonth || day != time.wDay ||
					hour != time.wHour || min != time.wMinute )
				{
					file.Release();
					return FALSE;
				}
				else
					break;
			}
		}
		file.Release();
		///		

		bResult = FindNextFile( hSrch, &wfd );
	}

	return TRUE;

filesave:
	SaveFileList();
	return TRUE;
}

void ChangeVerInfo()
{
	char temp[256];
	FILE* fp = fopen( "MHVerInfo.ver", "r" );
	if( fp == NULL )
		return;
	fscanf( fp, "%s", temp );
	fclose( fp );

	temp[10] = NULL;
	fp = fopen( "MHVerInfo.ver", "w" );
	if( fp == NULL )
		return;
	fprintf( fp, "%s%s", temp, "01" );
	fclose( fp );
}

BOOL SaveFileList()
{
	DWORD count = 1;
	HANDLE hSrch;
	WIN32_FIND_DATA wfd;
	SYSTEMTIME time;
	char Dir[MAX_PATH];
	char filename[MAX_PATH];
	BOOL bResult = TRUE;
	
	GetWindowsDirectory( Dir, MAX_PATH );
	strcat( Dir, "\\mfl.dat" );
	FILE* fp = fopen( Dir, "w" );
	if( fp == NULL )
	{
		fclose( fp );
		return FALSE;
	}

	GetCurrentDirectory( MAX_PATH, filename );
	strcat( filename, "\\Resource\\*.bin" );
	hSrch = FindFirstFile( filename, &wfd );
	while( bResult )
	{
		FileTimeToSystemTime( &wfd.ftLastWriteTime, &time );
		fprintf( fp, "%d %s\t", count, wfd.cFileName );
		fprintf( fp, "%4d %02d %02d %02d %02d\n", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute );
		bResult = FindNextFile( hSrch, &wfd );
		++count;
	}
	
	bResult = TRUE;
	GetCurrentDirectory( MAX_PATH, filename );
	strcat( filename, "\\Resource\\SkillArea\\*.bsad" );
	hSrch = FindFirstFile( filename, &wfd );
	while( bResult )
	{
		FileTimeToSystemTime( &wfd.ftLastWriteTime, &time );
		fprintf( fp, "%d %s\t", count, wfd.cFileName );
		fprintf( fp, "%4d %02d %02d %02d %02d\n", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute );
		bResult = FindNextFile( hSrch, &wfd );
		++count;
	}

	fclose( fp );

	return TRUE;
}

#ifdef _HACK_SHIELD_
BOOL HS_Init(void)
{
	int		dwRet = 0;			// _AhnHS_Initialize 함수 리턴 �?


	TCHAR	szFullFilePath[MAX_PATH];	// 파일 경로
	TCHAR	szMsg[MAX_PATH];		// 메시지 버퍼
	DWORD	dwOption = 0;			// 초기�?옵션

	// 현재 게임�?실행 경로�?구합니다.
	// �?주의 :
	//    GetCurrentDirectory 함수가 아닌, GetModuleFileName 함수�?이용해서 현재실행중인
	//    파일�?경로�?구하시기 바랍니다.
	strcpy(  szFullFilePath, DIRECTORYMGR->GetFullDirectoryName(eLM_Root) );
	// 게임�?연동�?HackShield�?EhSvc.Dll�?경로 설정	
	lstrcat ( szFullFilePath, _T( "HShield\\EhSvc.dll" ) );

	// 초기�?옵션�?설정합니�? AHNHS_CHKOPT_�?시작하는 옵션�?모두 적용하려�?


	// dwOption = AHNHS_CHKOPT_ALL �?간단하게 정의�?�?있습니다.
	// 자세�?내용은 "프로그래�?가이드"�?참조하세�?
	// �?주의 :
	//    게임 디버�?�? 
	//    AHNHS_CHKOPT_READWRITEPROCESSMEMORY, AHNHS_CHKOPT_KDTARCER
	//    AHNHS_CHKOPT_OPENPROCESS, AHNHS_CHKOPT_MESSAGEHOOK 옵션은 제거
	//    하셔�?디버깅이 가능합니다.
	dwOption = 
#ifndef _GMTOOL_
		AHNHS_CHKOPT_READWRITEPROCESSMEMORY |
		AHNHS_CHKOPT_KDTRACER |
//		AHNHS_CHKOPT_KDTARCER |
		AHNHS_CHKOPT_OPENPROCESS |
		AHNHS_CHKOPT_MESSAGEHOOK |
#endif
		AHNHS_CHKOPT_SPEEDHACK | 
		AHNHS_CHKOPT_AUTOMOUSE |
		AHNHS_CHKOPT_PROCESSSCAN |
		AHNHS_USE_LOG_FILE |
		AHNHS_ALLOW_SVCHOST_OPENPROCESS |
		AHNHS_ALLOW_LSASS_OPENPROCESS |
		AHNHS_ALLOW_CSRSS_OPENPROCESS |
		AHNHS_DONOT_TERMINATE_PROCESS |
		AHNHS_CHKOPT_HSMODULE_CHANGE;

	// HackShield 서비�?초기�?


	// 초기�?함수 _AhnHS_Initialize�?다음�?같은 인자 값을 가지�?있습니다.
	// 3번째: 게임코드,
	// 4번째: 라이센스 �?
	// 6번째: 스피드핵 민감�?


	// 적용 �?알맞은 값으�?대체하시기 바랍니다.
	// 자세�?내용은 "프로그래�?가이드"�?참조하세�?


//	dwRet = _AhnHS_Initialize ( szFullFilePath, HS_CallbackProc, 4401, "D74945F75050F76EC6EA7DF0", 
//		dwOption, AHNHS_SPEEDHACK_SENSING_RATIO_HIGH );
	dwRet = _AhnHS_Initialize ( szFullFilePath, HS_CallbackProc, 4402, "93C4B89B1187AB1B7BBC398A", 
		dwOption, AHNHS_SPEEDHACK_SENSING_RATIO_HIGH );

	// HackShield 초기�?실패 �?오류 처리
	if ( dwRet != HS_ERR_OK ) 
	{
		// _AhnHS_Initialize 함수�?호출 실패 시에 넘어오는 코드�?따라 처리해주�?부분입니다.
		// "프로그래�?가이드"�?참조하시�?적당�?오류메시지�?설정해주시기 바랍니다.
		switch ( dwRet )
		{
		case HS_ERR_INVALID_PARAM:
			{
				wsprintf ( szMsg, "[HS Code=%x] Init: �����Callback����ָ��ָ��������֤��ֵָ������ȷ�� ", 
					dwRet );
				break;
			}
		case HS_ERR_INVALID_LICENSE:
			{
				wsprintf ( szMsg, "[HS Code=%x] Init: ����֤��ֵ����ȷ��", 
					dwRet );
				break;
			}
		default:
			{
				wsprintf ( szMsg, "[HS Code=%x] Init: ������δ֪�Ĵ���", 
					dwRet );
				break;
			}
		}
		// 게임 내에�?알림 메시지�?발생합니�?
//		MessageBox( _g_hWnd, szMsg, "HSERR", MB_OK );


		return FALSE;
	}
	return TRUE;
}

// HackShield 서비�?시작
BOOL HS_StartService ( void )
{
	int		nReturn = 0;
	TCHAR	szMsg[MAX_PATH];

	// 시작 함수 호출 
	nReturn = _AhnHS_StartService();

	// HackShield 시작 실패�?오류 처리
	if ( nReturn != HS_ERR_OK )
	{
		switch ( nReturn )
		{
		case HS_ERR_NOT_INITIALIZED:
			{
				wsprintf ( szMsg, "[HS Code=%x] StartService: _Ahn_HS_Initialize��Ҫ��ʼ���� ", nReturn ); 
					break;
			}
		case HS_ERR_ALREADY_SERVICE_RUNNING:
			{
				wsprintf ( szMsg, "[HS Code=%x] StartService: _Ahn_HS_Initialize�Ѿ���ʼ����", nReturn );
					break;
			}

		default:
			{
				wsprintf ( szMsg, "[HS Code=%x] StartService: ������δ֪�Ĵ��� ", nReturn );
					break;
			}
		}
		// 게임내에�?알림 메시지�?발생합니�?
//		MsgBox (szMsg, "알림" ..);
		return FALSE;
	}
	return TRUE;
}

// HackShield 서비�?중지
BOOL HS_StopService ( void )
{
	int		nReturn = 0;
//	TCHAR	szMsg[MAX_PATH];

	nReturn = _AhnHS_StopService();

	// HackShield 중지 실패 �?오류 처리
	if ( nReturn != HS_ERR_OK ) 
	{
//		...
			return FALSE;
	}
	return TRUE;
}

// HackShield 서비�?해제
BOOL HS_UnInit ( void )
{
	int		nReturn = 0;
//	TCHAR	szMsg[MAX_PATH];

	nReturn = _AhnHS_Uninitialize();

	// HackShield 해제 실패 �?오류 처리
	if ( nReturn != HS_ERR_OK ) 
	{
//		..
			return FALSE;
	}
	return TRUE;
}

// HackShield 서비스로부�?감지되는 모든 해킹관�?이벤트를 수신하기 위한 콜백 함수
int __stdcall HS_CallbackProc( long lCode, long lParamSize, void* pParam )
{
	TCHAR	szMsg[MAX_PATH];

	switch ( lCode )
	{
	case AHNHS_ENGINE_DETECT_GAME_HACK:
		{
			wsprintf ( szMsg, "[HS Code=%x] MoSiang can't play with this program[%s].", lCode, ( LPTSTR ) pParam );
			MessageBox( _g_hWnd, szMsg, "HSError", MB_OK );

				// 게임 내에�?알림 메시지�?발생합니�?
//				MsgBox (szMsg, "알림" ..);
			// 게임종료�?권장합니�?
			//PostQuitMessage(0);
			PostMessage( _g_hWnd, WM_CLOSE, NULL, NULL );
		}
		break;
	case AHNHS_ACTAPC_DETECT_SPEEDHACK_APP:
	case AHNHS_ACTAPC_DETECT_SPEEDHACK:
		{
			wsprintf ( szMsg, "[HS Code=%x] Detected SpeedHack.", lCode);
			MessageBox( _g_hWnd, szMsg, "HSError", MB_OK );
				// 게임 내에�?알림 메시지�?발생합니�?
	//			MsgBox (szMsg, "알림" ..);
			// 스피드핵 사용�?민감�?게임프로그램은 강제 종료합니�?
			//PostQuitMessage(0);
			PostMessage( _g_hWnd, WM_CLOSE, NULL, NULL );
		}
		break;

	case AHNHS_ACTAPC_DETECT_AUTOMACRO:
		{
			wsprintf ( szMsg, "Detected AutoMacro.");
			MessageBox( _g_hWnd, szMsg, "HSError", MB_OK );
				// 게임 내에�?알림 메시지�?발생합니�?
	//			MsgBox (szMsg, "알림" ..);
			//오토매크�?사용�?


			//PostQuitMessage(0);
			PostMessage( _g_hWnd, WM_CLOSE, NULL, NULL );			
		}
		break;

	case AHNHS_ACTAPC_DETECT_KDTRACE_CHANGED:
	case AHNHS_ACTAPC_DETECT_KDTRACE:
		{
			wsprintf ( szMsg, "[HS Code=%x] Detected Debuging.", lCode);
			MessageBox( _g_hWnd, szMsg, "HSError", MB_OK );

			// 게임 내에�?알림 메시지�?발생합니�?
//			MsgBox (szMsg, "알림" ..);
			// 사용자가 게임프로그램�?디버�?작업�?진행�?가능성�?높으므�?종료�?권장합니�?
			//PostQuitMessage(0);
			PostMessage( _g_hWnd, WM_CLOSE, NULL, NULL );
		}
		break;
	case AHNHS_ACTAPC_DETECT_HOOKFUNCTION:
	case AHNHS_ACTAPC_DETECT_MESSAGEHOOK:
	case AHNHS_ACTAPC_DETECT_MODULE_CHANGE:
		{
			wsprintf ( szMsg, "[HS Code=%x] HackShield Error.", lCode );
			MessageBox( _g_hWnd, szMsg, "HSError", MB_OK );
			// 게임 내에�?알림 메시지�?발생합니�?
//			MsgBox (szMsg, "알림" ..);
			// 게임종료�?권장�?


			//PostQuitMessage(0);
			PostMessage( _g_hWnd, WM_CLOSE, NULL, NULL );
		}
		break;
	case AHNHS_ENGINE_DETECT_GENERAL_HACK:
	case AHNHS_ACTAPC_DETECT_ALREADYHOOKED:
	case AHNHS_ACTAPC_DETECT_DRIVERFAILED:
//	case AHNHS_ACTAPC_DETECT_SPEEDHACK_APP:
		{
			// 위의 경우�?별도�?처리하지 않으셔도 됩니�?
			break;
		}
	}
	return 1;
}

// �?HS_PauseService :
//    특정 XP OS에서 채팅�?한글�?입력�?불가능한 경우,
//    키보�?MSG Hooking 보호 기능�?일시적으�?해제하는 함수입니�?
BOOL HS_PauseService ( void )
{
	int		nReturn = 0;
	TCHAR	szMsg[MAX_PATH];

	nReturn = _AhnHS_PauseService ( AHNHS_CHKOPT_MESSAGEHOOK );

	if ( nReturn != HS_ERR_OK )
	{
		switch ( nReturn )
		{
		case HS_ERR_NOT_INITIALIZED:
			{
				wsprintf ( szMsg, "[HS Code=%x] PauseService: _Ahn_HS_Initialize��Ҫ��ʼ���� ", nReturn );
					break;
			}
		case HS_ERR_SERVICE_NOT_RUNNING:
			{
				wsprintf ( szMsg, "[HS Code=%x] PauseService: _Ahn_HS_StartService��Ҫִ�С�", nReturn );
				break;
			}

		default:
			{
				wsprintf ( szMsg, "[HS Code=%x] PauseService: ������δ֪�Ĵ���", 
					nReturn );
				break;
			}
		}
		// 게임내에�?알림 메시지�?발생합니�?
//		MsgBox (szMsg, "알림" ..);
		return FALSE;
	}
	return TRUE;
}

// _AhnHS_PauseService() 함수�?이용하여,
// 해제�?키보�?MSG Hooking 보호 기능�?재실�?한다.
BOOL HS_ResumeService ( void )
{
	int		nReturn = 0;
	TCHAR	szMsg[MAX_PATH];

	nReturn = _AhnHS_ResumeService ( AHNHS_CHKOPT_MESSAGEHOOK );

	if ( nReturn != HS_ERR_OK )
	{
		switch ( nReturn )
		{
		case HS_ERR_NOT_INITIALIZED:
			{
				wsprintf ( szMsg, "[HS Code=%x] ResumeService: _Ahn_HS_Initialize��Ҫ��ʼ����", nReturn );
					break;
			}
		case HS_ERR_SERVICE_NOT_RUNNING:
			{
				wsprintf ( szMsg, "[HS Code=%x] ResumeService: _Ahn_HS_StartService��Ҫִ�С�", nReturn );
					break;
			}

		default:
			{
				wsprintf( szMsg, "[HS Code=%x] ResumeService: ������δ֪�Ĵ���", nReturn );
					break;
			}
		}
		// 게임내에�?알림 메시지�?발생합니�?
//		MsgBox (szMsg, "알림" ..);
		return FALSE;
	}
	return TRUE;
}

void HS_SaveFuncAddress()
{
//	TCHAR	szMsg[MAX_PATH];

    int nResult = _AhnHS_SaveFuncAddress( 3,
											HS_Init,
											HS_CallbackProc,
											CHackShieldManager::NetworkMsgParse
											);
}

#endif
