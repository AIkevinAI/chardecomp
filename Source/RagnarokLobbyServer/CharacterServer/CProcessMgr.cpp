#include "CProcessMgr.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

#include <new>

// GLOBAL: gl_00067
CProcessMgr* CProcessMgr::m_cpSelf = NULL;

// OFFSET: 0x0040BB91
// FUNCTION: fn_00343
CProcessMgr::CProcessMgr() : NThread("ProcessMgr") {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x0040BC25
// FUNCTION: fn_00344
CProcessMgr::~CProcessMgr() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0040BD1B
// FUNCTION: fn_00352
bool CProcessMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CProcessMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0040BD85
// FUNCTION: fn_00353
void CProcessMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040BD9D
// FUNCTION: fn_00354
void CProcessMgr::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_THREAD_QUIT, 0, 0);
}

// FOLDED: fn_02369
void CProcessMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
