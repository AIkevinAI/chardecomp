#include "RagnarokLobbyServer/common/Network.h"
#include "SecondPasswdMgr.h"
#include "SecondPasswdMgrScript.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/LuaAPI.h"
#include "RagnarokLobbyServer/common/NLuaState.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCHandler.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <new>

namespace {

class CSecondPwdRandom {
public:
  /* 0004 */ unsigned int m_Seed;
  /* 0008 */ unsigned int m_Multiplier;
  /* 000C */ unsigned int m_Increment;

  // OFFSET: 0x0041C09D
  // FUNCTION: fn_00748
  virtual ~CSecondPwdRandom() {}

  // INLINED
  CSecondPwdRandom(unsigned int in_Seed) : m_Seed(in_Seed), m_Multiplier(0x3498), m_Increment(0x881234) {}

  // INLINED
  unsigned int operator()(unsigned int in_Range) {
    m_Seed = m_Seed * m_Multiplier + m_Increment;
    return m_Seed % in_Range;
  }
};

}

// GLOBAL: gl_00034
CSecondPasswdMgr* CSecondPasswdMgr::m_cpSelf = NULL;

// OFFSET: 0x0041BF32
// FUNCTION: fn_00743
CSecondPasswdMgr::CSecondPasswdMgr() : m_bEnableSecondPW(false), m_bUsedSecondPWNotAvail(false) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0041C020
// FUNCTION: fn_00747
CSecondPasswdMgr::~CSecondPasswdMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0041C0C4
// FUNCTION: fn_00750
std::pair<bool, int> CSecondPasswdMgr::AvailSecondPW(DWORD in_dwAID) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_avail_secondpw( ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 662, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041C1DB
// FUNCTION: fn_00751
bool CSecondPasswdMgr::CheckFailCount(const DWORD in_dwAID) {
  std::map<DWORD, unsigned short>::iterator iter = m_FailCountMap.find(in_dwAID);
  if (iter == m_FailCountMap.end()) {
    m_FailCountMap.insert(std::make_pair(in_dwAID, 1));
    return false;
  }

  ++iter->second;
  if (3 <= iter->second) {
    m_FailCountMap.erase(iter);
    return true;
  }
  return false;
}

// OFFSET: 0x0041C23B
// FUNCTION: fn_00752
std::pair<bool, int> CSecondPasswdMgr::ConfirmSecondPW(DWORD in_dwAID, char* in_pszSecondPW) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;
  SQLINTEGER length = SQL_NTS;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);
  db.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, strlen(in_pszSecondPW), 0, in_pszSecondPW, 0, &length);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_secondpw_confirm( ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 513, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041C386
// FUNCTION: fn_00753
bool CSecondPasswdMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CSecondPasswdMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0041C3DA
// FUNCTION: fn_00754
std::pair<bool, int> CSecondPasswdMgr::DeleteSecondPW(DWORD in_dwAID, char* in_pszSecondPW) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;
  SQLINTEGER length = SQL_NTS;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);
  db.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, strlen(in_pszSecondPW), 0, in_pszSecondPW, 0, &length);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_delete_secondpw( ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 592, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041C525
// FUNCTION: fn_00755
void CSecondPasswdMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0041C547
// FUNCTION: fn_00756
std::pair<bool, int> CSecondPasswdMgr::EditSecondPW(DWORD in_dwAID, char* in_pszSecondPW) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;
  SQLINTEGER length = SQL_NTS;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);
  db.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, strlen(in_pszSecondPW), 0, in_pszSecondPW, 0, &length);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_edit_secondpw( ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 628, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041C692
// FUNCTION: fn_00757
bool CSecondPasswdMgr::GetEnableSecondPW() {
  return m_bEnableSecondPW;
}

// OFFSET: 0x0041C696
// FUNCTION: fn_00758
bool CSecondPasswdMgr::GetMoveServerUser(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);

  std::list<DWORD>::iterator iter = std::find(m_MoveServerUserList.begin(), m_MoveServerUserList.end(), in_dwAID);
  if (iter == m_MoveServerUserList.end()) {
    return false;
  }

  m_MoveServerUserList.erase(iter);
  return true;
}

