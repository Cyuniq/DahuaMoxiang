#ifndef __GAMERESOURCESTRUCT_H__
#define __GAMERESOURCESTRUCT_H__


class ITEM_MIX_INFO;
class ITEM_MIX_RES;
class ITEM_MIX_MATERIAL;

class CSkillInfo;

//#define MAX_ITEMNAME_LENGTH	30

//-----------------------------------------------------------------------
//	各职业基本点数数值及升级时点数加权
//-----------------------------------------------------------------------
struct CharBasicStats
{
	WORD	wGenGol;						// 肋骨
	WORD	wMinChub;							// 敏捷
	WORD	wCheRyuk;							// 体力
	WORD	wSimMek;						// 心脉
	//因新策划修改而移除
	//BYTE	BonusPoint;						// 奖励点数 general-15
};
class RECALLINFO
{
public:
	DWORD	RecallType;
	DWORD	RecallID;
	DWORD	RecallMonsterNum;
	DWORD	RecallRange;
};
class ATTACKPATTERNINFO
{
public:
	WORD	AttackPatternNum;
	WORD	* AttackPattern;		// 0->1->2->2->1->....
};
class CAttackPatternInfo
{
public:
	ATTACKPATTERNINFO * pAttackPatternInfo;
	virtual ~CAttackPatternInfo()
	{
		delete [] pAttackPatternInfo;
	}
	void Init(WORD wTotalNum)
	{
		MaxAttackNum = wTotalNum;
		pAttackPatternInfo = new ATTACKPATTERNINFO[MaxAttackNum];
		memset(pAttackPatternInfo, 0, sizeof(ATTACKPATTERNINFO)*MaxAttackNum);
	}
	void InitPattern(WORD PNum, WORD wTotalNum)
	{
		pAttackPatternInfo[PNum].AttackPatternNum = wTotalNum;
		pAttackPatternInfo[PNum].AttackPattern = new WORD[wTotalNum];
		memset(pAttackPatternInfo[PNum].AttackPattern, 0, sizeof(WORD)*wTotalNum);
	}
	void SetVal(WORD PNum, WORD PIdx, WORD PVal)
	{
		pAttackPatternInfo[PNum].AttackPattern[PIdx] = PVal;
	}
	WORD		MaxAttackNum;
};
class CRecallInfo
{
public:
	RECALLINFO * pRecallInfo;

	CRecallInfo(){ memset(this, 0, sizeof(CRecallInfo)); }
	virtual ~CRecallInfo()
	{
		if(pRecallInfo)
		delete [] pRecallInfo;
	}
	void Init(DWORD nRecall)
	{
		MaxRecallNum = nRecall;
		pRecallInfo = new RECALLINFO[MaxRecallNum];
		memset(pRecallInfo, 0, sizeof(RECALLINFO)*MaxRecallNum);
	}
	
	RECALLINFO * GetRecallInfo(DWORD dwIdx)
	{
		ASSERT(dwIdx < MaxRecallNum);
		return &pRecallInfo[dwIdx];
	}
	void SetRecallType(DWORD dwIdx, DWORD dwType)
	{
		pRecallInfo[dwIdx].RecallType = dwType;
	}
	void SetRecallID(DWORD dwIdx, DWORD dwID)
	{
		pRecallInfo[dwIdx].RecallID = dwID;
	}
	void SetRecallMonsterNum(DWORD dwIdx, DWORD dwNum)
	{
		pRecallInfo[dwIdx].RecallMonsterNum = dwNum;
	}
	void SetRecallRange(DWORD dwIdx, DWORD dwRange)
	{
		pRecallInfo[dwIdx].RecallRange = dwRange;
	}
protected:
	DWORD	MaxRecallNum;
	
};
//-----------------------------------------------------------------------
// 怪物列表信息
//-----------------------------------------------------------------------

class BASE_MONSTER_LIST
{
public:
	
	WORD		MonsterKind;			// 编号
	WORD		ObjectKind;				// Object编号 32 普通 33 BOSS 35 领域BOSS 36 领域BOSS手下
	char		Name[MAX_MONSTER_NAME_LENGTH +1];				// 怪物名字	
	char		EngName[MAX_NAME_LENGTH+1];			// 英文名字
	LEVELTYPE	Level;					// 怪物等级	
	int			MoveDramaNum;				// 移动演出编号	
	DWORD		MotionID;
	char		ChxName[MAX_CHXNAME_LENGTH];			// 怪物 CHX_Index	
	float		Scale;					// 怪物大小	
	DWORD		Gravity;				// 怪物比重
	float		Weight;					// 怪物重量	
	DWORD		MonsterRadius;
	DWORD		Life;					// 生命力	
	DWORD		Shield;					// 护身强气	
	DWORD		ExpPoint;				// 经验值
	WORD		Tall;					// 身高

	WORD		AttackPhysicalMin;// 攻击 最小物理攻击力	
	WORD		AttackPhysicalMax;// 攻击 最大物理攻击力
	WORD		CriticalPercent;// 暴击百分比
	WORD		PhysicalDefense;// 物理防御力	
	ATTRIBUTEREGIST AttribResist;		// 属性抵抗力

