#include "NAsyncWorkThread.h"

#include "NAsyncWork.h"
#include "NAsyncWorkRequestQueue.h"
#include "NAsyncWorkResponseQueue.h"
#include "NMessageMgr.h"

// OFFSET: 0x00453ED2
// FUNCTION: fn_02400
NAsyncWorkThread::NAsyncWorkThread(NAsyncWorkRequestQueue* in_pRequestQueue, NAsyncWorkResponseQueue* in_pResponseQueue)
    : NThread("AsyncWorkThread"), m_pRequestQueue(in_pRequestQueue), m_pResponseQueue(in_pResponseQueue) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x00453F6F
// FUNCTION: fn_02401
NAsyncWorkThread::~NAsyncWorkThread() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0045400E
// FUNCTION: fn_02405
void NAsyncWorkThread::PostThreadQuitMessage() {
  m_MessageQueue.Put(0x50000, 0, 0);
}

// OFFSET: 0x00454020
// FUNCTION: fn_02406
void NAsyncWorkThread::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0045402C
// FUNCTION: fn_02407
bool NAsyncWorkThread::Start() {
  return this->Begin();
}

// OFFSET: 0x00454034
// FUNCTION: fn_02408
void NAsyncWorkThread::Stop() {
  this->End();
}

// OFFSET: 0x0045403C
// FUNCTION: fn_02409
unsigned int NAsyncWorkThread::ThreadFunction() {
  for (;;) {
    HANDLE handles[] = {m_MessageQueue.m_hSemaphore, m_pRequestQueue->m_hSemaphore};
    DWORD result = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
    if (result == WAIT_OBJECT_0) {
      auto message = m_MessageQueue.Get();
      if (std::get<0>(message) == true && std::get<1>(message) == 0x50000)
        return 0;
    } else if (result == WAIT_OBJECT_0 + 1) {
      NAsyncWorkPtr work = m_pRequestQueue->Get();
      if (work.m_pWork) {
        const __int64 time = work.m_pWork->m_Time;
        if (work.m_pWork->Process())
          m_pRequestQueue->PutFront(std::move(work));
        else
          m_pResponseQueue->Put(std::move(work));
        m_pRequestQueue->Complete(time);
      }
    }
  }
}
