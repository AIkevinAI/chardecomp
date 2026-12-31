#include "CAsyncDBLog_CharacterCreate.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"

#include <stdio.h>
#include <time.h>

const char* NIPAddrc(NIPAddr in_IPAddr);

// GLOBAL: gl_00083
const char* CAsyncDBLog_CharacterCreate::m_pName = "AsyncDBLog_CharacterCreate";

// OFFSET: 0x0041E3A5
// FUNCTION: fn_00828
CAsyncDBLog_CharacterCreate::CAsyncDBLog_CharacterCreate() : NAsyncWork(m_pName) {}

// OFFSET: 0x0041E5B7
// FUNCTION: fn_00837
void CAsyncDBLog_CharacterCreate::Init(
  const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const NIPAddr in_IPAddr
) {
  m_Time = _time32(NULL);
  m_AID = in_AID;
  m_GID = in_GID;
  m_CharName = in_CharName;
  m_IPAddr = in_IPAddr;
}

// OFFSET: 0x0041E621
// FUNCTION: fn_00838
void CAsyncDBLog_CharacterCreate::Reset() {}

