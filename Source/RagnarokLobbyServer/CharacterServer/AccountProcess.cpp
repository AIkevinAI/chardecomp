#include "AccountProcess.h"

#include "Character.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountProcess.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneServer.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/CServerInfoList.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/Network.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#pragma pack(push, 1)
struct PACKET_CHECK_SERVER {
  /* 0000 */ short PacketType;
  /* 0002 */ int SID;
};

struct PACKET_REMAINTIME {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char unknown_0006[12];
};

struct PACKET_LIVING_ACCOUNT {
  /* 0000 */ short PacketType;
  /* 0002 */ char unknown_0002[12];
};

struct PACKET_LIMIT_LEVEL {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ int unknown_0006;
};
#pragma pack(pop)

C_ASSERT(sizeof(PACKET_CHECK_SERVER) == 0x06);
C_ASSERT(sizeof(PACKET_REMAINTIME) == 0x12);
C_ASSERT(sizeof(PACKET_LIVING_ACCOUNT) == 0x0E);
C_ASSERT(sizeof(PACKET_LIMIT_LEVEL) == 0x0A);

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
  CCriticalErrorLog::m_cpSelf->WriteFmtAlways(in_pSourceFileName, in_SourceLineNum, "[ASVR] account server %s disconnected", NIPAddrc(m_dwIP));
  NOutputTextMgr::m_cpSelf->InsertFmt("account server[%s] disconnected.", NIPAddrc(m_dwIP));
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

// OFFSET: 0x00412D67
// FUNCTION: fn_00600
bool CAccountProcess::ProcessPacket_CheckServer(DWORD dwSessionID, char* pPacket) {
  PACKET_CHECK_SERVER* p = reinterpret_cast<PACKET_CHECK_SERVER*>(pPacket);
  CServerInfoList* pServerInfoList = CServerInfoList::m_cpSelf;
  SSERVERINFO serverInfo;
  pServerInfoList->GetServerInfo(&serverInfo, pServerInfoList->GetSID(g_dwServerIP, 0));
  if (p->SID == serverInfo.SID) {
    CZoneServer::m_cpSelf->SendAll(pPacket, sizeof(PACKET_CHECK_SERVER));
  }
  return true;
}

// OFFSET: 0x00413149
// FUNCTION: fn_00603
bool CAccountProcess::ProcessPacket_LivingAccount(DWORD dwSessionID, char* pPacket) {
  PACKET_LIVING_ACCOUNT* p = reinterpret_cast<PACKET_LIVING_ACCOUNT*>(pPacket);
  p->PacketType = 0x2983;
  CZoneServer::m_cpSelf->SendAll(pPacket, sizeof(PACKET_LIVING_ACCOUNT));
  return true;
}

// OFFSET: 0x00413AE4
// FUNCTION: fn_00609
bool CAccountProcess::ProcessPacket_ack_LimitLevel(DWORD dwSessionID, char* pPacket) {
  PACKET_LIMIT_LEVEL* p = reinterpret_cast<PACKET_LIMIT_LEVEL*>(pPacket);
  PACKET_LIMIT_LEVEL packet;
  packet.PacketType = 0x29C0;
  packet.AID = p->AID;
  packet.unknown_0006 = p->unknown_0006;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
  return true;
}

// OFFSET: 0x00413B2D
// FUNCTION: fn_00610
bool CAccountProcess::ProcessPacket_ack_RemainTime(DWORD dwSessionID, char* pPacket) {
  PACKET_REMAINTIME* p = reinterpret_cast<PACKET_REMAINTIME*>(pPacket);
  p->PacketType = 0x2981;
  CZoneServer::m_cpSelf->SendAll(pPacket, sizeof(PACKET_REMAINTIME));
  return true;
}
