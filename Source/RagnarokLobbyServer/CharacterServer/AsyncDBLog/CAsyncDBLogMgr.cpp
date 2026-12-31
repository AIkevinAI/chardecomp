#include "CAsyncDBLogMgr.h"

#include "CAsyncDBLogRecycleObjectPoolMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWorkPtr.h"
#include "work/CAsyncDBLog_CharacterCreate.h"

#include <new>
#include <utility>

// GLOBAL: gl_00093
CAsyncDBLogMgr* CAsyncDBLogMgr::m_cpSelf = NULL;

// OFFSET: 0x0041D77A
// FUNCTION: fn_00785
CAsyncDBLogMgr::CAsyncDBLogMgr(const unsigned int in_ThreadCnt) : NAsyncWorkMgr(in_ThreadCnt), m_pPoolMgr(NULL) {
  m_bOK = false;
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041D7C1
// FUNCTION: fn_00786
CAsyncDBLogMgr::~CAsyncDBLogMgr() {
  this->Destroy();
}

// OFFSET: 0x0041D811
// FUNCTION: fn_00788
void CAsyncDBLogMgr::CharacterCreate(
  const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const NIPAddr in_IPAddr
) {
  NAsyncWorkPtr work(m_pPoolMgr, CAsyncDBLog_CharacterCreate::m_pName);
  CAsyncDBLog_CharacterCreate* pWork = static_cast<CAsyncDBLog_CharacterCreate*>(work.m_pWork);
  if (pWork != NULL) {
    pWork->Init(in_AID, in_GID, in_CharName, in_IPAddr);
    this->Request(std::move(work));
  }
}

// OFFSET: 0x0041D8CB
// FUNCTION: fn_00789
bool CAsyncDBLogMgr::Create() {
  m_pPoolMgr = new (std::nothrow) CAsyncDBLogRecycleObjectPoolMgr();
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

// OFFSET: 0x0041D928
// FUNCTION: fn_00790
bool CAsyncDBLogMgr::CreateInstance(const unsigned int in_ThreadCnt) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAsyncDBLogMgr(in_ThreadCnt);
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

// FOLDED: fn_00845
void CAsyncDBLogMgr::Destroy() {
  if (m_pPoolMgr != NULL) {
    delete m_pPoolMgr;
    m_pPoolMgr = NULL;
  }
}

// OFFSET: 0x0041D996
// FUNCTION: fn_03476
void CAsyncDBLogMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
