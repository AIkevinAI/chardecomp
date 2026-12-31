#include "CAsyncDBLogRecycleObjectPoolMgr.h"

#include "RagnarokLobbyServer/CharacterServer/AsyncDBLog/work/CAsyncDBLog_CharacterCreate.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPool.h"

#include <new>

// OFFSET: 0x0041DCB3
// FUNCTION: fn_00802
CAsyncDBLogRecycleObjectPoolMgr::CAsyncDBLogRecycleObjectPoolMgr() : m_bOK(false) {
  if (Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041DD60
// FUNCTION: fn_00804
CAsyncDBLogRecycleObjectPoolMgr::~CAsyncDBLogRecycleObjectPoolMgr() {
  Destroy();
}

// OFFSET: 0x0041DEF9
// FUNCTION: fn_00811
bool CAsyncDBLogRecycleObjectPoolMgr::Create() {
  std::pair<stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator, bool> ret =
    m_PoolMap.insert(std::pair<const char*, NRecycleObjectPoolInter*>(
      CAsyncDBLog_CharacterCreate::m_pName, new (std::nothrow) NRecycleObjectPool<CAsyncDBLog_CharacterCreate>(100)
    ));
  if (!ret.second) {
    return false;
  }
  return true;
}

// OFFSET: 0x0041DF58
// FUNCTION: fn_00812
void CAsyncDBLogRecycleObjectPoolMgr::Destroy() {
  for (stdext::hash_map<std::string, NRecycleObjectPoolInter*>::iterator iter = m_PoolMap.begin(); iter != m_PoolMap.end(); ++iter) {
    if (iter->second != NULL) {
      delete iter->second;
    }
  }
}
