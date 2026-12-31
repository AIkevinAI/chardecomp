#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPoolMgr.h"

class CAsyncDBLogRecycleObjectPoolMgr : public NRecycleObjectPoolMgr {
public:
  /* 0028 */ bool m_bOK;

  CAsyncDBLogRecycleObjectPoolMgr();
  virtual ~CAsyncDBLogRecycleObjectPoolMgr();

  bool Create();
  void Destroy();
};
