#include "NODBCSessionObject.h"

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