	WORD		WalkMove;// 怪物行走移动力	
	WORD		RunMove;// 怪物奔跑移动力	
	WORD		RunawayMove;// 怪物逃跑移动力

	int			Damage1DramaNum;// 受击 1 演出编号	
	int			Die1DramaNum;// 死亡 1 演出编号	
	int			Die2DramaNum;// 死亡 2 演出编号	

	DWORD		StandTime;
	BYTE		StandRate;
	BYTE		WalkRate;
	BYTE		RunRate;
	DWORD		DomainRange;					// 领域范围：半径
	DWORD		PursuitForgiveTime;
//	DWORD		PursuitForgiveStartTime;		//not inclue in txt list
	DWORD		PursuitForgiveDistance;	

	BOOL		bForeAttack;					// 先攻击
	DWORD		SearchPeriodicTime;				// 搜索周期
	WORD		TargetSelect;					// 目标选择：FIND_CLOSE, FIND_FIRST
	DWORD		SearchRange;
	DWORD		SearchAngle;
	WORD		TargetChange;

	WORD		AttackKind;
	DWORD		AttackNum;
	DWORD *		AttackIndex;
	DWORD *		AttackRate;
	CSkillInfo ** SkillInfo;	
	
	
	WORD		InitHelpType;		// 0 : no request, 1~~
	BOOL		bHearing;
	DWORD		HearingDistance;
};

class SMONSTER_LIST : public BASE_MONSTER_LIST
{
public:
	/*
	virtual ~SMONSTER_LIST()
	{
		for(int i = 0 ; i < MaxAttackNum ; ++i )
			delete [] AttackNumPattern[i];
		delete [] AttackNumPattern;
		
		delete [] MaxAttackIndexNum;
	}
	WORD		MaxAttackNum;
	WORD		* MaxAttackIndexNum;
	WORD		** AttackNumPattern;
	*/

	CAttackPatternInfo AttackPatternClass;
	CRecallInfo RecallInfoClass;
};

class MONSTEREX_LIST : public BASE_MONSTER_LIST
{
public:
	MONEYTYPE MinDropMoney;				// 最少金钱数额	
	MONEYTYPE MaxDropMoney;				// 最多金钱数额	

	
	WORD DropRate[eDROPITEMKIND_MAX];
	
	// 服务器端使用
	// 需要初始化！！
	WORD CurDropRate[eDROPITEMKIND_MAX];


	WORD ItemListNum1;				// 对应物品1列表表编号
	WORD ItemListNum2;				// 对应物品2列表表编号 - 追加 
	WORD ItemListNum3;				// 对应物品3列表表编号 - 追加 


	BYTE MaxDropItemNum;			// 最大物品数量

	float fRunawayLifeRate;			// 生命力概率 0~100
	WORD RunawayRate;				// 逃跑概率
	WORD RunawayHelpRate;			// 逃跑援助概率
	WORD RunawayDistance;			// 逃跑距离

	WORD Talk1;						// 台词 1
	WORD Talk2;				
	WORD Talk3;

	WORD HelpRequestCondition;
	WORD HelpRequestDistance;
	WORD HelpRequestTargetNum;

	WORD RecallCondition;
	WORD RecallObjectID;
	WORD RecallObjectNum;	
};
//////////////////////////////////////////////////////////////////////////
// 怪物 chx 文件列表
//////////////////////////////////////////////////////////////////////////
typedef struct _CHXLIST
{
	StaticString FileName;
}CHXLIST;

//-----------------------------------------------------------------------
// 宠物列表信息
//-----------------------------------------------------------------------
#define MAX_PET_GRADE	3
struct BASE_PET_LIST
{
	DWORD	PetKind;	//宠物索引
	char	Name[MAX_NAME_LENGTH+1];	//名字
	//PetGrade;
	DWORD	MotionID;	//动作库ID
	WORD	Pet2DIdx;
	char	ChxName_PerGrade[MAX_PET_GRADE][MAX_CHXNAME_LENGTH];
	float	Scale;		//缩放
	WORD	SummonLevel;	//召唤等级限制
	WORD	Tall[MAX_PET_GRADE];	//名字输出位置
	float	SpeedFromHero;	//与主人的速度差/策划书中无
	WORD	SkillIdx[MAX_PET_GRADE];	//使用技能索引
	CSkillInfo*	SkillInfo[MAX_PET_GRADE];//使用技能信息
	DWORD	SkillRecharge;	//技能再充能时间(速度)
//	DWORD	SkillGuageMax;	//技能总充能量
	DWORD	StaminaDecreasePerSkill[MAX_PET_GRADE];	//各阶段技能使用时消耗耐力
	DWORD	StaminaMax[MAX_PET_GRADE];	//宠物耐力(最大值):根据公式变化
	WORD	InventoryTapNum[MAX_PET_GRADE];	//拥有背包标签数
	int		DieDramaNum[MAX_PET_GRADE];		//各阶段死亡演出编号
	WORD	BuffList[MAX_PET_GRADE][3];

//	WORD	EvolutionStep;	//进化阶段
};

