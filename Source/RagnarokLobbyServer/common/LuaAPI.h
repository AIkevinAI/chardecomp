#pragma once

#include <stddef.h>

struct lua_State;

static const int LUA_GLOBALSINDEX = -10002;
static const int LUA_TBOOLEAN = 1;

extern "C" {
void fn_01185(lua_State* L, int idx, const char* k);
int fn_01192(lua_State* L, int idx);
int fn_01193(lua_State* L, int idx);
int fn_01200(lua_State* L, int nargs, int nresults, int errfunc);
void fn_01201(lua_State* L, int b);
void fn_01202(lua_State* L, int (*fn)(lua_State*), int n);
void fn_01209(lua_State* L, const char* s);
void fn_01221(lua_State* L, int idx, const char* k);
int fn_01228(lua_State* L, int idx);
const char* fn_01231(lua_State* L, int idx, size_t* len);
double fn_01232(lua_State* L, int idx);
int fn_01236(lua_State* L, int idx);
void fn_01239(lua_State* L);
int fn_01265(lua_State* L, const char* filename);
}
