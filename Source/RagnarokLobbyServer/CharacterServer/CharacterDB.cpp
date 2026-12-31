#include "CharacterDB.h"

#include "Character.h"
#include "CharInfo.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NDateTime.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"
#include <new>
#include <stdio.h>
#include <string.h>

// GLOBAL: gl_00087
CCharacterDB* CCharacterDB::m_cpSelf = NULL;

// OFFSET: 0x0040A029
// FUNCTION: fn_00315
bool CCharacterDB::CheckCharacterPassword(int in_AID, int in_Password) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Password, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call CheckCharacterPassword( ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 121, NULL);
      handler.Disconnect();
    }
    return false;
  }

  int result = 0;
  handler.BindCol(1, SQL_C_SLONG, &result, 0, &cbNumber);
  ret = handler.Fetch();
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 134, NULL);
      handler.Disconnect();
    }
    return false;
  }

  if (in_Password == -1 && result == 1) {
    return true;
  }
  if (result > 0) {
    return true;
  }
  return false;
}

// OFFSET: 0x0040A15C
// FUNCTION: fn_00316
bool CCharacterDB::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCharacterDB();
  if (m_cpSelf == NULL) {
    return false;
  }

  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  return true;
}

// OFFSET: 0x0040A1C9
// FUNCTION: fn_00317
BOOL CCharacterDB::DeleteCharInfo(int in_GID) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call DeleteCharInfo( ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 1602, NULL);
      handler.Disconnect();
    }
    return FALSE;
  }

  return TRUE;
}

