#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkPtr.h"

#include <windows.h>

#include <list>

class NAsyncWorkRequestQueue {
public:
  /* 0004 */ std::list<NAsyncWorkPtr> m_Queue;
  /* 000C */ std::list<__int64> m_ProcessingList;
  /* 0014 */ unsigned int m_WaitCnt;
  /* 0018 */ HANDLE m_hSemaphore;
  /* 001C */ CRITICAL_SECTION m_CS;
  /* 0034 */ bool m_bOK;

  virtual ~NAsyncWorkRequestQueue();

  NAsyncWorkRequestQueue();
  void Complete(const __int64 in_Time);
  NAsyncWorkPtr Get();
  void Put(NAsyncWorkPtr&& in_Work);
  void PutFront(NAsyncWorkPtr&& in_Work);
};
