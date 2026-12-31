#include "ThreadSafeBuffer.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include <array>
#include <map>

namespace {

enum {
  BUFFER_SIZE = 2048
};

class ThreadSafeBuffer {
public:
  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ std::map<int, std::array<char, BUFFER_SIZE> > m_Buffers;

  virtual ~ThreadSafeBuffer();

  ThreadSafeBuffer();
  char* GetBuffer();
};

// OFFSET: 0x0042AA09
// FUNCTION: fn_01406
ThreadSafeBuffer::ThreadSafeBuffer() {
  InitializeCriticalSection(&m_CS);
}

// OFFSET: 0x0042AF57
// FUNCTION: fn_01429
ThreadSafeBuffer::~ThreadSafeBuffer() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0042B552
// FUNCTION: fn_01454
char* ThreadSafeBuffer::GetBuffer() {
  NSyncObject sync(m_CS);

  int threadHandle = reinterpret_cast<int>(GetCurrentThread());
  if (m_Buffers.find(threadHandle) == m_Buffers.end()) {
    m_Buffers[threadHandle] = std::array<char, BUFFER_SIZE>();
  }
  return m_Buffers[threadHandle].data();
}

}

// OFFSET: 0x0042B5E5
// FUNCTION: fn_01455
const char* FormatText(const char* in_pFmt, ...) {
  // GLOBAL: gl_00109
  static ThreadSafeBuffer textBuffer;

  va_list ap;
  va_start(ap, in_pFmt);
  _vsnprintf(textBuffer.GetBuffer(), BUFFER_SIZE, in_pFmt, ap);
  return textBuffer.GetBuffer();
}

// OFFSET: 0x0042B6CB
// FUNCTION: fn_01457
const char* FormatFileLine(std::string in_FileName, int in_LineNum) {
  // GLOBAL: gl_00110
  static ThreadSafeBuffer fileLineBuffer;

  int pos = in_FileName.find_last_of("\\");
  if (pos != std::string::npos) {
    in_FileName = std::string(in_FileName.begin() + pos, in_FileName.end());
  }
  _snprintf_s(fileLineBuffer.GetBuffer(), BUFFER_SIZE, _TRUNCATE, "%s(%d)", in_FileName.c_str(), in_LineNum);
  return fileLineBuffer.GetBuffer();
}

// OFFSET: 0x0042B7B5
// FUNCTION: fn_01458
const char* FormatResult(const std::tuple<bool, std::string, std::string, int>& in_Result) {
  // GLOBAL: gl_00111
  static ThreadSafeBuffer resultBuffer;

  _snprintf_s(
    resultBuffer.GetBuffer(), BUFFER_SIZE, _TRUNCATE, "%s\n%s(%d)", std::get<1>(in_Result).c_str(), std::get<2>(in_Result).c_str(), std::get<3>(in_Result)
  );
  return resultBuffer.GetBuffer();
}
