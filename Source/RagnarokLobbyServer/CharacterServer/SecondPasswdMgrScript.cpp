#include "SecondPasswdMgrScript.h"

#include "SecondPasswdMgr.h"

#include <stddef.h>

#include <string>

struct lua_State;

int fn_01192(lua_State* L, int idx);
int fn_01193(lua_State* L, int idx);
double fn_01232(lua_State* L, int idx);
const char* fn_01231(lua_State* L, int idx, size_t* len);
void fn_01201(lua_State* L, int b);
void fn_01209(lua_State* L, const char* s);

// OFFSET: 0x0041D1E7
// FUNCTION: fn_00777
int ScriptCommandSetEnableSecondPW(lua_State* L) {
  if (fn_01192(L, -1)) {
    CSecondPasswdMgr::m_cpSelf->m_bEnableSecondPW = static_cast<int>(fn_01232(L, -1)) > 0;
    fn_01201(L, 1);
    fn_01209(L, MakeFormatString("good").c_str());
  } else {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argument 1th is must number").c_str());
  }
  return 2;
}

// OFFSET: 0x0041D285
// FUNCTION: fn_00778
int ScriptCommandSetRestrictSecondPW(lua_State* L) {
  if (!fn_01193(L, -1)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argument 1th is must string").c_str());
  } else {
    std::string secondPW(fn_01231(L, -1, NULL));
    if (CSecondPasswdMgr::m_cpSelf->SetRestrictSecondPW(secondPW.c_str())) {
      fn_01201(L, 1);
      fn_01209(L, MakeFormatString("good").c_str());
    } else {
      fn_01201(L, 0);
      fn_01209(L, MakeFormatString("insert failed").c_str());
    }
  }
  return 2;
}

// OFFSET: 0x0041D380
// FUNCTION: fn_00779
int ScriptCommandSetSecondPWNoCheckIP(lua_State* L) {
  if (!fn_01193(L, -1)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argument 1th is must string").c_str());
  } else {
    std::string secondPW(fn_01231(L, -1, NULL));
    if (CSecondPasswdMgr::m_cpSelf->SetSecondPWNoCheckIP(secondPW.c_str())) {
      fn_01201(L, 1);
      fn_01209(L, MakeFormatString("good").c_str());
    } else {
      fn_01201(L, 0);
      fn_01209(L, MakeFormatString("insert failed").c_str());
    }
  }
  return 2;
}

// OFFSET: 0x0041D47B
// FUNCTION: fn_00780
int ScriptCommandSetUsedSecondPWNotAvail(lua_State* L) {
  if (fn_01192(L, -1)) {
    CSecondPasswdMgr::m_cpSelf->m_bUsedSecondPWNotAvail = static_cast<int>(fn_01232(L, -1)) > 0;
    fn_01201(L, 1);
    fn_01209(L, MakeFormatString("good").c_str());
  } else {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argument 1th is must number").c_str());
  }
  return 2;
}
