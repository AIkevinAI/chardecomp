#include "CLoginRequestMgr.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <string.h>

#include <new>

// GLOBAL: gl_00124
CLoginRequestMgr* CLoginRequestMgr::m_cpSelf = NULL;

// OFFSET: 0x00410613
// FUNCTION: fn_00513
CLoginRequestMgr::CLoginRequestMgr() {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// FOLDED: fn_00533
CLoginRequestMgr::~CLoginRequestMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004106B1
// FUNCTION: fn_00515
bool CLoginRequestMgr::Pop(const unsigned long in_AID, lcRequest* out_pRequest) {
  NSyncObject sync(m_CS);
  bool result = false;
  REQUESTCONTAINER::const_iterator iter = m_RequestContainer.find(in_AID);
  if (m_RequestContainer.end() != iter) {
    memcpy_s(out_pRequest, sizeof(lcRequest), &iter->second, sizeof(lcRequest));
    m_RequestContainer.erase(iter);
    result = true;
  }
  return result;
}

// OFFSET: 0x0041071F
// FUNCTION: fn_00516
bool CLoginRequestMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CLoginRequestMgr();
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

// OFFSET: 0x00410790
// FUNCTION: fn_00517
void CLoginRequestMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004107B2
// FUNCTION: fn_00518
void CLoginRequestMgr::Push(const unsigned long in_AID, const lcRequest& in_Request) {
  NSyncObject sync(m_CS);
  if (in_AID > 0 && in_AID < 299999999) {
    if (IsExist(in_AID) == true) {
      lcRequest request = in_Request;
      m_RequestContainer[in_AID] = request;
    } else {
      m_RequestContainer.insert(REQUESTCONTAINER::value_type(in_AID, in_Request));
    }
  }
}

// FOLDED: fn_00542
bool CLoginRequestMgr::IsExist(const unsigned long in_AID) {
  NSyncObject sync(m_CS);
  REQUESTCONTAINER::const_iterator iter = m_RequestContainer.find(in_AID);
  return m_RequestContainer.end() != iter;
}
