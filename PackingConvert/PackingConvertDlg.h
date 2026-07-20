// PackingConvertDlg.h : header file
//

#pragma once

#define WM_CONVERSION_DONE (WM_APP + 1)

struct TPARAM
{
	CProgressCtrl* m_Progress;
	CListBox*      m_List;
	CButton*       m_BtStart;
	CButton*       m_BtBrown;
	int            m_OldEncrypt;
	int            m_NewEncrypt;
	HWND           m_hNotifyWnd;
};

UINT ThreadFunc_Convert(LPVOID lpParam);

class CPackingConvertDlg : public CDialog
{
	CButton*        pBtStart;
	CButton*        pBtBrown;
	CComboBox*      pPathCombo;
	CListBox*       pList;
	CComboBox*      pCombox1;
	CComboBox*      pCombox2;
	CProgressCtrl*  pProgress;
	CWinThread*     pThread;
	TPARAM          pParam;

public:
	CPackingConvertDlg(CWnd* pParent = NULL);

	void BrowseCurrentAllFile(const CString& strDir, int nDepth = 0);
	void LoadPathHistory();
	void SavePathHistory(const CString& strPath);

	enum { IDD = IDD_PACKINGCONVERT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);

	HICON m_hIcon;

	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg LRESULT OnConversionDone(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton2();
};
