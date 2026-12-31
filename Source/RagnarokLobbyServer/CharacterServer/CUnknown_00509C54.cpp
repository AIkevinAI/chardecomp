#include "CUnknown_00509C54.h"

#include <stdlib.h>

// GLOBAL: gl_00245
CUnknown_00509C54* CUnknown_00509C54::m_cpSelf = NULL;

// GLOBAL: gl_00244
CUnknown_00509C54 g_Unknown_00509C54;

// OFFSET: 0x0040E617
// FUNCTION: fn_00438
CUnknown_00509C54::CUnknown_00509C54() {
  unknown_0000 = 0;
  unknown_0004 = 0;
  unknown_0008 = NULL;
  unknown_000C = NULL;
}

// OFFSET: 0x0040E65E
// FUNCTION: fn_00439
CUnknown_00509C54::~CUnknown_00509C54() {
  if (unknown_0008 != NULL) {
    free(unknown_0008);
    unknown_0008 = NULL;
  }
  if (unknown_000C != NULL) {
    free(unknown_000C);
    unknown_000C = NULL;
  }
}
