#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

#include <windows.h>

#include <list>
#include <set>
#include <unordered_map>

class CIntSetAndListMap : public CSingleton<CIntSetAndListMap> {
public:
  struct lcListEntry {
    /* 0000 */ std::list<int> m_List;
  };

  struct lcListTable {
    /* 0000 */ std::unordered_map<int, lcListEntry> m_ListMap;
  };

  static CIntSetAndListMap* m_cpSelf;

  /* 0000 */ int unknown_0000[3];
  /* 000C */ std::set<int> m_IntSet;
  /* 0014 */ lcListTable m_ListTable;

  CIntSetAndListMap();
  ~CIntSetAndListMap();
};

C_ASSERT(sizeof(CIntSetAndListMap) == 0x34);
