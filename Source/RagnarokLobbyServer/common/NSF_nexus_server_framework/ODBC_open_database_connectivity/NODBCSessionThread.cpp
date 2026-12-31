#include "NODBCSessionThread.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"


// OFFSET: 0x0045322E
// FUNCTION: fn_02354
NODBCSessionThread::~NODBCSessionThread() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x004532CD
// FUNCTION: fn_02358
void NODBCSessionThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_THREAD_QUIT, 0, 0);
}

// OFFSET: 0x004532DF
// FUNCTION: fn_02359
void NODBCSessionThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x004532EB
// FUNCTION: fn_02360
bool NODBCSessionThread::Start() {
  return NThread::Begin();
}

// OFFSET: 0x004532F3
// FUNCTION: fn_02361
void NODBCSessionThread::Stop() {
  NThread::End();
}
