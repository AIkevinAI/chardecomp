#pragma once

#include "NFileLog.h"

class CCriticalErrorLog : public NFileLog {
public:
  static CCriticalErrorLog* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0828 */ bool m_bOK;
  /* 082C */ CRITICAL_SECTION m_CS;

  CCriticalErrorLog();
  virtual ~CCriticalErrorLog();

  void FatalError(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...);
  void WriteLogFile(const char* in_pFileName, const char* in_pFmt, ...);
};

// INLINED
inline CCriticalErrorLog* InstanceCCriticalErrorLog() {
  return CCriticalErrorLog::m_cpSelf;
}
