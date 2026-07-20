#include "stdafx.h"
#include "OptionDialog.h"
#include "WindowIDEnum.h"
#include "./Interface/cWindowManager.h"
#include "./Interface/cPushupButton.h"
#include "./Interface/cGuageBar.h"
#include "./Interface/cCheckBox.h"
#include "./interface/cStatic.h"
#include "./interface/cButton.h"
#include "MacroManager.h"
#include "GameIn.h"
#include "cMsgBox.h"
#include "ObjectManager.h"
#include "./interface/cScriptManager.h"
#include "ChatManager.h"
#include "GameResourceManager.h"
#include "Engine/GraphicEngine.h"

#include "MacroDialog.h"

#include "MainBarDialog.h"

namespace
{
	struct ResolutionPreset
	{
		DWORD width;
		DWORD height;
	};

	const ResolutionPreset kResolutionPresets[] =
	{
		{ 1024, 768 },
		{ 1280, 720 },
		{ 1366, 768 },
		{ 1600, 900 },
		{ 1920, 1080 },
	};

	const LONG OTI_BTN_RES_PREV = 190001;
	const LONG OTI_BTN_RES_NEXT = 190002;

	// Fixed relative positions within sheet 2 (graphic tab).
	// Y=168 was original (between brightness and shadow rows).
	// Y=350 places the row at the bottom, below "效果呈现".
	// Adjusted up by 3 px from 350 -> 347 on 2026-07-19.
	// Aligned with the yellow section header above (e.g. "效果呈现"): X=11.
	const LONG kResLabelX  = 11;
	const LONG kResValueX  = 68;   // keep original offset from label
	const LONG kResPrevX   = 152;
	const LONG kResNextX   = 170;
	const LONG kResRowY    = 347;

	int FindNearestResolutionPresetIndex(DWORD width, DWORD height)
	{
		int bestIndex = 0;
		DWORD bestDistance = 0xffffffff;
		for( int i = 0; i < (int)(sizeof(kResolutionPresets) / sizeof(kResolutionPresets[0])); ++i )
		{
			int dw = (int)width - (int)kResolutionPresets[i].width;
			int dh = (int)height - (int)kResolutionPresets[i].height;
			DWORD distance = (DWORD)(dw * dw + dh * dh);
			if( distance < bestDistance )
			{
				bestDistance = distance;
				bestIndex = i;
			}
		}
		return bestIndex;
	}

	BOOL SaveLauncherConfigForRuntime(DWORD width, DWORD height, BOOL bWindowed)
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

	void OptionDialogResolutionBtnFunc(LONG lId, void* p, DWORD we)
	{
		COptionDialog* pOptionDlg = (COptionDialog*)WINDOWMGR->GetWindowForID( OTI_TABDLG );
		if( pOptionDlg )
			pOptionDlg->OnActionEvent(lId, pOptionDlg, we);
	}
}


COptionDialog::COptionDialog()
{
//	m_pBtnPreview = NULL;
	m_pResolutionLabel = NULL;
	m_pResolutionValue = NULL;
	m_pResolutionPrevBtn = NULL;
	m_pResolutionNextBtn = NULL;
	m_nResolutionSelectIndex = 0;
}

COptionDialog::~COptionDialog()
{

}

void COptionDialog::Add(cWindow * window)
{
	if(window->GetType() == WT_PUSHUPBUTTON)
		AddTabBtn(curIdx1++, (cPushupButton * )window);
	else if(window->GetType() == WT_DIALOG)
		AddTabSheet(curIdx2++, window);
	else 
		cTabDialog::Add(window);
}

void COptionDialog::Linking()
{
//	m_pBtnPreview = (cButton*)GetWindowForID( OTI_BTN_PREVIEW );
//	m_pBtnPreview->SetDisable( TRUE );
	EnsureResolutionControls();

	//SW050824 üũ�ڽ� ���� ����
#ifndef _JAPAN_LOCAL_
	cWindow* pWnd = ((cWindow*)((cDialog*)GetTabSheet(2))->GetWindowForID( OTI_CB_AUTOCONTROL ));
	cImage ToolTipImage;
	SCRIPTMGR->GetImage( 63, &ToolTipImage, PFT_HARDPATH );
	pWnd->SetToolTip( CHATMGR->GetChatMsg(1098), RGBA_MAKE(255, 255, 255, 255), &ToolTipImage, TTCLR_DEFAULT );
#endif
}

