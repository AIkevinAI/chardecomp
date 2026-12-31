#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"

#include <windows.h>

#include <map>

class CUnknown_0054AC88 : public CSingleton<CUnknown_0054AC88> {
public:
  static CUnknown_0054AC88* m_cpSelf;

  /* 0000 */ float unknown_0000;
  /* 0004 */ float unknown_0004;
  /* 0008 */ std::map<int, int> unknown_0008;

  CUnknown_0054AC88();
  ~CUnknown_0054AC88();
};

C_ASSERT(sizeof(CUnknown_0054AC88) == 0x10);
