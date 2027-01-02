#include "CBufferedStringListMap.h"

// GLOBAL: gl_00245
CBufferedStringListMap* CBufferedStringListMap::m_cpSelf = NULL;

// GLOBAL: gl_00244
CBufferedStringListMap g_BufferedStringListMap;

// OFFSET: 0x0040E617
// FUNCTION: fn_00438
CBufferedStringListMap::CBufferedStringListMap() {
  m_nFirstValue = 0;
  m_nSecondValue = 0;
  m_pFirstBuffer = NULL;
  m_pSecondBuffer = NULL;
}

// OFFSET: 0x0040E65E
// FUNCTION: fn_00439
CBufferedStringListMap::~CBufferedStringListMap() {
  if (m_pFirstBuffer != NULL) {
    delete[] m_pFirstBuffer;
    m_pFirstBuffer = NULL;
  }
  if (m_pSecondBuffer != NULL) {
    delete[] m_pSecondBuffer;
    m_pSecondBuffer = NULL;
  }
}
