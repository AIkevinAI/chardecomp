#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/CUnknown_00437B28.h"

#include <windows.h>

class CUnknown_00509C54 : public CSingleton<CUnknown_00509C54> {
public:
  static CUnknown_00509C54* m_cpSelf;

  /* 0000 */ int unknown_0000;
  /* 0004 */ int unknown_0004;
  /* 0008 */ char* unknown_0008;
  /* 000C */ char* unknown_000C;
  /* 0010 */ CUnknown_00437B28 unknown_0010;

  CUnknown_00509C54();
  ~CUnknown_00509C54();
};

C_ASSERT(sizeof(CUnknown_00509C54) == 0x18);
