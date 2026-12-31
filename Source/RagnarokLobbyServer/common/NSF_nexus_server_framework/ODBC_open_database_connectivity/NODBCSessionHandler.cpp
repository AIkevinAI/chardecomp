#include "NODBCSessionHandler.h"

#include "NODBCSessionMgr.h"
#include "NODBCSessionObject.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

#include <string.h>

// OFFSET: 0x00436D81
// FUNCTION: fn_01826
NODBCSessionHandler::NODBCSessionHandler(const std::string in_Name) : m_cpODBCSessionObject(NULL), m_hStmt(SQL_NULL_HSTMT) {
  m_bOK = false;
  m_cpODBCSessionObject = NODBCSessionMgr::m_cpSelf->GetSession(in_Name);
  if (m_cpODBCSessionObject != NULL) {
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, m_cpODBCSessionObject->m_hDbc, &m_hStmt);
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      return;
    }
  }
  m_bOK = true;
}

// OFFSET: 0x00436E0A
// FUNCTION: fn_01827
NODBCSessionHandler::~NODBCSessionHandler() {
  if (m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
    m_hStmt = SQL_NULL_HSTMT;
  }
  if (m_cpODBCSessionObject != NULL) {
    NODBCSessionMgr::m_cpSelf->ReleaseSession(m_cpODBCSessionObject);
    m_cpODBCSessionObject = NULL;
  }
}

// OFFSET: 0x00436E68
// FUNCTION: fn_01829
SQLRETURN NODBCSessionHandler::BindCol(
  SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind
) {
  return SQLBindCol(m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
}

// FOLDED: fn_01898
SQLRETURN NODBCSessionHandler::BindParameter(
  SQLUSMALLINT in_ParameterNumber, SQLSMALLINT in_InputOutputType, SQLSMALLINT in_ValueType, SQLSMALLINT in_ParameterType, SQLUINTEGER in_ColumnSize,
  SQLSMALLINT in_DecimalDigits, SQLPOINTER in_ParameterValue, SQLINTEGER in_BufferLength, SQLINTEGER* in_StrLen_or_Ind
) {
  return SQLBindParameter(
    m_hStmt, in_ParameterNumber, in_InputOutputType, in_ValueType, in_ParameterType, in_ColumnSize, in_DecimalDigits, in_ParameterValue, in_BufferLength,
    in_StrLen_or_Ind
  );
}

// OFFSET: 0x00436E86
// FUNCTION: fn_01830
void NODBCSessionHandler::Disconnect() {
  if (m_hStmt != SQL_NULL_HSTMT) {
    SQLCloseCursor(m_hStmt);
    SQLFreeHandle(SQL_HANDLE_STMT, m_hStmt);
    m_hStmt = SQL_NULL_HSTMT;
  }
  if (m_cpODBCSessionObject != NULL) {
    m_cpODBCSessionObject->Disconnect();
  }
}

// FOLDED: fn_01899
SQLRETURN NODBCSessionHandler::ExecDirect(std::string in_Query) {
  return SQLExecDirect(m_hStmt, (SQLCHAR*)in_Query.c_str(), SQL_NTS);
}

// OFFSET: 0x00436EB2
// FUNCTION: fn_01831
SQLRETURN NODBCSessionHandler::Fetch() {
  return SQLFetch(m_hStmt);
}

// OFFSET: 0x00436EBB
// FUNCTION: fn_01832
std::string NODBCSessionHandler::GetErrorString() {
  if (m_hStmt == SQL_NULL_HSTMT) {
    return "odbc statement handler null";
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

  return result.empty() ? std::string("unknown") : std::string(result);
}

// OFFSET: 0x004370AE
// FUNCTION: fn_01833
SQLRETURN NODBCSessionHandler::MoreResults() {
  return SQLMoreResults(m_hStmt);
}

// OFFSET: 0x004370B7
// FUNCTION: fn_01834
void NODBCSessionHandler::OutputErrorString(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pMessage) {
  const char* sourceFileName = in_pSourceFileName;
  if (strrchr(in_pSourceFileName, '\\') != NULL) {
    sourceFileName = strrchr(in_pSourceFileName, '\\');
  }
  if (in_pMessage != NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(sourceFileName, in_SourceLineNum, "%s", in_pMessage);
  }
  if (m_hStmt == SQL_NULL_HSTMT) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(sourceFileName, in_SourceLineNum, "Statement Handle Not Ready");
    return;
  }

  SQLCHAR state[64] = {0};
  SQLCHAR message[1024] = {0};
  SQLINTEGER nativeError = 0;
  const SQLSMALLINT messageLength = sizeof(message);
  for (int i = 1; i < 10; ++i) {
    SQLRETURN ret = SQLGetDiagRec(SQL_HANDLE_STMT, m_hStmt, i, state, &nativeError, message, messageLength, NULL);
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      break;
    }
    CCriticalErrorLog::m_cpSelf->WriteFmt(sourceFileName, in_SourceLineNum, "%s, %d, %s, %d", state, nativeError, message, messageLength);
  }
}
