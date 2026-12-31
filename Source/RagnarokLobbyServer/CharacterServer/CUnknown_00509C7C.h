#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

#include <windows.h>

#include <list>
#include <set>
#include <unordered_map>

class CUnknown_00509C7C : public CSingleton<CUnknown_00509C7C> {
public:
  struct lcListEntry {
    /* 0000 */ std::list<int> unknown_0000;
  };

  struct lcListTable {
    /* 0000 */ std::unordered_map<int, lcListEntry> unknown_0000;
  };

  static CUnknown_00509C7C* m_cpSelf;

  /* 0000 */ int unknown_0000[3];
  /* 000C */ std::set<int> unknown_000C;
  /* 0014 */ lcListTable unknown_0014;

  CUnknown_00509C7C();
  ~CUnknown_00509C7C();
};

C_ASSERT(sizeof(CUnknown_00509C7C) == 0x34);
