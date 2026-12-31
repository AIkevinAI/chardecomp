#include "CSyncInfo.h"

#include <string.h>

// GLOBAL: gl_00230
CSyncInfo g_SyncInfo;

// OFFSET: 0x0041093F
// FUNCTION: fn_00523
CSyncInfo::CSyncInfo() {
  memset(m_nInfo, 0, sizeof(m_nInfo));
}
