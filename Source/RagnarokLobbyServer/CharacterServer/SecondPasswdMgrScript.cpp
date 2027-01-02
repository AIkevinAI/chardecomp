#include "SecondPasswdMgrScript.h"

#include "SecondPasswdMgr.h"

#include "RagnarokLobbyServer/common/LuaAPI.h"

#include <string>

// OFFSET: 0x0041D1E7
// FUNCTION: fn_00777
int ScriptCommandSetEnableSecondPW(lua_State* L) {
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("argument 1th is must number").c_str());
    return 2;
  }

  if (CSecondPasswdMgr::m_cpSelf->SetEnableSecondPW(static_cast<int>(lua_tonumber(L, -1)) > 0) == true) {
    lua_pushboolean(L, 1);
    lua_pushstring(L, MakeFormatString("good").c_str());
  } else {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x0041D285
// FUNCTION: fn_00778
int ScriptCommandSetRestrictSecondPW(lua_State* L) {
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("argument 1th is must string").c_str());
    return 2;
  }

  std::string secondPW(lua_tolstring(L, -1, NULL));
  if (CSecondPasswdMgr::m_cpSelf->SetRestrictSecondPW(secondPW.c_str()) == true) {
    lua_pushboolean(L, 1);
    lua_pushstring(L, MakeFormatString("good").c_str());
  } else {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x0041D380
// FUNCTION: fn_00779
int ScriptCommandSetSecondPWNoCheckIP(lua_State* L) {
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("argument 1th is must string").c_str());
    return 2;
  }

  std::string secondPW(lua_tolstring(L, -1, NULL));
  if (CSecondPasswdMgr::m_cpSelf->SetSecondPWNoCheckIP(secondPW.c_str()) == true) {
    lua_pushboolean(L, 1);
    lua_pushstring(L, MakeFormatString("good").c_str());
  } else {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("insert failed").c_str());
  }
  return 2;
}

// OFFSET: 0x0041D47B
// FUNCTION: fn_00780
int ScriptCommandSetUsedSecondPWNotAvail(lua_State* L) {
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("argument 1th is must number").c_str());
    return 2;
  }

  if (CSecondPasswdMgr::m_cpSelf->SetUsedSecondPWNotAvail(static_cast<int>(lua_tonumber(L, -1)) > 0) == true) {
    lua_pushboolean(L, 1);
    lua_pushstring(L, MakeFormatString("good").c_str());
  } else {
    lua_pushboolean(L, 0);
    lua_pushstring(L, MakeFormatString("insert failed").c_str());
  }
  return 2;
}
