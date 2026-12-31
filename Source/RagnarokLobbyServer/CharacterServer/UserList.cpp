#include "UserList.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <string.h>

#include <new>

// GLOBAL: gl_00126
CUserList* CUserList::m_cpSelf = NULL;

// OFFSET: 0x00410F14
// FUNCTION: fn_00532
CUserList::CUserList() {
  m_bOK = false;
  InitializeCriticalSection(&m_cs);
  m_bOK = true;
}

// OFFSET: 0x00410F4D
// FUNCTION: fn_00533
CUserList::~CUserList() {
  DeleteCriticalSection(&m_cs);
}

// OFFSET: 0x00411041
// FUNCTION: fn_00536
bool CUserList::Pop(const unsigned long in_AID, SUSER_DATA* out_pUserData) {
  NSyncObject sync(m_cs);
  bool result = false;
  std::map<unsigned long, SUSER_DATA>::const_iterator iter = m_UserMap.find(in_AID);
  if (m_UserMap.end() != iter) {
    memcpy_s(out_pUserData, sizeof(SUSER_DATA), &iter->second, sizeof(SUSER_DATA));
    m_UserMap.erase(iter);
    result = true;
  }
  return result;
}

// OFFSET: 0x004110B2
// FUNCTION: fn_00537
bool CUserList::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CUserList();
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

// OFFSET: 0x00411123
// FUNCTION: fn_00538
void CUserList::Delete(unsigned long in_AID) {
  NSyncObject sync(m_cs);
  std::map<unsigned long, SUSER_DATA>::iterator iter;
  iter = m_UserMap.find(in_AID);
  if (m_UserMap.end() != iter) {
    m_UserMap.erase(iter);
  }
}

// OFFSET: 0x00411179
// FUNCTION: fn_00539
void CUserList::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0041119B
// FUNCTION: fn_00540
bool CUserList::Get(const unsigned long in_AID, SUSER_DATA* out_pUserData) {
  NSyncObject sync(m_cs);
  bool result = false;
  std::map<unsigned long, SUSER_DATA>::const_iterator iter = m_UserMap.find(in_AID);
  if (m_UserMap.end() != iter) {
    memcpy_s(out_pUserData, sizeof(SUSER_DATA), &iter->second, sizeof(SUSER_DATA));
    result = true;
  }
  return result;
}

// OFFSET: 0x004111FF
// FUNCTION: fn_00541
void CUserList::Insert(const unsigned long in_AID, const SUSER_DATA& in_UserData) {
  NSyncObject sync(m_cs);
  if (in_AID > 0 && in_AID < 299999999) {
    if (IsExist(in_AID) == true) {
      SUSER_DATA userData = in_UserData;
      m_UserMap[in_AID] = userData;
    } else {
      m_UserMap.insert(std::map<unsigned long, SUSER_DATA>::value_type(in_AID, in_UserData));
    }
  }
}

// OFFSET: 0x00411294
// FUNCTION: fn_00542
bool CUserList::IsExist(const unsigned long in_AID) {
  NSyncObject sync(m_cs);
  std::map<unsigned long, SUSER_DATA>::const_iterator iter = m_UserMap.find(in_AID);
  return m_UserMap.end() != iter;
}
