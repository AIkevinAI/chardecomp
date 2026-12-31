#pragma once

#include <winsock2.h>

#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountProcess.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NPacketHandler.h"

class CAccountClient;

class CAccountClientPacketHandler : public NPacketHandler {
public:
  /* 0008 */ CAccountClient* m_pClient;
  /* 000C */ CAccountProcess m_Process;
  /* 0058 */ DWORD m_LastRecvTime;

  CAccountClientPacketHandler();
  virtual ~CAccountClientPacketHandler();

  virtual unsigned int GetOwnerID();
  virtual void Slot14(int, int);
};
