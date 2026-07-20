// ErrorMsg.cpp: server-side implementation of CErrorMsg (shared via [CC]Header\ErrorMsg.h)
// 提供 MapServer 等服务端工程需要的 CErrorMsg 实现，避免链接时找不到符号。
// 输出到 ./Log/ServerError.log，不弹 MessageBox。

#include "stdafx.h"
#include "ErrorMsg.h"

GLOBALTON(CErrorMsg)

CErrorMsg::CErrorMsg()
{
}

CErrorMsg::~CErrorMsg()
{
}

void CErrorMsg::PrintError(ERRORCODE ecode, PRINTTYPE PrintType)
{
	// 服务端不使用 MessageBox，统一写入日志文件
	char tmp[256] = {0};
	switch(ecode)
	{
	case EC_GENERAL_ERROR:						sprintf(tmp, "General Error"); break;
	case EC_CONNECT_DISTRIBUTESERVER_FAILED:	sprintf(tmp, "TIMEOUT : Connecting To distribute is Failed"); break;
	case EC_CONNECT_AGENTSERVER_FAILED:		sprintf(tmp, "Connecting To Agent is Failed"); break;
	case EC_UNKNOWN_PROTOCOL:					sprintf(tmp, "Unknow(Unnecessary) Protocol is Received"); break;
	case EC_MSGSEND_FAILED:					sprintf(tmp, "Sending Msg is Failed"); break;
	case EC_CHARACTERLIST_FAILED:				sprintf(tmp, "Receiving CHARACTERLIST is FAILED"); break;
	case EC_IDPWAUTH_FAILED:					sprintf(tmp, "Checking ID/PW is FAILED"); break;
	case EC_CHARACTERSELECT_FAILED:			sprintf(tmp, "Selected Character is Invalid"); break;
	case EC_IMAGELOAD_FAILED:					sprintf(tmp, "Cann't load Image file from deginated position"); break;
	case EC_MUGONG_ADDNITEMDELETE_FAILED:		sprintf(tmp, "Mugong add & item delete failed"); break;
	case EC_VERSION_CHECK_FAILED:				sprintf(tmp, "Client Version is not updated"); break;
	case EC_IPADDRESS_INVALID_FAILED:			sprintf(tmp, "Your IP Address is not allowed"); break;
	case EC_MAPSERVER_CLOSED:					sprintf(tmp, "MapServer Closed. Try Again Later."); break;
	default:									sprintf(tmp, "Unknown Error Code"); break;
	}
	PrintErrorEx(tmp, PT_FILE);
}

void CErrorMsg::PrintErrorEx(char * buffer, PRINTTYPE PrintType)
{
	if(PrintType == PT_FILE || PrintType == PT_MESSAGEBOX || PrintType == PT_INTERFACE)
	{
		OutputErrorFile("./Log/ServerError.log", buffer, APPEND);
	}
}

void CErrorMsg::PrintErrorEx(int value, PRINTTYPE PrintType)
{
	char tmp[256];
	sprintf(tmp, "%d", value);
	PrintErrorEx(tmp, PrintType);
}

void CErrorMsg::PrintErrorFile(char * buffer,...)
{
	char msg2[255];
	char msg3[255];
	va_list argList;

	va_start(argList, buffer);
	vsprintf(msg2, buffer, argList);
	va_end(argList);
	
	sprintf(msg3, "%s   [%s]", msg2, GetCurTimeToString());
	OutputErrorFile("./Log/ServerError.log", msg3, APPEND);
}

void CErrorMsg::PrintErrorMessage(char * buffer,...)
{
	char msg2[255];
	va_list argList;

	va_start(argList, buffer);
	vsprintf(msg2, buffer, argList);
	va_end(argList);

	OutputErrorFile("./Log/ServerError.log", msg2, APPEND);
}

char* CErrorMsg::TransObjToString(CObject* pObject)
{
	static char buf[256] = {0};
	// 服务端无需解析 CObject，返回空字符串即可
	buf[0] = 0;
	return buf;
}

int CErrorMsg::OutputErrorFile(char *fn, char * buffer, int type)
{
	FILE *fp = NULL;
	if(type == TRUNC)
	{
		fp = fopen(fn, "wt");
		if(fp)
		{
			fwrite(buffer, strlen(buffer), 1, fp);
			fclose(fp);
		}
	}
	else if(type == APPEND)
	{
		fp = fopen(fn, "a+t");
		if(fp)
		{
			fprintf(fp, "\n%s", buffer);
			fclose(fp);
		}
	}
	return 0;
}
