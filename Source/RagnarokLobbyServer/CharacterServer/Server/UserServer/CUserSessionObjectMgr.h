#pragma once

#include "CUserSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPool.h"

template <>
NRecycleObjectPool<CUserSessionObject>::NRecycleObjectPool(const unsigned int in_MinSize);

template <>
NRecycleObjectPool<CUserSessionObject>::~NRecycleObjectPool();

template <>
NRecycleObject* NRecycleObjectPool<CUserSessionObject>::Alloc();

class CUserSessionObjectMgr : public NRecycleObjectPool<CUserSessionObject> {
public:
  /* 0040 */ bool m_bOK;

  virtual CUserSessionObject* Alloc();
  virtual ~CUserSessionObjectMgr();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  CUserSessionObjectMgr(const unsigned int in_MinSize);
};