struct PET_RULE
{
	DWORD ResummonVilidTime;
	DWORD GradeUpProb1to2;
	DWORD GradeUpProb2to3;
	DWORD MaxFriendship;
	DWORD DefaultFriendship;
	DWORD RevivalFriendship;
	DWORD RevivalFriendship_Shop;
	int FriendShipPerSkill[3];
	int FriendShipPer10Sec[3];
	int FriendShipPerMasterDie;
	int FriendShipPerStaminaZero;
	int FriendShipPerTrade;
	int FriendShipPerUpgradeFail;
	int StaminaStand;
	int StaminaMove;
};

struct PET_BUFF_LIST
{
	WORD Idx;
	char BuffName[MAX_NAME_LENGTH+1];
	BYTE BuffKind;
	DWORD BuffSuccessProb;
	DWORD BuffValueData;
	DWORD BuffAdditionalData;
};

//SW070127 泰坦
//-----------------------------------------------------------------------
// 泰坦列表信息
//-----------------------------------------------------------------------
#define MAX_TITAN_GRADE	3

//#define MAX_CHXNAME_LENGTH	32
struct TITANINFO_GRADE
{
	//char	BodyChxName[MAX_CHXNAME_LENGTH];
	//char	FaceModName[MAX_CHXNAME_LENGTH];
	//char	CloakModName[MAX_CHXNAME_LENGTH];
	//char	ShoulderModName[MAX_CHXNAME_LENGTH];

	DWORD	Speed;
	WORD	KyungGongSpeed[3];
	float	Scale;
	WORD	Tall;

	DWORD	MaxFuel;			// 燃料，相当于角色的体力
	DWORD	MaxSpell;			// 魔力，相当于角色的内力
	//DWORD	Endurance;		// 每次伤害的耐久度
	DWORD	Critical;
	float	AttackRange;

	WORD	MeleeAttackPowerMin;
	WORD	MeleeAttackPowerMax;
	WORD	RangeAttackPowerMin;
	WORD	RangeAttackPowerMax;

	//float	PhyAtk;			// 物理攻击
	float	PhyDef;			// 物理防御

	ATTRIBUTEATTACK	AttAtk;			// 属性攻击
	ATTRIBUTEREGIST	AttReg;			// 属性防御

	DWORD	RecallReduceTime;		//泰坦再召唤时间
	DWORD	dwRecallSpellTime;			//2007. 11. 19. CBH - 泰坦召唤施法时间
};

struct BASE_TITAN_LIST
{
	DWORD	TitanIdx;						//泰坦编号
	char	TitanName[MAX_NAME_LENGTH+1];	//泰坦名字
	char	TitanBaseChxName[MAX_CHXNAME_LENGTH+1];
	char	TitanfaceModName[MAX_CHXNAME_LENGTH+1];
	//DWORD	MotionID;						//动作库ID
	WORD	Titan2DImage;						//
	
	TITANINFO_GRADE	GradeInfo[MAX_TITAN_GRADE];
};

struct TITAN_SKILLLINK
{
	//DWORD	linkIdx;
	DWORD	CharSkillIdx;
	DWORD	TitanSkillIdx;
#ifdef _DEBUG
	char	skillName[MAX_NAME_LENGTH+1];
#endif

};

struct TITAN_EQUIPITEM_ENDURANCE
{
	DWORD titanEquipItemIdx;
	DWORD decreaseEndurance;
};

struct TITAN_RULE
{
	DWORD	TitanRecallValidTime_ZeroFuel;	// 幻想地图因魔力耗尽被强制解除时的再召唤限制时间。
	DWORD	TitanRecallValidTime_Seal;		// 幻想地图再召唤限制时间。
	DWORD	TitanRecallValidTime_General;		// magi82(24) - Titan(071108) 普通地图再召唤限制时间。(普通地图无条件适用强制解除再召唤时间)
	DWORD	TitanVampValidTime;			// 主人体力吸收限制时间。
	DWORD	TitanFuelRate_ForVamp;			// 主人体力吸收条件。泰坦体力%以下时。
	DWORD	MasterLifeRate_AllowForTitanVamp;			// 主人体力吸收限制。主人体力为总体力的%以上时吸收。
	DWORD	MasterLifeRate_FromTitanVamp;			// 主人体力吸收比例。吸收主人总体力的%。
	DWORD	FuelConvertRate_FromTitanVamp;			// 主人体力吸收时转换率%。
	DWORD	MasterLifeRate_forTitanCall;			// 泰坦可召唤的主人体力%。
	DWORD	TitanDamageShareRate;				// 与主人分配的伤害%。
	DWORD	Prob_DecreaseEndurance;				// 耐久度下降概率%。
	DWORD	Prob_DecreaseArmorEndurance_Atk;	// 攻击时防具耐久度下降的概率 %.
	DWORD	Prob_DecreaseArmorEndurance_Def;	// 防御时防具耐久度下降的概率 %.
	DWORD	TitanMaintainTime;					// magi82(25)
};

