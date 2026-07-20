// PackingConvertDlg.cpp : implementation file
//

#include "stdafx.h"
#include "PackingConvert.h"
#include "PackingConvertDlg.h"
#include ".\packingconvertdlg.h"
#include "MHFileEx.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

#include "shlwapi.h"
#pragma comment(lib,"shlwapi.lib")


// CPackingConvertDlg dialog

CPackingConvertDlg::CPackingConvertDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CPackingConvertDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CPackingConvertDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CPackingConvertDlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_CONVERSION_DONE, OnConversionDone)
	ON_BN_CLICKED(IDC_BUTTON1, OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, OnBnClickedButton2)
END_MESSAGE_MAP()


// CPackingConvertDlg message handlers

BOOL CPackingConvertDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	SetIcon(m_hIcon, TRUE);
	SetIcon(m_hIcon, FALSE);

	pPathCombo = (CComboBox*)GetDlgItem(IDC_EDIT1);
	pList      = (CListBox*)GetDlgItem(IDC_LIST1);
	pCombox1   = (CComboBox*)GetDlgItem(IDC_COMBO_OLD);
	pCombox2   = (CComboBox*)GetDlgItem(IDC_COMBO_NEW);
	pBtStart   = (CButton*)GetDlgItem(IDC_BUTTON2);
	pBtBrown   = (CButton*)GetDlgItem(IDC_BUTTON1);
	pProgress  = (CProgressCtrl*)GetDlgItem(IDC_PROGRESS1);

	pParam.m_BtStart    = pBtStart;
	pParam.m_BtBrown    = pBtBrown;
	pParam.m_List       = pList;
	pParam.m_Progress   = pProgress;
	pParam.m_hNotifyWnd = GetSafeHwnd();
	pParam.m_OldEncrypt = pCombox1->GetCurSel() + 1;
	pParam.m_NewEncrypt = pCombox2->GetCurSel() + 1;

	LoadPathHistory();

	for(int i = 1; i < 21; i++)
	{
		char TempStr[50];
		sprintf_s(TempStr, sizeof(TempStr), "%d level encrypt", i);
		pCombox1->AddString(TempStr);
		pCombox2->AddString(TempStr);
	}
	
	return TRUE;
}

void CPackingConvertDlg::LoadPathHistory()
{
	char szPath[MAX_PATH] = {0};
	GetModuleFileNameA(NULL, szPath, MAX_PATH);
	char* pSlash = strrchr(szPath, '\\');
	if(pSlash)
		*(pSlash + 1) = '\0';
	if(strlen(szPath) + sizeof("PackingConvert_History.ini") >= MAX_PATH)
		return;
	strcat_s(szPath, sizeof(szPath), "PackingConvert_History.ini");

	for(int i = 0; i < 10; i++)
	{
		char key[16] = {0};
		char value[MAX_PATH] = {0};
		sprintf_s(key, sizeof(key), "Path%d", i);
		GetPrivateProfileStringA("History", key, "", value, MAX_PATH, szPath);
		if(value[0] != '\0')
			pPathCombo->AddString(value);
	}
}

void CPackingConvertDlg::SavePathHistory(const CString& strPath)
{
	if(strPath.IsEmpty())
		return;

	char szPath[MAX_PATH] = {0};
	GetModuleFileNameA(NULL, szPath, MAX_PATH);
	char* pSlash = strrchr(szPath, '\\');
	if(pSlash)
		*(pSlash + 1) = '\0';
	if(strlen(szPath) + sizeof("PackingConvert_History.ini") >= MAX_PATH)
		return;
	strcat_s(szPath, sizeof(szPath), "PackingConvert_History.ini");

	CStringArray arr;
	arr.Add(strPath);
	for(int i = 0; i < pPathCombo->GetCount() && arr.GetSize() < 10; i++)
	{
		CString item;
		pPathCombo->GetLBText(i, item);
		if(item.CompareNoCase(strPath) != 0)
			arr.Add(item);
	}

	WritePrivateProfileStringA("History", NULL, NULL, szPath);
	for(int i = 0; i < arr.GetSize(); i++)
	{
		char key[16] = {0};
		sprintf_s(key, sizeof(key), "Path%d", i);
		WritePrivateProfileStringA("History", key, arr[i], szPath);
	}
}

