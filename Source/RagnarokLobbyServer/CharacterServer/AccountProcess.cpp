#include "AccountProcess.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/Network.h"

#include <string.h>

// GLOBAL: gl_00089
bool g_bAccountConnected;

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
