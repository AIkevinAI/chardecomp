#pragma once

struct lua_State;

int ScriptCommandSetEnableSecondPW(lua_State* L);
int ScriptCommandSetRestrictSecondPW(lua_State* L);
int ScriptCommandSetSecondPWNoCheckIP(lua_State* L);
int ScriptCommandSetUsedSecondPWNotAvail(lua_State* L);
