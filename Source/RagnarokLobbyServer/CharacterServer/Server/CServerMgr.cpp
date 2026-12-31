#include "CServerMgr.h"

// GLOBAL: gl_00113
CServerMgr* CServerMgr::m_cpSelf = NULL;

// OFFSET: 0x00421DFE
// FUNCTION: fn_01001
void CServerMgr::Process() {
  for (SERVERCONTAINER::iterator iter = m_ServerContainer.begin(); iter != m_ServerContainer.end(); ++iter) {
    iter->second->Process();
  }
}

// OFFSET: 0x00421E1D
// FUNCTION: fn_01002
bool CServerMgr::Start() {
  for (SERVERCONTAINER::iterator iter = m_ServerContainer.begin(); iter != m_ServerContainer.end(); ++iter) {
    if (!iter->second->Start()) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00421E46
// FUNCTION: fn_01003
void CServerMgr::Stop() {
  for (SERVERCONTAINER::iterator iter = m_ServerContainer.begin(); iter != m_ServerContainer.end(); ++iter) {
    iter->second->Stop();
  }
}