void COptionDialog::SetActive(BOOL val)
{
	if( !m_bDisable )
	{
		if( val )
		{
			m_GameOption = *( OPTIONMGR->GetGameOption() );
			m_nResolutionSelectIndex = FindNearestResolutionPresetIndex(
				GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth,
				GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight);
			UpdateData( FALSE );
		}

		cTabDialog::SetActive(val);
	}

//--- main bar icon
	CMainBarDialog* pDlg = GAMEIN->GetMainInterfaceDialog();
	if( pDlg )
		pDlg->SetPushBarIcon( OPT_OPTIONDLGICON, m_bActive );
}

void COptionDialog::UpdateData( BOOL bSave )
{
	cDialog* pDlg;

	if( bSave )	// ���õ� �ɼ� �������� 
	{
		pDlg = (cDialog*)GetTabSheet( 0 );	
		m_GameOption.bNoDeal		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NODEAL ))->IsChecked();
		m_GameOption.bNoParty		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOPARTY ))->IsChecked();
		m_GameOption.bNoFriend		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOFRIEND ))->IsChecked();
		m_GameOption.bNoVimu		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOFIGHT ))->IsChecked();
		m_GameOption.bNameMunpa		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPANAME ))->IsChecked();
		m_GameOption.bNameParty		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_PARTYNAME ))->IsChecked();
		m_GameOption.bNameOthers	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_OTHERSNAME ))->IsChecked();
		m_GameOption.bNoMemberDamage	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MEMBERDAMAGE ))->IsChecked();
		m_GameOption.bNoGameTip		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_GAMETIP ))->IsChecked();
		// magi82 - �α��νø� ���ļҰ�â �ɼ����� 070108
		m_GameOption.bMunpaIntro	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPAPR ))->IsChecked();
		//////////////////////////////////////////////////////////////////////////
		m_GameOption.nMacroMode		= ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_MACROMODE ))->IsPushed();
		
		pDlg = (cDialog*)GetTabSheet( 1 );
		m_GameOption.bNoWhisper		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOWHISPER ))->IsChecked();
		m_GameOption.bNoChatting	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOCHATTING ))->IsChecked();
		m_GameOption.bNoBalloon		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOBALLOON ))->IsChecked();
		m_GameOption.bAutoHide		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOHIDE ))->IsChecked();
		m_GameOption.bNoShoutChat	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_WORLDHIDE ))->IsChecked();
		m_GameOption.bNoGuildChat	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPAHIDE ))->IsChecked();
		m_GameOption.bNoAllianceChat= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_ALLMUNPAHIDE ))->IsChecked();
		m_GameOption.bNoSystemMsg	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOSYSTEMMSG ))->IsChecked();
		m_GameOption.bNoExpMsg		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOACQUIREMSG ))->IsChecked();
		m_GameOption.bNoItemMsg		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOITEMMSG ))->IsChecked();

		pDlg = (cDialog*)GetTabSheet( 2 ); // �ɼǿ��� �׷��ȼ����κ��̴�.
		m_GameOption.nGamma			= ((cGuageBar*)pDlg->GetWindowForID( OTI_GB_GAMMA ))->GetCurValue(); // ���ӹ��
		m_GameOption.nSightDistance = ((cGuageBar*)pDlg->GetWindowForID( OTI_GB_SIGHT ))->GetCurValue(); // �þ߰Ÿ�
//		m_GameOption.bGraphicCursor = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_CURSOR ))->IsChecked();
		m_GameOption.bShadowHero	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HEROSHADOW ))->IsChecked(  ); // �ڽ�
		m_GameOption.bShadowMonster = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MONSTERSHADOW ))->IsChecked(  ); // ����/NPC
		m_GameOption.bShadowOthers	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_OTHERSSHADOW ))->IsChecked( ); // �ٸ��ɸ���
		m_GameOption.bNoAvatarView = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AVATA ))->IsChecked();
	

		//SW050822 Add RadioBtn for GraphicCtrl
#ifndef _JAPAN_LOCAL_		
		m_GameOption.nEffectSnow    = ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SNOWEFFECT ))->IsChecked( ); // �� On/Off 2005.12.28���߰�	

		m_GameOption.bAutoCtrl		= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOCONTROL ))->IsChecked();
		m_GameOption.bAmbientMax	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AMBIENT ))->IsChecked();
		
