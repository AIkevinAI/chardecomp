#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class CUserSessionObject : public NInter, public NRecycleObject, public NObject {
public:
  /* 0028 */ char unknown_0028[0xF8];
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
};
