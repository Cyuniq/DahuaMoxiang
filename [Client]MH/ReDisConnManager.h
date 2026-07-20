
#if !defined(AFX_REDISCONN_H__8C774E0A_9D8C_4535_A3B2_F847517FA424__INCLUDED_)
#define AFX_REDISCONN_H__8C774E0A_9D8C_4535_A3B2_F847517FA424__INCLUDED_


#include "./interface/cDialog.h"

//liuwei 断线重连系统开发 2016-08-22

#define REDISCONN  USINGTON(CReDisConnManager)

class CReDisConnManager
{

	BOOL m_Start;             //liuwei 是否执行断线重连进程

	BOOL m_ServerListStep;    //liuwei 判断重连步骤-选择线路窗口

	BOOL m_MovePlayAIMap;     //liuwei 是否移动到挂机地图 

	BOOL m_MovePlayAIMapStatic;  //liuwei 移动到挂机地图是否完成 2016-08-22

	BOOL m_MovePlayAIPos;       //liuwei 是否移动到挂机地点

	BOOL m_MovePlayAIPosStatic;  //liuwei 移动到挂机地点是否完成 2016-08-22

	DWORD m_dwStartTime;      //liuwei 进程阻塞时间标志

	DWORD m_dwMoveTime;       //liuwei 重连后阻塞时间标志

	DWORD m_dwMovePosTime;    //liuwei 移动到挂机地点阻塞时间标志

	int   m_ServerListIndex;  //liuwei 最后一次选择的线路索引

	char  UserName[MAX_NAME_LENGTH + 1];  //liuwei 角色用户名

	char  UserPwd[MAX_NAME_LENGTH + 1];   //liuwei 角色密码

	char  UserPin[5];                     //liuwei 角色安全码

	int   m_CharIndex;                     //liuwei 选择的是那一个角色

	int   m_ChannelIndex;                  //liuwei 选择是那一个分流


public:

   CReDisConnManager();

   ~CReDisConnManager();
  
   void Init();

   void StartProcess();

   void Process();   //liuwei 断线重连主进程 2016-08-22

   void GoToGameLoginDialog();   //liuei 跳转到游戏登陆界面

   void ExecuteLogin(cDialog * p);          //liuwei 游戏登陆过程 2016-08-22

   BOOL GetStart(){return m_Start;}

   void SetStart(BOOL Val){m_Start=Val;}

   BOOL GetServerListStep(){return m_ServerListStep;}

   void SetServerListStep(BOOL Val){m_ServerListStep=Val;}

   int  GetServerListIndex(){return m_ServerListIndex;}

   void SetServerListIndex(int Val){m_ServerListIndex=Val;}

   char * GetUserName(){return UserName;}

   void SetUserName(char * Val){ SafeStrCpy(UserName,Val,MAX_NAME_LENGTH + 1);}

   char * GetUserPwd(){return UserPwd;}

   void SetUserPwd(char * Val){SafeStrCpy(UserPwd,Val,MAX_NAME_LENGTH + 1);}

   char * GetUserPin(){return UserPin;}

   void SetUserPin(char * Val){SafeStrCpy(UserPin,Val,MAX_NAME_LENGTH + 1);}

   int  GetCharIndex(){return  m_CharIndex;}

   void SetCharIndex(int Val){m_CharIndex=Val;}

   int  GetChannelIndex(){return m_ChannelIndex;}

   void SetChannelIndex(int Val){m_ChannelIndex=Val;}

   BOOL GetMovePlayAIMap(){return m_MovePlayAIMap;}

   void SetMovePlayAIMap(BOOL Val){m_MovePlayAIMap=Val;}

   BOOL GetMovePlayAIMapStatic(){return m_MovePlayAIMapStatic;}

   void SetMovePlayAIMapStatic(BOOL Val){m_MovePlayAIMapStatic=Val;}

   BOOL GetMovePlayAIPos(){return m_MovePlayAIPos;}

   void SetMovePlayAIPos(BOOL Val){m_MovePlayAIPos=Val;}

   BOOL GetMovePlayAIPosStatic(){return m_MovePlayAIPosStatic;}

   void SetMovePlayAIPosStatic(BOOL Val){m_MovePlayAIPosStatic=Val;}

   void SetMoveStartTime(DWORD m_MoveTime){m_dwMoveTime=m_MoveTime;}

   void SetMovePosStartTime(DWORD m_MovePosTime){m_dwMovePosTime=m_MovePosTime;}

};

EXTERNGLOBALTON(CReDisConnManager);

#endif