#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <string>

class CDatabase;

class NODBCHandler {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ CDatabase* m_cpDatabase;
  /* 000C */ SQLHSTMT m_hStmt;

  NODBCHandler(CDatabase& in_Database);
  virtual ~NODBCHandler();

  bool Init();
  SQLRETURN BindParameter(
    SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
    SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind
  );
  SQLRETURN ExecDirect(std::string in_Query);
  std::string GetErrorString();
};
