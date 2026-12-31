#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include "CAccountClient.h"

#include "CAccountClientPacketLengthMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"

#include <new>

// GLOBAL: gl_00039
CAccountClient* CAccountClient::m_cpSelf = NULL;

namespace {
  // GLOBAL: gl_00041
  NStreamOperationPacketLength g_PacketLength;
}

// OFFSET: 0x0041ECD8
// FUNCTION: fn_00856
CAccountClient::CAccountClient(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port)
    : CClient(in_Name, in_IPAddr, in_Port), m_pStreamObject(NULL), m_bConnected(false), m_LastSendTime(timeGetTime()) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Init()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041EE13
// FUNCTION: fn_00858
CAccountClient::lcProcessStep::lcProcessStep() : m_Step(STEP_NONE), m_Time(timeGetTime()) {}

// OFFSET: 0x0041EEC2
// FUNCTION: fn_00862
CAccountClient::~CAccountClient() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0041F40B
// FUNCTION: fn_00882
bool CAccountClient::Init() {
  if (!CAccountClientPacketLengthMgr::CreateInstance()) {
    return false;
  }

  m_pStreamObject = NStreamObjectMgr::m_cpSelf->Alloc(512000, 512000);
  m_PacketHandler.Init(this);
  if (m_pStreamObject == NULL) {
    return false;
  }

  this->Reset();
  return true;
}

// OFFSET: 0x0041F453
// FUNCTION: fn_00883
bool CAccountClient::CreateInstance(const NIPAddr in_IPAddr, const int in_Port) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAccountClient("AccountClient", in_IPAddr, in_Port);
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

// OFFSET: 0x0041F50B
// FUNCTION: fn_00884
void CAccountClient::Destroy() {
  if (m_pStreamObject != NULL) {
    NStreamObjectMgr::m_cpSelf->Free(m_pStreamObject);
    m_pStreamObject = NULL;
  }
  CAccountClientPacketLengthMgr::DestroyInstance();
}

// OFFSET: 0x0041F54A
// FUNCTION: fn_00886
int CClient::GetField30() {
  return this->m_DisconnectReqCnt;
}

// OFFSET: 0x0041F580
// FUNCTION: fn_00888
std::string CClient::GetIPAddr() {
  return NIPAddrc(m_IPAddr);
}

// OFFSET: 0x0041F5CF
// FUNCTION: fn_00889
void CAccountClient::Reset() {
  m_pStreamObject->Init(&m_PacketHandler, &g_PacketLength);
}

// OFFSET: 0x0041F954
// FUNCTION: fn_00894
void CAccountClient::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0041F960
// FUNCTION: fn_00895
bool CAccountClient::Send(const char* in_pBuf, const unsigned int in_Size) {
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    m_LastSendTime = timeGetTime();
    return m_pStreamObject->Send(in_pBuf, in_Size);
  }
  return false;
}
