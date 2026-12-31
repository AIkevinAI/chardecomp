#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include "CAccountClient.h"

#include "CAccountClientPacketLengthMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"

// GLOBAL: gl_00039
CAccountClient* CAccountClient::m_cpSelf = NULL;

namespace {
  // GLOBAL: gl_00041
  NStreamOperationPacketLength g_PacketLength;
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
