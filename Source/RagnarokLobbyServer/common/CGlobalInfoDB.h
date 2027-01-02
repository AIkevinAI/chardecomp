#pragma once

class CGlobalInfoDB {
public:
  static CGlobalInfoDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bSkipZoneServerCheck;
  /* 0005 */ bool m_bOK;

  // INLINED
  CGlobalInfoDB() : m_bSkipZoneServerCheck(false), m_bOK(true) {}

  // INLINED
  virtual ~CGlobalInfoDB() {}

  // INLINED
  bool IsZoneServerCheckSkipped() const {
    return m_bSkipZoneServerCheck;
  }
};
