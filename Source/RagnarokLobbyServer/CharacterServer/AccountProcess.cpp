#include "AccountProcess.h"

#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountProcess.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/Network.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

// GLOBAL: gl_00089
bool g_bAccountConnected;

// OFFSET: 0x004126C8
// FUNCTION: fn_00590
CAccountProcess::CAccountProcess() {
  unknown_003C = 0;
  unknown_0040 = 0;
  unknown_0044 = 0;
  m_pClient = NULL;
}

// OFFSET: 0x00412712
// FUNCTION: fn_00591
CAccountProcess::~CAccountProcess() {}

// OFFSET: 0x004127B4
// FUNCTION: fn_00594
int GetAge(const char* in_pBirthday) {
  if (strlen(in_pBirthday) < 6) {
    return 0;
  }

  int nYear = 0;
  int nMonth = 0;
  int nDay = 0;
  sscanf(in_pBirthday, "%2d%2d%2d", &nYear, &nMonth, &nDay);

  __time32_t now = _time32(NULL);
  tm* pNow = _localtime32(&now);
  if (nYear > pNow->tm_year % 100) {
    nYear += 1900;
  } else {
    nYear += 2000;
  }
  return pNow->tm_year - nYear + 1900;
}

// OFFSET: 0x0041283C
// FUNCTION: fn_00595
void CAccountProcess::OnClose(const char* in_pSourceFileName, int in_SourceLineNum) {
  g_bAccountConnected = false;
  CCriticalErrorLog::m_cpSelf->WriteFmtAlways(in_pSourceFileName, in_SourceLineNum, "[ASVR] account server %s disconnected", NIPAddrc(unknown_002C));
  NOutputTextMgr::m_cpSelf->InsertFmt("account server[%s] disconnected.", NIPAddrc(unknown_002C));
}

// OFFSET: 0x004128C0
// FUNCTION: fn_00596
void OnAccountConnected(CAccountClient* in_pClient) {
  char szIP[100];
  memset(szIP, 0, sizeof(szIP));
  CNetwork::m_cpSelf->GetTextIP(in_pClient->m_dwIP, szIP);
  NOutputTextMgr::m_cpSelf->InsertFmt("account server[%s] connected.", CNetwork::m_cpSelf->GetTextIP(in_pClient->m_dwIP).c_str());
  CCriticalErrorLog::m_cpSelf->WriteFmtAlways("AccountProcess.cpp", 145, "[ASVR] account server[%s]  connected", szIP);
  g_bAccountConnected = true;
}

// OFFSET: 0x00412D45
// FUNCTION: fn_00599
bool __stdcall OnAccountCheckNeverRecv(CAccountClient* in_pClient, char* in_pPacket) {
  CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 810, "This Message Never Recv CharSvr Check Account\n");
  return true;
}
