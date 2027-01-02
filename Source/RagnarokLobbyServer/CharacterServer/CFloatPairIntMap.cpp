#include "CFloatPairIntMap.h"

// GLOBAL: gl_00252
CFloatPairIntMap* CFloatPairIntMap::m_cpSelf = NULL;

// GLOBAL: gl_00251
CFloatPairIntMap g_FloatPairIntMap;

// OFFSET: 0x0041BB1C
// FUNCTION: fn_00731
CFloatPairIntMap::CFloatPairIntMap() : m_fFirstValue(0.0f), m_fSecondValue(0.0f) {
  m_IntMap.clear();
}

// OFFSET: 0x0041BB66
// FUNCTION: fn_00732
CFloatPairIntMap::~CFloatPairIntMap() {}
