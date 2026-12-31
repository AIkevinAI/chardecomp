#include "CZoneSessionObjectMgr.h"

// OFFSET: 0x0042508B
// FUNCTION: fn_01155
CZoneSessionObjectMgr::CZoneSessionObjectMgr(const unsigned int in_MinSize)
    : NRecycleObjectPool<CZoneSessionObject>(in_MinSize), m_bOK(true) {}

// OFFSET: 0x0042512E
// FUNCTION: fn_01157
CZoneSessionObjectMgr::~CZoneSessionObjectMgr() {}

// OFFSET: 0x00425252
// FUNCTION: fn_01162
CZoneSessionObject* CZoneSessionObjectMgr::Alloc() {
  return static_cast<CZoneSessionObject*>(NRecycleObjectPool<CZoneSessionObject>::Alloc());
}
