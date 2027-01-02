#include "CStartMapMgr.h"

#include "RagnarokLobbyServer/common/LuaAPI.h"
#include "RagnarokLobbyServer/common/NLuaState.h"

#include <windows.h>

#include <algorithm>
#include <new>
#include <vector>

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// GLOBAL: gl_00143
CStartMapMgr* CStartMapMgr::m_cpSelf = NULL;

// OFFSET: 0x0040F23A
// FUNCTION: fn_00481
CStartMapMgr::CStartMapMgr() : m_bOK(false), m_FileName("startmap.lua") {
  m_bOK = true;
}

// OFFSET: 0x0040F2CD
// FUNCTION: fn_00484
CStartMapMgr::~CStartMapMgr() {}

// OFFSET: 0x0040F369
// FUNCTION: fn_00486
bool CStartMapMgr::CreateInstance() {
  m_cpSelf = new (std::nothrow) CStartMapMgr();
  if (m_cpSelf != NULL && m_cpSelf->m_bOK && m_cpSelf->Init()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0040F3BF
// FUNCTION: fn_00487
void CStartMapMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040FC43
// FUNCTION: fn_00504
std::map<std::string, int> CreateStartJobMap() {
  std::map<std::string, int> jobs;
  jobs.insert(std::make_pair("NOVICE", 0));
  jobs.insert(std::make_pair("DO_SUMMONER", 4218));
  return jobs;
}

// OFFSET: 0x0040F3E1
// FUNCTION: fn_00488
int GetStartJob(const char* in_pJobName) {
  // GLOBAL: gl_00144
  static std::map<std::string, int> s_Jobs = CreateStartJobMap();

  std::map<std::string, int>::const_iterator iter = s_Jobs.find(in_pJobName);
  if (iter != s_Jobs.end()) {
    return iter->second;
  }
  return -1;
}

// OFFSET: 0x0040F464
// FUNCTION: fn_00489
std::pair<bool, const SStartMap*> CStartMapMgr::GetStartMap(int in_nJob) {
  std::pair<std::multimap<int, SStartMap>::iterator, std::multimap<int, SStartMap>::iterator> range = m_StartMaps.equal_range(in_nJob);
  if (m_StartMaps.end() == range.first) {
    return std::pair<bool, const SStartMap*>(false, NULL);
  }

  std::vector<const SStartMap*> startMaps;
  for (std::multimap<int, SStartMap>::iterator iter = range.first; iter != range.second; ++iter) {
    startMaps.push_back(&iter->second);
  }
  if (startMaps.size() > 1) {
    std::random_shuffle(startMaps.begin(), startMaps.end());
  }
  return std::pair<bool, const SStartMap*>(true, startMaps[0]);
}

// OFFSET: 0x0040F50E
// FUNCTION: fn_00490
void CStartMapMgr::SetStartMap(const char* in_pJobName, const char* in_pMapName, int in_xPos, int in_yPos, const char* in_pRestartMapName,
                               int in_restartXPos, int in_restartYPos) {
  int nJob = GetStartJob(in_pJobName);
  if (nJob == -1) {
    return;
  }

  SStartMap startMap;
  startMap.xPos = in_xPos;
  startMap.yPos = in_yPos;
  strncpy_s(startMap.mapname, in_pMapName, _TRUNCATE);
  startMap.restartXPos = in_restartXPos;
  startMap.restartYPos = in_restartYPos;
  strncpy_s(startMap.restartMapname, in_pRestartMapName, _TRUNCATE);
  m_StartMaps.insert(std::make_pair(nJob, startMap));
}

// OFFSET: 0x0040F5A5
// FUNCTION: fn_00491
std::string FormatLuaResult(const char* in_pFmt, ...) {
  char buffer[2049] = {0};
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf(buffer, sizeof(buffer) - 1, in_pFmt, va);
  va_end(va);
  return buffer;
}

// OFFSET: 0x0040F936
// FUNCTION: fn_00500
bool CStartMapMgr::Init() {
  if (this->Load() && !m_StartMaps.empty()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0040FE27
// FUNCTION: fn_00506
static int SetStartmap(lua_State* L) {
  if (!lua_isstring(L, -7)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 1st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -6)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 2nd is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -5)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 3rd is must number").c_str());
    return 2;
  }
  if (!lua_isstring(L, -4)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 4st is must string").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -3)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 5th is must number").c_str());
    return 2;
  }
  if (!lua_isnumber(L, -2)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 6th is must number").c_str());
    return 2;
  }
  if (!lua_isstring(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatLuaResult("argument 7th is must number").c_str());
    return 2;
  }

  std::string jobName = lua_tolstring(L, -7, NULL);
  int xPos = static_cast<int>(lua_tonumber(L, -6));
  int yPos = static_cast<int>(lua_tonumber(L, -5));
  std::string mapName = lua_tolstring(L, -4, NULL);
  int restartXPos = static_cast<int>(lua_tonumber(L, -3));
  int restartYPos = static_cast<int>(lua_tonumber(L, -2));
  std::string restartMapName = lua_tolstring(L, -1, NULL);

  CStartMapMgr::m_cpSelf->SetStartMap(jobName.c_str(), mapName.c_str(), xPos, yPos, restartMapName.c_str(), restartXPos, restartYPos);

  lua_pushboolean(L, true);
  lua_pushstring(L, FormatLuaResult("good").c_str());
  return 2;
}

// OFFSET: 0x0040FCAA
// FUNCTION: fn_00505
bool CStartMapMgr::Load() {
  NLuaState lua;
  if (!lua.isOK()) {
    return false;
  }

  luaL_openlibs(lua);
  lua_pushcclosure(lua, SetStartmap, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetStartmap");

  if (luaL_loadfile(lua, m_FileName.c_str()) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CStartMap", MB_OK);
    return false;
  }
  if (lua_pcall(lua, 0, 0, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CStartMap", MB_OK);
    return false;
  }

  lua_getfield(lua, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua, 0, 2, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CStartMap", MB_OK);
    return false;
  }
  if (!lua_isstring(lua, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CStartMap", MB_OK);
    return false;
  }
  if (!lua_toboolean(lua, -2)) {
    std::string error = std::string("error found :") + std::string(lua_tolstring(lua, -1, NULL));
    MessageBoxA(NULL, error.c_str(), "CAccountConfigMgr", MB_OK);
    return false;
  }
  return true;
}
