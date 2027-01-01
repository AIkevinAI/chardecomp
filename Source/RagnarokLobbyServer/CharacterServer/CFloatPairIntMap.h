#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

#include <windows.h>

#include <map>

class CFloatPairIntMap : public CSingleton<CFloatPairIntMap> {
public:
  static CFloatPairIntMap* m_cpSelf;

  /* 0000 */ float unknown_0000;
  /* 0004 */ float unknown_0004;
  /* 0008 */ std::map<int, int> unknown_0008;

  CFloatPairIntMap();
  ~CFloatPairIntMap();
};

C_ASSERT(sizeof(CFloatPairIntMap) == 0x10);
