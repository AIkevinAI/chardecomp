#pragma once

#include <windows.h>

#include <list>
#include <utility>

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkPtr.h"

class NAsyncWorkResponseQueue {
public:
  /* 0004 */ std::list<NAsyncWorkPtr> m_Queue;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ bool m_bOK;

  NAsyncWorkResponseQueue();
  virtual ~NAsyncWorkResponseQueue();

  std::pair<const bool, NAsyncWorkPtr> Get();
  void Put(NAsyncWorkPtr&& in_Work);
};
