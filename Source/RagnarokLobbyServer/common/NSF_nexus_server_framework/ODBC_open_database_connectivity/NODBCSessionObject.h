#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <string>
#include <tuple>

class NODBCSessionObject {
public:
  /* 0004 */ const std::string m_Name;
  /* 001C */ const std::string m_ConnectionStr;
  /* 0034 */ bool m_bOK;
  /* 0038 */ SQLHENV m_hEnv;
  /* 003C */ SQLHDBC m_hDbc;

  NODBCSessionObject(const std::string in_Name, const std::string in_ConnectionStr);
  virtual ~NODBCSessionObject();

  std::tuple<bool, std::string, std::string, int> Connect();
  void Disconnect();
  bool Create();
  const std::string GetName() const;
  bool isConnect() const;
  bool isOK() const;
};
