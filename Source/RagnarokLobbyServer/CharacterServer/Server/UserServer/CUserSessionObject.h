#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class NStreamObject;

class CUserSessionObject : public NInter, public NRecycleObject, public NObject {
public:
  enum enumState {
    STATE_CONNECTED = 1,
  };

  /* 0028 */ int unknown_0028;
  /* 002C */ int m_State;
  /* 0030 */ unsigned int unknown_0030;
  /* 0034 */ int unknown_0034;
  /* 0038 */ char unknown_0038[0xA0];
  /* 00D8 */ NStreamObject* m_pStreamObject;
  /* 00DC */ char unknown_00DC[0x44];
  /* 0120 */ NIPAddr m_IPAddr;
  /* 0128 */ int m_DisconnectReqCnt;
  /* 012C */ unsigned int unknown_012C;
  /* 0130 */ int unknown_0130;
  /* 0134 */ int unknown_0134;
  /* 0138 */ bool unknown_0138;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CUserSessionObject();
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual void Reset();

  const NIPAddr GetIPAddr() const;
  bool Send(const char* in_pBuf, const unsigned int in_Size);
  void RefuseEnter(const unsigned long in_AID, const unsigned char in_ErrorCode);
};
