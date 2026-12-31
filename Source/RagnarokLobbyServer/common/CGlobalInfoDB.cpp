#include "CGlobalInfoDB.h"

#include <new>

// GLOBAL: gl_00036
CGlobalInfoDB* CGlobalInfoDB::m_cpSelf = NULL;

// OFFSET: 0x0042F365
// FUNCTION: fn_01578
bool CGlobalInfoDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CGlobalInfoDB();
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

// OFFSET: 0x0042F3D4
// FUNCTION: fn_01579
void CGlobalInfoDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