// OFFSET: 0x0041C6F6
// FUNCTION: fn_00759
bool CSecondPasswdMgr::GetRestrictSecondPW(const char* in_pszSecondPW) {
  NSyncObject sync(m_CS);

  std::vector<std::string>::iterator iter = std::find(m_RestrictSecondPWList.begin(), m_RestrictSecondPWList.end(), in_pszSecondPW);
  if (iter != m_RestrictSecondPWList.end()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0041C742
// FUNCTION: fn_00760
bool CSecondPasswdMgr::GetSecondPWNoCheckIP(const DWORD in_dwIP) {
  NSyncObject sync(m_CS);

  if (std::find(m_NoCheckIPList.begin(), m_NoCheckIPList.end(), in_dwIP) != m_NoCheckIPList.end()) {
    return true;
  }
  return false;
}

// OFFSET: 0x0041C78E
// FUNCTION: fn_00761
bool CSecondPasswdMgr::GetUsedSecondPWNotAvail() {
  return m_bUsedSecondPWNotAvail;
}

// OFFSET: 0x0041C792
// FUNCTION: fn_00762
DWORD CSecondPasswdMgr::GetUserSeed(const DWORD in_dwAID, const bool in_bDelete) {
  NSyncObject sync(m_CS);
  DWORD dwSeed = 0;

  if (in_dwAID == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 404, "%s : in_dwAID is NULL.", "CSecondPasswdMgr::GetUserSeed");
  } else {
    std::map<DWORD, DWORD>::const_iterator iter = m_UserSeedList.find(in_dwAID);
    if (iter == m_UserSeedList.end()) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 412, "%s : Nothing UserSeedList. AID[%d]", "CSecondPasswdMgr::GetUserSeed", in_dwAID);
    } else {
      dwSeed = iter->second;
      if (in_bDelete == true) {
        m_UserSeedList.erase(iter);
      }
    }
  }
  return dwSeed;
}

