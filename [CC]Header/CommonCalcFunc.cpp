#include "stdafx.h"
#include "CommonCalcFunc.h"
#include <time.h>

#ifdef _MAPSERVER_
#include "Object.h"
#endif

DWORD CalcRangeAttackPower(WORD MinChub,WORD Weapon)
{
#ifdef _JAPAN_LOCAL_

	return Weapon + MinChub + MinChub/3;

#else

	double dW = Weapon;
	double dS = MinChub;

	return (DWORD)((dW * ((dS+200)/200)*((dS+1000)/500)+dS)*0.74 + min(dS-12,25));

#endif	
}


DWORD CalcMeleeAttackPower(WORD GenGol,WORD Weapon)
{
#ifdef _JAPAN_LOCAL_

	return Weapon + GenGol + GenGol/3;

#else

	double dW = Weapon;
	double dS = GenGol;

	return (DWORD)((dW * ((dS+200)/200)*((dS+1000)/500)+dS)*0.74 + min(dS-12,25));

#endif
}

WORD GetPercent(float SeedVal,LEVELTYPE OperatorLevel,LEVELTYPE TargetLevel)
{	
	//SeedVal+{(ÀÚ½ÅÀÇ ·¹º§ - »ó´ë ·¹º§)/2.5*0.01}
	int LevelGap = OperatorLevel - TargetLevel;
	float fRate = SeedVal + LevelGap*0.025f;
	if(fRate <= 0)
		return 0;

	return (WORD)(fRate * 100);
}

BOOL CheckRandom(float SeedVal,LEVELTYPE OperatorLevel,LEVELTYPE TargetLevel)
{
	WORD Percent = GetPercent(SeedVal,OperatorLevel,TargetLevel);
	WORD randVal = rand()%100;
	if(randVal <= Percent)
		return TRUE;
	else
		return FALSE;
}

/*
//임의의 정수와 반올림 자리수를 받아 반올림 값 리턴.
//ex> 234를 둘째 자리에서 반올림 => GetIntegerRound( 234, 1 );
//ex> -12를 첫째 자리에서 반올림 => GetIntegerRound( -12, 0 );
int	GetIntegerRound(int IntVal, int Cipher)
{
	//소수점이하는 반올림 하지 않는다.
	if(Cipher<0)	return 0;

	double RoundCipher = pow(10, Cipher);

	double RoundVal = IntVal;

	RoundVal += RoundCipher * 5;

	RoundVal /= RoundCipher * 10;

	RoundVal *= RoundCipher * 10;

	return int(RoundVal);
}
*/

//정수를 받아 일의 자리 반올림 값을 리턴. 단 반올림 되지 않을 시에는 원래 값을 리턴.
WORD GetStatRound( WORD StatVal )
{
	WORD RoundVal = StatVal;

	RoundVal += 5;

	RoundVal /= 10;

	RoundVal *= 10;

	if( RoundVal > StatVal )
		return RoundVal;
	else
		return StatVal;
}

WORD GetAddStatFromRound( WORD StatVal )
{
	/*
	WORD RoundVal = StatVal;

	RoundVal += 5;

	RoundVal /= 10;

	RoundVal *= 10;

	if( RoundVal > StatVal )
		return (RoundVal - StatVal);
	else
		return 0;
*/
	StatVal %= 10;

	if( StatVal < 5 )
		return 0;
	else
		return 10 - StatVal;
}

#ifdef _MAPSERVER_
BOOL CheckSpecialAttack( float SeedVal, CObject* pOperator, CObject* pTarget )
{
	if( SeedVal > 0.f )
	{
		LEVELTYPE OperLevel = pOperator->GetLevel();
		LEVELTYPE TargetLevel = pTarget->GetLevel();
		float fSAR = 0.f;
		if( OperLevel < TargetLevel )
		{
			if( TargetLevel - OperLevel < 10  )
				fSAR = SeedVal * ( 1.f - (float)( TargetLevel - OperLevel ) / 10.f );
			else
				fSAR = 0.f;
		}
		else
		{
			fSAR = SeedVal * ( 1.f + (float)( OperLevel - TargetLevel ) / 5.f );
		}
		
		if( pTarget->GetObjectKind() & eObjectKind_Monster )
		{
			fSAR *= 3.f;
		}
		
		float fRand = (float)(rand()%100) / 100.f;
		
		if( fSAR < fRand )
			return FALSE;
		
	}
	else
	{
		return FALSE;
	}
	
	return TRUE;
}
#endif

// DS_RMTool / ServerTool 自动登录辅助函数 ---------------------------------
static const char* AUTO_LOGIN_KEY = "DHMXAutoLoginKey2026";
static const DWORD COOKIE_VALID_SECONDS = 86400; // 24 小时

