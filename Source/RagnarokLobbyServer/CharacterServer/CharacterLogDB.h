#pragma once

#include <windows.h>

class CCharacterLogDB {
public:
  static CCharacterLogDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;

  // INLINED
  CCharacterLogDB() : m_bOK(true) {}

  // INLINED
  virtual ~CCharacterLogDB() {}

  BOOL DeleteCharLog(int in_GID, int in_AID, const char* in_pCharName, const char* in_pIP);
};
