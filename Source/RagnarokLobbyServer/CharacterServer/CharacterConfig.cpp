#include "CharacterConfig.h"
#include "CStringCrypt.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/LuaAPI.h"
#include "RagnarokLobbyServer/common/NLuaState.h"
#include "RagnarokLobbyServer/common/ThreadSafeBuffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <new>

// GLOBAL: gl_00153
static const char* s_pConfigFileName = "CharacterConfig.lua";

// GLOBAL: gl_00082
CCharacterConfig* CCharacterConfig::m_cpSelf = NULL;

// OFFSET: 0x00408FE0
// FUNCTION: fn_00291
CCharacterConfig::CCharacterConfig()
    : m_nCharDeleteDelaySecond(60), m_bGravityIndoorVer(false), m_bOutputCriticalLog(false), m_nDefaultMaxStoreCnt(300) {
  m_bOK = false;
  _snprintf_s(m_szFolderName, sizeof(m_szFolderName), _TRUNCATE, "%s", GetExecutableFolderName().c_str());
  if (Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0040913B
// FUNCTION: fn_00292
CCharacterConfig::~CCharacterConfig() {}

// OFFSET: 0x0040920C
// FUNCTION: fn_00294
bool CCharacterConfig::Create() {
  Open("character.config.txt");
  const std::pair<bool, std::string> result = InitDBPW();
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("CharacterConfig.cpp", 211, "%s", result.second.c_str());
    MessageBoxA(NULL, result.second.c_str(), "database password fail", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x004092B0
// FUNCTION: fn_00295
bool CCharacterConfig::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharacterConfig();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  if (!m_cpSelf->LoadConfigFile()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00409332
// FUNCTION: fn_00296
void CCharacterConfig::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040934A
// FUNCTION: fn_00297
int CCharacterConfig::GetCharacterDeleteDelaySecond(const NIPAddr in_IPAddr) {
  return m_nCharDeleteDelaySecond;
}

// OFFSET: 0x00409373
// FUNCTION: fn_00298
std::string CCharacterConfig::GetExecutableFolderName() {
  char szBuf[MAX_PATH] = {0};
  GetModuleFileNameA(NULL, szBuf, sizeof(szBuf) - 1);

  char* p = szBuf;
  int nSlashCount = 0;
  while (strchr(p, '\\') != NULL) {
    ++nSlashCount;
    p = strchr(p, '\\') + 1;
  }

  if (nSlashCount >= 4) {
    char* p2 = szBuf;
    for (int i = 1; i <= nSlashCount - 3; ++i) {
      p2 = strchr(p2, '\\') + 1;
    }
    _snprintf_s(szBuf, sizeof(szBuf), "%s", p2);
  }

  return szBuf;
}

// OFFSET: 0x00409451
// FUNCTION: fn_00299
std::pair<bool, std::string> CCharacterConfig::InitDBPW() {
  CStringCrypt crypt(0x0A5C0A01, 0x40B00502, 0x030ED253, "G1F2AEBJKNHLCD3IM");

  const char* gamePassword = GetInfo("GAME_DBPW");
  if (gamePassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->GAME_DBPW");
  }
  const std::pair<bool, std::string> gameResult = crypt.Decrypt(gamePassword);
  if (!gameResult.first) {
    return std::make_pair(false, gameResult.second + std::string("\n") + std::string("db password fail character.config.txt->GAME_DBPW"));
  }
  m_CharacterDBPW = gameResult.second;
  m_CharacterLogDBPW = gameResult.second;
  m_IPInfoDBPW = gameResult.second;
  m_GameDBPW1 = gameResult.second;
  m_GameDBPW2 = gameResult.second;
  m_GameDBPW3 = gameResult.second;

  const char* userPassword = GetInfo("USER_DBPW");
  if (userPassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->USER_DBPW");
  }
  const std::pair<bool, std::string> userResult = crypt.Decrypt(userPassword);
  if (!userResult.first) {
    return std::make_pair(false, userResult.second + std::string("\n") + std::string("db password fail character.config.txt->USER_DBPW"));
  }
  m_UserDBPW = userResult.second;

  const char* globalPassword = GetInfo("GLOBAL_DBPW");
  if (globalPassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->GLOBAL_DBPW");
  }
  const std::pair<bool, std::string> globalResult = crypt.Decrypt(globalPassword);
  if (!globalResult.first) {
    return std::make_pair(false, globalResult.second + std::string("\n") + std::string("db password fail character.config.txt->GLOBAL_DBPW"));
  }
  m_GlobalDBPW = globalResult.second;

  return std::make_pair(true, "good");
}

// OFFSET: 0x00409A0A
// FUNCTION: fn_00300
bool CCharacterConfig::LoadConfigFile() {
  NLuaState lua;
  if (!lua.isOK()) {
    return false;
  }

  luaL_openlibs(lua);
  lua_pushcclosure(lua, SetSecretScanSystemLogOutput, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetSecretScanSystemLogOutput");
  lua_pushcclosure(lua, GravityIndoorVer, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "GravityIndoorVer");
  lua_pushcclosure(lua, SetSecretScanSystemActive, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetSecretScanSystemActive");
  lua_pushcclosure(lua, SetSecretScanSystemServerCommunicationTimeOutSEC, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetSecretScanSystemServerCommunicationTimeOutSEC");
  lua_pushcclosure(lua, SetOutputCriticalLog, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetOutputCriticalLog");
  lua_pushcclosure(lua, SetDefaultMaxStoreCnt, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetDefaultMaxStoreCnt");
  lua_pushcclosure(lua, SetFatigue, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetFatigue");
  lua_pushcclosure(lua, TribeCharMakeBlock_Add, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "TribeCharMakeBlock_Add");

  if (luaL_loadfile(lua, s_pConfigFileName) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CAccountConfigMgr", MB_OK);
    return false;
  }
  if (lua_pcall(lua, 0, 0, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CAccountConfigMgr", MB_OK);
    return false;
  }

  lua_getfield(lua, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua, 0, 2, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CAccountConfigMgr", MB_OK);
    return false;
  }

  if (!lua_isstring(lua, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CAccountConfigMgr", MB_OK);
    return false;
  }
  if (!lua_toboolean(lua, -2)) {
    const std::string message = std::string("error found :") + std::string(lua_tolstring(lua, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CAccountConfigMgr", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x00409C44
// FUNCTION: fn_00301
void CCharacterConfig::Open(const char* pszScript) {
  CInfoScript::Open(pszScript);

  const char* pInfo = GetInfo("CHARACTER_DELETE_DELAY_SECOND");
  if (pInfo != NULL) {
    m_nCharDeleteDelaySecond = atoi(pInfo);
  }
}

// OFFSET: 0x00409C71
// FUNCTION: fn_00302
int CCharacterConfig::GravityIndoorVer(lua_State* L) {
  if (lua_type(L, -1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must boolean"));
    return 2;
  }

  m_cpSelf->m_bGravityIndoorVer = lua_toboolean(L, -1) != 0;
  lua_pushboolean(L, true);
  lua_pushstring(L, FormatText("good"));
  return 2;
}

// OFFSET: 0x00409CDF
// FUNCTION: fn_00303
int CCharacterConfig::SetDefaultMaxStoreCnt(lua_State* L) {
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must number"));
    return 2;
  }

  m_cpSelf->m_nDefaultMaxStoreCnt = static_cast<int>(lua_tonumber(L, -1));
  lua_pushboolean(L, true);
  lua_pushstring(L, "good");
  return 2;
}

// OFFSET: 0x00409D46
// FUNCTION: fn_00304
int CCharacterConfig::SetFatigue(lua_State* L) {
  if (lua_type(L, 1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must boolean"));
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, "good");
  return 2;
}

// OFFSET: 0x00409D96
// FUNCTION: fn_00305
int CCharacterConfig::SetOutputCriticalLog(lua_State* L) {
  if (lua_type(L, -1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must boolean"));
    return 2;
  }

  m_cpSelf->m_bOutputCriticalLog = lua_toboolean(L, -1) != 0;
  lua_pushboolean(L, true);
  lua_pushstring(L, FormatText("good"));
  return 2;
}

// OFFSET: 0x00409E04
// FUNCTION: fn_00306
int CCharacterConfig::SetSecretScanSystemActive(lua_State* L) {
  if (lua_type(L, -1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1rd is must boolean"));
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, FormatText("good"));
  return 2;
}

// OFFSET: 0x00409E4B
// FUNCTION: fn_00307
int CCharacterConfig::SetSecretScanSystemLogOutput(lua_State* L) {
  if (lua_type(L, -1) != LUA_TBOOLEAN) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 3rd is must number"));
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, FormatText("good"));
  return 2;
}

// OFFSET: 0x00409E92
// FUNCTION: fn_00308
int CCharacterConfig::SetSecretScanSystemServerCommunicationTimeOutSEC(lua_State* L) {
  if (!lua_isnumber(L, -1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must number"));
    return 2;
  }

  lua_tonumber(L, -1);
  lua_pushboolean(L, true);
  lua_pushstring(L, FormatText("good"));
  return 2;
}

// OFFSET: 0x00409EF0
// FUNCTION: fn_00309
int CCharacterConfig::TribeCharMakeBlock_Add(lua_State* L) {
  if (!lua_isnumber(L, 1)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, FormatText("argument 1st is must number"));
    return 2;
  }

  lua_pushboolean(L, true);
  lua_pushstring(L, "good");
  return 2;
}
