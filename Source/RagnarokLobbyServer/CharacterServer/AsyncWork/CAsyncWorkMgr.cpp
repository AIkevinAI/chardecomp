#include "CAsyncWorkMgr.h"

#include "CAsyncWorkRecycleObjectPoolMgr.h"

#include <new>

// GLOBAL: gl_00114
CAsyncWorkMgr* CAsyncWorkMgr::m_cpSelf = NULL;

// OFFSET: 0x0041E7FF
// FUNCTION: fn_00840
CAsyncWorkMgr::CAsyncWorkMgr(const unsigned int in_ThreadCnt) : NAsyncWorkMgr(in_ThreadCnt), m_pPoolMgr(NULL) {
  m_bOK = false;
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041E846
// FUNCTION: fn_00841
CAsyncWorkMgr::~CAsyncWorkMgr() {
  this->Destroy();
}

// OFFSET: 0x0041E896
// FUNCTION: fn_00843
bool CAsyncWorkMgr::Create() {
  m_pPoolMgr = new (std::nothrow) CAsyncWorkRecycleObjectPoolMgr();
  if (m_pPoolMgr == NULL) {
    return false;
  }
  if (!m_pPoolMgr->m_bOK) {
    delete m_pPoolMgr;
    m_pPoolMgr = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0041E8F3
// FUNCTION: fn_00844
bool CAsyncWorkMgr::CreateInstance(const unsigned int in_ThreadCnt) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAsyncWorkMgr(in_ThreadCnt);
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

// OFFSET: 0x0041E961
// FUNCTION: fn_00845
void CAsyncWorkMgr::Destroy() {
  if (m_pPoolMgr != NULL) {
    delete m_pPoolMgr;
    m_pPoolMgr = NULL;
  }
}

// OFFSET: 0x0041E977
// FUNCTION: fn_00846
void CAsyncWorkMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
