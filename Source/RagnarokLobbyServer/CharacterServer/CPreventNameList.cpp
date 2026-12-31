#include "CPreventNameList.h"
#include <string.h>

// GLOBAL: gl_00102
CPreventNameList* CPreventNameList::m_cpSelf = NULL;

// OFFSET: 0x0040EB99
// FUNCTION: fn_00463
CPreventNameList::CPreventNameList() {
  m_nCount = 0;
  memset(m_szName, 0, sizeof(m_szName));
}

// OFFSET: 0x0040EBDD
// FUNCTION: fn_00464
int CPreventNameList::IsPreventName(const char* in_pName) {
  for (int i = 0; i < m_nCount; ++i) {
    if (strstr(in_pName, m_szName[i]) != NULL) {
      return 1;
    }
  }
  return 0;
}
