#include "CUserServer.h"

#include "CUserServerAcceptThread.h"
#include "CUserServerPacketLengthMgr.h"
#include "CUserSessionObjectMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"

#include <new>
#include <vector>

// GLOBAL: gl_00164
CUserServer* CUserServer::m_cpSelf = NULL;

namespace {
  class NServerStreamOperationPacketLength : public NStreamOperationPacketLength {
  public:
    virtual int GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength);
  };

  // GLOBAL: gl_00166
  NServerStreamOperationPacketLength g_UserServerPacketLength;
}

// OFFSET: 0x0042201E
// FUNCTION: fn_01008
CUserServer::CUserServer(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize)
    : CServer(in_Name), m_pAcceptThread(NULL), m_pSessionObjectMgr(NULL), m_UserCount(0) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create(in_IPAddr, in_Port, in_MinSize)) {
    m_bOK = true;
  }
}

// OFFSET: 0x004220ED
// FUNCTION: fn_01009
CUserServer::~CUserServer() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0042217A
// FUNCTION: fn_01011
int NServerStreamOperationPacketLength::GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength) {
  if (in_DataLength < 2) {
    return 0;
  }

  const unsigned short packetID = *reinterpret_cast<const unsigned short*>(in_pBuf);
  const CUserServerPacketLengthMgr::lcPacketLength length = CUserServerPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
  unsigned short packetSize;
  if (length.m_Type == CUserServerPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
    packetSize = length.m_MinSize;
  } else if (length.m_Type == CUserServerPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
    if (in_DataLength < 4) {
      return 0;
    }

    packetSize = *reinterpret_cast<const unsigned short*>(in_pBuf + 2);
    if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
      return -1;
    }
  } else {
    return -1;
  }
  return packetSize <= in_DataLength ? packetSize : 0;
}

// OFFSET: 0x00422241
// FUNCTION: fn_01014
bool CUserServer::Create(const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize) {
  if (!CUserServerPacketLengthMgr::CreateInstance()) {
    return false;
  }

  m_pSessionObjectMgr = new (std::nothrow) CUserSessionObjectMgr(in_MinSize);
  if (m_pSessionObjectMgr == NULL) {
    return false;
  }
  if (!m_pSessionObjectMgr->isOK()) {
    delete m_pSessionObjectMgr;
    m_pSessionObjectMgr = NULL;
    return false;
  }

  m_pAcceptThread = new (std::nothrow) CUserServerAcceptThread(this->GetMyID(), in_IPAddr, in_Port);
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

// OFFSET: 0x00422326
// FUNCTION: fn_01015
bool CUserServer::CreateInstance() {
  const NIPAddr IPAddr(g_ServerInfo.IP);
  const int port = g_ServerInfo.Port;

  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CUserServer("UserServer", IPAddr, port, 100);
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

// OFFSET: 0x004223E8
// FUNCTION: fn_01016
void CUserServer::Destroy() {
  if (m_pAcceptThread != NULL) {
    delete m_pAcceptThread;
    m_pAcceptThread = NULL;
  }
  if (m_pSessionObjectMgr != NULL) {
    delete m_pSessionObjectMgr;
    m_pSessionObjectMgr = NULL;
  }
  CUserServerPacketLengthMgr::DestroyInstance();
}

// OFFSET: 0x00422414
// FUNCTION: fn_01017
void CUserServer::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042242D
// FUNCTION: fn_01018
void CUserServer::ProcessMessage() {
  for (int count = 1; count <= 10; ++count) {
    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) != WAIT_OBJECT_0) {
      break;
    }

    std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
    if (std::get<0>(message) == true && std::get<1>(message) == CUserServerAcceptThread::MSG_ACCEPT) {
      this->Accept(std::get<2>(message), std::get<3>(message));
    }
  }
}

// OFFSET: 0x0042247B
// FUNCTION: fn_01019
void CUserServer::Accept(const SOCKET in_Socket, const unsigned long in_IP) {
  NStreamObject* stream = NStreamObjectMgr::m_cpSelf->Alloc(0x5000, 0x19000);
  if (stream == NULL) {
    closesocket(in_Socket);
    return;
  }
  CUserSessionObject* session = m_pSessionObjectMgr->Alloc();
  if (session == NULL) {
    closesocket(in_Socket);
    NStreamObjectMgr::m_cpSelf->Free(stream);
    return;
  }

  stream->Init(&session->m_PacketHandler, &g_UserServerPacketLength);
  session->Open(stream, in_IP);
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

  session->SetDisconnectTime(timeGetTime() + 10000, 1);
}

// OFFSET: 0x0042257D
// FUNCTION: fn_01020
void CUserServer::Process() {
  this->ProcessMessage();
  m_UserCount = m_SessionContainer.size();

  std::vector<CUserSessionObject*> closedSessions;
  for (SESSIONCONTAINER::iterator iter = m_SessionContainer.begin(); iter != m_SessionContainer.end(); ++iter) {
    CUserSessionObject* session = iter->second;
    if (!session->Process()) {
      closedSessions.push_back(session);
    }
  }

  for (std::vector<CUserSessionObject*>::iterator closed = closedSessions.begin(); closed != closedSessions.end(); ++closed) {
    CUserSessionObject* session = *closed;
    SESSIONCONTAINER::const_iterator iter = m_SessionContainer.find(session->GetMyID());
    if (iter != m_SessionContainer.end()) {
      m_SessionContainer.erase(iter);
      NStreamObjectMgr::m_cpSelf->Free(session->m_pStreamObject);
      m_pSessionObjectMgr->Free(session);
    }
  }
}

// OFFSET: 0x0042265E
// FUNCTION: fn_01021
void CUserServer::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// FOLDED: fn_01111
bool CUserServer::Start() {
  if (!m_pAcceptThread->Start()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0042266A
// FUNCTION: fn_01022
void CUserServer::Stop() {
  m_pAcceptThread->End();
}
