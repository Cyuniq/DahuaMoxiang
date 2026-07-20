#ifndef __CLIENTGAMEDEFINE_H__
#define __CLIENTGAMEDEFINE_H__

//------------------------------------------------------------------------------------
//
//	ClientGameDefine.h: Å¬¶óÀÌ¾ðÆ® °ÔÀÓ½Ã½ºÅÛ¿¡¼­¸¸ »ç¿ëÇÏ´Â define, typedef, enum
//						global variable extern µµ Æ÷ÇÔÇÑ´Ù.
//	»ç¿ë ¿øÄ¢:
//	1. comment¸¦ ÇÑ´Ù
//	2. ÀÌ ÆÄÀÏ¿¡ »ç¿ëÇÏ±â¿¡ Àû´çÇÑÁö ´Ù½Ã ÇÑ¹ø »ý°¢ÇÑ´Ù
//
//------------------------------------------------------------------------------------


enum eGameInInitKind
{
	eGameInInitKind_Login,
	eGameInInitKind_MapChange,
	eGameInInitKind_SuryunEnter,
	eGameInInitKind_SuryunLeave,
	eGameInInitKind_MovePos,
	eGameInInitKind_EventMapEnter,
	eGameInInitKind_EventMapLeave,
	eGameInInitKind_GTEnter,
	eGameInInitKind_GTLeave,
	eGameInInitKind_GTObserverEnter,
	eGameInInitKind_SWEnter,
	eGameInInitKind_SWLeave,
	eGameInInitKind_SWObserverEnter,
	eGameInInitKind_SVMapLeave,
};

typedef WORD	SNDIDX;

#define HEROID gHeroID
extern DWORD gHeroID;
extern DWORD gUserID;

extern DWORD gCurTime;
extern DWORD gTickTime;
extern float gTickPerFrame;
extern float gAntiGravity;
extern int gChannelNum;
extern bool IsBattleChannel[];

#define MAX_PLAYEROBJECT_NUM	500
#define MAX_MONSTEROBJECT_NUM	500
#define MAX_NPCOBJECT_NUM		100
#define MAX_TACTICOBJECT_NUM	100
#define MAX_PETOBJECT_NUM		300
#define MAX_MAPOBJECT_NUM		20

#define WEAPON_ATTACH_BONENAME_R	"Bone_R"
#define WEAPON_ATTACH_BONENAME_L	"Bone_L"
#define WEAPON_ATTACH_BONENAME_BACK	"Bone_Back"

#define MAX_MUNPA_PAGEBTN		9	//º¸¿©ÁÖ´Â ÆäÀÌÁö°¹¼ö(7) + ÀÌÀü¸ñ·Ï, ÀÌÈÄ ¸ñ·Ï
#define MAX_QUEST_PAGEBTN		5	//1~5
#define MAX_JOURNAL_PAGEBTN		5	//1~5
#define MAX_CHECKBOX_PERPAGE	5
enum wantnpcmode
{
	eWantNpcMode_Npc,
	eWantNpcMode_My,
	eWantNpcMode_Search,
	eWantNpcMode_Max
};
enum
{
	eDamageKind_Front = 1,
	eDamageKind_Left,
	eDamageKind_Right,
	
	eDamageKind_Counter,
	eDamageKind_ContinueDamage,
};

enum
{
	eRangeDamageKind_SameTime = 1,
	eRangeDamageKind_FrontToBack,
	eRangeDamageKind_LeftToRight,
	eRangeDamageKind_RightToLeft,
	eRangeDamageKind_CenterToEdge,
};

// LBS ³ëÁ¡»ó °ü·Ã 03.09.30
#define STREETSTALL_ENTER_DISTANCE		200

#define _CLIENT_RESOURCE_FIELD_			// ¸®¼Ò½ºÀÇ ±¸ºÐÀû »ç¿ëÀ» À§ÇØ

//#define SIGNAL_COMMON_TEXT	"°øÁö"		//KES : msg·Î ÇÏ´Â°ÍÀÌ ÀÏ°ýÀû?
//#define SIGNAL_ONEUSER_TEXT "¾Ë¸²"
//#define SIGNAL_SYSTEM_TEXT	"½Ã½ºÅÛ"

//DirectInputVersion
#define DIRECTINPUT_VERSION		0x0800

enum MUNPALIST
{
	eMun_MunpaFamous, eMun_MunpaMemberNum, eMun_MunpaID
		
};

enum Wanted
{
	eWan_Date, eWan_Prize, eWan_Volunteer, eWan_OrderTypeMax,
};

