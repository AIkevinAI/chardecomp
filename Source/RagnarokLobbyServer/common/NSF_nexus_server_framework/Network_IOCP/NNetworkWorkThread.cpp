#include "NNetworkWorkThread.h"

#include "NStreamObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"

// OFFSET: 0x004533AC
// FUNCTION: fn_02363
NNetworkWorkThread::NNetworkWorkThread() : NThread("NetworkWorkThread") {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00453440
// FUNCTION: fn_02364
NNetworkWorkThread::~NNetworkWorkThread() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x004534DF
// FUNCTION: fn_02368
void NNetworkWorkThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(0x10000, 0, 0);
}

// OFFSET: 0x004534F1
// FUNCTION: fn_02369
void NNetworkWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x004534FD
// FUNCTION: fn_02370
unsigned int NNetworkWorkThread::ThreadFunction() {
  bool quit = false;
  do {
    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
      std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::get<0>(message) == true && std::get<1>(message) == 0x10000) {
        quit = true;
      }
    } else {
      DWORD transferBytes = 0;
      ULONG_PTR completionKey = 0;
      NStreamObject::NStreamOperation* operation = NULL;
      BOOL result = GetQueuedCompletionStatus(NNetworkMgr::GetObj()->GetIOCPHandle(), &transferBytes, &completionKey, (LPOVERLAPPED*)&operation, INFINITE);
      if (operation != NULL && operation->m_pStreamObject != NULL && operation->m_pStreamObject->m_CompletionKey == completionKey) {
        operation->m_pStreamObject->OnComplete(result == TRUE, transferBytes, operation);
      }
    }
  } while (!quit);
  return 0;
}
