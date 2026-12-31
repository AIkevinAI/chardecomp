#include "NLuaState.h"

#include <stddef.h>

// OFFSET: 0x00427343
// FUNCTION: fn_01279
NLuaState::NLuaState() : m_pLuaState(NULL), m_bOK(false) {
  if (this->Init()) {
    m_bOK = true;
  }
}

// OFFSET: 0x00427365
// FUNCTION: fn_01280
NLuaState::~NLuaState() {
  this->Destroy();
}