//		if( ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_BASICGRAPHIC ))->IsPushed() )
//		{
//			m_GameOption.nLODMode = MODEL_LOD_USING_MODE_DEFAULT;
//		}
//		else if( ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_DOWNGRAPHIC ))->IsPushed() )
//		{
//			m_GameOption.nLODMode = MODEL_LOD_USING_MODE_SET_LEVEL;
//		}

		m_GameOption.nLODMode = ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_DOWNGRAPHIC ))->IsPushed(); // �׷��� ����
		m_GameOption.nEffectMode = ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_ONEEFFECT ))->IsPushed();// ����Ʈ ǥ��


//		else if( ((cPushupButton*)pDlg->GetWindowForID( OTI_PB_ALLOFFEFFECT ))->IsPushed() )
//		{
//			m_GameOption.nEffectMode = eOO_EFFECT_NOT_USE;
//		}
#endif
		pDlg = (cDialog*)GetTabSheet( 3 );
		m_GameOption.bSoundBGM			= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_BGMSOUND ))->IsChecked();
		m_GameOption.bSoundEnvironment	= ((cCheckBox*)pDlg->GetWindowForID( OTI_CB_ENVSOUND ))->IsChecked();
		m_GameOption.nVolumnBGM			= ((cGuageBar*)pDlg->GetWindowForID( OTI_GB_BGMSOUND ))->GetCurValue();
		m_GameOption.nVolumnEnvironment = ((cGuageBar*)pDlg->GetWindowForID( OTI_GB_ENVSOUND ))->GetCurValue();

	}
	else	//���� ������ �ͼ� â ���� (�⺻������ â�� ��)
	{
		pDlg = (cDialog*)GetTabSheet( 0 );	
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NODEAL ))->SetChecked( m_GameOption.bNoDeal );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOPARTY ))->SetChecked( m_GameOption.bNoParty );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOFRIEND ))->SetChecked( m_GameOption.bNoFriend );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOFIGHT ))->SetChecked( m_GameOption.bNoVimu );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPANAME ))->SetChecked( m_GameOption.bNameMunpa );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_PARTYNAME ))->SetChecked( m_GameOption.bNameParty );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_OTHERSNAME ))->SetChecked( m_GameOption.bNameOthers );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MEMBERDAMAGE ))->SetChecked( m_GameOption.bNoMemberDamage );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_GAMETIP ))->SetChecked( m_GameOption.bNoGameTip );
		// magi82 - �α��νø� ���ļҰ�â �ɼ����� 070108
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPAPR ))->SetChecked( m_GameOption.bMunpaIntro );
		//////////////////////////////////////////////////////////////////////////
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_CHATMODE ))->SetPush( !m_GameOption.nMacroMode );
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_MACROMODE ))->SetPush( m_GameOption.nMacroMode );
		
		pDlg = (cDialog*)GetTabSheet( 1 );	
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOWHISPER ))->SetChecked( m_GameOption.bNoWhisper );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOCHATTING ))->SetChecked( m_GameOption.bNoChatting );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOBALLOON ))->SetChecked( m_GameOption.bNoBalloon );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOHIDE ))->SetChecked( m_GameOption.bAutoHide );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_WORLDHIDE ))->SetChecked( m_GameOption.bNoShoutChat );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MUNPAHIDE ))->SetChecked( m_GameOption.bNoGuildChat );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_ALLMUNPAHIDE ))->SetChecked( m_GameOption.bNoAllianceChat );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOSYSTEMMSG ))->SetChecked( m_GameOption.bNoSystemMsg );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOACQUIREMSG ))->SetChecked( m_GameOption.bNoExpMsg );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_NOITEMMSG ))->SetChecked( m_GameOption.bNoItemMsg );

		pDlg = (cDialog*)GetTabSheet( 2 );
		((cGuageBar*)pDlg->GetWindowForID( OTI_GB_GAMMA ))->SetCurValue( m_GameOption.nGamma );
		((cGuageBar*)pDlg->GetWindowForID( OTI_GB_SIGHT ))->SetCurValue( m_GameOption.nSightDistance );
//		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_CURSOR ))->SetChecked( m_GameOption.bGraphicCursor );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_HEROSHADOW ))->SetChecked( m_GameOption.bShadowHero );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_MONSTERSHADOW ))->SetChecked( m_GameOption.bShadowMonster );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_OTHERSSHADOW ))->SetChecked( m_GameOption.bShadowOthers );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AVATA ))->SetChecked( m_GameOption.bNoAvatarView );



