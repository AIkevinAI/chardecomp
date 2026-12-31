#include "CFPS.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

// OFFSET: 0x00402F47
// FUNCTION: fn_00096
CFPS::CFPS() : m_Count(0), m_TotalTime(0), m_MaxTime(0), m_StartTime(0), m_bChecking(false) {}

// OFFSET: 0x00402F6D
// FUNCTION: fn_00097
CFPS::~CFPS() {}

// OFFSET: 0x00402F74
// FUNCTION: fn_00098
void CFPS::Check(__int64 in_Period) {
  if (!m_bChecking) {
    m_StartTime = timeGetTime();
    m_bChecking = true;
    return;
  }

  __int64 delta = timeGetTime() - m_StartTime;
  m_TotalTime += delta;
  ++m_Count;
  if (delta > m_MaxTime) {
    m_MaxTime = delta;
  }

  if (m_TotalTime >= in_Period) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("CFPS.cpp", 37, "[FPS] Ave: %I64d Max: %I64d", m_TotalTime / m_Count, m_MaxTime);
    m_TotalTime = 0;
    m_Count = 0;
    m_MaxTime = 0;
  }

  m_bChecking = false;
}
