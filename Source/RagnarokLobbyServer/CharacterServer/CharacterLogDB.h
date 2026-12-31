#pragma once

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
};
