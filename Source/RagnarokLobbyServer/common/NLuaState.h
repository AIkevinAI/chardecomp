#pragma once

struct lua_State;

class NLuaState {
public:
  /* 0004 */ lua_State* m_pLuaState;
  /* 0008 */ bool m_bOK;

  virtual ~NLuaState();

  NLuaState();

  bool Init();
  void Destroy();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  // INLINED
  operator lua_State*() {
    return m_pLuaState;
  }
};
