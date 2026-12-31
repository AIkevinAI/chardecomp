#pragma once

#include <map>
#include <utility>

class CUserVerify {
public:
  struct SUSER_VERIFY_DATA {
    /* 0000 */ unsigned long m_dwAID;
    /* 0004 */ unsigned long m_dwVerifyTime;
    /* 0008 */ unsigned long m_dwLastUpdateTime;
  };

  static CUserVerify* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ std::multimap<unsigned long, unsigned long> m_VerifyTimeMap;
  /* 0010 */ std::map<unsigned long, SUSER_VERIFY_DATA> m_UserVerifyMap;

  virtual ~CUserVerify();

  CUserVerify();
  void DeleteUserVerify(unsigned long in_AID);
  std::pair<bool, unsigned long> GetLastUpdateTime(unsigned long in_AID);
  void Process();
  void UpdateUserVerify(unsigned long in_AID, unsigned long in_VerifyTime);
};