//-----------------------------------------------------------------------
// 地图切换坐标记忆结构体
//-----------------------------------------------------------------------
typedef struct _MAPCHANGE_INFO
{
	WORD Kind;
	char CurMapName[MAX_NAME_LENGTH+1];
	char ObjectName[MAX_NAME_LENGTH+1];
	WORD CurMapNum;
	WORD MoveMapNum;
	VECTOR3 CurPoint;
	VECTOR3 MovePoint;
	WORD chx_num;
	
	// 方向设置
}MAPCHANGE_INFO;

//-----------------------------------------------------------------------
// LogIn 坐标记忆结构体
//-----------------------------------------------------------------------
typedef struct _LOGINPOINT_INFO
{
	WORD Kind;
	char MapName[MAX_NAME_LENGTH+1];
	WORD MapNum;
	BYTE MapLoginPointNum;
	VECTOR3 CurPoint[10];
	WORD chx_num;

	// 方向设置
}LOGINPOINT_INFO;

//-----------------------------------------------------------------------
// NPC 信息
//-----------------------------------------------------------------------
typedef struct _NPC_LIST
{
	WORD NpcKind;			// Npc 种类
	char Name[MAX_NAME_LENGTH+1];			// Npc 名字
	WORD ModelNum;			// MonsterChxList中的编号
	WORD JobKind;			// 按职业种类区分
	float Scale;			// Npc 大小
	WORD Tall;				// 身高
	BOOL ShowJob;
}NPC_LIST;

//-----------------------------------------------------------------------
// NPC 刷新
//-----------------------------------------------------------------------
typedef struct _NPC_REGEN
{

	_NPC_REGEN():dwObjectID(0),NpcKind(0)
	{
		Pos.x = Pos.y = Pos.z = 0;
	}
	DWORD	dwObjectID;		// 新增 taiyo
	MAPTYPE	MapNum;			// Map编号
	WORD	NpcKind;		// NpcKind
	char	Name[MAX_NAME_LENGTH+1];		// Npc 名字
	WORD	NpcIndex;		// NpcIndex(用作唯一编号)
	VECTOR3 Pos;			// 怪物位置
	float	Angle;			// 怪物角度
}NPC_REGEN;


//-----------------------------------------------------------------------
// MOD 列表 
//-----------------------------------------------------------------------
typedef struct _MOD_LIST
{
	_MOD_LIST()
	{
		MaxModFile = 0;
		ModFile = NULL;
	}
	~_MOD_LIST()
	{
		if(MaxModFile == 0)
			return;
		SAFE_DELETE_ARRAY(ModFile);
	}
	DWORD MaxModFile;
	StaticString* ModFile;
	StaticString BaseObjectFile;
	
}MOD_LIST;

//---------------<物品统合列表>------------------------------------------------------
struct ITEM_INFO
{
	WORD ItemIdx;			//		Item_Index	
	char ItemName[MAX_ITEMNAME_LENGTH+1];		//		Item_name
	WORD ItemTooltipIdx;	//		Item说明提示 index
	WORD Image2DNum;		//		2D_Image	
	WORD ItemKind;			//		物品种类	"0 : 灵药 1 : 武功书 2 : 装备物品 3 : 其他"
	DWORD BuyPrice;			//		购买价格	
	DWORD SellPrice;		//		出售价格	
//	WORD Rarity;			//		稀有价值	
	DWORD Rarity;			//		稀有价值	
	WORD WeaponType;		//		武器类型	装备 / 武功书
	WORD GenGol;			//		肋骨+(永久)	灵药和装备物品共用
	WORD MinChub;			//		敏捷+(永久)	灵药和装备物品共用
	WORD CheRyuk;			//		体力+(永久)	灵药和装备物品共用
	WORD SimMek;			//		心脉+(永久)	灵药和装备物品共用
	DWORD Life;				//		生命力+(永久)	灵药和装备物品共用
	DWORD Shield;			//		护身强气+(永久)	灵药和装备物品共用
	WORD NaeRyuk;			//		内力+(永久)	灵药和装备物品共用
	ATTRIBUTEREGIST AttrRegist;		//		火 属性抵抗力+(永久)	灵药和装备物品共用
							//		水 属性抵抗力+(永久)	灵药和装备物品共用
							//		木 属性抵抗力+(永久)	灵药和装备物品共用
							//		金 属性抵抗力+(永久)	灵药和装备物品共用
							//		土 属性抵抗力+(永久)	灵药和装备物品共用
	WORD LimitJob;			//		可装备职业	仅装备 / 武功书使用 / 上升武功-化境, 极魔
	WORD LimitGender;		//		可装备男女	仅装备 / 武功书使用
	LEVELTYPE LimitLevel;		//		可装备等级	仅装备 / 武功书使用
	WORD LimitGenGol;		//		可装备肋骨	仅装备 / 武功书使用
	WORD LimitMinChub;		//		可装备敏捷	仅装备 / 武功书使用
	WORD LimitCheRyuk;		//		可装备体力	仅装备 / 武功书使用
	WORD LimitSimMek;		//		可装备心脉	仅装备 / 武功书使用

