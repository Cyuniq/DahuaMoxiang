// PackingConvert.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "PackingConvert.h"
#include "PackingConvertDlg.h"
#include "MHFileEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CPackingConvertApp

BEGIN_MESSAGE_MAP(CPackingConvertApp, CWinApp)
	ON_COMMAND(ID_HELP, CWinApp::OnHelp)
END_MESSAGE_MAP()


// CPackingConvertApp construction

CPackingConvertApp::CPackingConvertApp()
{
}


// The one and only CPackingConvertApp object

CPackingConvertApp theApp;


// CPackingConvertApp initialization

static BOOL IsBinExt(const char* szFileName)
{
	const char* szExt = strrchr(szFileName, '.');
	if(szExt == NULL)
		return FALSE;

	if(_stricmp(szExt, ".bin") == 0 ||
	   _stricmp(szExt, ".beff") == 0 ||
	   _stricmp(szExt, ".befl") == 0 ||
	   _stricmp(szExt, ".bmhm") == 0 ||
	   _stricmp(szExt, ".bsad") == 0)
		return TRUE;

	return FALSE;
}

static BOOL ConvertSingleFile(const char* szInput, const char* szOutput, int nOldEncrypt, int nNewEncrypt)
{
	CMHFileEx file;
	file.SetEncryptNum(nOldEncrypt);

	BOOL bOpened = FALSE;
	if(IsBinExt(szInput))
	{
		bOpened = file.OpenBin(szInput);
	}
	else
	{
		bOpened = file.OpenTxt(szInput);
	}

	if(!bOpened)
		return FALSE;

	file.SetEncryptNum(nNewEncrypt);

	if(IsBinExt(szOutput))
		return file.SaveToBin(szOutput);
	else
		return file.SaveToTxt(szOutput);
}

static BOOL ConvertFolder(const char* szFolder, int nOldEncrypt, int nNewEncrypt)
{
	char szSearch[MAX_PATH] = {0};
	strncpy_s(szSearch, sizeof(szSearch), szFolder, _TRUNCATE);
	int nLen = (int)strlen(szSearch);
	if(nLen > 0 && szSearch[nLen - 1] != '\\')
		strcat_s(szSearch, sizeof(szSearch), "\\");
	strcat_s(szSearch, sizeof(szSearch), "*.*");

	BOOL bAny = FALSE;
	WIN32_FIND_DATAA findData;
	HANDLE hFind = FindFirstFileA(szSearch, &findData);
	if(hFind == INVALID_HANDLE_VALUE)
		return FALSE;

	do
	{
		if(strcmp(findData.cFileName, ".") == 0 || strcmp(findData.cFileName, "..") == 0)
			continue;

		char szPath[MAX_PATH] = {0};
		strncpy_s(szPath, sizeof(szPath), szFolder, _TRUNCATE);
		if(szPath[strlen(szPath)-1] != '\\')
			strcat_s(szPath, sizeof(szPath), "\\");
		strcat_s(szPath, sizeof(szPath), findData.cFileName);

		if(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if(ConvertFolder(szPath, nOldEncrypt, nNewEncrypt))
				bAny = TRUE;
		}
		else
		{
			const char* szExt = strrchr(findData.cFileName, '.');
			if(szExt && (
			   _stricmp(szExt, ".bin") == 0 ||
			   _stricmp(szExt, ".beff") == 0 ||
			   _stricmp(szExt, ".befl") == 0 ||
			   _stricmp(szExt, ".bmhm") == 0 ||
			   _stricmp(szExt, ".bsad") == 0))
			{
				char szOutput[MAX_PATH] = {0};
				strncpy_s(szOutput, sizeof(szOutput), szPath, _TRUNCATE);
				char* pDot = strrchr(szOutput, '.');
				if(pDot) *pDot = '\0';
				strcat_s(szOutput, sizeof(szOutput), ".bin");
				if(ConvertSingleFile(szPath, szOutput, nOldEncrypt, nNewEncrypt))
					bAny = TRUE;
			}
		}
	} while(FindNextFileA(hFind, &findData));

	FindClose(hFind);
	return bAny;
}

BOOL CPackingConvertApp::InitInstance()
{
	InitCommonControls();

	CWinApp::InitInstance();

	AfxEnableControlContainer();

	SetRegistryKey(_T("PackingConvert"));

	// Parse command line manually (GUI app __argv may be unreliable)
	LPWSTR lpCmdLine = GetCommandLineW();
	int argc = 0;
	LPWSTR* argvW = CommandLineToArgvW(lpCmdLine, &argc);

	char argv[16][MAX_PATH] = {0};
	int validArgs = min(argc, 16);
	for(int i = 0; i < validArgs; i++)
	{
		WideCharToMultiByte(CP_ACP, 0, argvW[i], -1, argv[i], MAX_PATH, NULL, NULL);
	}
	LocalFree(argvW);

	// Command-line mode: PackingConvert.exe <input> <output> <oldEncrypt> <newEncrypt>
	// or: PackingConvert.exe <folder> <oldEncrypt> <newEncrypt>
	if(validArgs == 5)
	{
		int nOld = atoi(argv[3]);
		int nNew = atoi(argv[4]);
		if(nOld < 1) nOld = 1;
		if(nNew < 1) nNew = 1;

		ConvertSingleFile(argv[1], argv[2], nOld, nNew);
		return FALSE;
	}
	else if(validArgs == 4)
	{
		int nOld = atoi(argv[2]);
		int nNew = atoi(argv[3]);
		if(nOld < 1) nOld = 1;
		if(nNew < 1) nNew = 1;

		ConvertFolder(argv[1], nOld, nNew);
		return FALSE;
	}

	// GUI mode
	CPackingConvertDlg dlg;
	m_pMainWnd = &dlg;
	dlg.DoModal();

	return FALSE;
}
