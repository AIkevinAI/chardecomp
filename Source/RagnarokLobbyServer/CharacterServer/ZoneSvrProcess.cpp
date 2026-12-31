#include "ZoneSvrProcess.h"

#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneSessionObject.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/Network.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"

class CAccountClient {
public:
  static CAccountClient* m_cpSelf;

  void Send(char* buf, int len);
};

#pragma pack(push, 1)
struct PACKET_HZ_PING_LIVE {
  /* 0000 */ short PacketType;
};

struct PACKET_ZH_REQ_REMAINTIME {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};
#pragma pack(pop)

// OFFSET: 0x00419385
// FUNCTION: fn_00700
CZoneSvrProcess::CZoneSvrProcess() {
  m_BeforePKT = 0;
  m_BeforePKTRecvSize = 0;
  m_BeforePKTOrgSize = 0;
  m_cpZoneSessionObject = NULL;
}

// OFFSET: 0x004193CF
// FUNCTION: fn_00701
CZoneSvrProcess::~CZoneSvrProcess() {}

// OFFSET: 0x004194E9
// FUNCTION: fn_00704
bool CZoneSvrProcess::OnConnect() {
  char szIP[100];
  CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
  CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 89, "Zone server %s connected.", szIP);
  NOutputTextMgr::m_cpSelf->InsertFmt("Zone server %s connected.", CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());
  return true;
}

// OFFSET: 0x00419872
// FUNCTION: fn_00708
void CZoneSvrProcess::OnPingLive(DWORD dwSessionID, char* pPacket) {
  PACKET_HZ_PING_LIVE packet;
  packet.PacketType = 0x2A92;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
}

// OFFSET: 0x00419B7F
// FUNCTION: fn_00713
bool CZoneSvrProcess::OnReqRemainTime(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_REQ_REMAINTIME* p = reinterpret_cast<PACKET_ZH_REQ_REMAINTIME*>(pPacket);
  p->PacketType = 0x297F;
  CAccountClient::m_cpSelf->Send(reinterpret_cast<char*>(p), sizeof(PACKET_ZH_REQ_REMAINTIME));
  return true;
}

// OFFSET: 0x00419E20
// FUNCTION: fn_00718
void CZoneSvrProcess::Send(char* buf, int len, DWORD dwSessionID, bool bBroadcast) {
  if (m_cpZoneSessionObject != NULL) {
    m_cpZoneSessionObject->Send(buf, len);
  }
}

// OFFSET: 0x00419F38
// FUNCTION: fn_00723
bool CZoneSvrProcess::OnPacket2908(DWORD dwSessionID, char* pPacket) {
  return true;
}
