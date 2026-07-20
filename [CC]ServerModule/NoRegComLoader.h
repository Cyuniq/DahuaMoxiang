#pragma once

#include <windows.h>
#include <objbase.h>

typedef HRESULT (STDAPICALLTYPE* PFN_DllGetClassObject)(REFCLSID, REFIID, LPVOID*);

inline HRESULT CreateComInstanceFromDllPathKeepModule(
	const wchar_t* dllPath,
	REFCLSID clsid,
	REFIID iid,
	void** ppv,
	HMODULE* pModule)
{
	if (ppv == NULL)
		return E_POINTER;

	*ppv = NULL;
	if (pModule != NULL)
		*pModule = NULL;

	HMODULE module = LoadLibraryW(dllPath);
	if (module == NULL)
		return HRESULT_FROM_WIN32(GetLastError());

	PFN_DllGetClassObject getClassObject =
		(PFN_DllGetClassObject)GetProcAddress(module, "DllGetClassObject");
	if (getClassObject == NULL)
	{
		HRESULT hr = HRESULT_FROM_WIN32(GetLastError());
		FreeLibrary(module);
		return hr;
	}

	IClassFactory* classFactory = NULL;
	HRESULT hr = getClassObject(clsid, IID_IClassFactory, (void**)&classFactory);
	if (FAILED(hr))
	{
		FreeLibrary(module);
		return hr;
	}

	hr = classFactory->CreateInstance(NULL, iid, ppv);
	classFactory->Release();

	if (FAILED(hr))
	{
		FreeLibrary(module);
		return hr;
	}

	if (pModule != NULL)
		*pModule = module;

	return hr;
}

inline HRESULT CreateComInstanceFromDllPath(
	const wchar_t* dllPath,
	REFCLSID clsid,
	REFIID iid,
	void** ppv)
{
	return CreateComInstanceFromDllPathKeepModule(dllPath, clsid, iid, ppv, NULL);
}

inline HRESULT CreateComInstanceFromDllCandidates(
	const wchar_t* const* dllCandidates,
	int candidateCount,
	REFCLSID clsid,
	REFIID iid,
	void** ppv)
{
	if (ppv == NULL)
		return E_POINTER;

	*ppv = NULL;
	HRESULT lastHr = REGDB_E_CLASSNOTREG;

	for (int i = 0; i < candidateCount; ++i)
	{
		HRESULT hr = CreateComInstanceFromDllPath(dllCandidates[i], clsid, iid, ppv);
		if (SUCCEEDED(hr))
			return hr;
		lastHr = hr;
	}

	return lastHr;
}

inline HRESULT CreateComInstanceFromDllCandidatesKeepModule(
	const wchar_t* const* dllCandidates,
	int candidateCount,
	REFCLSID clsid,
	REFIID iid,
	void** ppv,
	HMODULE* pModule)
{
	if (ppv == NULL)
		return E_POINTER;

	*ppv = NULL;
	if (pModule != NULL)
		*pModule = NULL;

	HRESULT lastHr = REGDB_E_CLASSNOTREG;

	for (int i = 0; i < candidateCount; ++i)
	{
		HRESULT hr = CreateComInstanceFromDllPathKeepModule(
			dllCandidates[i],
			clsid,
			iid,
			ppv,
			pModule);
		if (SUCCEEDED(hr))
			return hr;
		lastHr = hr;
	}

	return lastHr;
}
