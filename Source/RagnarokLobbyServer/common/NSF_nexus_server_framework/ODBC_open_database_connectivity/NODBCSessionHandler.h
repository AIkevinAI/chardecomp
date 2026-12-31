#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

class NODBCSessionObject;

class NODBCSessionHandler {
public:
  /* 0000 */ void* unknown_0000;
  /* 0004 */ bool m_bOK;
  /* 0008 */ NODBCSessionObject* m_cpODBCSessionObject;
  /* 000C */ SQLHSTMT m_hStmt;

  SQLRETURN BindCol(
    SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind
  );
  void Disconnect();
  SQLRETURN Fetch();
  SQLRETURN MoreResults();
  void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);
};