// OFFSET: 0x0040A288
// FUNCTION: fn_00318
void CCharacterDB::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040A2A0
// FUNCTION: fn_00319
std::pair<bool, int> CCharacterDB::GetCharInfo(int in_AID, CCharInfoList& in_Characters, int in_Unused) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call usp_hsvr_chr_get3( ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 926, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
    }
    return std::make_pair(false, 0);
  }

  CHARINFO info = {0};
  TIMESTAMP_STRUCT timestamp = {0};
  SQLINTEGER cbString = SQL_NTS;
  SQLINTEGER cbTimestamp = SQL_NTS;

  handler.BindCol(1, SQL_C_SLONG, &info.GID, 0, &cbNumber);
  handler.BindCol(2, SQL_C_CHAR, info.charname, sizeof(info.charname), &cbString);
  handler.BindCol(3, SQL_C_SLONG, &info.job, 0, &cbNumber);
  handler.BindCol(4, SQL_C_SLONG, &info.clevel, 0, &cbNumber);
  handler.BindCol(5, SQL_C_SLONG, &info.sppoint, 0, &cbNumber);
  handler.BindCol(6, SQL_C_SBIGINT, &info.exp, 0, &cbNumber);
  handler.BindCol(7, SQL_C_SLONG, &info.jobpoint, 0, &cbNumber);
  handler.BindCol(8, SQL_C_SLONG, &info.Str, 0, &cbNumber);
  handler.BindCol(9, SQL_C_SLONG, &info.Agi, 0, &cbNumber);
  handler.BindCol(10, SQL_C_SLONG, &info.Vit, 0, &cbNumber);
  handler.BindCol(11, SQL_C_SLONG, &info.Int, 0, &cbNumber);
  handler.BindCol(12, SQL_C_SLONG, &info.Dex, 0, &cbNumber);
  handler.BindCol(13, SQL_C_SLONG, &info.Luk, 0, &cbNumber);
  handler.BindCol(14, SQL_C_SLONG, &info.hp, 0, &cbNumber);
  handler.BindCol(15, SQL_C_SLONG, &info.maxhp, 0, &cbNumber);
  handler.BindCol(16, SQL_C_SLONG, &info.sp, 0, &cbNumber);
  handler.BindCol(17, SQL_C_SLONG, &info.maxsp, 0, &cbNumber);
  handler.BindCol(18, SQL_C_SLONG, &info.AID, 0, &cbNumber);
  handler.BindCol(19, SQL_C_CHAR, info.mapname, sizeof(info.mapname), &cbString);
  handler.BindCol(20, SQL_C_SLONG, &info.xPos, 0, &cbNumber);
  handler.BindCol(21, SQL_C_SLONG, &info.yPos, 0, &cbNumber);
  handler.BindCol(22, SQL_C_SLONG, &info.unknown_0014, 0, &cbNumber);
  handler.BindCol(23, SQL_C_SLONG, &info.CharNum, 0, &cbNumber);
  handler.BindCol(24, SQL_C_SLONG, &info.speed, 0, &cbNumber);
  handler.BindCol(25, SQL_C_SLONG, &info.money, 0, &cbNumber);
  handler.BindCol(26, SQL_C_SBIGINT, &info.jobexp, 0, &cbNumber);
  handler.BindCol(27, SQL_C_SLONG, info.unknown_0038, 0, &cbNumber);
  handler.BindCol(28, SQL_C_SLONG, info.unknown_0038 + 4, 0, &cbNumber);
  handler.BindCol(29, SQL_C_SLONG, info.unknown_00F4, 0, &cbNumber);
  handler.BindCol(30, SQL_C_SLONG, &info.joblevel, 0, &cbNumber);
  handler.BindCol(31, SQL_C_SLONG, &info.bodystate, 0, &cbNumber);
  handler.BindCol(32, SQL_C_SLONG, &info.healthstate, 0, &cbNumber);
  handler.BindCol(33, SQL_C_SLONG, &info.restartXPos, 0, &cbNumber);
  handler.BindCol(34, SQL_C_SLONG, &info.restartYPos, 0, &cbNumber);
  handler.BindCol(35, SQL_C_CHAR, info.restartMapname, sizeof(info.restartMapname), &cbString);
  handler.BindCol(36, SQL_C_SLONG, &info.effectstate, 0, &cbNumber);
  handler.BindCol(37, SQL_C_SLONG, &info.head, 0, &cbNumber);
  handler.BindCol(38, SQL_C_SLONG, &info.weapon, 0, &cbNumber);
  handler.BindCol(39, SQL_C_SLONG, &info.accessory, 0, &cbNumber);
  handler.BindCol(40, SQL_C_SLONG, &info.headpalette, 0, &cbNumber);
  handler.BindCol(41, SQL_C_SLONG, &info.bodypalette, 0, &cbNumber);
  handler.BindCol(42, SQL_C_SLONG, &info.accessory2, 0, &cbNumber);
  handler.BindCol(43, SQL_C_SLONG, &info.accessory3, 0, &cbNumber);
  handler.BindCol(44, SQL_C_SLONG, &info.shield, 0, &cbNumber);
  handler.BindCol(45, SQL_C_TYPE_TIMESTAMP, &timestamp, 8, &cbTimestamp);
  handler.BindCol(46, SQL_C_SLONG, &info.unknown_0100, 0, &cbNumber);
  handler.BindCol(47, SQL_C_SLONG, &info.unknown_0104, 0, &cbNumber);
  handler.BindCol(48, SQL_C_SLONG, &info.unknown_0108, 0, &cbNumber);
  handler.BindCol(49, SQL_C_SLONG, &info.body, 0, &cbNumber);
  handler.BindCol(50, SQL_C_TINYINT, &info.sex, 0, &cbNumber);
  handler.BindCol(51, SQL_C_SLONG, &info.unknown_0110, 0, &cbNumber);

  const TIMESTAMP_STRUCT emptyTimestamp = {0};
  int count = 0;
  for (; count < g_ServerConfig.MaxUserSlot; ++count) {
    SecureZeroMemory(&info, sizeof(info));
    timestamp = emptyTimestamp;
    ret = handler.Fetch();
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      if (SQL_NO_DATA == ret) {
        break;
      }
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 1030, "AID(%d) %s", in_AID, handler.GetErrorString().c_str());
      handler.Disconnect();
      return std::make_pair(false, 0);
    }

    info.DeleteReservedDate = NDateTime(timestamp);
    in_Characters.push_back(info);
  }
  return std::make_pair(true, count);
}