	WORD ItemGrade;			//	装备物品	物品等级	
	WORD RangeType;			//				距离类型	
	WORD EquipKind;			//				装备种类	
	WORD Part3DType;		//				3D部件编号	
	WORD Part3DModelNum;	//				3D部件模型编号	
	WORD MeleeAttackMin;	//				近战 最小攻击力
	WORD MeleeAttackMax;	//				近战 最大攻击力
	WORD RangeAttackMin;	//				远程 最小攻击力
	WORD RangeAttackMax;	//				远程 最大攻击力
	WORD CriticalPercent;	//				暴击百分比
	ATTRIBUTEATTACK AttrAttack;		//				火属性攻击力+%
							//				水属性攻击力+%
							//				木属性攻击力+%
							//				金属性攻击力+%
							//				土攻击攻击力+%
	WORD PhyDef;			//				物理防御力+ 
	WORD Plus_MugongIdx;	//				特定武功+ index
	WORD Plus_Value;		//				特定武功+ 程度
	WORD AllPlus_Kind;		//				按武功类型的武功+ 
	WORD AllPlus_Value;		//				按武功类型的武功+ 程度

	WORD MugongNum;			//	武功书	关联武功编号
	WORD MugongType;		//			武功类型

	WORD LifeRecover;		//	灵药	生命力+(恢复) 固定数值	灵药专用
	float LifeRecoverRate;		//			生命力+(恢复)  	灵药专用
	WORD NaeRyukRecover;	//			内力+(恢复) 固定数值	灵药专用
	float NaeRyukRecoverRate;	//			内力+(恢复)    	灵药专用

	WORD ItemType;			//	其他	物品属性	=>任务、悲剧书、材料
	WORD wItemAttr;			// 物品属性(火、水、木、金、土) => 日本本地化相关
	WORD wAcquireSkillIdx1;	// 需要的技能索引 => 日本本地化相关
	WORD wAcquireSkillIdx2;	// 需要的技能索引 => 日本本地化相关
	WORD wDeleteSkillIdx;	// 删除的技能索引 => 日本本地化相关

	WORD wSetItemKind;		// 套装物品种类  *** 2007. 6. 7. CBH ***
};


//// 2007. 6. 8. CBH - SETITEM 选项相关结构体追加 ////////////////////////////////////////////
struct SET_ITEM_OPTION
{
	WORD wIndex;									// 套装物品选项索引
	WORD wSetItemKind;								// 套装物品种类
	char szSetItemName[MAX_NAME_LENGTH+1];			// 套装物品前缀名字
	
	WORD wGenGol;									//	肋骨
	WORD wMinChub;									//	敏捷
	WORD wCheRyuk;									//	体力
	WORD wSimMek;									//	心脉
	DWORD dwLife;									//	生命力
	DWORD dwShield;									//	护身强气
	DWORD dwNaeRyuk;									//	内力
	ATTRIBUTEREGIST AttrRegist;						//	火 属性抵抗力+(永久)
													//	水 属性抵抗力+(永久)
													//	木 属性抵抗力+(永久)
													//	金 属性抵抗力+(永久)
													//	土 属性抵抗力+(永久)

	LEVELTYPE wLimitLevel;							//	可装备等级
	char szEffect[100];								//	应用特效
	WORD wLimitGenGol;								//	可装备肋骨
	WORD wLimitMinChub;								//	可装备敏捷
	WORD wLimitCheRyuk;								//	可装备体力
	WORD wLimitSimMek;								//	可装备心脉	
	
	WORD wMeleeAttackMin;							//	近战 最小攻击力
	WORD wMeleeAttackMax;							//	近战 最大攻击力
	WORD wRangeAttackMin;							//	远程 最小攻击力
	WORD wRangeAttackMax;							//	远程 最大攻击力
	WORD wCriticalPercent;							//	暴击百分比
	ATTRIBUTEATTACK AttrAttack;						//	火属性攻击力+%
													//	水属性攻击力+%
													//	木属性攻击力+%
													//	金属性攻击力+%
													//	土攻击攻击力+%
	
	WORD wPhyDef;									//	物理防御力+ 
	WORD wLifeRecover;								//	生命力+(恢复) 固定数值
	float fLifeRecoverRate;							//	生命力+(恢复)
	WORD wNaeRyukRecover;							//	内力+(恢复) 固定数值
	float fNaeRyukRecoverRate;						//	内力+(恢复)
	WORD wSetValue;									//	套装数量
	WORD wApplicationValue;							//  特效应用套装值
};

struct SET_ITEM_INFO
{
	WORD wKind;
	WORD wCount;
};
///////////////////////////////////////////////////////////////////////////

//!//
struct PET_NAME
{
	WORD PetIdx;			//		Item_Index	
	char ItemName[MAX_PETNAME_LENGTH+1];		//		Item_name

};
/*
class ITEM_REINFORCE_INFO
{
public:
	WORD			wItemIdx;
	char			szItemName[MAX_ITEMNAME_LENGTH+1];
	LEVELTYPE		ItemLevel;
	WORD			ReinforceType;
	float			w;
};
*/


