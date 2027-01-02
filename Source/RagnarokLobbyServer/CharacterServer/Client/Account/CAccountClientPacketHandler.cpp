#include "CAccountClientPacketHandler.h"

#include "CAccountClient.h"
#include "CAccountClientPacketLengthMgr.h"
#include "RagnarokLobbyServer/CharacterServer/CEnterTraceLog.h"
#include "RagnarokLobbyServer/CharacterServer/CLoginRequestMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserSessionObject.h"
#include "RagnarokLobbyServer/CharacterServer/UserProcess.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NLinearPacketQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

#include <windows.h>

extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();

#pragma pack(push, 1)
struct PACKET_AH_LOGON_REFUSE {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned long AID;
};
#pragma pack(pop)

// OFFSET: 0x0041F9F1
// FUNCTION: fn_00899
CAccountClientPacketHandler::CAccountClientPacketHandler() : m_pClient(NULL), m_LastRecvTime(timeGetTime()) {}

// OFFSET: 0x0041FA36
// FUNCTION: fn_00900
CAccountClientPacketHandler::~CAccountClientPacketHandler() {}

// OFFSET: 0x0041FA89
// FUNCTION: fn_00902
void CAccountClientPacketHandler::OnConnect() {
  static_cast<CProcess&>(m_Process).OnConnect();
  m_LastRecvTime = timeGetTime();
}

// OFFSET: 0x0041FA9F
// FUNCTION: fn_00903
void CAccountClientPacketHandler::OnClose(const char* in_pSourceFileName, int in_SourceLineNum) {
  m_Process.OnClose(in_pSourceFileName, in_SourceLineNum);
}

// OFFSET: 0x0041FAAB
// FUNCTION: fn_00904
void CAccountClientPacketHandler::OnPacket(const unsigned short in_PacketID, const int in_PacketSize, char* in_pPacket) {
  switch (in_PacketID) {
  case 0x2AD9:
    break;
  case 0x2ADD:
    break;
  case 0x2ADE:
    break;
  case 0x2AE2:
    break;
  case 0x2F08:
    this->OnLogonRefuse(in_pPacket);
    break;
  case 0x2F1F:
    break;
  case 0x2F35:
    break;
  default:
    if (!m_Process.ProcessPacket(0, in_pPacket, in_PacketID, in_PacketSize)) {
      m_pClient->AddDisconnectReqCnt("Client\\Account\\CAccountClientPacketHandler.cpp", 755);
    }
    break;
  }
}

// OFFSET: 0x0041FB11
// FUNCTION: fn_00905
unsigned int CAccountClientPacketHandler::GetOwnerID() {
  if (m_pClient != NULL) {
    return m_pClient->GetMyID();
  }
  return 0;
}

// OFFSET: 0x0041FB1F
// FUNCTION: fn_00906
void CAccountClientPacketHandler::OnLogonRefuse(const char* in_pPacket) {
  const PACKET_AH_LOGON_REFUSE* pPacket = (const PACKET_AH_LOGON_REFUSE*)in_pPacket;
  CEnterTraceLog::GetObj()->WriteFmt("Client\\Account\\CAccountClientPacketHandler.cpp", 543, NIPAddr(0), "[%d] recv AH_LOGON_REFUSE", pPacket->AID);

  CLoginRequestMgr::lcRequest request;
  if (!CLoginRequestMgr::m_cpSelf->Pop(pPacket->AID, &request)) {
    CEnterTraceLog::GetObj()->WriteFmt("Client\\Account\\CAccountClientPacketHandler.cpp", 549, NIPAddr(0), "[%d] fail not request LOGIN at ASVR", pPacket->AID);
    return;
  }

  if (request.m_pProcess != NULL) {
    CUserSessionObject* pSession = request.m_pProcess->m_pSession;
    if (pSession != NULL) {
      pSession->RefuseEnter(pPacket->AID, 0);
    }
  }
}

// OFFSET: 0x0041FBD3
// FUNCTION: fn_00907
void CAccountClientPacketHandler::OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum) {}

// OFFSET: 0x0041FBD6
// FUNCTION: fn_00908
int CAccountClientPacketHandler::Process() {
  for (int i = 1; i <= 500; ++i) {
    const int size = m_pRecvQueue->GetSize();
    if (size < 2) {
      return 0;
    }

    char* pPacket = m_pRecvQueue->Peek(2);
    const unsigned short packetID = *(unsigned short*)pPacket;
    const CAccountClientPacketLengthMgr::lcPacketLength length = CAccountClientPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
    unsigned short packetSize;
    if (length.m_Type == CAccountClientPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
      packetSize = length.m_MinSize;
    } else if (length.m_Type == CAccountClientPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
      if (size < 4) {
        return 0;
      }

      packetSize = *(unsigned short*)&pPacket[2];
      if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
        NNetworkLog::m_cpSelf->WriteFmt("Client\\Account\\CAccountClientPacketHandler.cpp", 93, "variable packet size minimum guarantee. header(%d) packetSize(%d) min(%d) max(%d)", packetID, packetSize,
                                        length.m_MinSize, length.m_MaxSize);
        m_pClient->AddDisconnectReqCnt("Client\\Account\\CAccountClientPacketHandler.cpp", 99);
        return -1;
      }
    } else {
      m_pClient->AddDisconnectReqCnt("Client\\Account\\CAccountClientPacketHandler.cpp", 106);
      return -1;
    }

    if (packetSize > size) {
      return 0;
    }

    this->OnPacket(packetID, packetSize, pPacket);
    m_pRecvQueue->Remove(packetSize);
    m_LastRecvTime = timeGetTime();
  }
  return 1;
}

// OFFSET: 0x0041FCDB
// FUNCTION: fn_00909
void CAccountClientPacketHandler::Slot0C(int) {}

// OFFSET: 0x0041FCDE
// FUNCTION: fn_00910
int CAccountClientPacketHandler::Slot08(int, int) {
  return 0;
}

// OFFSET: 0x0041FCE3
// FUNCTION: fn_00911
void CAccountClientPacketHandler::Init(CAccountClient* in_pClient) {
  m_pClient = in_pClient;
  m_Process.Open(0, in_pClient->m_IPAddr.m_IPAddr);
  m_Process.SetClient(in_pClient);
}
