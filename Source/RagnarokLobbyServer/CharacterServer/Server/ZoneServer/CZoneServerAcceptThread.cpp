#include "CZoneServerAcceptThread.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"

// OFFSET: 0x004244FB
// FUNCTION: fn_01115
CZoneServerAcceptThread::CZoneServerAcceptThread(const unsigned int in_ServerID, const NIPAddr in_IPAddr, const int in_Port)
    : NThread("ZoneServerAcceptThread"), m_ServerID(in_ServerID), m_MessageQueue(), m_IPAddr(in_IPAddr), m_Port(in_Port), m_Socket(INVALID_SOCKET) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x004245CC
// FUNCTION: fn_01116
CZoneServerAcceptThread::~CZoneServerAcceptThread() {
  this->Stop();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0042467C
// FUNCTION: fn_01120
bool CZoneServerAcceptThread::Create() {
  m_Socket = WSASocketA(AF_INET, SOCK_STREAM, 0, NULL, 0, WSA_FLAG_OVERLAPPED);
  if (m_Socket == INVALID_SOCKET) {
    return false;
  }

  sockaddr_in address = {0};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = m_IPAddr.m_IPAddr;
  address.sin_port = htons(m_Port);
  if (bind(m_Socket, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) {
    return false;
  }

  if (listen(m_Socket, 100) == SOCKET_ERROR) {
    return false;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("[ZSVR] listen %s:%d", NIPAddrc(m_IPAddr), m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Server\\ZoneServer\\CZoneServerAcceptThread.cpp", 50, "[ZSVR] listen %s:%d", NIPAddrc(m_IPAddr), m_Port);
  return true;
}

// OFFSET: 0x00424783
// FUNCTION: fn_01121
void CZoneServerAcceptThread::PostThreadQuitMessage() {
  if (m_Socket != INVALID_SOCKET) {
    closesocket(m_Socket);
    m_Socket = INVALID_SOCKET;
  }
  m_MessageQueue.Put(0x660000, 0, 0);
}

// FOLDED: fn_01035
void CZoneServerAcceptThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// FOLDED: fn_00936
bool CZoneServerAcceptThread::Start() {
  if (!this->Begin()) {
    return false;
  }
  return true;
}

// FOLDED: fn_01036
void CZoneServerAcceptThread::Stop() {
  if (m_Socket != INVALID_SOCKET) {
    closesocket(m_Socket);
    m_Socket = INVALID_SOCKET;
  }
  this->End();
}

// OFFSET: 0x004247B2
// FUNCTION: fn_01122
unsigned int CZoneServerAcceptThread::ThreadFunction() {
  bool quit = false;
  do {
    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
      std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::get<0>(message) == true && std::get<1>(message) == 0x660000) {
        quit = true;
      }
    } else {
      sockaddr_in address = {0};
      int length = sizeof(address);
      SOCKET socket = WSAAccept(m_Socket, (sockaddr*)&address, &length, NULL, 0);
      if (socket != INVALID_SOCKET) {
        NMessageMgr::m_cpSelf->Post(m_ServerID, 0x650000, socket, address.sin_addr.s_addr);
      }
    }
  } while (!quit);
  return 0;
}
