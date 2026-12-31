#include "CZoneServer.h"

#include "CZoneServerPacketLengthMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"

#include <new>
#include <vector>

namespace {
  class NServerStreamOperationPacketLength : public NStreamOperationPacketLength {
  public:
    virtual int GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength);
  };

  // GLOBAL: gl_00165
  NServerStreamOperationPacketLength InstanceNServerStreamOperationPacketLength;
}

// GLOBAL: gl_00167
CZoneServer* CZoneServer::m_cpSelf = NULL;

// OFFSET: 0x00423D8B
// FUNCTION: fn_01099
CZoneServer::CZoneServer(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize)
    : CServer(in_Name), m_pAcceptThread(NULL), m_pSessionObjectMgr(NULL), m_SessionCount(0) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create(in_IPAddr, in_Port, in_MinSize)) {
    m_bOK = true;
  }
}

// OFFSET: 0x00423E5A
// FUNCTION: fn_01100
CZoneServer::~CZoneServer() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00423EC3
// FUNCTION: fn_01101
int NServerStreamOperationPacketLength::GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength) {
  if (in_DataLength < 2) {
    return 0;
  }
  const unsigned short packetID = *(const unsigned short*)in_pBuf;
  const CZoneServerPacketLengthMgr::lcPacketLength length = CZoneServerPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
  unsigned short packetSize;
  if (length.m_Type == CZoneServerPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
    packetSize = (unsigned short)length.m_MinSize;
  } else if (length.m_Type == CZoneServerPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
    if (in_DataLength < 4) {
      return 0;
    }
    packetSize = *(const unsigned short*)(in_pBuf + 2);
    if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
      return -1;
    }
  } else {
    return -1;
  }
  return packetSize <= in_DataLength ? packetSize : 0;
}

// OFFSET: 0x00423F8A
// FUNCTION: fn_01104
void CZoneServer::SendAll(const char* in_pBuf, const unsigned int in_Size) {
  for (SESSIONCONTAINER::iterator iter = m_SessionContainer.begin(); iter != m_SessionContainer.end(); ++iter) {
    iter->second->Send(in_pBuf, in_Size);
  }
}

// OFFSET: 0x00423FC0
// FUNCTION: fn_01105
bool CZoneServer::Create(const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize) {
  if (!CZoneServerPacketLengthMgr::CreateInstance()) {
    return false;
  }

  m_pSessionObjectMgr = new (std::nothrow) CZoneSessionObjectMgr(in_MinSize);
  if (m_pSessionObjectMgr == NULL) {
    return false;
  }
  if (!m_pSessionObjectMgr->isOK()) {
    delete m_pSessionObjectMgr;
    m_pSessionObjectMgr = NULL;
    return false;
  }

  m_pAcceptThread = new (std::nothrow) CZoneServerAcceptThread(this->GetMyID(), in_IPAddr, in_Port);
  if (m_pAcceptThread == NULL) {
    return false;
  }
  if (!m_pAcceptThread->isOK()) {
    delete m_pAcceptThread;
    m_pAcceptThread = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004240A5
// FUNCTION: fn_01106
bool CZoneServer::CreateInstance() {
  const NIPAddr IPAddr(g_ServerInfo.PrivateIP);
  const int port = g_ServerInfo.PrivatePort;

  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CZoneServer("ZoneServer", IPAddr, port, 50);
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00424167
// FUNCTION: fn_01107
void CZoneServer::Destroy() {
  if (m_pAcceptThread != NULL) {
    delete m_pAcceptThread;
    m_pAcceptThread = NULL;
  }
  if (m_pSessionObjectMgr != NULL) {
    delete m_pSessionObjectMgr;
    m_pSessionObjectMgr = NULL;
  }
  CZoneServerPacketLengthMgr::DestroyInstance();
}

// OFFSET: 0x00424193
// FUNCTION: fn_03479
void CZoneServer::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004241AC
// FUNCTION: fn_01108
void CZoneServer::ProcessMessage() {
  if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
    std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
    if (std::get<0>(message) == true && std::get<1>(message) == 0x650000) {
      this->Accept(std::get<2>(message), std::get<3>(message));
    }
  }
}

// OFFSET: 0x004241EF
// FUNCTION: fn_01109
void CZoneServer::Accept(const SOCKET in_Socket, const unsigned long in_IP) {
  NStreamObject* stream = NStreamObjectMgr::m_cpSelf->Alloc(0x5000, 0x19000);
  if (stream == NULL) {
    closesocket(in_Socket);
    return;
  }
  CZoneSessionObject* session = m_pSessionObjectMgr->Alloc();
  if (session == NULL) {
    closesocket(in_Socket);
    NStreamObjectMgr::m_cpSelf->Free(stream);
    return;
  }

  stream->Init(&session->m_PacketHandler, &InstanceNServerStreamOperationPacketLength);
  session->Init(stream, in_IP);
  std::pair<SESSIONCONTAINER::iterator, bool> result = m_SessionContainer.insert(SESSIONCONTAINER::value_type(session->GetMyID(), session));
  if (!result.second) {
    closesocket(in_Socket);
    NStreamObjectMgr::m_cpSelf->Free(stream);
    m_pSessionObjectMgr->Free(session);
    return;
  }
  if (!stream->Open(in_Socket)) {
    m_SessionContainer.erase(result.first);
    closesocket(in_Socket);
    NStreamObjectMgr::m_cpSelf->Free(stream);
    m_pSessionObjectMgr->Free(session);
    return;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("[%s] accept session object %s", m_Name.c_str(), NIPAddrc(NIPAddr(in_IP)));
}

// OFFSET: 0x004243FC
// FUNCTION: fn_01111
bool CZoneServer::Start() {
  if (!m_pAcceptThread->Begin()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0042431B
// FUNCTION: fn_01110
void CZoneServer::Process() {
  this->ProcessMessage();
  m_SessionCount = m_SessionContainer.size();

  std::vector<CZoneSessionObject*> closedSessions;
  for (SESSIONCONTAINER::iterator iter = m_SessionContainer.begin(); iter != m_SessionContainer.end(); ++iter) {
    CZoneSessionObject* session = iter->second;
    if (!session->Process()) {
      closedSessions.push_back(session);
    }
  }

  for (std::vector<CZoneSessionObject*>::iterator closed = closedSessions.begin(); closed != closedSessions.end(); ++closed) {
    CZoneSessionObject* session = *closed;
    SESSIONCONTAINER::const_iterator iter = m_SessionContainer.find(session->GetMyID());
    if (iter != m_SessionContainer.end()) {
      m_SessionContainer.erase(iter);
      NStreamObjectMgr::m_cpSelf->Free(session->m_pStreamObject);
      m_pSessionObjectMgr->Free(session);
    }
  }
}

// FOLDED: fn_01021
void CZoneServer::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// FOLDED: fn_01022
void CZoneServer::Stop() {
  m_pAcceptThread->Stop();
}
