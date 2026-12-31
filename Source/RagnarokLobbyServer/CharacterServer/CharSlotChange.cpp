#include "CharSlotChange.h"

#include <new>

// GLOBAL: gl_00055
CCharSlotChange* CCharSlotChange::m_cpSelf = NULL;

// OFFSET: 0x0041D6F5
// FUNCTION: fn_00783
bool CCharSlotChange::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharSlotChange();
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

// OFFSET: 0x0041D762
// FUNCTION: fn_00784
void CCharSlotChange::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
