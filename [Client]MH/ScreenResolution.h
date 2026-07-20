
#if !defined(AFX_SCREENRESOLUTION_H__8C774E0A_9D8C_4535_A3B2_F847517FA424__INCLUDED_)
#define AFX_SCREENRESOLUTION_H__8C774E0A_9D8C_4535_A3B2_F847517FA424__INCLUDED_

struct SCREENRESOLUTION
{
	int Index;

	DWORD sWidth;

	DWORD sHeight;

};

#define SCRRESOLUMGR  USINGTON(CScreenResolution)

class CScreenResolution
{

	CYHHashTable<SCREENRESOLUTION> m_ScreenResolution;

	int m_ScreenResolutionIndex;  //liuwei ���õķֱ�������

public:

     CScreenResolution();

	 ~CScreenResolution();

	 void ClearScreenResolution();

	 BOOL LoadScreenResolution();

     SCREENRESOLUTION * GetScreenResolution(int Index);

	 void SetScreenResolutionIndex(int Index){m_ScreenResolutionIndex=Index;}

	 int  GetScreenResolutionIndex(){return m_ScreenResolutionIndex;}

};

EXTERNGLOBALTON(CScreenResolution);
#endif