#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

class CPreventNameList : public CSingleton<CPreventNameList> {
public:
  static CPreventNameList* m_cpSelf;

  /* 0000 */ int m_nCount;
  /* 0004 */ char m_szName[10000][26];

  CPreventNameList();
  int IsPreventName(const char* in_pName);
};
