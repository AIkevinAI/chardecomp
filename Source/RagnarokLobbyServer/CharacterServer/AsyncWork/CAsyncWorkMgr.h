#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkMgr.h"

class CAsyncWorkRecycleObjectPoolMgr;

class CAsyncWorkMgr : public NAsyncWorkMgr {
public:
  static CAsyncWorkMgr* m_cpSelf;

  static bool CreateInstance(const unsigned int in_ThreadCnt);
  static void DestroyInstance();

  /* 0020 */ bool m_bOK;
  /* 0024 */ CAsyncWorkRecycleObjectPoolMgr* m_pPoolMgr;

  virtual ~CAsyncWorkMgr();

  CAsyncWorkMgr(const unsigned int in_ThreadCnt);
  bool Create();
  void Destroy();
};