#ifndef _JAPAN_LOCAL_
		// �� ����Ʈ �߰� ���� 2005.12.28 �� On/Off �߰� 
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_SNOWEFFECT ))->SetChecked( m_GameOption.nEffectSnow );

		//SW050822 Add RadioBtn for GraphicCtrl
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AUTOCONTROL ))->SetChecked( m_GameOption.bAutoCtrl );
		//SW060904 Add MapAmbientCtrlOptn
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_AMBIENT ))->SetChecked( m_GameOption.bAmbientMax );
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_BASICGRAPHIC ))->SetPush( !m_GameOption.nLODMode );
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_DOWNGRAPHIC ))->SetPush( m_GameOption.nLODMode );
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_BASICEFFECT ))->SetPush( !m_GameOption.nEffectMode );
		((cPushupButton*)pDlg->GetWindowForID( OTI_PB_ONEEFFECT ))->SetPush( m_GameOption.nEffectMode );

		DisableGraphicTab(m_GameOption.bAutoCtrl);
//		else if( m_GameOption.nEffectMode == eOO_EFFECT_NOT_USE )
//		{
//			((cPushupButton*)pDlg->GetWindowForID( OTI_PB_ALLOFFEFFECT ))->SetPush( TRUE );
//		}
#endif
		pDlg = (cDialog*)GetTabSheet( 3 );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_BGMSOUND ))->SetChecked( m_GameOption.bSoundBGM );
		((cCheckBox*)pDlg->GetWindowForID( OTI_CB_ENVSOUND ))->SetChecked( m_GameOption.bSoundEnvironment );
		((cGuageBar*)pDlg->GetWindowForID( OTI_GB_BGMSOUND ))->SetCurValue( m_GameOption.nVolumnBGM );
		((cGuageBar*)pDlg->GetWindowForID( OTI_GB_ENVSOUND ))->SetCurValue( m_GameOption.nVolumnEnvironment );

	}
}

void COptionDialog::OnActionEvent(LONG lId, void * p, DWORD we)
{
	if( we & WE_BTNCLICK )
	{
		if( lId == OTI_BTN_OK )
		{
			UpdateData( TRUE );
			// magi82 - �α��νø� ���ļҰ�â �ɼ����� 070108
			if( m_GameOption.bMunpaIntro )
			{
				// �ɼ�â Ȯ���� �������� ���ļҰ�â���Ⱑ TRUE�� ���� �����Ƿ�
				// ��� FLASE�� �ٲٰ� ���������� �ٽ� TRUE�� �ٲ㼭 �ɼǰ��� �����Ѵ�.
				m_GameOption.bMunpaIntro = FALSE;
				OPTIONMGR->SetGameOption( &m_GameOption );
				OPTIONMGR->ApplySettings();
				m_GameOption.bMunpaIntro = TRUE;
				OPTIONMGR->SetGameOption( &m_GameOption );
			}
			else
			{
				OPTIONMGR->SetGameOption( &m_GameOption );
				OPTIONMGR->ApplySettings();
			}
			//////////////////////////////////////////////////////////////////////////
			ApplySelectedResolution();
			OPTIONMGR->SendOptionMsg();		
			SetActive( FALSE );
		}
//		else if( lId == OTI_BTN_PREVIEW )
//		{
//			UpdateData( TRUE );
//			OPTIONMGR->ApplySettings();
//			OPTIONMGR->SaveGameOption();
//			m_pBtnPreview->SetDisable( TRUE );
//		}
		else if( lId == OTI_BTN_CANCEL )
		{
			OPTIONMGR->CancelSettings();
			SetActive( FALSE );
		}
		else if( lId == OTI_BTN_RESET )
		{
			OPTIONMGR->SetDefaultOption();
			m_GameOption = *( OPTIONMGR->GetGameOption() );
			UpdateData( FALSE );
		}
		else if( lId == OTI_BTN_SETCHAT )
		{
/*
			if( GAMEIN->GetMacroDialog()->IsActive() )
			{
				GAMEIN->GetMacroDialog()->SetActive( FALSE );
			}
			else
			{
				GAMEIN->GetMacroDialog()->SetMode( MM_CHAT );
				GAMEIN->GetMacroDialog()->SetActive( TRUE );
			}
*/
		}
		else if( lId == OTI_BTN_SETMACRO )
		{
/*
			if( GAMEIN->GetMacroDialog()->IsActive() )
			{
				GAMEIN->GetMacroDialog()->SetActive( FALSE );
			}
			else
			{
				GAMEIN->GetMacroDialog()->SetMode( MM_MACRO );
				GAMEIN->GetMacroDialog()->SetActive( TRUE );
			}
*/
		}
		else if( lId == OTI_BTN_RES_PREV )
		{
			int maxPreset = (int)(sizeof(kResolutionPresets) / sizeof(kResolutionPresets[0]));
			m_nResolutionSelectIndex = (m_nResolutionSelectIndex + maxPreset - 1) % maxPreset;
			UpdateResolutionDisplay();
		}
		else if( lId == OTI_BTN_RES_NEXT )
		{
			int maxPreset = (int)(sizeof(kResolutionPresets) / sizeof(kResolutionPresets[0]));
			m_nResolutionSelectIndex = (m_nResolutionSelectIndex + 1) % maxPreset;
			UpdateResolutionDisplay();
		}
	}
	
	if( we & WE_PUSHUP )		//���� ��ư ó��
	{
		if( lId == OTI_PB_CHATMODE || lId == OTI_PB_MACROMODE )
			((cPushupButton*)((cDialog*)GetTabSheet( 0 ))->GetWindowForID( lId ))->SetPush( TRUE );
#ifndef _JAPAN_LOCAL_
		//SW050822 Add GraphicCtrl
		if( lId == OTI_PB_BASICGRAPHIC || lId == OTI_PB_DOWNGRAPHIC )
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( lId ))->SetPush( TRUE );
		if( lId == OTI_PB_BASICEFFECT || lId == OTI_PB_ONEEFFECT )
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( lId ))->SetPush( TRUE );
#endif
	}

	if( we & WE_PUSHDOWN )		//
	{
		if( lId == OTI_PB_CHATMODE )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 0 ))->GetWindowForID( OTI_PB_MACROMODE ))->SetPush( FALSE );
		}
		else if( lId == OTI_PB_MACROMODE )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 0 ))->GetWindowForID( OTI_PB_CHATMODE ))->SetPush( FALSE );
		}
