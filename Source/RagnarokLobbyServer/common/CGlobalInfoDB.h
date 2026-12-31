#pragma once

class CGlobalInfoDB {
public:
  static CGlobalInfoDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool unknown_0004;
  /* 0005 */ bool m_bOK;

  // INLINED
  CGlobalInfoDB() : unknown_0004(false), m_bOK(true) {}

  // INLINED
  virtual ~CGlobalInfoDB() {}

  // INLINED
  bool GetUnknown0004() const {
    return unknown_0004;
  }
};
