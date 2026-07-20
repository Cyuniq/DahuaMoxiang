// stdafx.cpp : source file that includes just the standard includes
//	MonitoringServer.pch will be the pre-compiled header
//	stdafx.obj will contain the pre-compiled type information

#include "stdafx.h"
#include "stdio.h"

// TODO: reference any additional headers you need in STDAFX.H
// and not in this file

void WriteAssertMsg(char* pStrFileName,int Line,char* pMsg)
{
//	MessageBox(NULL,pMsg,NULL,NULL);
}

void SafeStrCpy(char* pDest, const char* pSrc, int nDestBufSize)
{
	if(pDest == NULL || nDestBufSize <= 0)
		return;

	if(pSrc == NULL)
	{
		pDest[0] = 0;
		return;
	}

	strncpy(pDest, pSrc, nDestBufSize - 1);
	pDest[nDestBufSize - 1] = 0;
}

void WriteDebugFile(char* pStrFileName, int Line, char* pMsg)
{
	char buff[512] = {0,};
	sprintf(buff, "%s(%d): %s", pStrFileName ? pStrFileName : "", Line, pMsg ? pMsg : "");
	LOG(buff);
}

void LOG( char* msg, ... )
{
	char buff[256];
	
	va_list vl;
	va_start( vl, msg );
	vsprintf( buff, msg, vl );
	va_end( vl );

	FILE* file = fopen( "MS_Debug.txt", "a+" );
	if( file )
	{
		fprintf( file, "%s\n", buff );
		fclose( file );
	}
}