#ifndef _JAPAN_LOCAL_
		//SW050822 Add GraphicCtrl
		if( lId == OTI_PB_BASICGRAPHIC )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_DOWNGRAPHIC ))->SetPush( FALSE );
		}
		else if( lId == OTI_PB_DOWNGRAPHIC )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICGRAPHIC ))->SetPush( FALSE );
		}
		if( lId == OTI_PB_BASICEFFECT )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_ONEEFFECT ))->SetPush( FALSE );
		}
		else if( lId == OTI_PB_ONEEFFECT )
		{
			((cPushupButton*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICEFFECT ))->SetPush( FALSE );
		}
#endif
	}
#ifndef _JAPAN_LOCAL_
	if( we & WE_CHECKED )	//SW �ڵ� �ɼ��� Ű�� �ɼǹ�ư ��Ȱ��ȭ & ���� �帮��� ��Ȱ�� ǥ��
	{

		if( lId == OTI_CB_AUTOCONTROL )
		{
			DisableGraphicTab(TRUE);
		}
	}
	else if( we & WE_NOTCHECKED )
	{
		if( lId == OTI_CB_AUTOCONTROL )
		{
			DisableGraphicTab(FALSE);
		}
	}
#endif
//	if( m_pBtnPreview->IsDisable() && lId != OTI_BTN_PREVIEW )
//		m_pBtnPreview->SetDisable( FALSE );
}

