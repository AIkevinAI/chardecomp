#pragma once

#include "RagnarokLobbyServer/common/NFileLog.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

class CEnterTraceLog : public NFileLog {
public:
  static CEnterTraceLog* m_cpSelf;

  // INLINED
  static CEnterTraceLog* GetObj() {
    return m_cpSelf;
  }

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0828 */ bool m_bOK;

  CEnterTraceLog();
  virtual ~CEnterTraceLog();

  void WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const NIPAddr in_IPAddr, const char* in_pFmt, ...);
};
