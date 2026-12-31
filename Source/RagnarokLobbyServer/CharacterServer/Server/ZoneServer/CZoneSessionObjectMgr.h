#pragma once

#include "CZoneSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPool.h"

class CZoneSessionObjectMgr : public NRecycleObjectPool<CZoneSessionObject> {
public:
  /* 0040 */ bool m_bOK;

  virtual CZoneSessionObject* Alloc();
  virtual ~CZoneSessionObjectMgr();

  CZoneSessionObjectMgr(const unsigned int in_MinSize);
};