void COptionDialog::EnsureResolutionControls()
{
	cDialog* pDlg = (cDialog*)GetTabSheet( 2 );
	if( pDlg == NULL )
		return;

	if( m_pResolutionLabel == NULL )
	{
		m_pResolutionLabel = new cStatic;
		m_pResolutionLabel->Init( kResLabelX, kResRowY, 0, 0, NULL, -1 );
		// GBK-encoded " 分辨率" (with a leading space to match how
		// image_msg.bin loads the header strings in packed-file mode).
		m_pResolutionLabel->SetStaticText( " \xB7\xD6\xB1\xE6\xC2\xCA" );
		// Match the yellow section header above it exactly:
		// FGCOLOR 255 214 0, FONTIDX 0, TXT_LEFT, no shadow, no textXY offset.
		m_pResolutionLabel->SetFGColor( RGBA_MAKE(255, 214, 0, 255) );
		m_pResolutionLabel->SetShadow( FALSE );
		m_pResolutionLabel->SetFontIdx( 0 );
		m_pResolutionLabel->SetAlign( TXT_LEFT );
		pDlg->Add( m_pResolutionLabel );
	}

	if( m_pResolutionValue == NULL )
	{
		m_pResolutionValue = new cStatic;
		m_pResolutionValue->Init( kResValueX, kResRowY, 0, 0, NULL, -1 );
		m_pResolutionValue->SetFGColor( RGBA_MAKE(255, 255, 255, 255) );
		m_pResolutionValue->SetShadow( TRUE );
		m_pResolutionValue->SetFontIdx( 0 );
		m_pResolutionValue->SetAlign( TXT_LEFT );
		pDlg->Add( m_pResolutionValue );
	}

	if( m_pResolutionPrevBtn == NULL )
	{
		m_pResolutionPrevBtn = new cButton;
		m_pResolutionPrevBtn->Init( kResPrevX, kResRowY - 1, 14, 14, NULL, NULL, NULL, OptionDialogResolutionBtnFunc, OTI_BTN_RES_PREV );
		m_pResolutionPrevBtn->SetText( "<", RGBA_MAKE(255,255,255,255), RGBA_MAKE(255,255,0,255), RGBA_MAKE(255,255,0,255) );
		m_pResolutionPrevBtn->SetAlign( TXT_CENTER );
		m_pResolutionPrevBtn->SetTextXY( 0, 1 );
		m_pResolutionPrevBtn->SetShadow( TRUE );
		pDlg->Add( m_pResolutionPrevBtn );
	}

	if( m_pResolutionNextBtn == NULL )
	{
		m_pResolutionNextBtn = new cButton;
		m_pResolutionNextBtn->Init( kResNextX, kResRowY - 1, 14, 14, NULL, NULL, NULL, OptionDialogResolutionBtnFunc, OTI_BTN_RES_NEXT );
		m_pResolutionNextBtn->SetText( ">", RGBA_MAKE(255,255,255,255), RGBA_MAKE(255,255,0,255), RGBA_MAKE(255,255,0,255) );
		m_pResolutionNextBtn->SetAlign( TXT_CENTER );
		m_pResolutionNextBtn->SetTextXY( 0, 1 );
		m_pResolutionNextBtn->SetShadow( TRUE );
		pDlg->Add( m_pResolutionNextBtn );
	}

	UpdateResolutionDisplay();
}

void COptionDialog::UpdateResolutionDisplay()
{
	if( m_pResolutionValue == NULL )
		return;

	if( m_nResolutionSelectIndex < 0 )
		m_nResolutionSelectIndex = 0;
	if( m_nResolutionSelectIndex >= (int)(sizeof(kResolutionPresets) / sizeof(kResolutionPresets[0])) )
		m_nResolutionSelectIndex = (int)(sizeof(kResolutionPresets) / sizeof(kResolutionPresets[0])) - 1;

	char buf[64] = {0};
	sprintf( buf, "%ux%u",
		kResolutionPresets[m_nResolutionSelectIndex].width,
		kResolutionPresets[m_nResolutionSelectIndex].height );
	m_pResolutionValue->SetStaticText( buf );
}

