#include "CharacterLogDB.h"

#include "Character.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"

#include <stdio.h>

#include <new>

// GLOBAL: gl_00088
CCharacterLogDB* CCharacterLogDB::m_cpSelf = NULL;

// OFFSET: 0x0041BBB9
// FUNCTION: fn_00734
bool CCharacterLogDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharacterLogDB();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0041BC26
// FUNCTION: fn_00735
BOOL CCharacterLogDB::DeleteCharLog(int in_GID, int in_AID, const char* in_pCharName, const char* in_pIP) {
  NODBCSessionHandler handler(g_szCharacterLogDBName);

  char charName[24] = {0};
  _snprintf_s(charName, sizeof(charName), _TRUNCATE, "%s", in_pCharName);
  char ip[24] = {0};
  _snprintf_s(ip, sizeof(ip), _TRUNCATE, "%s", in_pIP);

  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(charName), 0, charName, 0, &cbString);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(ip), 0, ip, 0, &cbString);

  SQLRETURN ret = handler.ExecDirect("{call deleteCharLog( ?, ?, ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterLogDB.cpp", 100, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
    }
    return FALSE;
  }
  return TRUE;
}

// OFFSET: 0x0041BDC8
// FUNCTION: fn_00736
void CCharacterLogDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
