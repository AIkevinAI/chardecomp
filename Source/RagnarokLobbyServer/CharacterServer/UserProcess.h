#pragma once

#include "CharInfo.h"
#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

#include <tuple>

class CUserProcess;
class CUserSessionObject;

struct USERINFO {
  /* 0000 */ CUserProcess* pProcess;
  /* 0004 */ DWORD dwSessionID;
  /* 0008 */ DWORD unknown_0008;
  /* 000C */ DWORD unknown_000C;
  /* 0010 */ int ServerID;
  /* 0014 */ char unknown_0014;
  /* 0015 */ char Birthday[24];
  /* 002D */ char unknown_002D;
  /* 002E */ char ID[25];
  /* 0047 */ char unknown_0047;
  /* 0048 */ char Email[50];
  /* 007A */ char unknown_007A[2];
  /* 007C */ DWORD unknown_007C;
  /* 0080 */ char unknown_0080[4];
  /* 0084 */ DWORD AID;
  /* 0088 */ char unknown_0088[0x54];
  /* 00DC */ int unknown_00DC;
  /* 00E0 */ int RateType;
  /* 00E4 */ char unknown_00E4[3];
  /* 00E7 */ bool bAuthSecondPW;
  /* 00E8 */ char unknown_00E8;
  /* 00E9 */ bool unknown_00E9;
  /* 00EA */ char unknown_00EA[2];
};

C_ASSERT(sizeof(USERINFO) == 0xEC);

class CUserProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ char unknown_003C[0x24];
  /* 0060 */ DWORD m_dwAID;
  /* 0064 */ char unknown_0064[8];
  /* 006C */ CCharInfoList m_CharInfoList;
  /* 0078 */ char unknown_0078[0x18];
  /* 0090 */ CUserSessionObject* m_pSession;

  CUserProcess();
  virtual ~CUserProcess();

  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual bool OnRecv(char* buffer, int* len);
  virtual bool OnConnect();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  void Open(unsigned int in_0030, unsigned int in_002C);
  void SetDisconnectTime(DWORD in_dwSessionID, DWORD in_dwTime);
  void SetSession(CUserSessionObject* in_pSession);
  NIPAddr GetIPAddr();
  std::tuple<bool, bool, CHARINFO*> AddMakeCharInfo(DWORD in_dwSessionID, const USERINFO& in_UserInfo, int in_nCharNum);
  CHARINFO* GetCharInfoByGID(DWORD in_dwGID);
  bool UpdateMapnameByRestart(int in_CharNum);
  bool IsExistChar(DWORD in_dwGID);
  bool LoadCharInfo(DWORD in_dwAID);
};

static_assert(sizeof(CUserProcess) == 0x94, "");

void SetUserInfoServerID(USERINFO* in_pUserInfo, int in_ServerID);
