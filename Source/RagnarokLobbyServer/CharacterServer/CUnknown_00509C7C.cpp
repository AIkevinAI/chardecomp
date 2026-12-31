#include "CUnknown_00509C7C.h"

// GLOBAL: gl_00247
CUnknown_00509C7C* CUnknown_00509C7C::m_cpSelf = NULL;

// GLOBAL: gl_00246
CUnknown_00509C7C g_Unknown_00509C7C;

// OFFSET: 0x0040E8DD
// FUNCTION: fn_00452
CUnknown_00509C7C::CUnknown_00509C7C() {}

// OFFSET: 0x0040E9E8
// FUNCTION: fn_00458
CUnknown_00509C7C::~CUnknown_00509C7C() {
  if (unknown_000C.size() > 0) {
    unknown_000C.clear();
  }
}
