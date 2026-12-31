#include "CAccountClientPacketLengthMgr.h"

#include <new>

// GLOBAL: gl_00052
CAccountClientPacketLengthMgr* CAccountClientPacketLengthMgr::m_cpSelf = NULL;

// OFFSET: 0x0041FD0B
// FUNCTION: fn_00912
CAccountClientPacketLengthMgr::CAccountClientPacketLengthMgr() {
  m_bOK = true;
}

// OFFSET: 0x0041FD47
// FUNCTION: fn_00913
CAccountClientPacketLengthMgr::~CAccountClientPacketLengthMgr() {}

// OFFSET: 0x0041FD94
// FUNCTION: fn_00915
bool CAccountClientPacketLengthMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAccountClientPacketLengthMgr();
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

// OFFSET: 0x0041FDFE
// FUNCTION: fn_03467
void CAccountClientPacketLengthMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
