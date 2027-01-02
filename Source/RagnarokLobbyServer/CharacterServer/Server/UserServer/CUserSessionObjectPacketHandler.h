#pragma once

#include "RagnarokLobbyServer/CharacterServer/UserProcess.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NPacketHandler.h"

class CUserSessionObject;

class CUserSessionObjectPacketHandler : public NPacketHandler {
public:
  /* 0008 */ CUserSessionObject* m_pSession;
  /* 000C */ CUserProcess m_Process;

  CUserSessionObjectPacketHandler();
  virtual ~CUserSessionObjectPacketHandler();

  virtual unsigned int GetOwnerID();
  virtual int Process();
  virtual void OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum);

  void Close();
  void Init(CUserSessionObject* in_pSession);
  void OnOpen();
  void OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket);
};
