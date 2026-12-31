#include "NAsyncWorkRequestQueue.h"

#include "NAsyncWork.h"
#include "NSyncObject.h"

#include <algorithm>
#include <utility>

// OFFSET: 0x00453788
// FUNCTION: fn_02380
NAsyncWorkRequestQueue::NAsyncWorkRequestQueue() : m_WaitCnt(0), m_hSemaphore(NULL), m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore != NULL) {
    m_bOK = true;
  }
}

// OFFSET: 0x0045384C
// FUNCTION: fn_02383
NAsyncWorkRequestQueue::~NAsyncWorkRequestQueue() {
  if (m_hSemaphore != NULL) {
    CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004538C4
// FUNCTION: fn_02385
void NAsyncWorkRequestQueue::Complete(const __int64 in_Time) {
  NSyncObject sync(m_CS);
  std::list<__int64>::iterator iter = std::find(m_ProcessingList.begin(), m_ProcessingList.end(), in_Time);
  if (iter != m_ProcessingList.end()) {
    m_ProcessingList.erase(iter);
  }
  if (m_WaitCnt != 0) {
    --m_WaitCnt;
    ReleaseSemaphore(m_hSemaphore, 1, NULL);
  }
}

// OFFSET: 0x00453936
// FUNCTION: fn_02386
NAsyncWorkPtr NAsyncWorkRequestQueue::Get() {
  NSyncObject sync(m_CS);
  if (m_Queue.empty()) {
    return NAsyncWorkPtr(NULL, "");
  }

  int TryCnt = 1;
  for (std::list<NAsyncWorkPtr>::iterator iter = m_Queue.begin(); iter != m_Queue.end(); ++iter, ++TryCnt) {
    if (TryCnt > 40) {
      break;
    }

    if (std::find(m_ProcessingList.begin(), m_ProcessingList.end(), iter->m_pWork->GetTime()) == m_ProcessingList.end()) {
      m_ProcessingList.push_back(iter->m_pWork->GetTime());
      NAsyncWorkPtr Work(std::move(*iter));
      m_Queue.erase(iter);
      return Work;
    }
  }

  ++m_WaitCnt;
  return NAsyncWorkPtr(NULL, "");
}

// OFFSET: 0x00453A8A
// FUNCTION: fn_02387
void NAsyncWorkRequestQueue::Put(NAsyncWorkPtr&& in_Work) {
  NSyncObject sync(m_CS);
  m_Queue.push_back(std::move(in_Work));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}

// OFFSET: 0x00453AD6
// FUNCTION: fn_02388
void NAsyncWorkRequestQueue::PutFront(NAsyncWorkPtr&& in_Work) {
  NSyncObject sync(m_CS);
  m_Queue.push_front(std::move(in_Work));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
