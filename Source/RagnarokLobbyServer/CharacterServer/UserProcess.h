#pragma once

#include "CharInfo.h"
#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

#include <tuple>

class CUserSessionObject;

struct USERINFO {
  /* 0000 */ char unknown_0000[0x84];
  /* 0084 */ DWORD AID;
  /* 0088 */ char unknown_0088[0x58];
  /* 00E0 */ int RateType;
  /* 00E4 */ char unknown_00E4[3];
  /* 00E7 */ bool bAuthSecondPW;
  /* 00E8 */ char unknown_00E8[4];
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
  virtual void Slot0C();
  virtual void OnOpen();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  void Open(unsigned int in_0030, unsigned int in_002C);
  void SetSession(CUserSessionObject* in_pSession);
  NIPAddr GetIPAddr();
  std::tuple<bool, bool, CHARINFO*> AddMakeCharInfo(DWORD in_dwSessionID, const USERINFO& in_UserInfo, int in_nCharNum);
  CHARINFO* GetCharInfoByGID(DWORD in_dwGID);
};

static_assert(sizeof(CUserProcess) == 0x94, "");
