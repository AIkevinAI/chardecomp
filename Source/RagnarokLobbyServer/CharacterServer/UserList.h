#pragma once

#include <windows.h>

#include <map>

struct SUSER_DATA {
  /* 0000 */ DWORD unknown_0000;
  /* 0004 */ DWORD unknown_0004;
  /* 0008 */ DWORD unknown_0008;
  /* 000C */ DWORD unknown_000C;
  /* 0010 */ int ServerID;
  /* 0014 */ char unknown_0014[0x1A];
  /* 002E */ char unknown_002E[24];
  /* 0046 */ char unknown_0046[0x36];
  /* 007C */ DWORD unknown_007C;
  /* 0080 */ DWORD unknown_0080;
  /* 0084 */ DWORD AID;
  /* 0088 */ char unknown_0088[0x61];
  /* 00E9 */ bool unknown_00E9;
  /* 00EA */ char unknown_00EA[2];
};

C_ASSERT(sizeof(SUSER_DATA) == 0xEC);

class CUserList {
public:
  static CUserList* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0000 */ bool m_bOK;
  /* 0004 */ std::map<unsigned long, SUSER_DATA> m_UserMap;
  /* 000C */ CRITICAL_SECTION m_cs;

  CUserList();
  ~CUserList();

  bool Pop(const unsigned long in_AID, SUSER_DATA* out_pUserData);
  void Delete(unsigned long in_AID);
  bool Get(const unsigned long in_AID, SUSER_DATA* out_pUserData);
  void Insert(const unsigned long in_AID, const SUSER_DATA& in_UserData);
  bool IsExist(const unsigned long in_AID);
};
