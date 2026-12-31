#include "CClientMgr.h"

#include "CClientConnectThread.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

// GLOBAL: gl_00092
CClientMgr* CClientMgr::m_cpSelf = NULL;

// OFFSET: 0x00421112
// FUNCTION: fn_00967
void CClientMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042112B
// FUNCTION: fn_00968
CClient* CClientMgr::GetClient(const unsigned int in_ClientID) {
  for (CLIENTCONTAINER::iterator iter = m_ClientContainer.begin(); iter != m_ClientContainer.end(); ++iter) {
    CClient* pClient = iter->second;
    if (pClient->GetMyID() == in_ClientID) {
      return pClient;
    }
  }
  return NULL;
}

// OFFSET: 0x0042146B
// FUNCTION: fn_00974
void CClientMgr::OnConnect(const unsigned int in_ClientID, const SOCKET in_hSocket) {
  CClient* pClient = this->GetClient(in_ClientID);
  if (pClient == NULL) {
    closesocket(in_hSocket);
    return;
  }
  pClient->Slot18(in_hSocket);
}

// OFFSET: 0x004216B0
// FUNCTION: fn_00978
bool CClientMgr::Start() {
  if (!CClientConnectThread::m_cpSelf->Start()) {
    return false;
  }
  for (CLIENTCONTAINER::iterator iter = m_ClientContainer.begin(); iter != m_ClientContainer.end(); ++iter) {
    NMessageMgr::m_cpSelf->Post(this->GetMyID(), 0x690003, iter->second->GetMyID(), 0);
  }
  return true;
}

// OFFSET: 0x004216F5
// FUNCTION: fn_00979
void CClientMgr::Stop() {
  CClientConnectThread::m_cpSelf->Stop();
}
