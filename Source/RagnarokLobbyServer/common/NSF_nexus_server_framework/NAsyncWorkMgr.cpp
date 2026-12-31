#include "NAsyncWorkMgr.h"

#include "NAsyncWork.h"
#include "NAsyncWorkPtr.h"
#include "NAsyncWorkThread.h"

#include <windows.h>

#include <list>
#include <new>
#include <utility>

class NAsyncWorkRequestQueue {
public:
  /* 0004 */ std::list<NAsyncWorkPtr> m_List;
  /* 000C */ std::list<__int64> m_WorkingKeyList;
  /* 0014 */ int m_WaitCnt;
  /* 0018 */ HANDLE m_hSemaphore;
  /* 001C */ CRITICAL_SECTION m_CS;
  /* 0034 */ bool m_bOK;

  virtual ~NAsyncWorkRequestQueue();

  NAsyncWorkRequestQueue();
  void Put(NAsyncWorkPtr&& in_WorkPtr);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};

class NAsyncWorkResponseQueue {
public:
  /* 0004 */ std::list<NAsyncWorkPtr> m_List;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ bool m_bOK;

  virtual ~NAsyncWorkResponseQueue();

  NAsyncWorkResponseQueue();
  std::pair<bool, NAsyncWorkPtr> Get();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};

// OFFSET: 0x0043780F
// FUNCTION: fn_01858
NAsyncWorkMgr::NAsyncWorkMgr(const unsigned int in_ThreadCnt)
    : m_pRequestQueue(NULL), m_pResponseQueue(NULL), m_ThreadCnt(in_ThreadCnt) {
  m_bOK = false;
  if (this->Create(in_ThreadCnt)) {
    m_bOK = true;
  }
}

// OFFSET: 0x00437882
// FUNCTION: fn_01860
NAsyncWorkMgr::~NAsyncWorkMgr() {
  this->Destroy();
}

// OFFSET: 0x004378D3
// FUNCTION: fn_01862
bool NAsyncWorkMgr::Create(const unsigned int in_ThreadCnt) {
  m_pRequestQueue = new (std::nothrow) NAsyncWorkRequestQueue();
  if (m_pRequestQueue == NULL) {
    return false;
  }
  if (!m_pRequestQueue->isOK()) {
    delete m_pRequestQueue;
    m_pRequestQueue = NULL;
    return false;
  }

  m_pResponseQueue = new (std::nothrow) NAsyncWorkResponseQueue();
  if (m_pResponseQueue == NULL) {
    return false;
  }
  if (!m_pResponseQueue->isOK()) {
    delete m_pResponseQueue;
    m_pResponseQueue = NULL;
    return false;
  }

  for (unsigned int cnt = 1; cnt <= in_ThreadCnt; ++cnt) {
    NAsyncWorkThread* pThread = new (std::nothrow) NAsyncWorkThread(m_pRequestQueue, m_pResponseQueue);
    if (pThread == NULL) {
      return false;
    }
    if (!pThread->m_bOK) {
      delete pThread;
      return false;
    }
    m_ThreadList.push_back(pThread);
  }

  return true;
}

// OFFSET: 0x004379DE
// FUNCTION: fn_01863
void NAsyncWorkMgr::Destroy() {
  for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter) {
    (*iter)->Stop();
  }

  for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter) {
    delete *iter;
  }

  if (m_pRequestQueue != NULL) {
    delete m_pRequestQueue;
    m_pRequestQueue = NULL;
  }

  if (m_pResponseQueue != NULL) {
    delete m_pResponseQueue;
    m_pResponseQueue = NULL;
  }
}

// OFFSET: 0x00437A34
// FUNCTION: fn_01864
void NAsyncWorkMgr::Process(const unsigned int in_MaxCnt) {
  for (unsigned int cnt = 1; cnt <= in_MaxCnt; ++cnt) {
    std::pair<bool, NAsyncWorkPtr> ret = m_pResponseQueue->Get();
    if (!ret.first) {
      return;
    }
    NAsyncWork* pWork = ret.second.m_pWork;
    if (pWork == NULL) {
      return;
    }
    pWork->Complete();
  }
}

// OFFSET: 0x00437AB1
// FUNCTION: fn_01865
void NAsyncWorkMgr::Request(NAsyncWorkPtr&& in_Work) {
  m_pRequestQueue->Put(std::move(in_Work));
}

// OFFSET: 0x00437ABD
// FUNCTION: fn_01866
bool NAsyncWorkMgr::Start() {
  for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter) {
    if (!(*iter)->Start()) {
      return false;
    }
  }
  return true;
}

// OFFSET: 0x00437AE2
// FUNCTION: fn_01867
void NAsyncWorkMgr::Stop() {
  for (std::vector<NAsyncWorkThread*>::iterator iter = m_ThreadList.begin(); iter != m_ThreadList.end(); ++iter) {
    (*iter)->Stop();
  }
}
