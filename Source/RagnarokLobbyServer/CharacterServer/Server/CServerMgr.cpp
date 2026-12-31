#include <winsock2.h>

#include "CServerMgr.h"

#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserServer.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneServer.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

#include <new>

// GLOBAL: gl_00113
CServerMgr* CServerMgr::m_cpSelf = NULL;

// OFFSET: 0x00421B9A
// FUNCTION: fn_00993
CServerMgr::CServerMgr() {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x00421CB4
// FUNCTION: fn_00996
bool CServerMgr::Create() {
  if (!CZoneServer::CreateInstance()) {
    return false;
  }
  if (!this->Insert(CZoneServer::m_cpSelf)) {
    return false;
  }
  if (!CUserServer::CreateInstance()) {
    return false;
  }
  if (!this->Insert(CUserServer::m_cpSelf)) {
    return false;
  }
  return true;
}

// OFFSET: 0x00421CF2
// FUNCTION: fn_00997
bool CServerMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CServerMgr();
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

// OFFSET: 0x00421D95
// FUNCTION: fn_01000
bool CServerMgr::Insert(CServer* in_pServer) {
  return m_ServerContainer.insert(SERVERCONTAINER::value_type(in_pServer->GetName(), in_pServer)).second;
}

// OFFSET: 0x00421DFE
// FUNCTION: fn_01001
void CServerMgr::Process() {
  for (SERVERCONTAINER::iterator iter = m_ServerContainer.begin(); iter != m_ServerContainer.end(); ++iter) {
    iter->second->Process();
  }
}

// OFFSET: 0x00421C19
// FUNCTION: fn_00994
CServerMgr::~CServerMgr() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00421D5D
// FUNCTION: fn_00998
void CServerMgr::Destroy() {
  m_ServerContainer.clear();
  CUserServer::DestroyInstance();
  CZoneServer::DestroyInstance();
}

// OFFSET: 0x00421D7C
// FUNCTION: fn_00999
void CServerMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// FOLDED: fn_02369
void CServerMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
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
