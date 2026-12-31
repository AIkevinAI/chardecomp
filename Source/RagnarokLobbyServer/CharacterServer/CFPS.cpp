#include "CFPS.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

#include <windows.h>

// OFFSET: 0x00402F47
// FUNCTION: fn_00096
CFPS::CFPS() : m_Count(0), m_Sum(0), m_Max(0), m_StartTime(0), m_isStarted(false) {}

// OFFSET: 0x00402F6D
// FUNCTION: fn_00097
CFPS::~CFPS() {}

// OFFSET: 0x00402F74
// FUNCTION: fn_00098
void CFPS::Check(const __int64 in_Period) {
  if (!m_isStarted) {
    m_StartTime = timeGetTime();
    m_isStarted = true;
  } else {
    const __int64 elapsed = timeGetTime() - m_StartTime;
    m_Sum += elapsed;
    ++m_Count;
    if (elapsed > m_Max) {
      m_Max = elapsed;
    }
    if (m_Sum >= in_Period) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("CFPS.cpp", 37, "[FPS] Ave: %I64d Max: %I64d", m_Sum / m_Count, m_Max);
      m_Sum = 0;
      m_Count = 0;
      m_Max = 0;
    }
    m_isStarted = false;
  }
}
