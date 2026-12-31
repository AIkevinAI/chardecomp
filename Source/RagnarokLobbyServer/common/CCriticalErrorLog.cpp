#include "CCriticalErrorLog.h"

#include <stdio.h>

#include <new>

// GLOBAL: gl_00017
static const char* g_logFolder = "logs";

// GLOBAL: gl_00018
static const char* g_logFilesFolder = "logfiles";

// GLOBAL: gl_00014
CCriticalErrorLog* CCriticalErrorLog::m_cpSelf = NULL;

// OFFSET: 0x004287C4
// FUNCTION: fn_01323
CCriticalErrorLog::CCriticalErrorLog() : NFileLog(g_logFolder, "CriticalErrorHSVR", false), m_bOK(false) {
  if (!NFileLog::isOK()) {
    return;
  }

  InitializeCriticalSection(&m_CS);

  char currentDirectory[1024] = {0};
  char path[1024] = {0};
  GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
  _snprintf_s(path, sizeof(path), _TRUNCATE, "%s\\%s\\%s", currentDirectory, g_logFolder, g_logFilesFolder);
  CreateDirectoryA(path, NULL);
  m_bOK = true;
}

// OFFSET: 0x0042889F
// FUNCTION: fn_01324
CCriticalErrorLog::~CCriticalErrorLog() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004288F7
// FUNCTION: fn_01326
bool CCriticalErrorLog::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CCriticalErrorLog();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00428967
// FUNCTION: fn_01327
void CCriticalErrorLog::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}
