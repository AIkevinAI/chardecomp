#include "NMessageQueue.h"

#include "NSyncObject.h"

// OFFSET: 0x00437407
// FUNCTION: fn_01847
NMessageQueue::NMessageQueue() : m_hSemaphore(NULL), m_bOK(false) {
  InitializeCriticalSection(&m_CS);
  m_hSemaphore = CreateSemaphoreA(NULL, 0, 0x7FFFFFFF, "");
  if (m_hSemaphore != NULL) {
    m_bOK = true;
  }
}

// OFFSET: 0x00437464
// FUNCTION: fn_01848
NMessageQueue::~NMessageQueue() {
  if (m_hSemaphore != NULL) {
    CloseHandle(m_hSemaphore);
    m_hSemaphore = NULL;
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004374E5
// FUNCTION: fn_01851
std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> NMessageQueue::Get() {
  NSyncObject sync(m_CS);
  if (m_Queue.empty()) {
    return std::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(false, 0, 0, 0);
  }

  lcData data = m_Queue.front();
  m_Queue.pop_front();
  return std::tuple<bool, const unsigned int, const unsigned int, const unsigned int>(true, data.m_Message, data.m_wParam, data.m_lParam);
}

// OFFSET: 0x0043756A
// FUNCTION: fn_01852
void NMessageQueue::Clear() {
  m_Queue.clear();
}

// OFFSET: 0x00437572
// FUNCTION: fn_01853
void NMessageQueue::Put(const unsigned int in_Message, const unsigned int in_wParam, const unsigned int in_lParam) {
  NSyncObject sync(m_CS);
  m_Queue.push_back(lcData(in_Message, in_wParam, in_lParam));
  ReleaseSemaphore(m_hSemaphore, 1, NULL);
}
