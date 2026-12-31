#include "IPInfoDB.h"

#include <new>

// GLOBAL: gl_00037
CIPInfoDB* CIPInfoDB::m_cpSelf = NULL;

// OFFSET: 0x0042F40C
// FUNCTION: fn_01581
bool CIPInfoDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CIPInfoDB();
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

// OFFSET: 0x0042F479
// FUNCTION: fn_01582
void CIPInfoDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
