#include "SyncObject.h"

// OFFSET: 0x004277ED
// FUNCTION: fn_01298
SyncObject::SyncObject(CRITICAL_SECTION* in_pCS) : m_pCS(in_pCS) {
  EnterCriticalSection(m_pCS);
}

// OFFSET: 0x0042780D
// FUNCTION: fn_01299
SyncObject::~SyncObject() {
  LeaveCriticalSection(m_pCS);
}
