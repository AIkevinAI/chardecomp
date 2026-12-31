#pragma once

#include "RagnarokLobbyServer/common/NFileLog.h"

class CEnterTraceLog : public NFileLog {
public:
  static CEnterTraceLog* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0828 */ bool m_bOK;

  CEnterTraceLog();
  virtual ~CEnterTraceLog();
};
