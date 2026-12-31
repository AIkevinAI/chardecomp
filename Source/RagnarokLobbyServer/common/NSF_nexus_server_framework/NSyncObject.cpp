#include "NSyncObject.h"

// OFFSET: 0x00437F89
// FUNCTION: fn_01879
NSyncObject::NSyncObject(CRITICAL_SECTION& in_CS) : m_CS(in_CS) {
  EnterCriticalSection(&m_CS);
}

// OFFSET: 0x00437FA9
// FUNCTION: fn_01880
NSyncObject::~NSyncObject() {
  LeaveCriticalSection(&m_CS);
}
