#include "CAccessibleMapInfoList.h"
#include "CZoneServerInfoList.h"
#include "SecondPasswdMgr.h"
#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/NLuaState.h"
#include "RagnarokLobbyServer/common/SyncObject.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <new>

static const int LUA_GLOBALSINDEX = -10002;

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
void fn_01239(lua_State* L);
int fn_01265(lua_State* L, const char* filename);
}

C_ASSERT(sizeof(SESCAPEINFO) == 0x24);
C_ASSERT(sizeof(SACCESSIBLEMAPINFO) == 0x14);
C_ASSERT(sizeof(CAccessibleMapInfoList) == 0x40);

// GLOBAL: gl_00145
CAccessibleMapInfoList* CAccessibleMapInfoList::m_cpSelf = NULL;

// OFFSET: 0x00401A9B
// FUNCTION: fn_00047
CAccessibleMapInfoList::CAccessibleMapInfoList() {
  m_bOK = true;
}

// OFFSET: 0x00401C06
// FUNCTION: fn_00053
CAccessibleMapInfoList::~CAccessibleMapInfoList() {}

// OFFSET: 0x00401C7B
// FUNCTION: fn_00055
bool CAccessibleMapInfoList::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAccessibleMapInfoList();
  if (m_cpSelf == NULL) {
    return false;
  }
  return true;
}

// OFFSET: 0x00401CC9
// FUNCTION: fn_00056
void CAccessibleMapInfoList::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00401CEB
// FUNCTION: fn_00057
std::pair<bool, SESCAPEINFO> CAccessibleMapInfoList::GetEscapeInfo(int in_Index) {
  SyncObject sync(&m_cs.m_cs);
  int nSize = m_EscapeList.size();
  if (in_Index >= 0 && in_Index < nSize) {
    return std::make_pair(true, m_EscapeList[in_Index]);
  }
  return std::make_pair(false, SESCAPEINFO());
}

// OFFSET: 0x00401DE5
// FUNCTION: fn_00058
std::pair<bool, std::string> CAccessibleMapInfoList::GetMapName(int in_Index) {
  int nSize = m_AccessibleMapList.size();
  if (in_Index >= 0 && in_Index < nSize) {
    return std::make_pair(true, m_AccessibleMapList[in_Index].MapName);
  }
  return std::make_pair(false, "no");
}

// OFFSET: 0x00401E4E
// FUNCTION: fn_00059
int CAccessibleMapInfoList::GetMapStatus(const char* in_pMapName) {
  SyncObject sync(&m_cs.m_cs);
  int nZSID = CMapInfoList::m_cpSelf->GetServerID(in_pMapName);
  if (nZSID != -1) {
    return CZoneServerInfoList::m_cpSelf->GetStatus(nZSID);
  }
  return -1;
}

// OFFSET: 0x00401EA8
// FUNCTION: fn_00060
bool CAccessibleMapInfoList::Init() {
  if (!LoadAccessibleMapListFromFile()) {
    return false;
  }
  return true;
}

// OFFSET: 0x00401EB3
// FUNCTION: fn_00061
void CAccessibleMapInfoList::InsertEscape(int in_ZSID, std::string in_MapName, int in_X, int in_Y) {
  if (in_ZSID == -1) {
    char buffer[256] = {0};
    sprintf(buffer, "No MapData on ipinfo DB in LoadAccessibleMapListFromFile :%s", in_MapName.c_str());
    MessageBoxA(NULL, buffer, "Need to Check", MB_OK);
  }

  SACCESSIBLEMAPINFO info;
  memcpy(info.MapName, in_MapName.c_str(), sizeof(info.MapName));
  info.Status = CZoneServerInfoList::m_cpSelf->GetStatus(in_ZSID);
  m_AccessibleMapList.push_back(info);
  m_EscapeList.push_back(SESCAPEINFO(in_ZSID, in_MapName, in_X, in_Y));
}

// OFFSET: 0x00401FD5
// FUNCTION: fn_00062
void CAccessibleMapInfoList::InsertJail(std::string in_MapName) {
  m_JailList.push_back(in_MapName);
}

// OFFSET: 0x00402005
// FUNCTION: fn_00063
bool CAccessibleMapInfoList::IsAccessible(int in_Index) {
  SyncObject sync(&m_cs.m_cs);
  std::pair<bool, std::string> mapName = GetMapName(in_Index);
  if (mapName.first) {
    return CZoneServerInfoList::m_cpSelf->IsAvailable(CMapInfoList::m_cpSelf->GetServerID(mapName.second.c_str()));
  }
  return false;
}

