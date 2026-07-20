
#include "./Interface/cTabDialog.h"
#include "skillinfo.h"
#include "Monster.h"
#include <set>

//liuwei �ڹҿ��� 2016-03-15


enum prtected_enum_config
{
	protected_life_first,// �������� һ��
	protected_neo_first,//	����
	protected_aco_first,//  ����	
	protected_life_second,
	protected_neo_second,
	protected_aco_second,
	Protected_Num,
};
struct sGameProtectSet
{
	BOOL isopen;//�Ƿ��
	int keyword;//�Ǹ�����
	int timelong; //��ʱ s
	int ivalue;
	sGameProtectSet()
	{
		isopen = FALSE;
		keyword = 0;
		timelong = 2;
		ivalue = 0;
	}
};

//liuwei 2016-03-15 ������������!
struct sGameFzConfig
{

	BOOL isReConnServer;
	BOOL isAutoCallPet;
	BOOL isAutoCloseGetItemWin;
	BOOL isReBulid;               //liuwei �Ƿ��Զ�����  
	BOOL isReBulidTime;           //liuwei �Զ��������

};

struct sGameFzSkillSet
{
	BOOL isopen;//�Ƿ��
	int keyword;//�Ǹ�����
	int timelong; //��ʱ s
	sGameFzSkillSet()
	{
		isopen = FALSE;
		keyword = 0;
		timelong = 5;
	}
};

struct sGameOther
{
	BOOL hidepet;
	BOOL hidenpc;
	BOOL hidemonster;
};

struct sGameActtactMonsterSet
{
	struct AUTOACCTMONSTER
	{
		BOOL Auto;
		int x;
		int y;
		int r;
		WORD LastMap;

	} ;
	struct AOTODAZO
	{
		BOOL Auto;
		int lifePecent;
		int NerPecent;
		int HutiPecent;
		int beActtactTimes;//���������ٴ� ֹͣ����
	} ;
	struct AUTOSKILL
	{
		BOOL Auto1;
		int PressKey1;
		BOOL Auto2;
		int PressKey2;
	};
	struct NOTMAINSKILL
	{
		BOOL AutoSkill1;//�Զ�����1
		BOOL AutoSkill2;//�Զ�����2
		BOOL AutoSkill3;//�Զ�����3
		BOOL AutoSkill4;//�Զ�����4
		BOOL AutoSkill5;//�Զ�����5
		BOOL AutoSkill6;//�Զ�����6
		BOOL AutoSkill7;//�Զ�����7
		BOOL AutoSkill8;//�Զ�����8
		BOOL AutoSkill9;//�Զ�����9

		BOOL AutoToNa;
		int	LifeLimitPecent;

		BOOL AutoAoeSkill;
		int ereaR;
		int MonsterNumLimit;//�����������ڶ��� ʹ��
		int PressKey;

	};//��������

	sGameActtactMonsterSet()
	{
		memset(&AutoActtactMonsterSet,0,sizeof(AUTOACCTMONSTER));
		memset(&AutoDaZuo,0,sizeof(AOTODAZO));
		memset(&AutoSkill,0,sizeof(AUTOSKILL));
		memset(&NotMainSkill,0,sizeof(NOTMAINSKILL));
	}
	AUTOACCTMONSTER AutoActtactMonsterSet;

	AOTODAZO AutoDaZuo;

	AUTOSKILL AutoSkill;

	NOTMAINSKILL NotMainSkill;

};
enum player_state
{
	player_isin_idel,
	player_isin_dazuo,
	player_isin_acttact_monster,
};
class CPlayerAIManager 
{

public:

	 CPlayerAIManager();
	 virtual ~CPlayerAIManager();

	 void Process();
	 void ProcessLifeProtect();
	 void UseQuickItem( DOUBLE minValue,DOUBLE maxValue ,DWORD curtime,int type);
	 void ProcessActtacMonster();
	 void ProcessDaZuo();
	 void ClcDazuo(DOUBLE d1,DOUBLE d2,int pecent);
	 void ProcessFz();  	    //liuwei 2014-07-22 ���帨������
	 void ProcessCheckArea();   //liuwei 2016-09-07 �һ���Χ��������  2016-09-09
	 BOOL PlayerUseSkill(CSkillInfo* pInfo);
	 void ProcessNotMainSkill();
	 void AttactMonster(LPOBJECT lpObj,double distance1);
	 BOOL FindSkillStatusFLg(DWORD dwFlg, CMonster* pMonster);
	 void StartReBulidProcess();  //liuwei �Զ�������̿�ʼ 2016-08-20
	 void ProcessReBuild();      //liuwei �Զ�������� 2016-08-20
	 void UseMuGongSkill(DWORD skillIndex);
	 void SetSkillTime(DWORD  skillIndex);
	 void InitSkillTime();
	 void HideObject();

public:
	static CPlayerAIManager& getinstance();
public:


	sGameActtactMonsterSet m_AttactedSet;

	sGameProtectSet	m_GameLiftPriSet[Protected_Num];//��������


	//liuwei ���屻���﹥���Ĵ���

	static int  m_MonsterAttrTime;

	//liuwei 2014-07-19 ���帨����������

    sGameFzConfig  m_GameFzConfig;

	//liuwei 2014-07-19 ���帨������ʹ�� , ʹ��5����������!

    sGameFzSkillSet m_GameFzSkillSet[5];

	sGameOther      m_OtherSet;  //liuwei �ڹ��������� 2016-09-20

	//liuwei 2014-02-22 �����ɫ��������
	static DWORD m_PlayerDealTime;

	//liuwei 2014-07-22 ���帨������ʱ��

	DWORD m_TimeForFzSkill[5];
	DWORD m_TimeForLife;
	DWORD m_TimeForActtact;
	DWORD m_TimeForNotMainSkill[7];
	DWORD m_TimeForTuna;
	int m_playerstate;
	DWORD m_TimeHeroDead;
	BOOL  ReadyForRelive;
	std::set<DWORD> m_SkillIdSet;

	DWORD m_ReBuildTime;      //liuwei �Զ������������ 2016-08-20 
	static  BOOL  IsFirstRun; //liuwei �ж��Ƿ��һ��ִ�и��
	VECTOR3 Heropos;        //liuwei 2014-11-25 �һ�λ����Ϣ
	int   mSkillUseIndex1; //liuwei ����ʹ�ñ�־1 2014-10-22
	int   mSkillUseIndex2; //liuwei ����ʹ�ñ�־2 2014-10-22
	BOOL  mSkillUseFlag;   //liuwei �����Ƿ���һ��ѭ��ǰʹ�ù�����־! 2014-11-09
	DWORD m_CheckAreaTime; //liuwei ���һ���Χʱ���־ 2016-09-09
	BOOL IsRun;            //liuwei �����־ 2016-09-15

};

#define sCPlayerAI CPlayerAIManager::getinstance()