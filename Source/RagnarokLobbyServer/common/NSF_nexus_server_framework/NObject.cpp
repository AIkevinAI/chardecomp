#include "NObject.h"

// GLOBAL: gl_00001
unsigned int NObject::m_LastID = 0;

// OFFSET: 0x004371DE
// FUNCTION: fn_01835
NObject::NObject() {
  m_MyID = ++m_LastID;
}

// OFFSET: 0x004371F5
// FUNCTION: fn_01836
NObject::~NObject() {}
