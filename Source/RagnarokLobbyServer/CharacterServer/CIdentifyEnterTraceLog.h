#pragma once

#include "RagnarokLobbyServer/common/NFileLog.h"

class CIdentifyEnterTraceLog : public NFileLog {
public:
  static CIdentifyEnterTraceLog* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0828 */ bool m_bOK;

  CIdentifyEnterTraceLog();
  virtual ~CIdentifyEnterTraceLog();
};
