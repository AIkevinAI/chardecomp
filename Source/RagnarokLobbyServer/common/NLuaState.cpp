#include "NLuaState.h"

#include <stddef.h>

extern "C" lua_State* fn_01267();
extern "C" void fn_01979(lua_State*);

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

// OFFSET: 0x00427395
// FUNCTION: fn_01282
bool NLuaState::Init() {
  m_pLuaState = fn_01267();
  if (m_pLuaState == NULL) {
    return false;
  }
  return true;
}

// OFFSET: 0x004273A7
// FUNCTION: fn_01283
void NLuaState::Destroy() {
  if (m_pLuaState != NULL) {
    fn_01979(m_pLuaState);
    m_pLuaState = NULL;
  }
}
