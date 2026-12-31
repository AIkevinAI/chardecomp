#pragma once

class CIPInfoDB {
public:
  static CIPInfoDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;

  // INLINED
  CIPInfoDB() {
    m_bOK = true;
  }

  // INLINED
  virtual ~CIPInfoDB() {}

  void LoadMapInfo();
};
