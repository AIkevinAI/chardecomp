#include "CUserServer.h"

#include "CUserServerAcceptThread.h"
#include "CUserServerPacketLengthMgr.h"
#include "CUserSessionObjectMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include <new>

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
  if (!m_pSessionObjectMgr->m_bOK) {
    delete m_pSessionObjectMgr;
    m_pSessionObjectMgr = NULL;
    return false;
  }

  m_pAcceptThread = new (std::nothrow) CUserServerAcceptThread(this->GetMyID(), in_IPAddr, in_Port);
  if (m_pAcceptThread == NULL) {
    return false;
  }
  if (!m_pAcceptThread->m_bOK) {
    delete m_pAcceptThread;
    m_pAcceptThread = NULL;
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

// OFFSET: 0x0042265E
// FUNCTION: fn_01021
void CUserServer::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0042266A
// FUNCTION: fn_01022
void CUserServer::Stop() {
  m_pAcceptThread->End();
}
