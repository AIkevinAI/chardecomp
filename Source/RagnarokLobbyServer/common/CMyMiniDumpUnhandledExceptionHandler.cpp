#include "CMyMiniDumpUnhandledExceptionHandler.h"

#include <dbghelp.h>
#include <io.h>
#include <stdio.h>
#include <string.h>

#include <algorithm>
#include <new>
#include <string>
#include <vector>

typedef BOOL(WINAPI* MINIDUMPWRITEDUMP)(
  HANDLE hProcess, DWORD dwPid, HANDLE hFile, MINIDUMP_TYPE DumpType, const PMINIDUMP_EXCEPTION_INFORMATION ExceptionParam,
  const PMINIDUMP_USER_STREAM_INFORMATION UserStreamParam, const PMINIDUMP_CALLBACK_INFORMATION CallbackParam
);

struct DumpFileNameGreater {
  bool operator()(std::string in_Left, std::string in_Right);
};

// GLOBAL: gl_00127
CMyMiniDumpUnhandledExceptionHandler* CMyMiniDumpUnhandledExceptionHandler::m_cpSelf = NULL;

// GLOBAL: gl_00128
CMyMiniDumpUnhandledExceptionHandler::CALLBACKFUNC CMyMiniDumpUnhandledExceptionHandler::m_pCallback = NULL;

// GLOBAL: gl_00129
char CMyMiniDumpUnhandledExceptionHandler::m_szModulePath[MAX_PATH];

// GLOBAL: gl_00130
char CMyMiniDumpUnhandledExceptionHandler::m_szModuleName[MAX_PATH];

// GLOBAL: gl_00131
char CMyMiniDumpUnhandledExceptionHandler::m_szDumpTime[20];

// OFFSET: 0x004363ED
// FUNCTION: fn_01807
CMyMiniDumpUnhandledExceptionHandler::CMyMiniDumpUnhandledExceptionHandler(CALLBACKFUNC in_pCallback) {
  m_bOK = false;
  m_pCallback = in_pCallback;

  GetModuleFileNameA(NULL, m_szModulePath, sizeof(m_szModulePath));
  if (strrchr(m_szModulePath, '\\') == NULL) {
    return;
  }

  strncpy_s(m_szModuleName, sizeof(m_szModuleName), strrchr(m_szModulePath, '\\') + 1, _TRUNCATE);
  *strrchr(m_szModulePath, '\\') = '\0';
  *strrchr(m_szModuleName, '.') = '\0';

  SetUnhandledExceptionFilter(ExceptionFilter);
  m_bOK = true;
}

// OFFSET: 0x00436471
// FUNCTION: fn_01808
bool DumpFileNameGreater::operator()(std::string in_Left, std::string in_Right) {
  return in_Left.compare(in_Right) > 0;
}

// OFFSET: 0x004364C7
// FUNCTION: fn_01809
bool CMyMiniDumpUnhandledExceptionHandler::CreateInstance(CALLBACKFUNC in_pCallback) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CMyMiniDumpUnhandledExceptionHandler(in_pCallback);
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  m_cpSelf->DeleteOldDumpFiles();
  return true;
}

// OFFSET: 0x00436538
// FUNCTION: fn_01810
void CMyMiniDumpUnhandledExceptionHandler::DeleteOldDumpFiles() {
  char szFindName[MAX_PATH] = "unknown.dmp";
  _snprintf_s(szFindName, sizeof(szFindName), _TRUNCATE, "%s\\%s.*.dmp", m_szModulePath, m_szModuleName);

  std::vector<std::string> fileList;
  WIN32_FIND_DATAA findData = {0};
  HANDLE hFind = FindFirstFileA(szFindName, &findData);
  if (hFind != INVALID_HANDLE_VALUE) {
    do {
      fileList.push_back(findData.cFileName);
    } while (FindNextFileA(hFind, &findData));
    FindClose(hFind);
  }

  std::sort(fileList.begin(), fileList.end(), DumpFileNameGreater());

  for (int i = 1; i <= fileList.size(); ++i) {
    if (i > 2) {
      char szFileName[MAX_PATH] = {0};
      _snprintf_s(szFileName, sizeof(szFileName), _TRUNCATE, "%s\\%s", m_szModulePath, fileList[i - 1].c_str());
      _unlink(szFileName);
    }
  }
}

// OFFSET: 0x004366D7
// FUNCTION: fn_01811
void CMyMiniDumpUnhandledExceptionHandler::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004366EF
// FUNCTION: fn_01812
LONG WINAPI CMyMiniDumpUnhandledExceptionHandler::ExceptionFilter(EXCEPTION_POINTERS* in_pExceptionInfo) {
  SYSTEMTIME localTime;
  GetLocalTime(&localTime);

  LONG result = EXCEPTION_CONTINUE_SEARCH;

  char szDllName[MAX_PATH] = {0};
  _snprintf_s(szDllName, sizeof(szDllName), _TRUNCATE, "%s\\DBGHELP.DLL", m_szModulePath);
  HMODULE hDll = LoadLibraryA(szDllName);
  if (hDll == NULL) {
    hDll = LoadLibraryA("DBGHELP.DLL");
  }

  if (hDll != NULL) {
    MINIDUMPWRITEDUMP pMiniDumpWriteDump = reinterpret_cast<MINIDUMPWRITEDUMP>(GetProcAddress(hDll, "MiniDumpWriteDump"));
    if (pMiniDumpWriteDump != NULL) {
      char szDumpName[MAX_PATH] = "unknown.dmp";
      _snprintf_s(
        m_szDumpTime, sizeof(m_szDumpTime), _TRUNCATE, "%04d%02d%02d%02d%02d%02d", localTime.wYear, localTime.wMonth, localTime.wDay, localTime.wHour,
        localTime.wMinute, localTime.wSecond
      );
      _snprintf_s(szDumpName, sizeof(szDumpName), _TRUNCATE, "%s\\%s.%s.dmp", m_szModulePath, m_szModuleName, m_szDumpTime);

      HANDLE hFile = CreateFileA(szDumpName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
      if (hFile != INVALID_HANDLE_VALUE) {
        MINIDUMP_EXCEPTION_INFORMATION exceptionInfo;
        exceptionInfo.ThreadId = GetCurrentThreadId();
        exceptionInfo.ExceptionPointers = in_pExceptionInfo;
        exceptionInfo.ClientPointers = FALSE;
        if (pMiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), hFile, MiniDumpNormal, &exceptionInfo, NULL, NULL)) {
          result = EXCEPTION_EXECUTE_HANDLER;
        }
        CloseHandle(hFile);
      }
    }
  }

  if (m_pCallback != NULL) {
    m_pCallback();
  }
  return result;
}
