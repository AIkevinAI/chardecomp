#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPoolMgr.h"

class CAsyncWorkRecycleObjectPoolMgr : public NRecycleObjectPoolMgr {
public:
  /* 0028 */ bool m_bOK;

  virtual ~CAsyncWorkRecycleObjectPoolMgr();

  CAsyncWorkRecycleObjectPoolMgr();
  void Destroy();
};
