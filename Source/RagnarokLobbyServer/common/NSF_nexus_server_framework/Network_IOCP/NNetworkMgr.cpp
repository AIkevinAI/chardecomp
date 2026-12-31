#include "NNetworkMgr.h"

#include "NNetworkWorkThread.h"
#include "RagnarokLobbyServer/common/NFileLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

#include <new>

class NStreamObjectMgr {
public:
  static bool CreateInstance();
  static void DestroyInstance();
};

class NNetworkLog : public NFileLog {
public:
  static NNetworkLog* m_cpSelf;
};

// GLOBAL: gl_00031
NNetworkMgr* NNetworkMgr::m_cpSelf = NULL;

// OFFSET: 0x004357A5
// FUNCTION: fn_01783
NNetworkMgr::NNetworkMgr() : m_hIOCP(NULL), m_WorkThreadNum(32) {
  m_bOK = false;
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x004357F0
// FUNCTION: fn_01784
NNetworkMgr::~NNetworkMgr() {
  this->Destroy();
}

// OFFSET: 0x00435841
// FUNCTION: fn_01786
bool NNetworkMgr::Create() {
  WSADATA wsaData = {0};
  if (WSAStartup(MAKEWORD(2, 2), &wsaData) == SOCKET_ERROR) {
    NNetworkLog::m_cpSelf->WriteFmt("NSF(nexus server framework)\\Network(IOCP)\\NNetworkMgr.cpp", 51, "%s error", "NNetworkMgr::Create");
    return false;
  }

  if (!NStreamObjectMgr::CreateInstance()) {
    return false;
  }

  m_hIOCP = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 0);
  if (m_hIOCP == NULL) {
    return false;
  }

  for (int i = 1; i <= m_WorkThreadNum; ++i) {
    NNetworkWorkThread* pThread = new (std::nothrow) NNetworkWorkThread();
    if (pThread == NULL) {
      return false;
    }
    if (!pThread->m_bOK) {
      delete pThread;
      return false;
    }
    m_WorkThreadContainer.push_back(pThread);
  }

  return true;
}

// OFFSET: 0x00435933
// FUNCTION: fn_01787
bool NNetworkMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) NNetworkMgr();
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

// OFFSET: 0x0043599D
// FUNCTION: fn_01788
void NNetworkMgr::Destroy() {
  if (m_hIOCP != NULL) {
    CloseHandle(m_hIOCP);
    m_hIOCP = NULL;
  }

  for (WORKTHREAD_CONTAINER::iterator iter = m_WorkThreadContainer.begin(); iter != m_WorkThreadContainer.end(); ++iter) {
    (*iter)->Stop();
  }

  for (WORKTHREAD_CONTAINER::iterator iter = m_WorkThreadContainer.begin(); iter != m_WorkThreadContainer.end(); ++iter) {
    delete *iter;
  }

  NStreamObjectMgr::DestroyInstance();
  WSACleanup();
}

// OFFSET: 0x004359EE
// FUNCTION: fn_01789
void NNetworkMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00435A06
// FUNCTION: fn_01790
bool NNetworkMgr::Start() {
  for (WORKTHREAD_CONTAINER::iterator iter = m_WorkThreadContainer.begin(); iter != m_WorkThreadContainer.end(); ++iter) {
    if (!(*iter)->Start()) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00435A2B
// FUNCTION: fn_01791
void NNetworkMgr::Stop() {
  for (WORKTHREAD_CONTAINER::iterator iter = m_WorkThreadContainer.begin(); iter != m_WorkThreadContainer.end(); ++iter) {
    NMessageMgr::m_cpSelf->Post((*iter)->GetMyID(), 0x10000, 0, 0);
  }
  for (WORKTHREAD_CONTAINER::iterator iter = m_WorkThreadContainer.begin(); iter != m_WorkThreadContainer.end(); ++iter) {
    PostQueuedCompletionStatus(m_hIOCP, 0, 0, NULL);
  }
}
