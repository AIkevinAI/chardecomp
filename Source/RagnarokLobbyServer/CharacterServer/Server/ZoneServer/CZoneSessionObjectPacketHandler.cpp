#include "CZoneSessionObjectPacketHandler.h"

#include "CZoneServerPacketLengthMgr.h"
#include "CZoneSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NLinearPacketQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

// OFFSET: 0x004252C0
// FUNCTION: fn_01164
CZoneSessionObjectPacketHandler::CZoneSessionObjectPacketHandler() : m_pSession(NULL) {}

// OFFSET: 0x004252F8
// FUNCTION: fn_01165
CZoneSessionObjectPacketHandler::~CZoneSessionObjectPacketHandler() {}

// OFFSET: 0x0042534B
// FUNCTION: fn_01167
void CZoneSessionObjectPacketHandler::OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket) {
  if (!m_Process.ProcessPacket(0, in_pPacket, in_PacketID, in_PacketSize)) {
    m_pSession->AddDisconnectReqCnt("Server\\ZoneServer\\CZoneSessionObjectPacketHandler.cpp", 159);
  }
}

// OFFSET: 0x0042537E
// FUNCTION: fn_01168
const NIPAddr CZoneSessionObject::GetIPAddr() const {
  return m_IPAddr;
}

// OFFSET: 0x004253B3
// FUNCTION: fn_01169
void CZoneSessionObjectPacketHandler::Init(CZoneSessionObject* in_pSession) {
  m_pSession = in_pSession;
  m_Process.m_cpZoneSessionObject = in_pSession;
  m_Process.Open(0, in_pSession->GetIPAddr().m_IPAddr);
}

// OFFSET: 0x004253FF
// FUNCTION: fn_01170
int CZoneSessionObjectPacketHandler::Slot04() {
  for (int i = 1; i <= 100; ++i) {
    const int size = m_pRecvQueue->GetSize();
    if (size < 2) {
      return 0;
    }

    char* pPacket = m_pRecvQueue->Peek(2);
    const unsigned short packetID = *(unsigned short*)pPacket;
    const CZoneServerPacketLengthMgr::lcPacketLength length = CZoneServerPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
    unsigned short packetSize;
    if (length.m_Type == CZoneServerPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
      packetSize = length.m_MinSize;
    } else if (length.m_Type == CZoneServerPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
      if (size < 4) {
        return 0;
      }

      packetSize = *(unsigned short*)&pPacket[2];
      if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
        NNetworkLog::m_cpSelf->WriteFmt("Server\\ZoneServer\\CZoneSessionObjectPacketHandler.cpp", 79, "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d) max(%d)", packetID, packetSize,
                                        length.m_MinSize, length.m_MaxSize);
        m_pSession->AddDisconnectReqCnt("Server\\ZoneServer\\CZoneSessionObjectPacketHandler.cpp", 84);
        return -1;
      }
    } else {
      m_pSession->AddDisconnectReqCnt("Server\\ZoneServer\\CZoneSessionObjectPacketHandler.cpp", 91);
      return -1;
    }

    if (packetSize > size) {
      return 0;
    }

    this->OnPacket(packetID, packetSize, pPacket);
    m_pRecvQueue->Remove(packetSize);
  }
  return 1;
}