void COptionDialog::ApplySelectedResolution()
{
	DWORD targetWidth = kResolutionPresets[m_nResolutionSelectIndex].width;
	DWORD targetHeight = kResolutionPresets[m_nResolutionSelectIndex].height;

	if( GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth == targetWidth &&
		GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight == targetHeight )
	{
		SaveLauncherConfigForRuntime(targetWidth, targetHeight,
			GAMERESRCMNGR->m_GameDesc.dispInfo.dispType == WINDOW_WITH_BLT);
		return;
	}

	if( GAMERESRCMNGR->m_GameDesc.dispInfo.dispType != WINDOW_WITH_BLT )
	{
		CHATMGR->AddMsg( CTC_SYSMSG, "Switch to window mode before changing resolution in option page." );
		return;
	}

	GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = targetWidth;
	GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = targetHeight;

	extern HWND _g_hWnd;
	HWND hWnd = _g_hWnd;

	if( hWnd )
	{
		DWORD dwStyle = (DWORD)GetWindowLong(hWnd, GWL_STYLE);
		DWORD dwExStyle = (DWORD)GetWindowLong(hWnd, GWL_EXSTYLE);
		RECT rcClient = { 0, 0, (LONG)targetWidth, (LONG)targetHeight };
		AdjustWindowRectEx(&rcClient, dwStyle, FALSE, dwExStyle);

		// 将窗口居中到主显示器工作区，避免分辨率变大后被任务栏/屏幕边缘裁剪。
		RECT rcWork;
		SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0);
		int winW = rcClient.right - rcClient.left;
		int winH = rcClient.bottom - rcClient.top;
		int x = rcWork.left + ((rcWork.right - rcWork.left) - winW) / 2;
		int y = rcWork.top + ((rcWork.bottom - rcWork.top) - winH) / 2;

		SetWindowPos(hWnd, NULL, x, y,
			winW, winH,
			SWP_NOZORDER | SWP_NOACTIVATE);
	}

	if( g_pExecutive )
	{
		I4DyuchiGXRenderer* pRenderer = g_pExecutive->GetRenderer();
		if( pRenderer )
			pRenderer->UpdateWindowSize();

		I4DyuchiGXGeometry* pGeometry = g_pExecutive->GetGeometry();
		if( pGeometry )
			pGeometry->UpdateWindowSize();
	}

	// 以实际客户区大小为准，修正内部记录的分辨率，确保 UI 和渲染没有留白。
	if( hWnd )
	{
		RECT rcActual;
		GetClientRect(hWnd, &rcActual);
		DWORD actualWidth = (DWORD)(rcActual.right - rcActual.left);
		DWORD actualHeight = (DWORD)(rcActual.bottom - rcActual.top);
		if( actualWidth != targetWidth || actualHeight != targetHeight )
		{
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwWidth = actualWidth;
			GAMERESRCMNGR->m_GameDesc.dispInfo.dwHeight = actualHeight;
		}
	}

	WINDOWMGR->RefreshGameInUILayout();

	SaveLauncherConfigForRuntime(targetWidth, targetHeight, TRUE);
	// GBK-encoded "[系统]修改分辨率为：%u*%u".
	CHATMGR->AddMsg( CTC_SYSMSG, "[\xCF\xB5\xCD\xB3]\xD0\xDE\xB8\xC4\xB7\xD6\xB1\xE6\xC2\xCA\xCE\xAA\xA3\xBA%u*%u", targetWidth, targetHeight );
}

#ifndef _JAPAN_LOCAL_
void COptionDialog::DisableGraphicTab(BOOL bDisable)
{
			DWORD FullColor = 0xffffffff;
			DWORD HalfColor = RGBA_MAKE(200,200,200,255);

			if( bDisable )
			{
				FullColor = HalfColor;
			}

			cWindow* pWnd = NULL;
			cGuageBar* pGuag = NULL;
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_GB_GAMMA ))->SetDisable(FALSE);
			pGuag = ((cGuageBar*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_GB_GAMMA ));
			pGuag->SetDisable(bDisable);
			pGuag->SetImageRGB(FullColor);
			pGuag->SetGuageLock(bDisable, FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_GAMMA ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_GB_SIGHT ))->SetDisable(FALSE);
			pGuag = ((cGuageBar*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_GB_SIGHT ));
			pGuag->SetDisable(bDisable);
			pGuag->SetImageRGB(FullColor);
			pGuag->SetGuageLock(bDisable, FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_SIGHT ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_HEROSHADOW ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_HEROSHADOW ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_HEROSHADOW ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_MONSTERSHADOW ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_MONSTERSHADOW ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_MONSTERSHADOW ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_OTHERSSHADOW ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_CB_OTHERSSHADOW ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_OTHERSSHADOW ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICGRAPHIC ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICGRAPHIC ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_BASICGRAPHIC ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_DOWNGRAPHIC ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_DOWNGRAPHIC ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_DOWNGRAPHIC ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICEFFECT ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_BASICEFFECT ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_BASICEFFECT ))->SetFGColor(FullColor);
//			((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_ONEEFFECT ))->SetDisable(FALSE);
			pWnd = ((cWindow*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_PB_ONEEFFECT ));
			pWnd->SetDisable(bDisable);
			pWnd->SetImageRGB(FullColor);
			((cStatic*)((cDialog*)GetTabSheet( 2 ))->GetWindowForID( OTI_TEXT_ONEEFFECT ))->SetFGColor(FullColor);	
}
#endif
