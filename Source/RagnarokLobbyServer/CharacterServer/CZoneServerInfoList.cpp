#include "CZoneServerInfoList.h"

#include "CAccessibleMapInfoList.h"
#include "RagnarokLobbyServer/common/SyncObject.h"

#include <stddef.h>
#include <stdio.h>

C_ASSERT(sizeof(SZONESERVERINFO) == 0x28);
C_ASSERT(offsetof(SZONESERVERINFO, IsBusy) == 0x24);

// GLOBAL: gl_00146
CZoneServerInfoList* CZoneServerInfoList::m_cpSelf = NULL;

namespace {
class lcUpdateSeqGenerator {
public:
  /* 0000 */ unsigned int m_Seq;
  /* 0004 */ CCriticalSection m_cs;

  lcUpdateSeqGenerator();
  unsigned int operator()();
};

// GLOBAL: gl_00150
lcUpdateSeqGenerator InstancelcUpdateSeqGenerator;

// OFFSET: 0x00412049
// FUNCTION: fn_00571
lcUpdateSeqGenerator::lcUpdateSeqGenerator() : m_Seq(0) {}

// OFFSET: 0x004120BE
// FUNCTION: fn_00573
unsigned int lcUpdateSeqGenerator::operator()() {
  SyncObject sync(&m_cs.m_cs);
  return ++m_Seq;
}
}

// GLOBAL: gl_00149
CZoneServerInfoList g_ZoneServerInfoList;

// OFFSET: 0x00412006
// FUNCTION: fn_00570
CZoneServerInfoList::CZoneServerInfoList() {}

// OFFSET: 0x00412080
// FUNCTION: fn_00572
CZoneServerInfoList::~CZoneServerInfoList() {}

// OFFSET: 0x004120F5
// FUNCTION: fn_00574
void CZoneServerInfoList::AddZoneServerInfo(SSERVERINFO* in_pServerInfo) {
  m_cs.Enter();
  SZONESERVERINFO info;
  info.IP = in_pServerInfo->IP;
  info.Port = in_pServerInfo->Port;
  info.ZSID = in_pServerInfo->SID;
  info.PrivateIP = in_pServerInfo->PrivateIP;
  info.PrivatePort = in_pServerInfo->PrivatePort;
  info.UserCount = 0;
  m_List.push_back(info);
  printf("%s\n", in_pServerInfo->Name);
  m_cs.Leave();
}

// OFFSET: 0x00412164
// FUNCTION: fn_00575
int CZoneServerInfoList::GetSID(unsigned long in_IP, int in_Port) {
  m_cs.Enter();
  int nSize = m_List.size();
  int nSID = 0;
  for (int i = 0; i < nSize; ++i) {
    if ((m_List[i].IP == in_IP && m_List[i].Port == in_Port) ||
        (m_List[i].PrivateIP != 0 && m_List[i].PrivateIP == in_IP && m_List[i].PrivatePort == in_Port)) {
      nSID = m_List[i].ZSID;
    }
  }
  m_cs.Leave();
  return nSID;
}

// OFFSET: 0x004121C1
// FUNCTION: fn_00576
int CZoneServerInfoList::GetTotalUserCount() {
  m_cs.Enter();
  int nTotal = 0;
  for (int i = 0; i < static_cast<int>(m_List.size()); ++i) {
    nTotal += m_List[i].UserCount;
  }
  m_cs.Leave();
  return nTotal;
}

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

// OFFSET: 0x00412234
// FUNCTION: fn_00578
BOOL CZoneServerInfoList::GetZoneServerInfo(int in_SID, SZONESERVERINFO* out_pInfo) {
  m_cs.Enter();
  BOOL bRet = FALSE;
  for (int i = 0; i < static_cast<int>(m_List.size()); ++i) {
    if (m_List[i].ZSID == in_SID) {
      *out_pInfo = m_List[i];
      bRet = TRUE;
      break;
    }
  }
  m_cs.Leave();
  return bRet;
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
  if (pInfo->bConnect == 0) {
    nStatus = enumStatus_Disconnected;
  }
  if (pInfo->IsBusy) {
    nStatus = enumStatus_Busy;
  }
  return nStatus;
}

