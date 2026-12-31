#include "NAsyncWorkResponseQueue.h"

#include "NSyncObject.h"

// OFFSET: 0x00453CC9
// FUNCTION: fn_02395
NAsyncWorkResponseQueue::NAsyncWorkResponseQueue() : m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00453D0A
// FUNCTION: fn_02396
NAsyncWorkResponseQueue::~NAsyncWorkResponseQueue() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00453D60
// FUNCTION: fn_02398
std::pair<const bool, NAsyncWorkPtr> NAsyncWorkResponseQueue::Get() {
  NSyncObject sync(m_CS);
  if (m_Queue.empty()) {
    return std::make_pair(false, NAsyncWorkPtr(NULL, ""));
  }

  NAsyncWorkPtr work(std::move(m_Queue.front()));
  m_Queue.pop_front();
  return std::make_pair(true, std::move(work));
}

// OFFSET: 0x00453E93
// FUNCTION: fn_02399
void NAsyncWorkResponseQueue::Put(NAsyncWorkPtr&& in_Work) {
  NSyncObject sync(m_CS);
  m_Queue.push_back(std::move(in_Work));
}
