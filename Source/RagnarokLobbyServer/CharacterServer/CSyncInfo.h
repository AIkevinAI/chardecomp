#pragma once

#include "RagnarokLobbyServer/common/InfoScript.h"

#include <windows.h>

class CSyncInfo {
public:
  /* 0000 */ int m_nInfo[3];
  /* 000C */ CCriticalSection m_cs;

  CSyncInfo();
};

C_ASSERT(sizeof(CSyncInfo) == 0x24);
