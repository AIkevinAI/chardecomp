#include "CMapInfoList.h"

#include <string.h>

// GLOBAL: gl_00106
CMapInfoList* CMapInfoList::m_cpSelf = NULL;

// GLOBAL: gl_00112
CMapInfoList g_MapInfoList;

// OFFSET: 0x00427484
// FUNCTION: fn_01288
CMapInfoList::CMapInfoList() {}

// OFFSET: 0x004274CF
// FUNCTION: fn_01289
CMapInfoList::~CMapInfoList() {}

// OFFSET: 0x0042750D
// FUNCTION: fn_01290
void CMapInfoList::Insert(const SMAPINFO& in_MapInfo) {
  m_cs.Enter();
  m_List.push_back(in_MapInfo);
  m_cs.Leave();
}

// OFFSET: 0x00427535
// FUNCTION: fn_01291
int CMapInfoList::GetMapType(const char* lpszMapName) {
  m_cs.Enter();
  int nRet = -1;
  int nSize = m_List.size();
  for (int i = 0; i < nSize; ++i) {
    if (_stricmp(m_List[i].MapName, lpszMapName) == 0) {
      nRet = m_List[i].Type;
      break;
    }
  }
  m_cs.Leave();
  return nRet;
}

// OFFSET: 0x004275A7
// FUNCTION: fn_01292
int CMapInfoList::GetServerID(const char* lpszMapName, int nZSID) {
  // GLOBAL: gl_00122
  static CMapInfoList* pMapInfoList = CMapInfoList::m_cpSelf;
  if (nZSID != -1 && pMapInfoList->IsInstantMap(lpszMapName)) {
    return nZSID;
  }

  m_cs.Enter();
  int nRet = -1;
  int nSize = m_List.size();
  for (int i = 0; i < nSize; ++i) {
    if (_stricmp(m_List[i].MapName, lpszMapName) == 0) {
      nRet = m_List[i].ZSID;
      break;
    }
  }
  m_cs.Leave();
  return nRet;
}

// OFFSET: 0x00427658
// FUNCTION: fn_01293
bool CMapInfoList::IsInstantMap(const char* lpszMapName) {
  if (lpszMapName == NULL) {
    return false;
  }
  if (strlen(lpszMapName) < 9) {
    return false;
  }
  if (lpszMapName[4] == '@') {
    return true;
  }
  return false;
}
