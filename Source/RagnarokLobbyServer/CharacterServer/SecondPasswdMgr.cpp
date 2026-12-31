#include "SecondPasswdMgr.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <new>

namespace {

class CSecondPwdRandom {
public:
  /* 0004 */ unsigned int m_Seed;
  /* 0008 */ unsigned int m_Multiplier;
  /* 000C */ unsigned int m_Increment;

  // INLINED
  virtual ~CSecondPwdRandom() {}

  // INLINED
  CSecondPwdRandom(unsigned int in_Seed) : m_Seed(in_Seed), m_Multiplier(0x3498), m_Increment(0x881234) {}

  // INLINED
  unsigned int operator()(unsigned int in_Range) {
    m_Seed = m_Seed * m_Multiplier + m_Increment;
    return m_Seed % in_Range;
  }
};

}

// GLOBAL: gl_00034
CSecondPasswdMgr* CSecondPasswdMgr::m_cpSelf = NULL;

// OFFSET: 0x0041C1DB
// FUNCTION: fn_00751
bool CSecondPasswdMgr::CheckFailCount(const DWORD in_dwAID) {
  std::map<DWORD, unsigned short>::iterator iter = m_FailCountMap.find(in_dwAID);
  if (iter == m_FailCountMap.end()) {
    m_FailCountMap.insert(std::make_pair(in_dwAID, 1));
    return false;
  }

  ++iter->second;
  if (3 <= iter->second) {
    m_FailCountMap.erase(iter);
    return true;
  }
  return false;
}

// OFFSET: 0x0041C386
// FUNCTION: fn_00753
bool CSecondPasswdMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CSecondPasswdMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0041C525
// FUNCTION: fn_00755
void CSecondPasswdMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0041C692
// FUNCTION: fn_00757
bool CSecondPasswdMgr::GetEnableSecondPW() {
  return m_bEnableSecondPW;
}

// OFFSET: 0x0041C696
// FUNCTION: fn_00758
bool CSecondPasswdMgr::GetMoveServerUser(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);

  std::list<DWORD>::iterator iter = std::find(m_MoveServerUserList.begin(), m_MoveServerUserList.end(), in_dwAID);
  if (iter == m_MoveServerUserList.end()) {
    return false;
  }

  m_MoveServerUserList.erase(iter);
  return true;
}

// OFFSET: 0x0041C6F6
// FUNCTION: fn_00759
bool CSecondPasswdMgr::GetRestrictSecondPW(const char* in_pszSecondPW) {
  NSyncObject sync(m_CS);

  if (std::find(m_RestrictSecondPWList.begin(), m_RestrictSecondPWList.end(), in_pszSecondPW) != m_RestrictSecondPWList.end()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0041C742
// FUNCTION: fn_00760
bool CSecondPasswdMgr::GetSecondPWNoCheckIP(const DWORD in_dwIP) {
  NSyncObject sync(m_CS);

  if (std::find(m_NoCheckIPList.begin(), m_NoCheckIPList.end(), in_dwIP) != m_NoCheckIPList.end()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0041C78E
// FUNCTION: fn_00761
bool CSecondPasswdMgr::GetUsedSecondPWNotAvail() {
  return m_bUsedSecondPWNotAvail;
}

// OFFSET: 0x0041C792
// FUNCTION: fn_00762
DWORD CSecondPasswdMgr::GetUserSeed(const DWORD in_dwAID, const bool in_bDelete) {
  NSyncObject sync(m_CS);
  DWORD dwSeed = 0;

  if (in_dwAID == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 404, "%s : in_dwAID is NULL.", "CSecondPasswdMgr::GetUserSeed");
  } else {
    std::map<DWORD, DWORD>::const_iterator iter = m_UserSeedList.find(in_dwAID);
    if (iter == m_UserSeedList.end()) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 412, "%s : Nothing UserSeedList. AID[%d]", "CSecondPasswdMgr::GetUserSeed", in_dwAID);
    } else {
      dwSeed = iter->second;
      if (in_bDelete == true) {
        m_UserSeedList.erase(iter);
      }
    }
  }
  return dwSeed;
}

// OFFSET: 0x0041CB3F
// FUNCTION: fn_00766
std::string MakeFormatString(const char* in_pFmt, ...) {
  char Buffer[2048 + 1] = {0};
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(Buffer, 2048, _TRUNCATE, in_pFmt, va);
  va_end(va);
  return Buffer;
}

// OFFSET: 0x0041CE4A
// FUNCTION: fn_00769
bool CSecondPasswdMgr::RandNumSeq(char* out_pBuffer, const int in_nBufSize, const DWORD in_dwSeed, const char* in_pKeyIdx, const int in_nIdxSize) {
  NSyncObject sync(m_CS);

  if (in_dwSeed == 0 || in_pKeyIdx == NULL || in_nIdxSize < 4) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "SecondPasswdMgr.cpp",
      330,
      "%s - Invalid Parameters. Seed(%d), KeyIdx(NULL), IdxSize(%d)",
      "CSecondPasswdMgr::RandNumSeq",
      in_dwSeed,
      in_nIdxSize
    );
    return false;
  }

  char Number[10] = {0};
  memcpy_s(Number, sizeof(Number), "0123456789", 10);

  std::random_shuffle(Number, Number + 10, CSecondPwdRandom(in_dwSeed));

  for (int i = 0; i < in_nIdxSize; ++i) {
    out_pBuffer[i] = Number[in_pKeyIdx[i] - '0'];
  }
  out_pBuffer[in_nIdxSize] = '\0';
  return true;
}

// OFFSET: 0x0041CF4D
// FUNCTION: fn_00770
bool CSecondPasswdMgr::SetMoveServerUser(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);

  std::list<DWORD>::iterator iter = std::find(m_MoveServerUserList.begin(), m_MoveServerUserList.end(), in_dwAID);
  if (iter != m_MoveServerUserList.end()) {
    return false;
  }

  m_MoveServerUserList.push_back(in_dwAID);
  return true;
}

// OFFSET: 0x0041CFAC
// FUNCTION: fn_00771
bool CSecondPasswdMgr::SetRestrictSecondPW(const char* in_pszSecondPW) {
  m_RestrictSecondPWList.push_back(std::string(in_pszSecondPW));
  return true;
}

// OFFSET: 0x0041D013
// FUNCTION: fn_00773
DWORD CSecondPasswdMgr::SetUserSeed(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);
  DWORD dwSeed = 0;

  if (in_dwAID == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 379, "%s : in_dwAID is NULL.", "CSecondPasswdMgr::SetUserSeed");
  } else {
    dwSeed = timeGetTime();
    std::map<DWORD, DWORD>::const_iterator iter = m_UserSeedList.find(in_dwAID);
    if (iter != m_UserSeedList.end()) {
      dwSeed = iter->second;
    } else {
      m_UserSeedList.insert(std::map<DWORD, DWORD>::value_type(in_dwAID, dwSeed));
    }
  }
  return dwSeed;
}
