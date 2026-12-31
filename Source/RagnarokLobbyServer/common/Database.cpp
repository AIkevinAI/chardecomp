#include "Database.h"

#include "CCriticalErrorLog.h"
#include "NUtil.h"

// OFFSET: 0x00430308
// FUNCTION: fn_01608
CDatabase::CDatabase() {
  m_hEnv = SQL_NULL_HENV;
  m_hDbc = SQL_NULL_HDBC;
}

// OFFSET: 0x0043033A
// FUNCTION: fn_01609
CDatabase::~CDatabase() {
  if (m_hDbc != SQL_NULL_HDBC) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
  }
  if (m_hEnv != SQL_NULL_HENV) {
    SQLFreeHandle(SQL_HANDLE_ENV, m_hEnv);
    m_hEnv = SQL_NULL_HENV;
  }
}

// OFFSET: 0x0043038E
// FUNCTION: fn_01610
bool CDatabase::Connect(const char* in_FileDsn, const char* in_Passwd) {
  m_Name = in_FileDsn;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
  if (!SQL_SUCCEEDED(ret)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Database.cpp", 151, "CDatabase::CDatabase() - SQLAllocHandle() fail(SQL_HANDLE_ENV)");
    return false;
  }

  ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
  if (!SQL_SUCCEEDED(ret)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Database.cpp", 160, "CDatabase::CDatabase() - SQLSetEnvAttr() fail");
    return false;
  }

  ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
  if (!SQL_SUCCEEDED(ret)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Database.cpp", 169, "CDatabase::CDatabase() - SQLAllocHandle() fail(SQL_HANDLE_DBC)");
    return false;
  }

  std::string strConn = std::string("FILEDSN=.\\") + std::string(in_FileDsn) + std::string(";PWD=") + std::string(in_Passwd) + std::string(";");

  SQLCHAR outConnStr[256] = {0};
  SQLSMALLINT outConnStrLen = 0;
  ret = SQLDriverConnect(m_hDbc, NULL, (SQLCHAR*)strConn.c_str(), SQL_NTS, outConnStr, sizeof(outConnStr), &outConnStrLen, SQL_DRIVER_NOPROMPT);
  if (!SQL_SUCCEEDED(ret)) {
    char errMsg[2048] = {0};
    GetErrorString(m_hEnv, m_hDbc, SQL_NULL_HSTMT, errMsg);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "Database.cpp", 185, "%s - SQLDriverConnect() Fail!(%s) \n:%s", "CDatabase::Connect", MaskODBCConnectionPassword(strConn).c_str(), errMsg
    );
    return false;
  }

  return true;
}

// OFFSET: 0x004306A8
// FUNCTION: fn_01611
void GetErrorString(SQLHENV hEnv, SQLHDBC hDbc, SQLHSTMT hStmt, char* pszError) {
  SQLCHAR szState[2048] = {0};
  SQLError(hEnv, hDbc, hStmt, szState, NULL, (SQLCHAR*)pszError, 2048, NULL);
}
