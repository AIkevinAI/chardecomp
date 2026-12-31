#include "NRecycleObjectPoolMgr.h"

// OFFSET: 0x00445D12
// FUNCTION: fn_01907
NRecycleObjectPoolMgr::NRecycleObjectPoolMgr() {
  m_bOK = true;
}

// OFFSET: 0x00445D45
// FUNCTION: fn_01908
NRecycleObjectPoolMgr::~NRecycleObjectPoolMgr() {}

// OFFSET: 0x00445D92
// FUNCTION: fn_01910
NRecycleObject* NRecycleObjectPoolMgr::Alloc(const std::string in_Name) {
  NRecycleObject* object = NULL;
  stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
  if (iter != m_PoolMap.end()) {
    object = iter->second->Alloc();
  }
  return object;
}

// OFFSET: 0x00445DDB
// FUNCTION: fn_01911
void NRecycleObjectPoolMgr::Free(const std::string in_Name, NRecycleObject* in_pObject) {
  if (this == NULL) {
    return;
  }

  stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.find(in_Name);
  if (iter != m_PoolMap.end()) {
    iter->second->Free(in_pObject);
  }
}
