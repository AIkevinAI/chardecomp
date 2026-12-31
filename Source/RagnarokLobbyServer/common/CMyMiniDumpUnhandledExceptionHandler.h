#pragma once

#include <windows.h>

class CMyMiniDumpUnhandledExceptionHandler {
public:
  typedef void (*CALLBACKFUNC)();

  static CMyMiniDumpUnhandledExceptionHandler* m_cpSelf;
  static CALLBACKFUNC m_pCallback;
  static char m_szModulePath[MAX_PATH];
  static char m_szModuleName[MAX_PATH];
  static char m_szDumpTime[20];

  static bool CreateInstance(CALLBACKFUNC in_pCallback);
  static void DestroyInstance();
  static LONG WINAPI ExceptionFilter(EXCEPTION_POINTERS* in_pExceptionInfo);

  /* 0000 */ bool m_bOK;

  CMyMiniDumpUnhandledExceptionHandler(CALLBACKFUNC in_pCallback);

  void DeleteOldDumpFiles();
};