// OFFSET: 0x004122EF
// FUNCTION: fn_00580
std::vector<SZONESERVERINFO> CZoneServerInfoList::GetZoneServerUpdateList(unsigned int in_UpdateSeq) {
  std::vector<SZONESERVERINFO> result;
  for (std::vector<SZONESERVERINFO>::iterator it = m_List.begin(); it != m_List.end(); ++it) {
    if (it->UpdateSeq < in_UpdateSeq) {
      result.push_back(*it);
    }
  }
  return result;
}

// OFFSET: 0x00412346
// FUNCTION: fn_00581
bool CZoneServerInfoList::IsAvailable(int nZSID) {
  SyncObject sync(&m_cs.m_cs);
  SZONESERVERINFO* pInfo = Find(nZSID);
  if (pInfo == NULL || pInfo->bConnect == 0 || pInfo->IsBusy) {
    return false;
  }
  return true;
}

// OFFSET: 0x00412395
// FUNCTION: fn_00582
BOOL CZoneServerInfoList::IsZoneServer(unsigned long in_IP, int in_Port) {
  m_cs.Enter();
  BOOL bRet = FALSE;
  for (int i = 0; i < static_cast<int>(m_List.size()); ++i) {
    if ((m_List[i].IP == in_IP && m_List[i].Port == in_Port) ||
        (m_List[i].PrivateIP != 0 && m_List[i].PrivateIP == in_IP && m_List[i].PrivatePort == in_Port)) {
      bRet = TRUE;
      break;
    }
  }
  m_cs.Leave();
  return bRet;
}

// OFFSET: 0x004123FF
// FUNCTION: fn_00583
unsigned int CZoneServerInfoList::SetConnect(int in_SID, int in_bConnect) {
  SyncObject sync(&m_cs.m_cs);
  SZONESERVERINFO* pInfo = Find(in_SID);
  if (pInfo == NULL) {
    return 0;
  }
  unsigned int seq = InstancelcUpdateSeqGenerator();
  pInfo->bConnect = in_bConnect;
  pInfo->UpdateSeq = seq;
  pInfo->IsBusy = false;
  pInfo->MaxUserCount = 0;
  CAccessibleMapInfoList::m_cpSelf->UpdateStatus();
  return pInfo->UpdateSeq;
}

// OFFSET: 0x0041246B
// FUNCTION: fn_00584
void CZoneServerInfoList::SetMaxUserCount(int in_SID, unsigned int in_MaxUserCount) {
  SyncObject sync(&m_cs.m_cs);
  SZONESERVERINFO* pInfo = Find(in_SID);
  if (pInfo != NULL) {
    pInfo->MaxUserCount = in_MaxUserCount;
  }
}

// OFFSET: 0x004124B1
// FUNCTION: fn_00585
std::pair<bool, bool> CZoneServerInfoList::SetUserCount(int in_SID, unsigned int in_UserCount) {
  SyncObject sync(&m_cs.m_cs);
  SZONESERVERINFO* pInfo = Find(in_SID);
  if (pInfo == NULL) {
    return std::pair<bool, bool>(false, false);
  }
  bool prevFull = pInfo->IsBusy;
  pInfo->UserCount = in_UserCount;
  unsigned int margin = m_List.size();
  if (margin < 20) {
    margin = 20;
  }
  pInfo->IsBusy = (in_UserCount > pInfo->MaxUserCount - margin);
  if (prevFull != pInfo->IsBusy) {
    pInfo->UpdateSeq = InstancelcUpdateSeqGenerator();
    CAccessibleMapInfoList::m_cpSelf->UpdateStatus();
  }
  return std::pair<bool, bool>(prevFull != pInfo->IsBusy, pInfo->IsBusy);
}
