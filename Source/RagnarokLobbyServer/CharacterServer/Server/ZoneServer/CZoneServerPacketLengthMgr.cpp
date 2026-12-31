#include "CZoneServerPacketLengthMgr.h"

#include <new>

// GLOBAL: gl_00054
CZoneServerPacketLengthMgr* CZoneServerPacketLengthMgr::m_cpSelf = NULL;

// OFFSET: 0x00424855
// FUNCTION: fn_01123
CZoneServerPacketLengthMgr::CZoneServerPacketLengthMgr() {
  m_bOK = true;
}

// OFFSET: 0x00424888
// FUNCTION: fn_01124
CZoneServerPacketLengthMgr::~CZoneServerPacketLengthMgr() {}

// OFFSET: 0x004248D5
// FUNCTION: fn_01126
bool CZoneServerPacketLengthMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CZoneServerPacketLengthMgr();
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

// OFFSET: 0x0042493F
// FUNCTION: fn_03469
void CZoneServerPacketLengthMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
