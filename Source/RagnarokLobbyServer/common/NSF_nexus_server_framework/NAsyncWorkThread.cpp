#include "NAsyncWorkThread.h"

#include "NMessageMgr.h"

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
