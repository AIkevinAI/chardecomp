#pragma once

#include "RagnarokLobbyServer/common/Database.h"

#include <list>
#include <map>
#include <string>
#include <utility>
#include <vector>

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

  // INLINED
  bool SetEnableSecondPW(const bool in_bEnable) {
    m_bEnableSecondPW = in_bEnable;
    return true;
  }

  // INLINED
  bool SetUsedSecondPWNotAvail(const bool in_bNotAvail) {
    m_bUsedSecondPWNotAvail = in_bNotAvail;
    return true;
  }

  std::pair<bool, int> AvailSecondPW(DWORD in_dwAID);
  std::pair<bool, int> ConfirmSecondPW(DWORD in_dwAID, char* in_pszSecondPW);
  std::pair<bool, int> DeleteSecondPW(DWORD in_dwAID, char* in_pszSecondPW);
  std::pair<bool, int> EditSecondPW(DWORD in_dwAID, char* in_pszSecondPW);
  std::pair<bool, int> GetUserStatusInfo(DWORD in_dwAID);
  std::pair<bool, int> MakeSecondPW(DWORD in_dwAID, char* in_pszSecondPW, bool);
  std::pair<bool, int> NotAvailSecondPW(DWORD in_dwAID, char* in_pszSecondPW);
  bool CheckFailCount(const DWORD in_dwAID);
  bool GetEnableSecondPW();
  bool GetMoveServerUser(const DWORD in_dwAID);
  bool GetRestrictSecondPW(const char* in_pszSecondPW);
  bool GetSecondPWNoCheckIP(const DWORD in_dwIP);
  bool GetUsedSecondPWNotAvail();
  DWORD GetUserSeed(const DWORD in_dwAID, const bool in_bDelete);
  bool Init();
  bool LoadScript();
  bool RandNumSeq(char* out_pBuffer, const int in_nBufSize, const DWORD in_dwSeed, const char* in_pKeyIdx, const int in_nIdxSize);
  bool SetMoveServerUser(const DWORD in_dwAID);
  bool SetRestrictSecondPW(const char* in_pszSecondPW);
  bool SetSecondPWNoCheckIP(const char* in_pszIP);
  DWORD SetUserSeed(const DWORD in_dwAID);
};

std::string MakeFormatString(const char* in_pFmt, ...);
