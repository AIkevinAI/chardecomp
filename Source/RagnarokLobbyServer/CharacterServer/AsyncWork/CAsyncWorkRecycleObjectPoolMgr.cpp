#include "CAsyncWorkRecycleObjectPoolMgr.h"

// OFFSET: 0x0041E990
// FUNCTION: fn_00847
CAsyncWorkRecycleObjectPoolMgr::CAsyncWorkRecycleObjectPoolMgr() {
  m_bOK = true;
}

// OFFSET: 0x0041E9C0
// FUNCTION: fn_00848
CAsyncWorkRecycleObjectPoolMgr::~CAsyncWorkRecycleObjectPoolMgr() {
  this->Destroy();
}

// FOLDED: fn_00812
void CAsyncWorkRecycleObjectPoolMgr::Destroy() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter) {
    delete iter->second;
  }
}
