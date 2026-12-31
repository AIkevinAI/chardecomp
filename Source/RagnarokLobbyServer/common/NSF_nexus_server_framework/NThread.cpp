#include "NThread.h"

#include <process.h>

struct THREADNAME_INFO {
  /* 0000 */ DWORD dwType;
  /* 0004 */ LPCSTR szName;
  /* 0008 */ DWORD dwThreadID;
  /* 000C */ DWORD dwFlags;
};

// OFFSET: 0x0043721C
// FUNCTION: fn_01838
NThread::NThread(const std::string in_Name) : m_State(STATE_NONE), m_Name(in_Name) {
  m_hThread = NULL;
  m_ThreadID = 0;
  m_bOK = true;
}

// OFFSET: 0x0043726B
// FUNCTION: fn_01839
NThread::~NThread() {
  this->End();
}

// OFFSET: 0x0043737E
// FUNCTION: fn_01844
static void SetThreadName(DWORD in_ThreadID, const char* in_Name) {
  THREADNAME_INFO info;
  info.dwType = 0x1000;
  info.szName = in_Name;
  info.dwThreadID = in_ThreadID;
  info.dwFlags = 0;

  __try {
    RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
  }
}

// OFFSET: 0x004372BC
// FUNCTION: fn_01841
bool NThread::Begin() {
  if (m_hThread != NULL || m_State != STATE_NONE) {
    return false;
  }

  m_hThread = (HANDLE)_beginthreadex(NULL, 0, ThreadFunctionCaller, this, CREATE_SUSPENDED, (unsigned int*)&m_ThreadID);
  if (m_hThread == NULL) {
    return false;
  }

  ResumeThread(m_hThread);
  m_State = STATE_RUN;
  SetThreadName(m_ThreadID, m_Name.c_str());
  return true;
}

// OFFSET: 0x00437315
// FUNCTION: fn_01842
void NThread::End() {
  switch (m_State) {
  case STATE_NONE:
    return;
  case STATE_SUSPEND:
    this->Resume();
  case STATE_RUN:
    this->PostThreadQuitMessage();
    WaitForSingleObject(m_hThread, 3000);
  case STATE_END:
    if (m_hThread != NULL) {
      CloseHandle(m_hThread);
      m_hThread = NULL;
    }
    m_State = STATE_NONE;
    break;
  }
}

// OFFSET: 0x0043735E
// FUNCTION: fn_01843
void NThread::Resume() {
  if (m_State != STATE_SUSPEND) {
    return;
  }
  if (ResumeThread(m_hThread) != (DWORD)-1) {
    m_State = STATE_RUN;
  }
}

// OFFSET: 0x004373CD
// FUNCTION: fn_01845
unsigned int __stdcall NThread::ThreadFunctionCaller(void* in_pParam) {
  NThread* thread = static_cast<NThread*>(in_pParam);
  unsigned int result = thread->ThreadFunction();
  thread->m_State = STATE_END;
  return result;
}
