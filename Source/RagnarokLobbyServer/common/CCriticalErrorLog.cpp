#include "CCriticalErrorLog.h"

#include "NSF_nexus_server_framework/NSyncObject.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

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

// OFFSET: 0x0042897F
// FUNCTION: fn_01328
void CCriticalErrorLog::FatalError(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...) {
  NSyncObject sync(m_CS);

  char timeBuf[64] = {0};
  char dateBuf[64] = {0};
  char msgBuf[1024] = {0};
  char textBuf[1024] = {0};
  char titleBuf[1024] = {0};

  __time32_t currentTime;
  _time32(&currentTime);
  strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", _localtime32(&currentTime));
  strftime(dateBuf, sizeof(dateBuf), "%Y:%m:%d", _localtime32(&currentTime));

  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(msgBuf, sizeof(msgBuf), _TRUNCATE, in_pFmt, va);
  va_end(va);

  if (in_pFmt[strlen(in_pFmt) - 1] == '\n') {
    sprintf_s(textBuf, sizeof(textBuf), "%s - %s", timeBuf, msgBuf);
  } else {
    sprintf_s(textBuf, sizeof(textBuf), "%s - %s\n", timeBuf, msgBuf);
  }

  sprintf_s(titleBuf, sizeof(titleBuf), "FatalError() - %s", timeBuf);
  this->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s : %s", titleBuf, textBuf);
  MessageBoxA(NULL, textBuf, titleBuf, MB_OK);
  ExitProcess(0);
}

// OFFSET: 0x00428B14
// FUNCTION: fn_01329
void CCriticalErrorLog::WriteLogFile(const char* in_pFileName, const char* in_pFmt, ...) {
  NSyncObject sync(m_CS);

  char msgBuf[1024] = {0};
  char textBuf[1024] = {0};
  char dateBuf[64] = {0};
  char timeBuf[64] = {0};

  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(msgBuf, sizeof(msgBuf), _TRUNCATE, in_pFmt, va);
  va_end(va);

  __time32_t currentTime;
  _time32(&currentTime);
  strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d(%H)", _localtime32(&currentTime));
  strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", _localtime32(&currentTime));

  SYSTEMTIME st;
  GetLocalTime(&st);
  int length = static_cast<int>(strlen(in_pFmt));
  if (length > 0) {
    if (in_pFmt[length - 1] == '\n') {
      sprintf_s(textBuf, sizeof(textBuf), "%02d-%02d-%02d %02d:%02d:%02d.%03d %s",
                st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, msgBuf);
    } else {
      sprintf_s(textBuf, sizeof(textBuf), "%02d-%02d-%02d %02d:%02d:%02d.%03d %s\n",
                st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, msgBuf);
    }
  } else {
    sprintf(textBuf, "%02d-%02d-%02d %02d:%02d:%02d.%03d  error strlenXXXX [%d]\n",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, length);
  }

  memset(msgBuf, 0, sizeof(msgBuf));
  sprintf_s(msgBuf, sizeof(msgBuf), "%s\\%s\\%s_%s", g_logFolder, g_logFilesFolder, dateBuf, in_pFileName);
  FILE* file = NULL;
  fopen_s(&file, msgBuf, "a");
  if (file != NULL) {
    fputs(textBuf, file);
    fclose(file);
  }
}
