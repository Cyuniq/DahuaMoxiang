// CharacterView.cpp : implementation file
//

#include "stdafx.h"
#include "DS_RMTool.h"
#include "CharacterView.h"
#include "Characterinfo.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CCharacterView

IMPLEMENT_DYNCREATE(CCharacterView, CFormView)

CCharacterView::CCharacterView()
	: CFormView(CCharacterView::IDD)
{
	//{{AFX_DATA_INIT(CCharacterView)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT

	m_pSheet = NULL;

	for(int i=0;i<eCharPage_Max;++i)
		m_pPageList[i] = NULL;
}

CCharacterView::~CCharacterView()
{
	SAFE_DELETE(m_pSheet);

	for(int i=0;i<eCharPage_Max;++i)
		SAFE_DELETE(m_pPageList[i]);
}

void CCharacterView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CCharacterView)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CCharacterView, CFormView)
	//{{AFX_MSG_MAP(CCharacterView)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CCharacterView diagnostics

#ifdef _DEBUG
void CCharacterView::AssertValid() const
{
	CFormView::AssertValid();
}

void CCharacterView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CCharacterView message handlers
void CCharacterView::OnInitialUpdate() 
{
	CFormView::OnInitialUpdate();
	
	// Build the property-sheet host once the form view exists.
	GetParentFrame()->RecalcLayout();
	ResizeParentToFit();

// Create the property sheet inside the placeholder window.
	CWnd* pwndPropertySheetHolder = GetDlgItem(IDC_PROPSHEET);
	m_pSheet = new CLDPropSheet;

	// Only the character info page is currently hosted here.
	CCharacterInfo*	pPage = new CCharacterInfo;
	m_pPageList[eCharPage_CharacterInfo] = pPage;

	// forScope 확장 제거: i를 루프 밖에서도 사용하므로 외부 선언
	int i;
	for(i=0;i<eCharPage_Max;++i)
	{
		if( m_pPageList[i] != NULL )
			m_pSheet->AddPage(m_pPageList[i]);
	}
	if(!m_pSheet->Create(pwndPropertySheetHolder, WS_CHILD | WS_VISIBLE, 0)) 
	{
		SAFE_DELETE(m_pSheet);

		for(int i=0;i<eCharPage_Max;++i)
			SAFE_DELETE(m_pPageList[i]);
		return;
	}

	for(i=eCharPage_Max-1;i>=0;--i)
		m_pSheet->SetActivePage(i);

	// Fit the sheet into the placeholder so the controls keep the old layout.
	CRect rectPropertySheet;
	pwndPropertySheetHolder->SetWindowPos(NULL, 0, 0, 1260, 800, SWP_NOZORDER | SWP_NOACTIVATE);
	pwndPropertySheetHolder->GetWindowRect(rectPropertySheet);
	m_pSheet->SetWindowPos(NULL, 0, 0, rectPropertySheet.Width(), rectPropertySheet.Height(),
	SWP_NOZORDER | SWP_NOACTIVATE);
//
}

void CCharacterView::UpdateMainQuestData( TMSG_MAINQUESTINFO* pMsg )
{
	CCharacterInfo* pPage = GetCharacterInfoPage();
	// 防御晚到的网络消息：页面窗口可能已销毁但 C++ 对象仍存在
	if( pPage && ::IsWindow(pPage->GetSafeHwnd()) )
		pPage->UpdateMainQuestData( pMsg );
}

void CCharacterView::UpdateSubQuestData( TMSG_SUBQUESTINFO* pMsg )
{
	CCharacterInfo* pPage = GetCharacterInfoPage();
	if( pPage && ::IsWindow(pPage->GetSafeHwnd()) )
		pPage->UpdateSubQuestData( pMsg );
}

void CCharacterView::ChangeLoginPoint( DWORD dwMapNum )
{
	CCharacterInfo* pPage = GetCharacterInfoPage();
	if( pPage && ::IsWindow(pPage->GetSafeHwnd()) )
		pPage->ChangeLoginPoint( dwMapNum );
}
