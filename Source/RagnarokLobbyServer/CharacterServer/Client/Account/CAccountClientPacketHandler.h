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
  virtual int Process();
  virtual int Slot08(int, int);
  virtual void Slot0C(int);
  virtual void OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum);

  void OnConnect();
  void Init(CAccountClient* in_pClient);
  void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  void OnLogonRefuse(const char* in_pPacket);
  void OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket);
};
