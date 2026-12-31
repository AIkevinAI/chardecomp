#include "IPInfoDB.h"

#include "CMapInfoList.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"

#include <windows.h>
#include <stdio.h>

#include <new>

// GLOBAL: gl_00037
CIPInfoDB* CIPInfoDB::m_cpSelf = NULL;

// OFFSET: 0x0042F40C
// FUNCTION: fn_01581
bool CIPInfoDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CIPInfoDB();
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

// OFFSET: 0x0042F479
// FUNCTION: fn_01582
void CIPInfoDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042F491
// FUNCTION: fn_01583
void CIPInfoDB::LoadMapInfo() {
  NODBCSessionHandler handler(g_szIPInfoDBName);

  SQLRETURN ret = handler.ExecDirect("SELECT * FROM MapInfo");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("IPInfoDB.cpp", 60, NULL);
      handler.Disconnect();
    }
    return;
  }

  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  SMAPINFO mapInfo;
  char mapName[50] = {0};
  handler.BindCol(1, SQL_C_SLONG, &mapInfo.ZSID, 0, &cbNumber);
  handler.BindCol(2, SQL_C_CHAR, mapName, sizeof(mapName), &cbString);
  handler.BindCol(3, SQL_C_SLONG, &mapInfo.unknown_0014, 0, &cbNumber);
  handler.BindCol(4, SQL_C_SLONG, &mapInfo.Type, 0, &cbNumber);

  while (true) {
    SecureZeroMemory(&mapInfo, sizeof(mapInfo));
    SecureZeroMemory(mapName, sizeof(mapName));

    ret = handler.Fetch();
    if (SQL_NO_DATA == ret) {
      break;
    }
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      handler.OutputErrorString("IPInfoDB.cpp", 91, NULL);
      handler.Disconnect();
      break;
    }

    _snprintf_s(mapInfo.MapName, sizeof(mapInfo.MapName), _TRUNCATE, "%s", mapName);
    CMapInfoList::m_cpSelf->Insert(mapInfo);
  }
}
