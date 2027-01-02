#pragma once

#include <stddef.h>

struct lua_State;

static const int LUA_GLOBALSINDEX = -10002;
static const int LUA_TBOOLEAN = 1;

extern "C" {
void lua_getfield(lua_State* L, int idx, const char* k);
int lua_isnumber(lua_State* L, int idx);
int lua_isstring(lua_State* L, int idx);
int lua_pcall(lua_State* L, int nargs, int nresults, int errfunc);
void lua_pushboolean(lua_State* L, int b);
void lua_pushcclosure(lua_State* L, int (*fn)(lua_State*), int n);
void lua_pushstring(lua_State* L, const char* s);
void lua_setfield(lua_State* L, int idx, const char* k);
int lua_toboolean(lua_State* L, int idx);
const char* lua_tolstring(lua_State* L, int idx, size_t* len);
double lua_tonumber(lua_State* L, int idx);
int lua_type(lua_State* L, int idx);
void luaL_openlibs(lua_State* L);
int luaL_loadfile(lua_State* L, const char* filename);
lua_State* luaL_newstate();
void lua_close(lua_State* L);
}
