#pragma once

#include <windows.h>

class SyncObject {
public:
  /* 0004 */ CRITICAL_SECTION* m_pCS;

  SyncObject(CRITICAL_SECTION* in_pCS);
  virtual ~SyncObject();
};
