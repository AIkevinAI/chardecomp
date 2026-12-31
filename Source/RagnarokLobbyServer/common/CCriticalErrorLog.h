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
};
