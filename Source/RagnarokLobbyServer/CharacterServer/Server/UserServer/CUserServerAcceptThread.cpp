#include "CUserServerAcceptThread.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"

// OFFSET: 0x004227FB
// FUNCTION: fn_01028
CUserServerAcceptThread::CUserServerAcceptThread(const unsigned int in_ParentObj, const NIPAddr in_IPAddr, const int in_Port)
    : NThread("UserServerAcceptThread"), m_ParentObj(in_ParentObj), m_MessageQueue(), m_IPAddr(in_IPAddr), m_Port(in_Port), m_ListenSocket(INVALID_SOCKET) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x004228CC
// FUNCTION: fn_01029
CUserServerAcceptThread::~CUserServerAcceptThread() {
  this->End();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0042297C
// FUNCTION: fn_01033
bool CUserServerAcceptThread::Create() {
  m_ListenSocket = WSASocketA(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
  if (m_ListenSocket == INVALID_SOCKET) {
    return false;
  }

  sockaddr_in addr = {0};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = m_IPAddr.m_IPAddr;
  addr.sin_port = htons(m_Port);
  if (bind(m_ListenSocket, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
    return false;
  }

  if (listen(m_ListenSocket, 100) == SOCKET_ERROR) {
    return false;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("[USER] listen %s:%d", NIPAddrc(m_IPAddr), m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Server\\UserServer\\CUserServerAcceptThread.cpp", 56, "[USER] listen %s:%d", NIPAddrc(m_IPAddr), m_Port);
  return true;
}

// OFFSET: 0x00422A83
// FUNCTION: fn_01034
void CUserServerAcceptThread::PostThreadQuitMessage() {
  if (m_ListenSocket != INVALID_SOCKET) {
    closesocket(m_ListenSocket);
    m_ListenSocket = INVALID_SOCKET;
  }
  m_MessageQueue.Put(MSG_THREAD_QUIT, 0, 0);
}

// OFFSET: 0x00422AB2
// FUNCTION: fn_01035
void CUserServerAcceptThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00422ABE
// FUNCTION: fn_01036
void CUserServerAcceptThread::End() {
  if (m_ListenSocket != INVALID_SOCKET) {
    closesocket(m_ListenSocket);
    m_ListenSocket = INVALID_SOCKET;
  }
  NThread::End();
}

// FOLDED: fn_00936
bool CUserServerAcceptThread::Start() {
  if (!this->Begin()) {
    return false;
  }
  return true;
}

// OFFSET: 0x00422AE2
// FUNCTION: fn_01037
unsigned int CUserServerAcceptThread::ThreadFunction() {
  bool bQuit = false;
  while (!bQuit) {
    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
      std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> ret = m_MessageQueue.Get();
      if (std::get<0>(ret) == true) {
        switch (std::get<1>(ret)) {
        case MSG_THREAD_QUIT:
          bQuit = true;
          break;
        }
      }
    } else {
      sockaddr_in addr = {0};
      int addrLen = sizeof(addr);
      SOCKET s = WSAAccept(m_ListenSocket, (sockaddr*)&addr, &addrLen, NULL, 0);
      if (s != INVALID_SOCKET) {
        NMessageMgr::m_cpSelf->Post(m_ParentObj, MSG_ACCEPT, s, addr.sin_addr.s_addr);
      }
    }
  }
  return 0;
}
