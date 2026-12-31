#include "CZoneServerInfoList.h"

#include "RagnarokLobbyServer/common/SyncObject.h"

#include <stddef.h>

C_ASSERT(sizeof(SZONESERVERINFO) == 0x28);
C_ASSERT(offsetof(SZONESERVERINFO, IsBusy) == 0x24);

// GLOBAL: gl_00146
CZoneServerInfoList* CZoneServerInfoList::m_cpSelf = NULL;

// OFFSET: 0x004121FA
// FUNCTION: fn_00577
SZONESERVERINFO* CZoneServerInfoList::Find(int nZSID) {
  for (int i = 0; i < static_cast<int>(m_List.size()); ++i) {
    if (m_List[i].ZSID == nZSID) {
      return &m_List[i];
    }
  }
  return NULL;
}

// OFFSET: 0x00412294
// FUNCTION: fn_00579
int CZoneServerInfoList::GetStatus(int nZSID) {
  SyncObject sync(&m_cs.m_cs);
  int nStatus = enumStatus_Normal;
  SZONESERVERINFO* pInfo = Find(nZSID);
  if (pInfo == NULL) {
    return enumStatus_Unknown;
  }
  if (pInfo->unknown_0004 == 0) {
    nStatus = enumStatus_Disconnected;
  }
  if (pInfo->IsBusy) {
    nStatus = enumStatus_Busy;
  }
  return nStatus;
}

// OFFSET: 0x00412346
// FUNCTION: fn_00581
bool CZoneServerInfoList::IsAvailable(int nZSID) {
  SyncObject sync(&m_cs.m_cs);
  SZONESERVERINFO* pInfo = Find(nZSID);
  if (pInfo == NULL || pInfo->unknown_0004 == 0 || pInfo->IsBusy) {
    return false;
  }
  return true;
}
