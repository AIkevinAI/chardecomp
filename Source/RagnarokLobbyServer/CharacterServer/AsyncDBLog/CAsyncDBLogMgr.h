#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkMgr.h"

class CAsyncDBLogMgr : public NAsyncWorkMgr {
public:
  static CAsyncDBLogMgr* m_cpSelf;

  static bool CreateInstance(const unsigned int in_ThreadCnt);

  /* 0020 */ bool m_bOK;

  virtual ~CAsyncDBLogMgr();

  CAsyncDBLogMgr(const unsigned int in_ThreadCnt);
};
