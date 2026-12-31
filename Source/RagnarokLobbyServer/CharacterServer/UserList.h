#pragma once

#include <windows.h>

#include <map>

struct SUSER_DATA {
  /* 0000 */ char unknown_0000[0xEC];
};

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
