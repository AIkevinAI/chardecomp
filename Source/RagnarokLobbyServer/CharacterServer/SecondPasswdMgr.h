#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <list>
#include <map>
#include <string>
#include <vector>

class CDatabase {
public:
  /* 0000 */ SQLHENV m_henv;
  /* 0004 */ SQLHDBC m_hdbc;
  /* 0008 */ std::string m_strFileDSN;

  CDatabase();
  ~CDatabase();
};

class CSecondPasswdMgr : public CDatabase {
public:
  static CSecondPasswdMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0020 */ bool m_bOK;
  /* 0021 */ bool m_bEnableSecondPW;
  /* 0022 */ bool m_bUsedSecondPWNotAvail;
  /* 0024 */ std::vector<std::string> m_RestrictSecondPWList;
  /* 0030 */ std::vector<DWORD> m_NoCheckIPList;
  /* 003C */ std::map<DWORD, DWORD> m_UserSeedList;
  /* 0044 */ std::map<DWORD, unsigned short> m_FailCountMap;
  /* 004C */ std::list<DWORD> m_MoveServerUserList;
  /* 0054 */ CRITICAL_SECTION m_CS;

  CSecondPasswdMgr();
  ~CSecondPasswdMgr();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  bool CheckFailCount(const DWORD in_dwAID);
  bool GetEnableSecondPW();
  bool GetMoveServerUser(const DWORD in_dwAID);
  bool GetRestrictSecondPW(const char* in_pszSecondPW);
  bool GetSecondPWNoCheckIP(const DWORD in_dwIP);
  bool GetUsedSecondPWNotAvail();
  DWORD GetUserSeed(const DWORD in_dwAID, const bool in_bDelete);
  bool RandNumSeq(char* out_pBuffer, const int in_nBufSize, const DWORD in_dwSeed, const char* in_pKeyIdx, const int in_nIdxSize);
  bool SetMoveServerUser(const DWORD in_dwAID);
  bool SetRestrictSecondPW(const char* in_pszSecondPW);
  DWORD SetUserSeed(const DWORD in_dwAID);
};

std::string MakeFormatString(const char* in_pFmt, ...);