// OFFSET: 0x0040AAEF
// FUNCTION: fn_00320
std::pair<bool, int> CCharacterDB::GetGrid(int in_GID) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  int result = 0;
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &result, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{ ? = call usp_chr_get_grid( ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 379, NULL);
      handler.Disconnect();
    }
    return std::make_pair(false, 0);
  }

  return std::make_pair(true, result);
}

// OFFSET: 0x0040ABE7
// FUNCTION: fn_00321
bool CCharacterDB::HasCharacterPasswordColumn() {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLRETURN ret = handler.ExecDirect("EXEC sp_columns @table_name = charinfo, @column_name  = CharPassword");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 89, NULL);
      handler.Disconnect();
    }
    return false;
  }

  ret = handler.Fetch();
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 100, NULL);
      handler.Disconnect();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0040ACB1
// FUNCTION: fn_00322
BOOL CCharacterDB::MakeCharInfo(CHARINFO& in_Info) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  char charName[24] = {0};
  char mapName[16] = {0};
  char restartMapName[16] = {0};
  _snprintf_s(charName, sizeof(charName), _TRUNCATE, "%s", in_Info.charname);
  _snprintf_s(mapName, sizeof(mapName), _TRUNCATE, "%s", in_Info.mapname);
  _snprintf_s(restartMapName, sizeof(restartMapName), _TRUNCATE, "%s", in_Info.restartMapname);

  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  int result = 0;
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &result, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(charName), 0, charName, 0, &cbString);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.AID, 0, &cbNumber);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(mapName), 0, mapName, 0, &cbString);
  handler.BindParameter(5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.xPos, 0, &cbNumber);
  handler.BindParameter(6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.yPos, 0, &cbNumber);
  handler.BindParameter(7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.CharNum, 0, &cbNumber);
  handler.BindParameter(8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.restartXPos, 0, &cbNumber);
  handler.BindParameter(9, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.restartYPos, 0, &cbNumber);
  handler.BindParameter(10, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(restartMapName), 0, restartMapName, 0, &cbString);
  handler.BindParameter(11, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.head, 0, &cbNumber);
  handler.BindParameter(12, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.headpalette, 0, &cbNumber);
  handler.BindParameter(13, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Info.job, 0, &cbNumber);
  handler.BindParameter(14, SQL_PARAM_INPUT, SQL_C_TINYINT, SQL_INTEGER, 0, 0, &in_Info.sex, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{ ? = call usp_MakeCharInfo_Tribe( ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?,?,? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 233, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
    }
    return FALSE;
  }

  while (SQL_NO_DATA != (ret = handler.MoreResults())) {
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 245, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
      return FALSE;
    }
  }

  return result > 0;
}

// OFFSET: 0x0040AFED
// FUNCTION: fn_00323
bool CCharacterDB::UpdateAccessibleMapInfo(int in_GID, const char* in_MapName, int in_X, int in_Y) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  char mapName[16] = {0};
  _snprintf_s(mapName, sizeof(mapName), _TRUNCATE, "%s", in_MapName);

  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(mapName), 0, mapName, 0, &cbString);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_X, 0, &cbNumber);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_Y, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call usp_chr_UpdateAccessibleMapInfo( ?, ?, ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 894, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
    }
    return false;
  }

  return true;
}

// OFFSET: 0x0040B164
// FUNCTION: fn_00324
int CCharacterDB::UpdateCharName(int in_GID, char* in_CharName) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  int result = -1;
  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &result, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, strlen(in_CharName), 0, in_CharName, 0, &cbString);

  SQLRETURN ret = handler.ExecDirect("{?=call usp_chr_update_charname2( ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 753, NULL);
      handler.Disconnect();
    }
    return 0;
  }

  while (handler.MoreResults() != SQL_NO_DATA) {
  }
  return result;
}

