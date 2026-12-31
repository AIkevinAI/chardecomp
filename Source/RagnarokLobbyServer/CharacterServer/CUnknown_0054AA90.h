#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/Database.h"
#include "RagnarokLobbyServer/common/InfoScript.h"

#include <windows.h>

#include <list>

class CUnknown_0054AA90 : public CDatabase, public CSingleton<CUnknown_0054AA90> {
public:
  static CUnknown_0054AA90* m_cpSelf;

  /* 0020 */ CCriticalSection m_cs;
  /* 0038 */ char unknown_0038[0x94];
  /* 00CC */ std::list<int> unknown_00CC[3][10];
  /* 01BC */ char unknown_01BC[0x1C];

  CUnknown_0054AA90();
  ~CUnknown_0054AA90();
};

C_ASSERT(sizeof(CUnknown_0054AA90) == 0x1D8);
