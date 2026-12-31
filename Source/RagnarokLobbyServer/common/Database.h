#pragma once

#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <string>

class CDatabase {
public:
  /* 0000 */ SQLHENV m_hEnv;
  /* 0004 */ SQLHDBC m_hDbc;
  /* 0008 */ std::string m_Name;

  CDatabase();
  ~CDatabase();
};
