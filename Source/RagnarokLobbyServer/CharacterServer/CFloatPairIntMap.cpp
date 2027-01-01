#include "CFloatPairIntMap.h"

// GLOBAL: gl_00252
CFloatPairIntMap* CFloatPairIntMap::m_cpSelf = NULL;

// GLOBAL: gl_00251
CFloatPairIntMap g_FloatPairIntMap;

// OFFSET: 0x0041BB1C
// FUNCTION: fn_00731
CFloatPairIntMap::CFloatPairIntMap() : unknown_0000(0.0f), unknown_0004(0.0f) {
  unknown_0008.clear();
}

// OFFSET: 0x0041BB66
// FUNCTION: fn_00732
CFloatPairIntMap::~CFloatPairIntMap() {}
