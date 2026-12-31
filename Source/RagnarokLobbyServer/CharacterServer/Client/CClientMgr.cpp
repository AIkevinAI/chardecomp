#include "CClientMgr.h"

#include "CClientConnectThread.h"
#include "RagnarokLobbyServer/CharacterServer/CHsvrSchedulerIdentity.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountClient.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/CServerInfoList.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"

#include <new>

// GLOBAL: gl_00092
CClientMgr* CClientMgr::m_cpSelf = NULL;

namespace {
class lCRequestConnectTask : public NSchedulerTask<CClientMgr> {
public:
  /* 000C */ unsigned int m_ClientID;

  lCRequestConnectTask(const unsigned int in_ClientID, const unsigned long in_Delay);
  virtual bool operator()(CClientMgr* in_cpOwner);
};

// OFFSET: 0x00420D05
// FUNCTION: fn_00951
lCRequestConnectTask::lCRequestConnectTask(const unsigned int in_ClientID, const unsigned long in_Delay)
    : NSchedulerTask<CClientMgr>(InstanceCHsvrSchedulerIdentity()->Get(), timeGetTime() + in_Delay), m_ClientID(in_ClientID) {}

// OFFSET: 0x00420E92
// FUNCTION: fn_00958
bool lCRequestConnectTask::operator()(CClientMgr* in_cpOwner) {
  CClient* pClient = in_cpOwner->GetClient(m_ClientID);
  if (pClient != NULL) {
    NMessageMgr::m_cpSelf->Post(CClientConnectThread::m_cpSelf->GetMyID(), 0x6A0001, pClient->GetMyID(), pClient->m_IPAddr.m_IPAddr);
    NMessageMgr::m_cpSelf->Post(CClientConnectThread::m_cpSelf->GetMyID(), 0x6A0001, pClient->GetMyID(), pClient->m_Port);
    NMessageMgr::m_cpSelf->Post(CClientConnectThread::m_cpSelf->GetMyID(), 0x6A0002, pClient->GetMyID(), 0);
  }
  return true;
}
}

// OFFSET: 0x00420D58
// FUNCTION: fn_00952
template <>
NScheduler<CClientMgr>::~NScheduler() {
  m_Tasks.clear();
}

// OFFSET: 0x00420C7F
// FUNCTION: fn_00950
CClientMgr::CClientMgr() {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x00420E12
// FUNCTION: fn_00957
CClientMgr::~CClientMgr() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00420FA5
// FUNCTION: fn_00964
bool CClientMgr::Create() {
  if (!CClientConnectThread::CreateInstance()) {
    return false;
  }

  SSERVERINFO serverInfo = {0};
  InstanceCServerInfoList()->GetServerInfo(&serverInfo, InstanceCServerInfoList()->GetSID(g_dwServerIP, 2));
  InstanceCServerInfoList()->GetServerInfo(&serverInfo, serverInfo.DestinationOneSID);

  if (!CAccountClient::CreateInstance(NIPAddr(serverInfo.PrivateIPStr), serverInfo.PrivatePort)) {
    return false;
  }
  if (!this->Insert(CAccountClient::m_cpSelf)) {
    return false;
  }
  return true;
}

// OFFSET: 0x00421088
// FUNCTION: fn_00965
bool CClientMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CClientMgr();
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

// OFFSET: 0x004210F3
// FUNCTION: fn_00966
void CClientMgr::Destroy() {
  m_ClientContainer.clear();
  CAccountClient::DestroyInstance();
  CClientConnectThread::DestroyInstance();
}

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

// OFFSET: 0x00421172
// FUNCTION: fn_00970
bool CClientMgr::Insert(CClient* in_pClient) {
  if (m_ClientContainer.insert(CLIENTCONTAINER::value_type(in_pClient->GetName(), in_pClient)).second) {
    return true;
  }
  return false;
}

// OFFSET: 0x004211DE
// FUNCTION: fn_00971
void CClientMgr::ProcessMessage() {
  if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) != WAIT_OBJECT_0) {
    return;
  }

  std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
  if (std::get<0>(message) != true) {
    return;
  }

  switch (std::get<1>(message)) {
  case 0x690000:
    this->OnCreateSocketFail(std::get<2>(message));
    break;
  case 0x690001:
    this->OnConnectFail(std::get<2>(message));
    break;
  case 0x690002:
    this->OnConnect(std::get<2>(message), std::get<3>(message));
    break;
  case 0x690003:
    this->OnRequestConnect(std::get<2>(message));
    break;
  }
}

// OFFSET: 0x0042124F
// FUNCTION: fn_00972
void CClientMgr::OnConnectFail(const unsigned int in_ClientID) {
  CClient* pClient = this->GetClient(in_ClientID);
  if (pClient == NULL) {
    return;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("[%s] connect fail %s(%d)",
                                      std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\CClientMgr.cpp", 181, "[acc connection] [%s] connect fail %s(%d)",
                                        std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);

  NMessageMgr::m_cpSelf->Post(this->GetMyID(), 0x690003, pClient->GetMyID(), 0);
}

// OFFSET: 0x0042135D
// FUNCTION: fn_00973
void CClientMgr::OnCreateSocketFail(const unsigned int in_ClientID) {
  CClient* pClient = this->GetClient(in_ClientID);
  if (pClient == NULL) {
    return;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("[%s] connect fail(createsocket) %s(%d)",
                                      std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\CClientMgr.cpp", 169, "[acc connection] [%s] connect fail(createsocket) %s(%d)",
                                        std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);

  NMessageMgr::m_cpSelf->Post(this->GetMyID(), 0x690003, pClient->GetMyID(), 0);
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

// OFFSET: 0x00421490
// FUNCTION: fn_00975
void CClientMgr::OnRequestConnect(const unsigned int in_ClientID) {
  CClient* pClient = this->GetClient(in_ClientID);
  if (pClient == NULL) {
    return;
  }

  pClient->Reset();
  NOutputTextMgr::m_cpSelf->InsertFmt("[%s] scheduler connect %s(%d)",
                                      std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\CClientMgr.cpp", 204, "[acc connection] [%s] scheduler connect %s(%d)",
                                        std::string(pClient->m_Name).c_str(), std::string(NIPAddrc(pClient->m_IPAddr)).c_str(), pClient->m_Port);

  std::shared_ptr<NSchedulerTask<CClientMgr> > task(new (std::nothrow) lCRequestConnectTask(pClient->GetMyID(), 3000));
  m_Scheduler.Insert(task);
}

// OFFSET: 0x00421683
// FUNCTION: fn_00977
void CClientMgr::Process() {
  this->ProcessMessage();
  m_Scheduler.Process(this);
  for (CLIENTCONTAINER::iterator iter = m_ClientContainer.begin(); iter != m_ClientContainer.end(); ++iter) {
    iter->second->Process();
  }
}

// FOLDED: fn_02369
void CClientMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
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
