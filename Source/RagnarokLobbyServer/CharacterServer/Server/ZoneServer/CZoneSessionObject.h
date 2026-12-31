#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class CZoneSessionObject : public NInter, public NRecycleObject, public NObject {
public:
  /* 0028 */ char unknown_0028[0xB0];
  /* 00D8 */ NIPAddr m_IPAddr;
  /* 00E0 */ int m_DisconnectReqCnt;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CZoneSessionObject();
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual void Reset();

  const NIPAddr GetIPAddr() const;
};