void CPackingConvertDlg::OnPaint() 
{
	if (IsIconic())
	{
		CPaintDC dc(this);

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

HCURSOR CPackingConvertDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CPackingConvertDlg::OnBnClickedButton1()
{
	CString strFolderPath;
	BROWSEINFO broInfo = {0};
	TCHAR szDisName[MAX_PATH] = {0};

	broInfo.hwndOwner        = this->m_hWnd;
	broInfo.pidlRoot         = NULL;
	broInfo.pszDisplayName   = szDisName;
	broInfo.lpszTitle        = _T("Select Folder");
	broInfo.ulFlags          = BIF_NEWDIALOGSTYLE | BIF_DONTGOBELOWDOMAIN
	                         | BIF_RETURNONLYFSDIRS | BIF_RETURNFSANCESTORS;
	broInfo.lpfn             = NULL;
	broInfo.lParam           = NULL;
	broInfo.iImage           = IDR_MAINFRAME;

	LPITEMIDLIST pIDList = SHBrowseForFolder(&broInfo);
	if (pIDList != NULL)
	{
		if(SHGetPathFromIDList(pIDList, szDisName))
		{
			strFolderPath = szDisName;

			pPathCombo->SetWindowText(strFolderPath);
			pPathCombo->AddString(strFolderPath);
			SavePathHistory(strFolderPath);

			pList->ResetContent();
			BrowseCurrentAllFile(strFolderPath);
		}
		CoTaskMemFree(pIDList);
	}
}

void CPackingConvertDlg::BrowseCurrentAllFile(const CString& strDir, int nDepth)
{
	const int MAX_RECURSION_DEPTH = 32;
	if(strDir.IsEmpty() || nDepth > MAX_RECURSION_DEPTH)
		return;

	CString strSearch = strDir;
	int nLen = strSearch.GetLength();
	if(nLen > 0 && strSearch.GetAt(nLen - 1) != '\\')
		strSearch += _T("\\");
	strSearch += _T("*.*");

	CFileFind finder;
	BOOL bWorking = finder.FindFile(strSearch);
	while(bWorking)
	{
		bWorking = finder.FindNextFile();
		CString strPath = finder.GetFilePath();

		if(finder.IsDirectory())
		{
			if(!finder.IsDots())
				BrowseCurrentAllFile(strPath, nDepth + 1);
		}
		else
		{
			int dotPos = strPath.ReverseFind('.');
			if(dotPos < 0)
				continue;

			CString fileExt = strPath.Right(strPath.GetLength() - dotPos);
			fileExt.MakeLower();

			if(fileExt == _T(".bin")  ||
			   fileExt == _T(".beff") ||
			   fileExt == _T(".befl") ||
			   fileExt == _T(".bmhm") ||
			   fileExt == _T(".bsad"))
			{
				pList->AddString(strPath);
			}
		}
	}
}

void CPackingConvertDlg::OnBnClickedButton2()
{
	if(pList->GetCount() == 0)
		return;

	CString strPath;
	pPathCombo->GetWindowText(strPath);
	if(!strPath.IsEmpty())
	{
		SavePathHistory(strPath);
		pPathCombo->AddString(strPath);
	}

	pParam.m_OldEncrypt = pCombox1->GetCurSel() + 1;
	pParam.m_NewEncrypt = pCombox2->GetCurSel() + 1;

	pBtStart->EnableWindow(FALSE);
	pBtBrown->EnableWindow(FALSE);
	pThread = AfxBeginThread(ThreadFunc_Convert, &pParam);
}

LRESULT CPackingConvertDlg::OnConversionDone(WPARAM wParam, LPARAM lParam)
{
	pBtStart->EnableWindow(TRUE);
	pBtBrown->EnableWindow(TRUE);
	return 0;
}

UINT ThreadFunc_Convert(LPVOID lpParam)
{
	TPARAM* pParam = (TPARAM*)lpParam;
	if(pParam == NULL)
		return 1;

	int nCount = pParam->m_List->GetCount();
	pParam->m_Progress->SetRange(0, nCount);
	pParam->m_Progress->SetStep(1);
	pParam->m_Progress->SetPos(0);

	CMHFileEx cMHFile;
	for(int i = 0; i < nCount; i++)
	{
		char TempPath[MAX_PATH] = {0};
		pParam->m_List->GetText(i, TempPath);

		cMHFile.SetEncryptNum(pParam->m_OldEncrypt);
		if(!cMHFile.OpenBin(TempPath))
		{
			// Log error and continue with next file
			pParam->m_Progress->SetPos(i + 1);
			continue;
		}

		cMHFile.SetEncryptNum(pParam->m_NewEncrypt);
		cMHFile.SaveToBin();
		pParam->m_Progress->SetPos(i + 1);
	}

	// Notify UI thread to re-enable buttons (thread-safe)
	if(::IsWindow(pParam->m_hNotifyWnd))
		::PostMessage(pParam->m_hNotifyWnd, WM_CONVERSION_DONE, 0, 0);

	return 0;
}
