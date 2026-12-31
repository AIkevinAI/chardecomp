#pragma once

#include <windows.h>

#include <map>

struct SUSER_DATA {
  /* 0000 */ char unknown_0000[0xEC];
};

class CUserList {
public:
  static CUserList* m_cpSelf;

  /* 0000 */ bool m_bOK;
  /* 0004 */ std::map<unsigned long, SUSER_DATA> m_UserMap;
  /* 000C */ CRITICAL_SECTION m_cs;

  void Delete(unsigned long in_AID);
};
