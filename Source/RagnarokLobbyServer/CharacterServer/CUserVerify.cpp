#include "CUserVerify.h"

#include "UserList.h"

#include <windows.h>

#include <new>

// GLOBAL: gl_00115
CUserVerify* CUserVerify::m_cpSelf = NULL;

// OFFSET: 0x0040C538
// FUNCTION: fn_00370
CUserVerify::CUserVerify() {
  m_bOK = true;
}

// OFFSET: 0x0040C577
// FUNCTION: fn_00371
CUserVerify::~CUserVerify() {}

// OFFSET: 0x0040C63C
// FUNCTION: fn_00374
bool CUserVerify::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CUserVerify();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0040C6A6
// FUNCTION: fn_00375
void CUserVerify::DeleteUserVerify(unsigned long in_AID) {
  m_UserVerifyMap.erase(in_AID);
}

// OFFSET: 0x0040C6B9
// FUNCTION: fn_00376
void CUserVerify::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040C6D1
// FUNCTION: fn_00377
std::pair<bool, unsigned long> CUserVerify::GetLastUpdateTime(unsigned long in_AID) {
  std::map<unsigned long, SUSER_VERIFY_DATA>::iterator iter = m_UserVerifyMap.find(in_AID);
  if (iter != m_UserVerifyMap.end()) {
    return std::pair<bool, unsigned long>(true, iter->second.m_dwLastUpdateTime);
  }
  return std::pair<bool, unsigned long>(false, 0);
}

// OFFSET: 0x0040C70C
// FUNCTION: fn_00378
void CUserVerify::Process() {
  DWORD dwCurTime = timeGetTime();
  std::multimap<unsigned long, unsigned long>::iterator iter = m_VerifyTimeMap.begin();
  while (iter != m_VerifyTimeMap.end()) {
    unsigned long dwVerifyTime = iter->first;
    unsigned long dwAID = iter->second;
    if (dwVerifyTime > dwCurTime) {
      break;
    }

    std::map<unsigned long, SUSER_VERIFY_DATA>::iterator userIter = m_UserVerifyMap.find(dwAID);
    if (userIter != m_UserVerifyMap.end()) {
      SUSER_VERIFY_DATA data = userIter->second;
      if (data.m_dwVerifyTime == dwVerifyTime) {
        CUserList::m_cpSelf->Delete(dwAID);
      }
    }

    iter = m_VerifyTimeMap.erase(iter);
  }
}

// OFFSET: 0x0040C79C
// FUNCTION: fn_00379
void CUserVerify::UpdateUserVerify(unsigned long in_AID, unsigned long in_VerifyTime) {
  SUSER_VERIFY_DATA data;
  data.m_dwAID = in_AID;
  data.m_dwVerifyTime = timeGetTime() + in_VerifyTime;
  data.m_dwLastUpdateTime = timeGetTime();
  m_UserVerifyMap[in_AID] = data;
  m_VerifyTimeMap.insert(std::make_pair(data.m_dwVerifyTime, in_AID));
}
