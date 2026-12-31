#include "CEnterTraceLog.h"

#include <new>

// GLOBAL: gl_00015
CEnterTraceLog* CEnterTraceLog::m_cpSelf = NULL;

// OFFSET: 0x00402D76
// FUNCTION: fn_00089
CEnterTraceLog::CEnterTraceLog() : NFileLog("logs", "EnterTrace", false) {
  m_bOK = true;
}

// OFFSET: 0x00402DB5
// FUNCTION: fn_00090
CEnterTraceLog::~CEnterTraceLog() {}

// OFFSET: 0x00402E17
// FUNCTION: fn_00093
bool CEnterTraceLog::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CEnterTraceLog();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00402E87
// FUNCTION: fn_00094
void CEnterTraceLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
