#include "CBufferedStringListMap.h"

// GLOBAL: gl_00245
CBufferedStringListMap* CBufferedStringListMap::m_cpSelf = NULL;

// GLOBAL: gl_00244
CBufferedStringListMap g_BufferedStringListMap;

// OFFSET: 0x0040E617
// FUNCTION: fn_00438
CBufferedStringListMap::CBufferedStringListMap() {
  unknown_0000 = 0;
  unknown_0004 = 0;
  unknown_0008 = NULL;
  unknown_000C = NULL;
}

// OFFSET: 0x0040E65E
// FUNCTION: fn_00439
CBufferedStringListMap::~CBufferedStringListMap() {
  if (unknown_0008 != NULL) {
    delete[] unknown_0008;
    unknown_0008 = NULL;
  }
  if (unknown_000C != NULL) {
    delete[] unknown_000C;
    unknown_000C = NULL;
  }
}
