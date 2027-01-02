#pragma once

#include "RagnarokLobbyServer/CharacterServer/ZoneSvrProcess.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NPacketHandler.h"

class CZoneSessionObject;

class CZoneSessionObjectPacketHandler : public NPacketHandler {
public:
  /* 0008 */ CZoneSessionObject* m_pSession;
  /* 000C */ CZoneSvrProcess m_Process;

  CZoneSessionObjectPacketHandler();
  virtual ~CZoneSessionObjectPacketHandler();

  virtual unsigned int GetOwnerID();
  virtual int Process();
  virtual void SetRecvQueue(NLinearPacketQueue* in_pRecvQueue);

  void Init(CZoneSessionObject* in_pSession);
  void OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket);
};
