#include "CIntSetAndListMap.h"

// GLOBAL: gl_00247
CIntSetAndListMap* CIntSetAndListMap::m_cpSelf = NULL;

// GLOBAL: gl_00246
CIntSetAndListMap g_IntSetAndListMap;

// OFFSET: 0x0040E8DD
// FUNCTION: fn_00452
CIntSetAndListMap::CIntSetAndListMap() {}

// OFFSET: 0x0040E9E8
// FUNCTION: fn_00458
CIntSetAndListMap::~CIntSetAndListMap() {
  if (m_IntSet.size() > 0) {
    m_IntSet.clear();
  }
}