//---物品强化
struct sITEM_REINFORCE_INFO
{
	WORD			wItemIdx;
	WORD			ReinforceType;
	float			fMaxReinforce;
	float			fw;
};
//-----------------------------------
struct sITEM_RAREREINFORCE_INFO	: public sITEM_REINFORCE_INFO
{
	WORD			wMaterialGravity;
};

//---物品分解
struct sITEM_DISSOLUTIONITEM
{
	WORD			wUnitItemIdx;					//分解的物品索引
	WORD			wUnitItemNum;						//分解的物品个数
};

struct sITEM_DISSOLUTION_INFO
{
	WORD					wDissolutionItemIdx;	//分解的基础物品索引
	WORD					wUnitKindNum;			//分解的物品种类个数
	WORD					wUnitTotalNum;			//分解的物品总个数
	sITEM_DISSOLUTIONITEM*	pUnitItem;				//分解物品信息
};
//-----------------------------------



class ITEM_MIX_INFO
{
public:
	WORD			wItemIdx;
	char			szItemName[MAX_ITEMNAME_LENGTH+1];
	
	WORD			wResultItemNum;
	ITEM_MIX_RES	* psResultItemInfo;
};

class ITEM_MIX_RES
{
public:
	WORD		wResItemIdx;
	char		szResItemName[MAX_ITEMNAME_LENGTH+1];
	WORD		wMixKind;
	MONEYTYPE	Money;
	WORD		SuccessRatio;
	WORD		wMaterialItemNum;
	ITEM_MIX_MATERIAL * psMaterialItemInfo;
};

class ITEM_MIX_MATERIAL
{
public:
	WORD		wMatItemIdx;
	char		szMatItemName[MAX_ITEMNAME_LENGTH+1];
	WORD		wMatItemNum;
};

//liuwei 商城物品信息结构体 泡点和元宝通用 2016-03-10

struct SHOP_ITEM_INFO
{
	WORD  TableIdx;
	int   PosIdx;
	DWORD ItemIdx;
    DWORD Money;
	DWORD SMoney;

};

struct HILEVEL_ITEM_MIX_RATE_INFO	// +10物品组合功能追加工作 by Stiner(2008/06/11)-10+ItemMix
{
	WORD	wItemLevel;
	DWORD	dwBaseRate;
	WORD	dwModulate;
};

// magi82 - Titan(070129)
struct TITAN_PARTS_KIND
{
	DWORD	dwPartsIdx;
	DWORD	dwPartsKind;
	DWORD	dwResultTitanIdx;
};

struct TITAN_STATSINFO
{
	DWORD	titanIdx;						// 泰坦索引
	DWORD	titanType;						// 类型
	DWORD	minAtt;							// 最小攻击力
	DWORD	maxAtt;							// 最大攻击力
	DWORD	woigongCri;						// 外功一击
	DWORD	naegongCri;						// 内功一击
	DWORD	minlongAtt;						// 最小远程攻击力
	DWORD	maxlongAtt;						// 最大远程攻击力
	DWORD	distance;						// 射程距离
	DWORD	Life;							// 生命力
	DWORD	defense;						// 防御力
	DWORD	Mana;							// 内力
	DWORD	Hosin;							// 护身强气
	WORD	AttrFire;						// 火
	WORD	AttrWater;						// 水
	WORD	AttrTree;						// 木
	WORD	AttrIron;						// 金
	WORD	AttrEarth;						// 土
};
//////////////////////////////////////////////////////////////////////////

// magi82 - Titan(070131)
struct TITAN_UPGRADE_MATERIAL
{
    DWORD dwIndex;
	DWORD dwCount;
};

struct TITAN_UPGRADEINFO
{
    DWORD	dwTitanIdx;
	DWORD	dwNextTitanIdx;
	DWORD	dwMoney;
	WORD	wMaterial_Num;
	TITAN_UPGRADE_MATERIAL* pTitanUpgradeMaterial;

	TITAN_UPGRADEINFO::TITAN_UPGRADEINFO()
	{
		pTitanUpgradeMaterial = NULL;
	}
	TITAN_UPGRADEINFO::~TITAN_UPGRADEINFO()
	{
		if( pTitanUpgradeMaterial )
		{
			delete [] pTitanUpgradeMaterial;
			pTitanUpgradeMaterial = NULL;
		}
	}
};
//////////////////////////////////////////////////////////////////////////

// magi82 - Titan(070205)
struct TITAN_BREAK_MATERIAL
{
	DWORD	dwMaterialIdx;
	WORD	wMaterCnt;
	WORD	wRate;
};

struct TITAN_BREAKINFO
{
	DWORD	dwIdx;
	DWORD	dwMoney;
	WORD	wTotalCnt;
	WORD	wGetCnt;
	TITAN_BREAK_MATERIAL* pTitanBreakMaterial;

	TITAN_BREAKINFO::TITAN_BREAKINFO()
	{
		dwIdx = 0;
		wTotalCnt = 0;
		wGetCnt = 0;
		pTitanBreakMaterial = NULL;
	}
	TITAN_BREAKINFO::~TITAN_BREAKINFO()
	{
		if( pTitanBreakMaterial )
		{
			delete [] pTitanBreakMaterial;
			pTitanBreakMaterial = NULL;
		}
	}
};