// OFFSET: 0x0041C844
// FUNCTION: fn_00763
std::pair<bool, int> CSecondPasswdMgr::GetUserStatusInfo(DWORD in_dwAID) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_get_user_status_info(?) }");
  if (SQL_NO_DATA == ret) {
    return std::make_pair(true, -1);
  }
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 476, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041C96E
// FUNCTION: fn_00764
bool CSecondPasswdMgr::Init() {
  if (!this->LoadScript()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0041C979
// FUNCTION: fn_00765
bool CSecondPasswdMgr::LoadScript() {
  NLuaState lua;
  if (!lua.isOK()) {
    return false;
  }

  luaL_openlibs(lua);
  lua_pushcclosure(lua, ScriptCommandSetRestrictSecondPW, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetRestrictSecondPW");
  lua_pushcclosure(lua, ScriptCommandSetSecondPWNoCheckIP, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetSecondPWNoCheckIP");
  lua_pushcclosure(lua, ScriptCommandSetEnableSecondPW, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetEnableSecondPW");
  lua_pushcclosure(lua, ScriptCommandSetUsedSecondPWNotAvail, 0);
  lua_setfield(lua, LUA_GLOBALSINDEX, "SetUsedSecondPWNotAvail");

  if (luaL_loadfile(lua, "SecondpwConfig.lua") != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CSecondPasswdMgr", MB_OK);
    return false;
  }
  if (lua_pcall(lua, 0, 0, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CSecondPasswdMgr", MB_OK);
    return false;
  }

  lua_getfield(lua, LUA_GLOBALSINDEX, "main");
  if (lua_pcall(lua, 0, 2, 0) != 0) {
    MessageBoxA(NULL, lua_tolstring(lua, -1, NULL), "CSecondPasswdMgr", MB_OK);
    return false;
  }

  if (!lua_isstring(lua, -1)) {
    MessageBoxA(NULL, "second return value is not string...", "CSecondPasswdMgr", MB_OK);
    return false;
  }
  if (!lua_toboolean(lua, -2)) {
    const std::string message = std::string("error found :") + std::string(lua_tolstring(lua, -1, NULL));
    MessageBoxA(NULL, message.c_str(), "CSecondPasswdMgr", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x0041CB3F
// FUNCTION: fn_00766
std::string MakeFormatString(const char* in_pFmt, ...) {
  char Buffer[2048 + 1] = {0};
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(Buffer, 2048, _TRUNCATE, in_pFmt, va);
  va_end(va);
  return Buffer;
}

// OFFSET: 0x0041CBB4
// FUNCTION: fn_00767
std::pair<bool, int> CSecondPasswdMgr::MakeSecondPW(DWORD in_dwAID, char* in_pszSecondPW, bool in_bEnable) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;
  SQLINTEGER length = SQL_NTS;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);
  db.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, strlen(in_pszSecondPW), 0, in_pszSecondPW, 0, &length);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_make_secondpw( ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 555, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041CCFF
// FUNCTION: fn_00768
std::pair<bool, int> CSecondPasswdMgr::NotAvailSecondPW(DWORD in_dwAID, char* in_pszSecondPW) {
  NSyncObject sync(m_CS);
  NODBCHandler db(*this);
  SQLINTEGER indicator = 0;
  int result = 0;
  SQLINTEGER length = SQL_NTS;

  db.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &indicator);
  db.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_dwAID, 0, &indicator);
  db.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_CHAR, strlen(in_pszSecondPW), 0, in_pszSecondPW, 0, &length);

  SQLRETURN ret = db.ExecDirect("{ ? = call usp_not_avail_secondpw( ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 699, "%s", db.GetErrorString().c_str());
    return std::make_pair(false, 0);
  }
  return std::make_pair(true, result);
}

// OFFSET: 0x0041CE4A
// FUNCTION: fn_00769
bool CSecondPasswdMgr::RandNumSeq(char* out_pBuffer, const int in_nBufSize, const DWORD in_dwSeed, const char* in_pKeyIdx, const int in_nIdxSize) {
  NSyncObject sync(m_CS);

  if (in_dwSeed == 0 || in_pKeyIdx == NULL || in_nIdxSize < 4) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "SecondPasswdMgr.cpp",
      330,
      "%s - Invalid Parameters. Seed(%d), KeyIdx(NULL), IdxSize(%d)",
      "CSecondPasswdMgr::RandNumSeq",
      in_dwSeed,
      in_nIdxSize
    );
    return false;
  }

  char Number[10] = {0};
  memcpy_s(Number, sizeof(Number), "0123456789", 10);

  std::random_shuffle(Number, Number + 10, CSecondPwdRandom(in_dwSeed));

  for (int i = 0; i < in_nIdxSize; ++i) {
    out_pBuffer[i] = Number[in_pKeyIdx[i] - '0'];
  }
  out_pBuffer[in_nIdxSize] = '\0';
  return true;
}

// OFFSET: 0x0041CF4D
// FUNCTION: fn_00770
bool CSecondPasswdMgr::SetMoveServerUser(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);

  std::list<DWORD>::iterator iter = std::find(m_MoveServerUserList.begin(), m_MoveServerUserList.end(), in_dwAID);
  if (iter != m_MoveServerUserList.end()) {
    return false;
  }

  m_MoveServerUserList.push_back(in_dwAID);
  return true;
}

// OFFSET: 0x0041CFAC
// FUNCTION: fn_00771
bool CSecondPasswdMgr::SetRestrictSecondPW(const char* in_pszSecondPW) {
  m_RestrictSecondPWList.push_back(std::string(in_pszSecondPW));
  return true;
}

// OFFSET: 0x0041CFE9
// FUNCTION: fn_00772
bool CSecondPasswdMgr::SetSecondPWNoCheckIP(const char* in_pszIP) {
  m_NoCheckIPList.push_back(CNetwork::m_cpSelf->GetDWORDIP(in_pszIP));
  return true;
}

// OFFSET: 0x0041D013
// FUNCTION: fn_00773
DWORD CSecondPasswdMgr::SetUserSeed(const DWORD in_dwAID) {
  NSyncObject sync(m_CS);
  if (in_dwAID == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("SecondPasswdMgr.cpp", 379, "%s : in_dwAID is NULL.", "CSecondPasswdMgr::SetUserSeed");
    return 0;
  }

  DWORD dwSeed = timeGetTime();
  std::map<DWORD, DWORD>::const_iterator iter = m_UserSeedList.find(in_dwAID);
  if (iter != m_UserSeedList.end()) {
    return iter->second;
  }

  m_UserSeedList.insert(std::make_pair(in_dwAID, dwSeed));
  return dwSeed;
}
