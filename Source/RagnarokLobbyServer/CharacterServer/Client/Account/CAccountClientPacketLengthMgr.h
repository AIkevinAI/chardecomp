#pragma once

#include <map>

class CAccountClientPacketLengthMgr {
public:
  struct lcLength {
    /* 0000 */ int unknown_0000;
    /* 0004 */ int unknown_0004;
  };

  static CAccountClientPacketLengthMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ std::map<int, lcLength> m_LengthMap;

  CAccountClientPacketLengthMgr();
  virtual ~CAccountClientPacketLengthMgr();
};
