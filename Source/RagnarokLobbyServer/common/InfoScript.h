#pragma once

#include <windows.h>

#include <map>
#include <string>

class CCriticalSection {
public:
  /* 0000 */ CRITICAL_SECTION m_cs;

  // INLINED
  CCriticalSection() {
    InitializeCriticalSectionAndSpinCount(&m_cs, 2000);
  }

  // INLINED
  ~CCriticalSection() {
    DeleteCriticalSection(&m_cs);
  }

  // INLINED
  void Enter() {
    EnterCriticalSection(&m_cs);
  }

  // INLINED
  void Leave() {
    LeaveCriticalSection(&m_cs);
  }
};

class CInfoScript {
public:
  /* 0004 */ CCriticalSection m_cs;
  /* 001C */ std::map<std::string, std::string> m_mapInfo;

  virtual ~CInfoScript();
  virtual void Open(const char* pszScript);

  CInfoScript();
  const char* GetInfo(const char* lpszColumnName);
};
