#include "NFileLog.h"

#include "NSF_nexus_server_framework/NSyncObject.h"

#include <io.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// OFFSET: 0x0042783C
// FUNCTION: fn_01301
NFileLog::NFileLog(const char* in_pFolder, const char* in_pName, bool in_bOutput) : m_bOutput(in_bOutput), m_FileIndex(0), m_FileSize(0) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  SecureZeroMemory(m_BaseName, sizeof(m_BaseName));
  if (this->Create(in_pFolder, in_pName)) {
    m_bOK = true;
  }
}

// OFFSET: 0x00427898
// FUNCTION: fn_01302
NFileLog::~NFileLog() {
  DeleteCriticalSection(&m_CS);
}

// INLINED
__forceinline int NFileLog::GetFileIndex() {
  int lastIndex = -1;
  int index;
  for (index = 0;; ++index) {
    char fileName[1024] = {0};
    this->GetFileName(fileName, sizeof(fileName), index);
    if (_access(fileName, 0) != 0) {
      break;
    }
    lastIndex = index;
  }

  if (lastIndex >= 0) {
    char fileName[1024] = {0};
    this->GetFileName(fileName, sizeof(fileName), lastIndex);

    FILE* fp = NULL;
    if (fopen_s(&fp, fileName, "r") == 0 && fp != NULL) {
      fseek(fp, 0, SEEK_END);
      m_FileSize = ftell(fp);
      fclose(fp);
      if (m_FileSize < 3 * 1024 * 1024) {
        return lastIndex;
      }
    }
  }

  m_FileSize = 0;
  return index;
}

// INLINED
__forceinline void NFileLog::Write(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pText) {
  const char* sourceFileName = in_pSourceFileName;
  if (strrchr(in_pSourceFileName, '\\') != NULL) {
    sourceFileName = strrchr(in_pSourceFileName, '\\') + 1;
  }

  char fileName[1024];
  this->GetFileName(fileName, sizeof(fileName), m_FileIndex);

  NSyncObject sync(m_CS);
  FILE* fp = NULL;
  if (fopen_s(&fp, fileName, "a") == 0 && fp != NULL) {
    char source[260] = {0};
    _snprintf_s(source, sizeof(source), _TRUNCATE, "%s(%d)", sourceFileName, in_SourceLineNum);

    SYSTEMTIME st;
    GetLocalTime(&st);
    m_FileSize += fprintf(
      fp, "%-33s [%02d-%02d-%02d %02d:%02d:%02d.%03d] %s\n", source, st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds, in_pText
    );
    if (m_FileSize > 3 * 1024 * 1024) {
      ++m_FileIndex;
      m_FileSize = 0;
    }
    fclose(fp);
    fp = NULL;
  } else {
    CreateDirectoryA(m_Path, NULL);
  }
}

// OFFSET: 0x004278C8
// FUNCTION: fn_01304
bool NFileLog::Create(const char* in_pFolder, const char* in_pName) {
  char currentDirectory[1024] = {0};
  GetCurrentDirectoryA(sizeof(currentDirectory), currentDirectory);
  _snprintf_s(m_Path, sizeof(m_Path), _TRUNCATE, "%s\\%s", currentDirectory, in_pFolder);
  CreateDirectoryA(m_Path, NULL);

  SYSTEMTIME st;
  GetLocalTime(&st);
  _snprintf_s(m_BaseName, sizeof(m_BaseName), _TRUNCATE, "%s\\%s(%04d%02d%02d)", m_Path, in_pName, st.wYear, st.wMonth, st.wDay);
  this->DeleteLogFile(m_Path, in_pName, 90);

  m_FileIndex = this->GetFileIndex();
  if ((unsigned int)m_FileIndex > 9999) {
    return false;
  }
  return true;
}

// OFFSET: 0x00427AEF
// FUNCTION: fn_01305
void NFileLog::DeleteLogFile(const char* in_pPath, const char* in_pName, int in_Days) {
  if (in_Days < 0 || in_Days > 365) {
    return;
  }

  __time32_t now = _time32(NULL) - in_Days * 24 * 60 * 60;
  tm date = *_localtime32(&now);

  char prefix[260] = {0};
  _snprintf_s(prefix, sizeof(prefix), _TRUNCATE, "%s(%04d%02d%2d)", in_pName, date.tm_year + 1900, date.tm_mon, date.tm_mday);

  char findPath[1024] = {0};
  _snprintf_s(findPath, sizeof(findPath), _TRUNCATE, "%s\\%s*.*", in_pPath, in_pName);

  WIN32_FIND_DATAA findData = {0};
  HANDLE hFind = FindFirstFileA(findPath, &findData);
  if (hFind == INVALID_HANDLE_VALUE) {
    return;
  }

  do {
    if (strncmp(findData.cFileName, prefix, strlen(prefix)) < 0) {
      char deletePath[260] = {0};
      _snprintf_s(deletePath, sizeof(deletePath), _TRUNCATE, "%s\\%s", in_pPath, findData.cFileName);
      _unlink(deletePath);
    }
  } while (FindNextFileA(hFind, &findData));
  FindClose(hFind);
}

// OFFSET: 0x00427CAF
// FUNCTION: fn_01306
void NFileLog::WriteFmtAlways(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...) {
  if (this == NULL) {
    return;
  }

  char buffer[2048] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  this->Write(in_pSourceFileName, in_SourceLineNum, buffer);
}

// OFFSET: 0x00427E6B
// FUNCTION: fn_01307
void NFileLog::GetFileName(char* out_pFileName, size_t in_Size, int in_FileIndex) {
  if (in_FileIndex == 0) {
    _snprintf_s(out_pFileName, in_Size, _TRUNCATE, "%s.txt", m_BaseName);
  } else {
    _snprintf_s(out_pFileName, in_Size, _TRUNCATE, "%s-%04d.txt", m_BaseName, in_FileIndex);
  }
}

// OFFSET: 0x00427EAF
// FUNCTION: fn_01308
void NFileLog::WriteFmt(const char* in_pSourceFileName, int in_SourceLineNum, const char* in_pFmt, ...) {
  if (this == NULL || !m_bOutput) {
    return;
  }

  char buffer[2048] = {0};
  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, ap);
  this->Write(in_pSourceFileName, in_SourceLineNum, buffer);
}
