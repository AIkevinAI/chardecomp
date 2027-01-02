#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/CStringListMap.h"

#include <windows.h>

class CBufferedStringListMap : public CSingleton<CBufferedStringListMap> {
public:
  static CBufferedStringListMap* m_cpSelf;

  /* 0000 */ int m_nFirstValue;
  /* 0004 */ int m_nSecondValue;
  /* 0008 */ char* m_pFirstBuffer;
  /* 000C */ char* m_pSecondBuffer;
  /* 0010 */ CStringListMap m_StringListMap;

  CBufferedStringListMap();
  ~CBufferedStringListMap();
};

C_ASSERT(sizeof(CBufferedStringListMap) == 0x18);
