#include "CClientConnectThread.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

// OFFSET: 0x004203D4
// FUNCTION: fn_00928
CClientConnectThread::~CClientConnectThread() {
  this->End();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00420636
// FUNCTION: fn_00935
void CClientConnectThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(0x6A0000, 0, 0);
}

// OFFSET: 0x00420648
// FUNCTION: fn_00936
bool CClientConnectThread::Start() {
  if (!this->Begin()) {
    return false;
  }
  return true;
}

// FOLDED: fn_02369
void CClientConnectThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
