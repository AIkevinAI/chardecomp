#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

#include <windows.h>

#include <map>

class CFloatPairIntMap : public CSingleton<CFloatPairIntMap> {
public:
  static CFloatPairIntMap* m_cpSelf;

  /* 0000 */ float m_fFirstValue;
  /* 0004 */ float m_fSecondValue;
  /* 0008 */ std::map<int, int> m_IntMap;

  CFloatPairIntMap();
  ~CFloatPairIntMap();
};

C_ASSERT(sizeof(CFloatPairIntMap) == 0x10);
