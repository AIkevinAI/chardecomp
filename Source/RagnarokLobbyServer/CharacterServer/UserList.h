#pragma once

#include <windows.h>

#include <map>

struct SUSER_DATA {
  /* 0000 */ DWORD dwProcess;
  /* 0004 */ DWORD dwSessionID;
  /* 0008 */ DWORD GID;
  /* 000C */ DWORD CharNum;
  /* 0010 */ int ServerID;
  /* 0014 */ char unknown_0014[0x1A];
  /* 002E */ char ID[24];
  /* 0046 */ char unknown_0046[0x36];
  /* 007C */ DWORD AuthCode;
  /* 0080 */ DWORD IP;
  /* 0084 */ DWORD AID;
  /* 0088 */ char unknown_0088[0x61];
  /* 00E9 */ bool bMovedServer;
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