struct BobusangPosPerMap
{
	VECTOR3	ApprPos;
	float	ApprDir;
};
//////////////////////////////////////////////////////////////////////////

// magi82 - UniqueItem(070625)
struct UNIQUE_ITEM_OPTION_INFO
{
	DWORD	dwItemIdx;								// 唯一物品索引
	char	strManEffectName[MAX_CHXNAME_LENGTH];	// 唯一物品特效文件名(男)
	char	strWomanEffectName[MAX_CHXNAME_LENGTH];	// 唯一物品特效文件名(女)
	BYTE	ExchangeFlag;							// 交易有无
	BYTE	MixFlag;								// 组合有无
	DWORD	dwCurseCancellation;					// 解除诅咒的物品索引

	// HP(+/-)
	int		nHp;
	// MP(+/-)
	int		nMp;
	// 物理伤害(+/-)
	int		nPhyDamage;
	// 一击伤害(+/-)
	int		nCriDamage;
	// 一击概率(+/-)
	int		nCriRate;
	// 肋骨(+/-)
	int		nGengol;
	// 敏捷(+/-)
	int		nMinChub;
	// 体力(+/-)
	int		nCheRyuk;
	// 心脉(+/-)
	int		nSimMek;
	// 防御力(+/-)
	int		nDefen;
	// 射程距离(+/-)
	int		nRange;
	// 属性攻击(+/-)
	int		nAttR;
	// 敌方防御力减少
	int		nEnemyDefen;
	// 护身强气(+/-)
	int		nShield;
    
	UNIQUE_ITEM_OPTION_INFO::UNIQUE_ITEM_OPTION_INFO()
	{
		dwItemIdx			= 0;
		ZeroMemory(strManEffectName, sizeof(strManEffectName));
		ZeroMemory(strWomanEffectName, sizeof(strWomanEffectName));
		ExchangeFlag		= 0;
		MixFlag				= 0;

		nHp					= 0;
		nMp					= 0;
		nPhyDamage			= 0;
		nCriDamage			= 0;
		nCriRate			= 0;
		nGengol				= 0;
		nMinChub			= 0;
		nCheRyuk			= 0;
		nSimMek				= 0;
		nDefen				= 0;
		nRange				= 0;
		nAttR				= 0;
		nEnemyDefen			= 0;
		nShield				= 0;
	}
};

struct UNIQUE_ITEM_MIX_MATERIAL_INFO
{
	DWORD	dwMaterialIdx;
	WORD	wMaterialNum;
};

struct UNIQUE_ITEM_MIX_RESULT_INFO
{
	DWORD	dwResultIdx;
	WORD	wResultRate;
};

struct UNIQUE_ITEM_MIX_INFO 
{
	DWORD	dwItemIdx;
	WORD	wMaterialKindNum;
	
	UNIQUE_ITEM_MIX_MATERIAL_INFO*	sUniqueItemMixMaterial;
	UNIQUE_ITEM_MIX_RESULT_INFO		sUniqueItemMixResult[UNIQUE_ITEM_MIX_RESULT_INDEX];
};

//// 2007. 12. 6. CBH - 皮肤 SETITEM 选项相关结构体追加 ////////////////////////////////////////////
struct SKIN_SELECT_ITEM_INFO
{
	DWORD dwIndex;							// 皮肤索引
	char szSkinName[MAX_ITEMNAME_LENGTH+1];	//皮肤名字
	DWORD dwLimitLevel;						// 装备等级
	WORD wEquipItem[SKINITEM_LIST_MAX];		//皮肤各部位物品索引数组

	SKIN_SELECT_ITEM_INFO::SKIN_SELECT_ITEM_INFO()
	{
		dwIndex = 0;	//初始值设为-1。为了与所选控件列表的返回值一致而设置
		dwLimitLevel = 0;
		memset( wEquipItem, 0, sizeof(WORD)*SKINITEM_LIST_MAX );		
	}
};
////////////////////////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------------------------------------//
//		仅客户端使用的部分
#ifdef _CLIENT_RESOURCE_FIELD_
//-----------------------------------------------------------------------------------------------------------//

typedef struct _PRELOAD
{
	StaticString FileName;
}PRELOAD;



struct SETSHOPITEM
{
	DWORD ItemIdx;
	char Name[MAX_ITEMNAME_LENGTH+1];
};


#ifdef _TESTCLIENT_

//trustpak
struct TESTCHARACTER_INFO
{
	BYTE byGender;
	float fX;
	float fY;
	float fZ;
	float fAngle;
};

#define MAX_TEST_CHARACTER_NO 8
//


