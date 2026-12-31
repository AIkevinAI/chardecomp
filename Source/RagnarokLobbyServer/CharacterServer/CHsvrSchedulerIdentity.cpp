#include "CHsvrSchedulerIdentity.h"

#include <new>

// GLOBAL: gl_00035
CHsvrSchedulerIdentity* CHsvrSchedulerIdentity::m_cpSelf = NULL;

// OFFSET: 0x0040B9D1
// FUNCTION: fn_00335
bool CHsvrSchedulerIdentity::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CHsvrSchedulerIdentity();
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

// OFFSET: 0x0040BA45
// FUNCTION: fn_00336
void CHsvrSchedulerIdentity::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040BA5D
// FUNCTION: fn_00337
unsigned int CHsvrSchedulerIdentity::Get() {
  const unsigned int identity = m_IdentityCnt;
  if (m_IdentityCnt >= 0xFFFFFFFF) {
    m_IdentityCnt = 3;
  } else {
    m_IdentityCnt = identity + 1;
  }
  return identity;
}
