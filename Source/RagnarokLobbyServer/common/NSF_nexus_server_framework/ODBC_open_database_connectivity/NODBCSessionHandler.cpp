#include "NODBCSessionHandler.h"

#include "NODBCSessionObject.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

#include <string.h>

// OFFSET: 0x00436E68
// FUNCTION: fn_01829
SQLRETURN NODBCSessionHandler::BindCol(
  SQLUSMALLINT in_ColumnNumber, SQLSMALLINT in_TargetType, SQLPOINTER in_TargetValue, SQLINTEGER in_BufferLength, SQLINTEGER* out_StrLen_or_Ind
) {
  return SQLBindCol(m_hStmt, in_ColumnNumber, in_TargetType, in_TargetValue, in_BufferLength, out_StrLen_or_Ind);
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

// OFFSET: 0x00436EB2
// FUNCTION: fn_01831
SQLRETURN NODBCSessionHandler::Fetch() {
  return SQLFetch(m_hStmt);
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
