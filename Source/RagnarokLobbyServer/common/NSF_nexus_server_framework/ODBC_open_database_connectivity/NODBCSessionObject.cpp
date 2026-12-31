#include "NODBCSessionObject.h"

#include "RagnarokLobbyServer/common/ThreadSafeBuffer.h"

#include <stdio.h>

// OFFSET: 0x00452DCD
// FUNCTION: fn_02345
NODBCSessionObject::NODBCSessionObject(const std::string in_Name, const std::string in_ConnectionStr) : m_Name(in_Name), m_ConnectionStr(in_ConnectionStr) {
  m_bOK = false;
  if (this->Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x00452E40
// FUNCTION: fn_02346
NODBCSessionObject::~NODBCSessionObject() {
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

// OFFSET: 0x00452ECB
// FUNCTION: fn_02348
std::tuple<bool, std::string, std::string, int> NODBCSessionObject::Connect() {
  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_DBC, m_hEnv, &m_hDbc);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    return std::tuple<bool, std::string, std::string, int>(false, "SQLAllocHandle", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionObject.cpp", 63);
  }

  char connectionStr[1024] = {0};
  _snprintf_s(connectionStr, sizeof(connectionStr), _TRUNCATE, "%s", m_ConnectionStr.c_str());
  SQLCHAR outConnectionStr[1024] = {0};
  ret = SQLDriverConnect(
    m_hDbc, NULL, reinterpret_cast<SQLCHAR*>(connectionStr), SQL_NTS, outConnectionStr, sizeof(outConnectionStr), NULL, SQL_DRIVER_NOPROMPT
  );
  if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO) {
    SQLCHAR state[64] = {0};
    SQLCHAR message[1024] = "unknown";
    SQLINTEGER nativeError = 0;
    SQLGetDiagRec(SQL_HANDLE_DBC, m_hDbc, 1, state, &nativeError, message, sizeof(message), NULL);
    if (m_hDbc != SQL_NULL_HDBC) {
      SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
      m_hDbc = SQL_NULL_HDBC;
    }
    return std::tuple<bool, std::string, std::string, int>(false, FormatText("%s\n%s", this->GetName().c_str(), message), "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionObject.cpp", 88);
  }
  return std::tuple<bool, std::string, std::string, int>(true, "good", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionObject.cpp", 91);
}

// OFFSET: 0x0045311B
// FUNCTION: fn_02349
void NODBCSessionObject::Disconnect() {
  if (m_hDbc != SQL_NULL_HDBC) {
    SQLDisconnect(m_hDbc);
    SQLFreeHandle(SQL_HANDLE_DBC, m_hDbc);
    m_hDbc = SQL_NULL_HDBC;
  }
}

// OFFSET: 0x0045313C
// FUNCTION: fn_02350
bool NODBCSessionObject::Create() {
  m_hEnv = SQL_NULL_HENV;
  m_hDbc = SQL_NULL_HDBC;

  SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hEnv);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    return false;
  }

  ret = SQLSetEnvAttr(m_hEnv, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, SQL_IS_INTEGER);
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    return false;
  }
  return true;
}

// FOLDED: fn_01906
const std::string NODBCSessionObject::GetName() const {
  return m_Name;
}

// OFFSET: 0x0045318A
// FUNCTION: fn_02351
bool NODBCSessionObject::isConnect() const {
  return m_hDbc != SQL_NULL_HDBC;
}

// OFFSET: 0x00453193
// FUNCTION: fn_02352
bool NODBCSessionObject::isOK() const {
  return m_bOK;
}
