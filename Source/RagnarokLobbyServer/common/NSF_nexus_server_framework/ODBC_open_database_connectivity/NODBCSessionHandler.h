#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <string>

class NODBCSessionObject;

class NODBCSessionHandler {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ NODBCSessionObject* m_cpODBCSessionObject;
  /* 000C */ SQLHSTMT m_hStmt;

  virtual ~NODBCSessionHandler();

  NODBCSessionHandler(const std::string in_Name);
  SQLRETURN BindCol(
    SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind
  );
  SQLRETURN BindParameter(
    SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
    SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind
  );
  void Disconnect();
  SQLRETURN ExecDirect(std::string in_Query);
  SQLRETURN Fetch();
  std::string GetErrorString();
  SQLRETURN MoreResults();
  void OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage);
};
