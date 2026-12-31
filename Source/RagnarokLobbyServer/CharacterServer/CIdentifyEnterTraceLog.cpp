#include "CIdentifyEnterTraceLog.h"

#include <new>

// GLOBAL: gl_00016
CIdentifyEnterTraceLog* CIdentifyEnterTraceLog::m_cpSelf = NULL;

// OFFSET: 0x0040BA79
// FUNCTION: fn_00338
CIdentifyEnterTraceLog::CIdentifyEnterTraceLog() : NFileLog("logs", "IdentifyEnterTraceLog", false), m_bOK(false) {
  if (NFileLog::isOK()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0040BAC6
// FUNCTION: fn_00339
CIdentifyEnterTraceLog::~CIdentifyEnterTraceLog() {}

// OFFSET: 0x0040BB09
// FUNCTION: fn_00341
bool CIdentifyEnterTraceLog::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CIdentifyEnterTraceLog();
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

// OFFSET: 0x0040BB79
// FUNCTION: fn_00342
void CIdentifyEnterTraceLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