void AutoLogin_GetConfigPath(char* outPath, int maxLen)
{
	if (outPath == NULL || maxLen <= 0)
		return;

	const char* CONFIG_PATH = "C:\\WorkSpace\\DHMX\\Mx_Tools\\AutoLogin.ini";
	strncpy_s(outPath, maxLen, CONFIG_PATH, _TRUNCATE);
}

static void BinToHex(const unsigned char* bin, int len, char* hex, int hexBufLen)
{
	if (bin == NULL || hex == NULL || hexBufLen <= 0)
		return;

	for (int i = 0; i < len; ++i)
	{
		if (i * 2 + 3 > hexBufLen)
			break;
		sprintf_s(hex + i * 2, hexBufLen - i * 2, "%02X", bin[i]);
	}
}

static BOOL IsHexString(const char* hex)
{
	if (hex == NULL)
		return FALSE;

	int len = (int)strlen(hex);
	if (len == 0 || (len % 2) != 0)
		return FALSE;

	for (int i = 0; i < len; ++i)
	{
		char c = hex[i];
		if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')))
			return FALSE;
	}
	return TRUE;
}

static int HexToBin(const char* hex, unsigned char* bin, int maxLen)
{
	if (hex == NULL || bin == NULL || maxLen <= 0)
		return 0;
	if (!IsHexString(hex))
		return 0;

	int len = (int)strlen(hex) / 2;
	if (len > maxLen)
		len = maxLen;

	for (int i = 0; i < len; ++i)
	{
		unsigned int val = 0;
		sscanf_s(hex + i * 2, "%02X", &val);
		bin[i] = (unsigned char)val;
	}
	return len;
}

BOOL AutoLogin_LoadAccount(const char* section, char* outID, int idLen, char* outPWD, int pwdLen)
{
	if (outID == NULL || idLen <= 0)
		return FALSE;

	char path[MAX_PATH] = {0};
	AutoLogin_GetConfigPath(path, MAX_PATH);

	outID[0] = '\0';
	if (outPWD && pwdLen > 0)
		outPWD[0] = '\0';

	GetPrivateProfileStringA(section, "ID", "", outID, idLen, path);
	if (outID[0] == '\0')
		return FALSE;

	if (outPWD && pwdLen > 0)
	{
		char encoded[512] = {0};
		GetPrivateProfileStringA(section, "PWD", "", encoded, sizeof(encoded), path);
		if (encoded[0] != '\0' && IsHexString(encoded))
		{
			unsigned char bin[256] = {0};
			int binLen = HexToBin(encoded, bin, sizeof(bin));
			int keyLen = (int)strlen(AUTO_LOGIN_KEY);
			for (int i = 0; i < binLen && i < pwdLen - 1; ++i)
			{
				outPWD[i] = (char)(bin[i] ^ AUTO_LOGIN_KEY[i % keyLen]);
			}
			if (binLen < pwdLen)
				outPWD[binLen] = '\0';
		}
	}

	return TRUE;
}

void AutoLogin_SaveAccount(const char* section, const char* id, const char* pwd)
{
	char path[MAX_PATH] = {0};
	AutoLogin_GetConfigPath(path, MAX_PATH);

	if (id && id[0] != '\0')
		WritePrivateProfileStringA(section, "ID", id, path);

	if (pwd && pwd[0] != '\0')
	{
		unsigned char encoded[256] = {0};
		int pwdLen = (int)strlen(pwd);
		if (pwdLen > (int)sizeof(encoded) - 1)
			pwdLen = (int)sizeof(encoded) - 1;
		int keyLen = (int)strlen(AUTO_LOGIN_KEY);
		for (int i = 0; i < pwdLen; ++i)
		{
			encoded[i] = (unsigned char)(pwd[i] ^ AUTO_LOGIN_KEY[i % keyLen]);
		}

		char hex[512] = {0};
		BinToHex(encoded, pwdLen, hex, sizeof(hex));
		WritePrivateProfileStringA(section, "PWD", hex, path);
	}
	else
	{
		WritePrivateProfileStringA(section, "PWD", "", path);
	}
}

BOOL AutoLogin_HasValidCookie(const char* section)
{
	char path[MAX_PATH] = {0};
	AutoLogin_GetConfigPath(path, MAX_PATH);

	DWORD lastLogin = GetPrivateProfileIntA(section, "LastLogin", 0, path);
	if (lastLogin == 0)
		return FALSE;

	time_t now = time(NULL);
	DWORD nowDword = (DWORD)now;

	if (nowDword >= lastLogin && (nowDword - lastLogin) <= COOKIE_VALID_SECONDS)
		return TRUE;

	return FALSE;
}

void AutoLogin_UpdateLastLogin(const char* section)
{
	char path[MAX_PATH] = {0};
	AutoLogin_GetConfigPath(path, MAX_PATH);

	time_t now = time(NULL);
	char buf[32] = {0};
	sprintf_s(buf, "%u", (DWORD)now);
	WritePrivateProfileStringA(section, "LastLogin", buf, path);
}

