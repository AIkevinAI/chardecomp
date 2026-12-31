#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkMgr.h"

#include <string>

class CAsyncDBLogRecycleObjectPoolMgr;

class CAsyncDBLogMgr : public NAsyncWorkMgr {
public:
  static CAsyncDBLogMgr* m_cpSelf;

  static bool CreateInstance(const unsigned int in_ThreadCnt);
  static void DestroyInstance();

  /* 0020 */ bool m_bOK;
  /* 0024 */ CAsyncDBLogRecycleObjectPoolMgr* m_pPoolMgr;

  virtual ~CAsyncDBLogMgr();

  CAsyncDBLogMgr(const unsigned int in_ThreadCnt);
  void CharacterCreate(const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const NIPAddr in_IPAddr);
  bool Create();
  void Destroy();
};

// INLINED
inline CAsyncDBLogMgr* InstanceCAsyncDBLogMgr() {
  return CAsyncDBLogMgr::m_cpSelf;
}
