#include "CharacterLogDB.h"

#include <new>

// GLOBAL: gl_00088
CCharacterLogDB* CCharacterLogDB::m_cpSelf = NULL;

// OFFSET: 0x0041BBB9
// FUNCTION: fn_00734
bool CCharacterLogDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharacterLogDB();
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

// OFFSET: 0x0041BDC8
// FUNCTION: fn_00736
void CCharacterLogDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
