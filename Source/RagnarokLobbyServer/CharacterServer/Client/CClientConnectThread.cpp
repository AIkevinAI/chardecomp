#include "CClientConnectThread.h"

#include "CClientMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

#include <new>

// GLOBAL: gl_00091
CClientConnectThread* CClientConnectThread::m_cpSelf = NULL;

// OFFSET: 0x00420334
// FUNCTION: fn_00927
CClientConnectThread::CClientConnectThread() : NThread("ClientConnectThread") {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00420514
// FUNCTION: fn_00933
bool CClientConnectThread::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CClientConnectThread();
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

// OFFSET: 0x0042057E
// FUNCTION: fn_03475
void CClientConnectThread::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004203D4
// FUNCTION: fn_00928
CClientConnectThread::~CClientConnectThread() {
  this->End();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00420596
// FUNCTION: fn_00934
void CClientConnectThread::Connect(const unsigned int in_ClientID, const NIPAddr in_IPAddr, const int in_Port) {
  SOCKET hSocket = socket(AF_INET, SOCK_STREAM, 0);
  if (hSocket == INVALID_SOCKET) {
    NMessageMgr::m_cpSelf->Post(CClientMgr::m_cpSelf->GetMyID(), 0x690000, in_ClientID, 0);
    return;
  }

  SOCKADDR_IN addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = in_IPAddr.m_IPAddr;
  addr.sin_port = htons(in_Port);
  if (connect(hSocket, (SOCKADDR*)&addr, sizeof(addr)) == SOCKET_ERROR) {
    NMessageMgr::m_cpSelf->Post(CClientMgr::m_cpSelf->GetMyID(), 0x690001, in_ClientID, 0);
    return;
  }
  NMessageMgr::m_cpSelf->Post(CClientMgr::m_cpSelf->GetMyID(), 0x690002, in_ClientID, hSocket);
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

// OFFSET: 0x00420653
// FUNCTION: fn_03474
void CClientConnectThread::Stop() {
  this->End();
}

// OFFSET: 0x00420658
// FUNCTION: fn_00937
unsigned int CClientConnectThread::ThreadFunction() {
  bool quit = false;
  do {
    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, INFINITE) == WAIT_OBJECT_0) {
      std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::get<0>(message) == true) {
        const unsigned int wParam = std::get<2>(message);
        const unsigned int lParam = std::get<3>(message);
        switch (std::get<1>(message)) {
          case 0x6A0000:
            quit = true;
            break;
          case 0x6A0001: {
            std::vector<unsigned int>& data = m_ConnectParamMap[wParam];
            data.push_back(lParam);
            break;
          }
          case 0x6A0002: {
            const unsigned int id = wParam;
            std::vector<unsigned int>& data = m_ConnectParamMap[id];
            if (data.size() == 2) {
              NIPAddr addr(data[0]);
              this->Connect(id, addr, data[1]);
            }
            data.clear();
            break;
          }
        }
      }
    }
  } while (!quit);
  return 0;
}

// FOLDED: fn_02369
void CClientConnectThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}
