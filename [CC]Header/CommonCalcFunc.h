#ifndef _COMMONCALCFUNC_H_
#define _COMMONCALCFUNC_H_

DWORD CalcRangeAttackPower(WORD Minchub,WORD Weapon);
DWORD CalcMeleeAttackPower(WORD Gengol,WORD Weapon);

BOOL CheckRandom(float SeedVal,LEVELTYPE OperatorLevel,LEVELTYPE TargetLevel);
WORD GetPercent(float SeedVal,LEVELTYPE OperatorLevel,LEVELTYPE TargetLevel);

//SW060906 �ű���(���ȹݿø�)
//int	GetIntegerRound(int IntVal, int Cipher);
WORD GetStatRound(WORD StatVal);
WORD GetAddStatFromRound(WORD StatVal);

#ifdef _MAPSERVER_
BOOL CheckSpecialAttack( float SeedVal, CObject* pOperator, CObject* pTarget );
#endif

// DS_RMTool / ServerTool 自动登录辅助函数
void AutoLogin_GetConfigPath(char* outPath, int maxLen);
BOOL AutoLogin_LoadAccount(const char* section, char* outID, int idLen, char* outPWD, int pwdLen);
void AutoLogin_SaveAccount(const char* section, const char* id, const char* pwd);
BOOL AutoLogin_HasValidCookie(const char* section);
void AutoLogin_UpdateLastLogin(const char* section);

#endif
