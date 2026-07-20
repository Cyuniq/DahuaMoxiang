#pragma once

interface ICode : public IUnknown
{
	virtual BOOL __stdcall Encode(char* pOut, DWORD* pOutLen, char* pMsg, DWORD dwLength) = 0;
};
