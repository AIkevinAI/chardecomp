#include "CharacterDB.h"

#include <new>

// GLOBAL: gl_00087
CCharacterDB* CCharacterDB::m_cpSelf = NULL;

// OFFSET: 0x0040A15C
// FUNCTION: fn_00316
bool CCharacterDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharacterDB();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x0040A288
// FUNCTION: fn_00318
void CCharacterDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
