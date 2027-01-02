#include "NLuaState.h"

#include "LuaAPI.h"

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

// OFFSET: 0x00427395
// FUNCTION: fn_01282
bool NLuaState::Init() {
  m_pLuaState = luaL_newstate();
  if (m_pLuaState == NULL) {
    return false;
  }
  return true;
}

// OFFSET: 0x004273A7
// FUNCTION: fn_01283
void NLuaState::Destroy() {
  if (m_pLuaState != NULL) {
    lua_close(m_pLuaState);
    m_pLuaState = NULL;
  }
}