enum guild_showmode
{
	eGuildMode_GuildInfo,
	eGuildMode_Func,
	eGuildMode_Max,
};

enum SuryunNpc_HyperLink
{
	eSuryunNpc_Suryun = 0,
	eSuryunNpc_About_GuildTournament,
	eSuryunNpc_Regist_GuildTournament,
	eSuryunNpc_Cancel_GuildTournament,
	eSuryunNpc_Show_GuildStand,
	eSuryunNpc_Enter_GuildTournament,
	eSuryunNpc_EnterObserver_GuildTournament,
	///////////////////////////////////////////////
	// 06. 06. 2Â÷ ÀüÁ÷ - ÀÌ¿µÁØ
	// ¹«°ø º¯È¯
	eSuryunNpc_SkillOption,
	///////////////////////////////////////////////
};

enum SiegeWar_NameBox
{
	eSiegeWarNameBox_CastleGuild = 0,
	eSiegeWarNameBox_SiegeGuild,
	eSiegeWarNameBox_Enermy,
};

////////// 2007. 5. 18. CBH - ScriptManager Parse Type °ü·Ã enum Ãß°¡ //////////////
#define MAX_PARSE_TYPE_NAME_LENGTH 40

enum PARSE_TYPE
{
	eDLG = 0,
	eCHARGUAGEDLG,
	eLISTDLG,
	eLISTDLGEX,
	eCHARINFODLG,
	eMUGONGSURYUNDLG,
	eMAINDLG,
	eINVENTORYDLG,
	eCHATDLG,
	eSTALLOPTIONDLG,
	eBUYSTALLDLG,
	eBUYREGDLG,
	eSTREETSTALLDLG,
	eNPCSCRIPTDLG,
	eHELPDLG,
	eCHARMAKEDLG,
	eHELPERSPEECHDLG,
	eMONEYDLG,
	eDEALDLG,
	eQUICKDIALOG,
	ePA_MEMBER1DLG,
	ePA_MEMBER2DLG,
	ePA_MEMBER3DLG,
	ePA_MEMBER4DLG,
	ePA_MEMBER5DLG,
	ePA_MEMBER6DLG,
	ePA_BTNDLG,
	ePA_CREATEDLG,
	ePA_INVITEDLG,
	eANI,
	eMOUSEPOINTER,
	ePYOGUKDLG,
	eFRIENDDLG,
	eNOTEDLG,
	eMINNOTEDLG,
	eMINFRIENDDLG,
	eREVIVEDLG,
	eCHANNELDLG,
	eWANTNPCDLG,
	eWANTREGISTDLG,
	eEXITDLG,
	eMACRODLG,
	eOPTIONDLG,
	eEXCHANGEDLG,
	eCHARSTATEDLG,
	eMENUSLOTDIALOG,
	ePKLOOTINGDLG,
	eCNADVICEDLG,
	eDISSOLUTIONDLG,
	eMNPLAYROOMDLG,
	eMNCHANNELDLG,
	eMINIMAPDLG,
	eBIGMAPDLG,
	eMONSTERGUAGEDLG,
	eDIVIDEBOX,
	eLOADINGDLG,
	eUPGRADEDLG,
	eMIXDLG,
	eREINFORCEDLG,
	eSERVERLISTDLG,
	eQUESTTOTALDLG,
	eMPREGISTDLG,
	eMPMISSIONDLG,
	eMPNOTICEDLG,
	eMPGUAGEDLG,
	eBAILDLG,
	eGMOPENTALKDLG,
	eITEM_MALLDLG,
	eGUILDCREATEDLG,
	eGUILDUNIONCREATEDLG,
	eGUILDDLG,
	eGUILDINVITEDlG,
	eGUILDMARKDLG,
	eGUILDLEVELUPDLG,
	eGUILDNICKNAMEDLG,
	eGUILDRANKDLG,
	eGUILDWAREHOUSEDLG,
	eITEMALLBASE,
	eSAVEMOVEDLG,
	eCHANGSAVEDLG,
	eGFWARDECLAREDLG,
	eGFWARRESULTDLG,
	eGFWARINFODLG,
	eGUILDWARINFODLG,
	eSKILLPOINTAGAINDLG,
	eSKILLPOINTOPDLG,
	ePARTYWARDLG,
	eCHALLWORLDCREATEDLG,
	eCHATALLDLG,
	eSEECHASEDLG,
	eCHASEDLG,
	eCHNAMECHANGEDLG,
	eOPCHNAMECHANGEDLG,
	eGDTENTRYDLG,
	eGDTENTRYCANCELDLG,
	eGDTOURNAMENTDLG,
	eGDTVIEWDLG,
	eEVENTMAPCOUNTDLG,
	eSEIGEWARTIMEREGDLG,
	eSEIGEWARPROTECTREGDLG,
	eSEIGEWARINFODLG,
	eSWSTARTTIMEDLG,
	eCHARCHANGEEDLG,
	eITEMLOCKDLG,
	eSWPROFITDLG,
	eENGRAVEDLG,
	eSWCOUNTDLG,
	eCHANGEJOBDLG,
	eRFDefaultDlg,
	eRareCreateDlg,
	ePETSTATEDLG,
	ePETSTATEMINIDLG,
	ePETINVENTORYDLG,
	ePETUPGRADEDLG,
	ePETREVIVALDLG,
	eRFDATAGUIDEDLG,
	eTIPBROWSERDLG,
	eKSDLG,
	eGUILDNOTEDLG,
	eALLYNOTEDLG,
	eGUILDNOTICEDLG,
	eGUILDPLUSTIMEDLG,
	eSkillTransDlg,
	eTDefaultDlg,
	eSCREENSHOTDLG,
	eJOINOPTIONDLG,
	eSURVCOUNTERDLG,
	eGUILDTRAINEEINFODLG,
	eGUILDTRAINEEDLG,
	eTITANPARTSMAKEDLG,
	eTITANMIXDLG,	
	eTITANUPGRADEDLG,
	eTITANBREAKDLG,
	eTITANPARTSCHANGEPREVIEWDLG,
	eTITAN_INVENTORY_DLG,
	eTITAN_GUAGE_DLG,
	eTITAN_MUGONGMIX_DLG,
	eTITAN_USE_DLG,
	eTITAN_BONGIN_DLG,
	eBTN,
	eEDITBOX,
	eSTATIC,
	ePUSHUPBTN,
	eCHECKBOX,
	eCOMBOBOX,
	eCOMBOBOXEX,
	eSPIN,
	eLISTCTRL,
	eLISTCTRLEX,
	eICONDLG,
	eICONGRIDDLG,	
	eWEAREDDLG,
	eLIST,
	eGUAGEBAR,
	eGUAGE,
	eTEXTAREA,
	eGUAGEN,
	eGUAGENE,
	eMUNPAMARKDLG,
	ePRIVATEWAREHOUSEDLG,
	eMUGONGDLG,
	eSURYUNDLG,
	eQUESTDLG,
	eWANTEDDLG,
	eJOURNALDLG,
	eITEMSHOPGRIDDLG,
	eSHOPITEMINVENGRID,
	ePOINT,
	ePOINT_,
	eFUNC,
	eID,
	eFONTIDX,
	eAUTOCLOSE,
	eTOOLTIPIMAGE,
	eTOOLTIPMSG,
	eTOOLTIPCOL,
	eTEXTXY,
	eMOVEABLE,
	eACTIVE,
	eBASICIMAGE,
	eBASICIMAGE_,
	eOVERIMAGE,
	eLISTOVERIMAGE,
	eSELECTIMAGE,
	ePRESSIMAGE,
	eFOCUSIMAGE,
	eBTNTEXT,
	eBTNTEXTANI,
	eIMAGESRCRECT,
	eALPHA,
	eEDITSIZE,
	eSPINSIZE,
	eSECRET,
	eTEXTCOLOR,
	eCOORD,
	eFGCOLOR,
	eTEXT,
	eITEMTOOLTIP,
	eSHADOW,
	eSHADOWCOLOR,
	eSHADOWTEXTXY,
	eMESSAGE,
	eTEXTRECT,
	ePUSHUP,
	eVALIDXY,
	eCAPTIONRECT,
	eICONCELLNUM,
	eICONCELL,
	eSELECTOPTION,
	eCELLRECT,
	eLIMITLINENUM,
	eLIMITBYTES,
	eTEXTALIGN,
	eAUTOSCROLL,
	ePASSIVE,
	eTABNUM,
	eICONCELLBGIMAGE,
	eDRAGOVERBGIMAGE,
	eCOLS,
	eROWS,
	eMIDDLENUM,
	eTOPIMAGE,
	eTOPHEIGHT,
	eDOWNHEIGHT,
	eMIDDELIMAGE,
	eMIDDLEHEIGHT,
	eDOWNIMAGE,
	eCOMBOTEXTCOLOR,
	eSELECTCOMBOINDEX,
	eREADONLY,
	eADDSTRING,
	eINITCOMBOLIST,
	eCREATE,
	eHEADIMAGE,
	eBODYIMAGE,
	eHEADHEIGHT,
	eBODYHEIGHT,
	eINSERTCOLUMN,
	eSETITEMTEXT,
	eSPINMINMAX,
	eSPINUNIT,
	eLINEUPWARD,
	eLISTBARINTERVAL,
	eLISTBARPOINT,
	eLISTBARIMAGE,
	eLISTMAXLINE,
	eLINEHEIGHT,
	eBTNCLICKSOUND,
	eMINMAXMIDDLENUM,
	eINITGRID,
	eINITGUAGEBAR,
	eMAXSPRITE,
	eSPRITELOOP,
	eTRAVELINGTYPE,
	eADDSPRITE,
	eGUAGEPIECEIMAGE,
	eGUAGEMINVALUE,
	eGUAGEMAXVALUE,
	eGUAGECURVALUE,
	eGUAGENEVALUE,
	eGUAGEPOS,
	eCHECKBOXIMAGE,
	eCHECKIMAGE,
	eSETCHECK,
	eSCALE,
	eLISTSCALE,
	eGUAGEWIDTH,
	eGUAGEPIECEWIDTH,
	eGUAGEEFFECTPIECEIMAGE,
	eGUAGEEFFECTPIECEWIDTH,
	eGUAGEPIECEHEIGHTSCALE,
	eGUAGEEFFECTPIECEHEIGHTSCALE,
	eBALLOONIMAGETOP,
	eBALLOONIMAGEMIDDLE,
	eBALLOONIMAGEBOTTOM,
	eBALLOONIMAGETAIL,
	eBALLOONIMAGEBORDER,
	eUNIQUEITEM_CURSECANCELLATION_DLG,
	eUNIQUEITEM_MIX_DLG,
	eSOS_DLG,
	eINTROREPLAY_DLG,
	eTITANREPAIR_DLG,
	eTITANRECALL_DLG,
	eUNIQUEITEMMIX_PROGRESSBAR_DLG,
	eTITANMIX_PROGRESSBAR_DLG,
	eTITANPARTS_PROGRESSBAR_DLG,
	eSKIN_SELECT_DLG,
    eSKILL_POINT_RESET_DLG,	// magi82(42) - ¼¥¾ÆÀÌÅÛ Ãß°¡(¼ö·ÃÄ¡ ÃÊ±âÈ­)
	eCOSTUMESKIN_SELECT_DLG,
	eNUMBERPAD_DLG,
	eSTALLVIEWDLG,			// ³ëÁ¡»ó º¸±â Ãß°¡ by Stiner(8)
	eSTALLFINDDLG,			// ³ëÁ¡»ó °Ë»ö Ãß°¡ by Stiner(8)
	ePARTYMATCHING_DLG,			//2008. 5. 23. CBH - ¹æÆÄ ¸ÅÄª
	eAUTONOTEDLG,			// AutoNote
	eAUTOANSWERDLG,			// AutoAnswer
	eFWENGRAVEDLG,			// ¿ä»õÀü
	eFWTIMEDLG,
	eFWWAREHOUSEDLG,
	eCONTROLDLG,          //liuwei ´´½¨Ö÷¹¦ÄÜ´°¿Ú±êÖ¾ 2016-03-08
	eMoneyPacketDialog,   //liuwei ´´½¨ÃÔÄãÇ®°üÖ÷´°¿Ú 2016-03-09
	eITEM_SHOPMALLDLG,        //liuwei ´´½¨ÅÝµã´°¿Ú±êÖ¾   2016-03-10
	eITEM_SHOPGOLDDLG,        //liuwei ´´½¨Ôª±¦´°¿Ú±êÖ¾   2016-03-10
	ePLAYERAIDLG,             //liuwei ´´½¨ÄÚ¹Ò´°¿Ú±êÖ¾   2016-03-15
	eTOPDLG,                  //liuwei ´´½¨ÓÎÏ·ÅÅÐÐ´°¿Ú   2016-03-20
	eLuckerDialog,            //liuwei ´´½¨³é½±´°¿Ú       2016-05-05
	ePLAYERINFODLG,           //liuwei ´´½¨²é¿´ÊôÐÔ´°¿Ú   2016-09-06
	ePLAYEREQUIPDLG,		  //liuwei ´´½¨²é¿´×°±¸´°¿Ú   2016-09-07
	eMAX_PARSETYPE_NUM, //ÃÑ °¹¼ö
};
//////////////////////////////////////////////////////////////////////////

#endif //__CLIENTGAMEDEFINE_H__
