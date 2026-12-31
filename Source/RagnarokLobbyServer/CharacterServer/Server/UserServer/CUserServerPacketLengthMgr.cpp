#include "CUserServerPacketLengthMgr.h"

#include <new>

// GLOBAL: gl_00053
CUserServerPacketLengthMgr* CUserServerPacketLengthMgr::m_cpSelf = NULL;

// OFFSET: 0x00422BB0
// FUNCTION: fn_01039
CUserServerPacketLengthMgr::CUserServerPacketLengthMgr() {
  m_bOK = true;
}

// OFFSET: 0x00422BE3
// FUNCTION: fn_01040
CUserServerPacketLengthMgr::~CUserServerPacketLengthMgr() {}

// OFFSET: 0x00422C30
// FUNCTION: fn_01042
bool CUserServerPacketLengthMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CUserServerPacketLengthMgr();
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

// OFFSET: 0x00422C9A
// FUNCTION: fn_03468
void CUserServerPacketLengthMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
