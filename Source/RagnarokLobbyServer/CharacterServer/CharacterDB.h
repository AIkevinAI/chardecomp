#pragma once

class CCharacterDB {
public:
  static CCharacterDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;

  // INLINED
  virtual ~CCharacterDB() {}

  // INLINED
  CCharacterDB() : m_bOK(true) {}

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};
