#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/CStringListMap.h"

#include <windows.h>

class CBufferedStringListMap : public CSingleton<CBufferedStringListMap> {
public:
  static CBufferedStringListMap* m_cpSelf;

  /* 0000 */ int unknown_0000;
  /* 0004 */ int unknown_0004;
  /* 0008 */ char* unknown_0008;
  /* 000C */ char* unknown_000C;
  /* 0010 */ CStringListMap unknown_0010;

  CBufferedStringListMap();
  ~CBufferedStringListMap();
};

C_ASSERT(sizeof(CBufferedStringListMap) == 0x18);
