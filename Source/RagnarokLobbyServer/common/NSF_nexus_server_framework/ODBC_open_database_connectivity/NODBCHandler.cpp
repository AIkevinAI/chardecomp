#include "NODBCHandler.h"

#include "RagnarokLobbyServer/common/Database.h"

// OFFSET: 0x0044599B
// FUNCTION: fn_01895
NODBCHandler::NODBCHandler(CDatabase& in_Database) : m_cpDatabase(&in_Database), m_hStmt(SQL_NULL_HSTMT) {
  m_bOK = false;
  if (this->Init()) {
    m_bOK = true;
  }
}

// OFFSET: 0x004459C9
// FUNCTION: fn_01896
NODBCHandler::~NODBCHandler() {
  if (m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
    m_hStmt = SQL_NULL_HSTMT;
  }
}

// OFFSET: 0x00445A0F
// FUNCTION: fn_01898
SQLRETURN NODBCHandler::BindParameter(
  SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
  SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind
) {
  return SQLBindParameter(
    m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize, in_DecimalDigits, in_ParameterValue, in_BufferLength,
    in_StrLen_or_Ind
  );
}

// OFFSET: 0x00445A39
// FUNCTION: fn_01899
SQLRETURN NODBCHandler::ExecDirect(std::string in_Query) {
  return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// OFFSET: 0x00445A79
// FUNCTION: fn_01900
std::string NODBCHandler::GetErrorString() {
  if (m_hStmt == SQL_NULL_HSTMT) {
    return "unknown";
  }

  SQLCHAR state[64] = {0};
  SQLCHAR message[1024] = {0};
  SQLINTEGER nativeError = 0;
  std::string result;

  for (int i = 1; i < 10; ++i) {
    SQLRETURN ret = SQLGetDiagRec(SQL_HANDLE_STMT, m_hStmt, i, state, &nativeError, message, sizeof(message), NULL);
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      break;
    }
    result += std::string(reinterpret_cast<char*>(message));
  }

  return result;
}

// OFFSET: 0x00445BCE
// FUNCTION: fn_01901
bool NODBCHandler::Init() {
  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, m_cpDatabase->m_hDbc, &m_hStmt);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    return false;
  }
  return true;
}