// OFFSET: 0x0040B27F
// FUNCTION: fn_00325
void CCharacterDB::UpdateCharNum(int in_GID, int in_CharNum) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_CharNum, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call UpdateCharNum( ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret) {
    handler.OutputErrorString("CharacterDB.cpp", 509, NULL);
    handler.Disconnect();
  }
}

// OFFSET: 0x0040B352
// FUNCTION: fn_00326
void CCharacterDB::UpdateCharStartMap(int in_GID) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call UpdateCharStartMap( ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret) {
    handler.OutputErrorString("CharacterDB.cpp", 483, NULL);
    handler.Disconnect();
  }
}

// OFFSET: 0x0040B40B
// FUNCTION: fn_00327
bool CCharacterDB::UpdateCharacterPassword(int in_AID, int in_Password, int in_NewPassword) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  SQLINTEGER cbNumber = 0;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_Password, 0, &cbNumber);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_NewPassword, 0, &cbNumber);

  SQLRETURN ret = handler.ExecDirect("{call UpdateCharacterPassword( ?, ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 165, NULL);
      handler.Disconnect();
    }
    return false;
  }

  int result = 0;
  handler.BindCol(1, SQL_C_SLONG, &result, 0, &cbNumber);
  ret = handler.Fetch();
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      handler.OutputErrorString("CharacterDB.cpp", 178, NULL);
      handler.Disconnect();
    }
    return false;
  }

  if (result > 0) {
    return true;
  }
  return false;
}

// OFFSET: 0x0040B54F
// FUNCTION: fn_00328
std::pair<bool, int> CCharacterDB::UpdateDeleteReservedDate(int in_AID, int in_GID, __time32_t in_Date) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  int result = 0;
  TIMESTAMP_STRUCT timestamp = NDateTime(in_Date);
  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbTimestamp = sizeof(timestamp);
  handler.BindParameter(1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &result, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_AID, 0, &cbNumber);
  handler.BindParameter(3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(4, SQL_PARAM_INPUT, SQL_C_TYPE_TIMESTAMP, SQL_TYPE_TIMESTAMP, 22, 0, &timestamp, sizeof(timestamp), &cbTimestamp);

  SQLRETURN ret = handler.ExecDirect("{ ? = call usp_chr_update_delrevdate_kor2( ?, ?, ? ) }");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    if (SQL_NO_DATA != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 421, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
    }
    return std::make_pair(false, -1);
  }

  while (SQL_NO_DATA != (ret = handler.MoreResults())) {
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("CharacterDB.cpp", 433, "%s", handler.GetErrorString().c_str());
      handler.Disconnect();
      return std::make_pair(false, -1);
    }
  }

  return std::make_pair(true, result);
}

// OFFSET: 0x0040B722
// FUNCTION: fn_00329
void CCharacterDB::UpdateMapName(int in_GID, const char* in_MapName) {
  NODBCSessionHandler handler(g_szCharacterDBName);

  char mapName[16] = {0};
  _snprintf_s(mapName, sizeof(mapName), _TRUNCATE, "%s", in_MapName);

  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  handler.BindParameter(1, SQL_PARAM_INPUT, SQL_C_LONG, SQL_INTEGER, 0, 0, &in_GID, 0, &cbNumber);
  handler.BindParameter(2, SQL_PARAM_INPUT, SQL_C_CHAR, SQL_VARCHAR, sizeof(mapName), 0, mapName, 0, &cbString);

  SQLRETURN ret = handler.ExecDirect("{call UpdateMapName( ?, ? )}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret && SQL_NO_DATA != ret) {
    handler.OutputErrorString("CharacterDB.cpp", 867, NULL);
    handler.Disconnect();
  }
}
