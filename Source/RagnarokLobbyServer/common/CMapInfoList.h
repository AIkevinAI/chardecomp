#pragma once

#include <windows.h>

#include <vector>

struct SMAPINFO {
  /* 0000 */ int ZSID;
  /* 0004 */ char MapName[16];
  /* 0014 */ int unknown_0014;
  /* 0018 */ int Type;
};

class CMapInfoList {
public:
  static CMapInfoList* m_cpSelf;

  /* 0000 */ std::vector<SMAPINFO> m_List;
  /* 000C */ CRITICAL_SECTION m_cs;

  void Insert(const SMAPINFO& in_MapInfo);
};