// OFFSET: 0x004020A6
// FUNCTION: fn_00064
bool CAccessibleMapInfoList::IsAccessible(const char* in_pMapName, int in_ZSID) {
  SyncObject sync(&m_cs.m_cs);
  if (IsJail(in_pMapName)) {
    return true;
  }
  return CZoneServerInfoList::m_cpSelf->IsAvailable(CMapInfoList::m_cpSelf->GetServerID(in_pMapName, in_ZSID));
}

// OFFSET: 0x0040211E
// FUNCTION: fn_00065
bool CAccessibleMapInfoList::IsJail(std::string in_MapName) {
  std::vector<std::string>::iterator it = std::find(m_JailList.begin(), m_JailList.end(), in_MapName);
  if (it == m_JailList.end()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0040215E
// FUNCTION: fn_00066
bool CAccessibleMapInfoList::LoadAccessibleMapListFromFile() {
  NLuaState luaState;
  bool result = false;
  if (!luaState.isOK()) {
    return result;
  }

  fn_01239(luaState);
  fn_01202(luaState, InsertEscape, 0);
  fn_01221(luaState, LUA_GLOBALSINDEX, "InsertEscape");
  fn_01202(luaState, InsertJail, 0);
  fn_01221(luaState, LUA_GLOBALSINDEX, "InsertJail");

  if (fn_01265(luaState, "AccessibleMaplist.lua") != 0) {
    MessageBoxA(NULL, fn_01231(luaState, -1, NULL), "CAccessibleMapInfoList", MB_OK);
    return result;
  }
  if (fn_01200(luaState, 0, 0, 0) != 0) {
    MessageBoxA(NULL, fn_01231(luaState, -1, NULL), "CAccessibleMapInfoList", MB_OK);
    return result;
  }

  fn_01185(luaState, LUA_GLOBALSINDEX, "main");
  if (fn_01200(luaState, 0, 2, 0) != 0) {
    MessageBoxA(NULL, fn_01231(luaState, -1, NULL), "CAccessibleMapInfoList", MB_OK);
    return result;
  }
  if (!fn_01193(luaState, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CAccessibleMapInfoList", MB_OK);
    return result;
  }
  if (!fn_01228(luaState, -2)) {
    std::string error = std::string("error found :") + std::string(fn_01231(luaState, -1, NULL));
    MessageBoxA(NULL, error.c_str(), "CAccessibleMapInfoList", MB_OK);
  } else {
    result = true;
  }
  return result;
}

// OFFSET: 0x004022E9
// FUNCTION: fn_00067
bool CAccessibleMapInfoList::UpdateStatus() {
  SyncObject sync(&m_cs.m_cs);
  for (std::vector<SACCESSIBLEMAPINFO>::iterator it = m_AccessibleMapList.begin(); it != m_AccessibleMapList.end(); ++it) {
    it->Status = GetMapStatus(it->MapName);
  }
  return true;
}

// OFFSET: 0x00402AEC
// FUNCTION: fn_00087
int CAccessibleMapInfoList::InsertEscape(lua_State* L) {
  if (!fn_01193(L, -3)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argment 1st is must string").c_str());
    return 2;
  }
  if (!fn_01192(L, -2)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argment 2nd is must number").c_str());
    return 2;
  }
  if (!fn_01192(L, -1)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argment 3rd is must number").c_str());
    return 2;
  }

  std::string mapName = fn_01231(L, -3, NULL);
  int zsid = CMapInfoList::m_cpSelf->GetServerID(mapName.c_str());
  int x = static_cast<int>(fn_01232(L, -2));
  int y = static_cast<int>(fn_01232(L, -1));
  InstanceCAccessibleMapInfoList()->InsertEscape(zsid, mapName, x, y);
  fn_01201(L, 1);
  fn_01209(L, MakeFormatString("good").c_str());
  return 2;
}

// OFFSET: 0x00402C91
// FUNCTION: fn_00088
int CAccessibleMapInfoList::InsertJail(lua_State* L) {
  if (!fn_01193(L, -1)) {
    fn_01201(L, 0);
    fn_01209(L, MakeFormatString("argment 1st is must string").c_str());
    return 2;
  }

  std::string mapName = fn_01231(L, -1, NULL);
  InstanceCAccessibleMapInfoList()->InsertJail(mapName);
  fn_01201(L, 1);
  fn_01209(L, MakeFormatString("good").c_str());
  return 2;
}

// OFFSET: 0x00414A36
// FUNCTION: fn_00655
std::vector<SACCESSIBLEMAPINFO> CAccessibleMapInfoList::GetAccessibleMapList() {
  return m_AccessibleMapList;
}