struct TESTCLIENTINFO {
	TESTCLIENTINFO()
	{
		//trustpak
		memset(this, 0, sizeof(TESTCLIENTINFO));
		//

		LightEffect = 1;
		Effect = 0;
		MugongIdx = 0;
		WeaponIdx = MIN_EQUIPMENTITEM_INDEX+1;
		Gender = GENDER_MALE;
		x = 30000.f;
		z = 30000.f;
		MonsterEffect = 1;
		MonsterNum = 1;
		MonsterKind = 13;
		Map = 17;

		DressIdx = 0;
		HatIdx = 0;
		ShoesIdx = 0;
		HairType = 0;
		FaceType = 0;
		

		CharacterNum = 0;
		BossMonsterNum = 0;
		BossMonsterKind = 1000;
		
		memset( &titaninfo, 0, sizeof(titaninfo) );
		titaninfo.TitanGrade = 1;
		titaninfo.TitanKind = 1;
		titaninfo.TitanScale = 100;
	}
	float x,z;

	BOOL bInTitan;

	WORD DressIdx;
	WORD HatIdx;
	WORD ShoesIdx;

	BYTE HairType;
	BYTE FaceType;

	WORD MonsterKind;
	BOOL bMonsterDie;

	WORD BossMonsterKind;
	WORD BossMonsterNum;
	char BossInfofile[17];

	int Effect;
	WORD MugongIdx;
	WORD WeaponIdx;
	BYTE Gender;
	int MonsterEffect;
	WORD MonsterNum;
	WORD CharacterNum;
	MAPTYPE Map;

	BOOL LightEffect;
	
	float Width;
	float Height;

	//trustpak
	DWORD				dwTestCharacterNo;
	TESTCHARACTER_INFO	aTestCharacterInfo[MAX_TEST_CHARACTER_NO];
	
	//
	TITAN_APPEARANCEINFO	titaninfo;

	int nTestEffectNum;
};
#endif

//-----------------------------------------------------------------------
// game config 信息 
//-----------------------------------------------------------------------
struct GAMEDESC_INI
{
	GAMEDESC_INI()
	{
		strcpy(DistributeServerIP,"211.233.35.36");
		DistributeServerPort = 400;

		AgentServerPort = 100;
		
		bShadow = MHSHADOW_CIRCLE;
		
		dispInfo.dwWidth = 1024;		//WINDOW SIZE
		dispInfo.dwHeight = 768;
		dispInfo.dwBPS = 4;
		dispInfo.dispType = WINDOW_WITH_BLT;
		//dispInfo.bWindowed = TRUE;
		dispInfo.dwRefreshRate = 70;

		MaxShadowTexDetail = 256;
		MaxShadowNum = 4;

		FramePerSec = 30;
		TickPerFrame = 1000/(float)FramePerSec;

		MasterVolume = 1;
		SoundVolume = 1;
		BGMVolume = 1;
		
		CameraMinAngleX = 0;
		CameraMaxAngleX = 89.f;
		CameraMinDistance = 200.f;
		CameraMaxDistance = 1000.f;

		LimitDay = 0;
		LimitID[0] = 0;
		LimitPWD[0] = 0;

		strWindowTitle[0] = 0;
	}

	float MasterVolume;
	float SoundVolume;
	float BGMVolume;

	char DistributeServerIP[32];
	WORD DistributeServerPort;
	
	WORD AgentServerPort;
	
	DISPLAY_INFO dispInfo;

	BYTE bShadow;
	DWORD MaxShadowNum;
	DWORD MaxShadowTexDetail;

	DWORD FramePerSec;
	float TickPerFrame;

	char MovePoint[64];

	float CameraMinAngleX;
	float CameraMaxAngleX;
	float CameraMinDistance;
	float CameraMaxDistance;

	DWORD LimitDay;
	char LimitID[MAX_NAME_LENGTH+1];
	char LimitPWD[MAX_NAME_LENGTH+1];

	char strWindowTitle[128];
};

struct SEVERLIST
{
	char	DistributeIP[16];
	WORD	DistributePort;
	char	ServerName[64];
	WORD	ServerNo;
	BOOL	bEnter;

	SEVERLIST()
	{
		ServerNo = 1;
		strcpy( DistributeIP, "211.233.35.36" );
		DistributePort = 400;
		strcpy( ServerName, "Test" );
		bEnter = TRUE;
	}
};

//-----------------------------------------------------------------------------------------------------------//
#endif //_CLIENT_RESOURCE_FIELD_
//-----------------------------------------------------------------------------------------------------------//


//-----------------------------------------------------------------------------------------------------------//
//		仅服务器使用的部分
#ifdef _SERVER_RESOURCE_FIELD_

//-----------------------------------------------------------------------------------------------------------//
#include "ServerTable.h"
//-----------------------------------------------------------------------
// 角色 IN/OUT POINT 设置
//-----------------------------------------------------------------------
typedef struct _CHARACTERINOUTPOINT
{
	WORD MapNum;
	VECTOR3 MapInPoint[MAX_MAP_NUM];
	VECTOR3 MapOutPoint[MAX_MAP_NUM];
}CHARACTERINOUTPOINT;


//-----------------------------------------------------------------------------------------------------------//
#endif //_SERVER_RESOURCE_FIELD_
//-----------------------------------------------------------------------------------------------------------//
#endif //__GAMERESOURCESTRUCT_H__
