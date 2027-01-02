#include "CUserSessionObjectPacketHandler.h"

#include "CUserServerPacketLengthMgr.h"
#include "CUserSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NLinearPacketQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

#include <stddef.h>

// OFFSET: 0x004239F0
// FUNCTION: fn_01086
CUserSessionObjectPacketHandler::CUserSessionObjectPacketHandler() : m_pSession(NULL) {}

// OFFSET: 0x00423A28
// FUNCTION: fn_01087
CUserSessionObjectPacketHandler::~CUserSessionObjectPacketHandler() {}

// OFFSET: 0x00423A7B
// FUNCTION: fn_01089
void CUserSessionObjectPacketHandler::OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket) {
  switch (in_PacketID) {
  case 0xAEC:
    m_pSession->m_bPacket0AECReceived = true;
    break;
  default:
    if (!m_Process.ProcessPacket(0, in_pPacket, in_PacketID, in_PacketSize)) {
      m_pSession->AddDisconnectReqCnt("Server\\UserServer\\CUserSessionObjectPacketHandler.cpp", 171);
    }
    break;
  }
}

// OFFSET: 0x00423AC5
// FUNCTION: fn_01090
const NIPAddr CUserSessionObject::GetIPAddr() const {
  return m_IPAddr;
}

// OFFSET: 0x00423AFA
// FUNCTION: fn_01091
unsigned int CUserSessionObjectPacketHandler::GetOwnerID() {
  if (m_pSession != NULL) {
    return m_pSession->GetMyID();
  }
  return 0;
}

// OFFSET: 0x00423B08
// FUNCTION: fn_01092
void CUserSessionObjectPacketHandler::Close() {
  m_pSession = NULL;
  m_Process.Open(0, 0);
  m_Process.SetSession(NULL);
}

// OFFSET: 0x00423B26
// FUNCTION: fn_01093
void CUserSessionObjectPacketHandler::OnOpen() {
  m_Process.OnConnect();
}

// FOLDED: fn_00903
void CUserSessionObjectPacketHandler::OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum) {
  m_Process.OnClose(in_pSourceFileName, in_SourceLineNum);
}

// OFFSET: 0x00423B2E
// FUNCTION: fn_01094
int CUserSessionObjectPacketHandler::Process() {
  const int size = m_pRecvQueue->GetSize();
  if (size < 2) {
    return 0;
  }

  char* pPacket = m_pRecvQueue->Peek(2);
  const unsigned short packetID = *(unsigned short*)pPacket;
  const CUserServerPacketLengthMgr::lcPacketLength length = CUserServerPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
  unsigned short packetSize;
  if (length.m_Type == CUserServerPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
    packetSize = length.m_MinSize;
  } else if (length.m_Type == CUserServerPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
    if (size < 4) {
      return 0;
    }

    packetSize = *(unsigned short*)&pPacket[2];
    if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
      NNetworkLog::m_cpSelf->WriteFmt("Server\\UserServer\\CUserSessionObjectPacketHandler.cpp", 80, "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d) max(%d)", packetID, packetSize,
                                      length.m_MinSize, length.m_MaxSize);
      m_pSession->AddDisconnectReqCnt("Server\\UserServer\\CUserSessionObjectPacketHandler.cpp", 85);
      return -1;
    }
  } else {
    m_pSession->AddDisconnectReqCnt("Server\\UserServer\\CUserSessionObjectPacketHandler.cpp", 92);
    return -1;
  }

  if (packetSize > size) {
    return 0;
  }

  this->OnPacket(packetID, packetSize, pPacket);
  m_pRecvQueue->Remove(packetSize);
  return 1;
}

// OFFSET: 0x00423C0B
// FUNCTION: fn_01095
void CUserSessionObjectPacketHandler::Init(CUserSessionObject* in_pSession) {
  m_pSession = in_pSession;
  m_Process.Open(0, in_pSession->GetIPAddr().m_IPAddr);
  m_Process.SetSession(in_pSession);
}
