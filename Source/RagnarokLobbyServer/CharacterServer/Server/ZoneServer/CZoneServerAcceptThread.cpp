#include "CZoneServerAcceptThread.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

// OFFSET: 0x004245CC
// FUNCTION: fn_01116
CZoneServerAcceptThread::~CZoneServerAcceptThread() {
  this->Stop();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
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
