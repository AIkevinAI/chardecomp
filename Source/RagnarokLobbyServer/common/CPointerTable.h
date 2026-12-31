#pragma once

#include <windows.h>

class CPointerTable {
public:
  /* 0000 */ void* m_pTable[0x10000];

  CPointerTable();
  ~CPointerTable();
};

C_ASSERT(sizeof(CPointerTable) == 0x40000);
