#include "CAsyncDBLog_CharacterCreate.h"

#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"

#include <stdio.h>
#include <time.h>

const char* NIPAddrc(NIPAddr in_IPAddr);

// GLOBAL: gl_00083
const char* CAsyncDBLog_CharacterCreate::m_pName = "AsyncDBLog_CharacterCreate";

// OFFSET: 0x0041E3A5
// FUNCTION: fn_00828
CAsyncDBLog_CharacterCreate::CAsyncDBLog_CharacterCreate() : NAsyncWork(m_pName) {}

// OFFSET: 0x0041E5B7
// FUNCTION: fn_00837
void CAsyncDBLog_CharacterCreate::Init(
  const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const NIPAddr in_IPAddr
) {
  m_Time = _time32(NULL);
  m_AID = in_AID;
  m_GID = in_GID;
  m_CharName = in_CharName;
  m_IPAddr = in_IPAddr;
}

// OFFSET: 0x0041E621
// FUNCTION: fn_00838
void CAsyncDBLog_CharacterCreate::Reset() {}

// OFFSET: 0x0041E622
// FUNCTION: fn_00839
bool CAsyncDBLog_CharacterCreate::Process() {
  NODBCSessionHandler handler(g_szCharacterLogDBName);

  SQLINTEGER cbInt = 0;
  SQLINTEGER cbChar = SQL_NTS;

  char CharName[25] = {0};
  _snprintf_s(CharName, sizeof(CharName), _TRUNCATE, "%s", m_CharName.c_str());

  char IPAddr[25] = {0};
  _snprintf_s(IPAddr, sizeof(IPAddr), _TRUNCATE, "%s", NIPAddrc(m_IPAddr));

  SQLINTEGER Time = static_cast<SQLINTEGER>(this->GetTime());
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &Time, 0, &cbInt);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_AID, 0, &cbInt);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &m_GID, 0, &cbInt);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, CharName, 0, &cbChar);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, 24, 0, IPAddr, 0, &cbChar);

  SQLRETURN ret = handler.ExecDirect("{call usp_character_create( ?, ?, ?, ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret) {
    CCriticalErrorLog::m_cpSelf->WriteFmtAlways(
      "AsyncDBLog\\work\\CAsyncDBLog_CharacterCreate.cpp", 63, "%s", handler.GetErrorString().c_str()
    );
    handler.Disconnect();
  }

  return false;
}
