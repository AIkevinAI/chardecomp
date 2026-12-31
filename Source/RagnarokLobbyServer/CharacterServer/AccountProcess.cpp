#include "AccountProcess.h"

#include "Character.h"
#include "CEnterTraceLog.h"
#include "CLoginRequestMgr.h"
#include "CUserVerify.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountClient.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountProcess.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneServer.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/CPacketLengthMap.h"
#include "RagnarokLobbyServer/common/CServerInfoList.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/Network.h"
#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Stream.h"
#include "SecondPasswdMgr.h"
#include "UserList.h"
#include "UserProcess.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

enum {
  BAN_DUPLICATE = 2,
  BAN_ADULT = 5,
  BAN_NOT_SETTLED = 6,
  BAN_IP_OVERFLOW = 9,
  BAN_PAY_OUT = 10,
  BAN_PAY_SUSPEND = 11,
  BAN_PAY_CHANGE = 12,
  BAN_PAY_WRONGIP = 13,
  BAN_PAY_PNGAMEROOM = 14,
  BAN_PC_IP_UNFAIR = 100,
  BAN_SHUTDOWN_TEENAGER = 113,
  BAN_BILLING_SERVER_ERROR = 114,
};

#pragma pack(push, 1)
struct PACKET_AH_LOGON {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char ID[24];
  /* 001E */ char Birthday[24];
  /* 0036 */ char Email[40];
  /* 005E */ int unknown_005E;
  /* 0062 */ WORD RateType;
  /* 0064 */ char unknown_0064[6];
  /* 006A */ int unknown_006A;
};

struct PACKET_AH_MOVE_SERVER {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char ID[24];
  /* 001E */ char Birthday[24];
  /* 0036 */ char Email[50];
  /* 0068 */ int unknown_0068;
  /* 006C */ DWORD AIDHigh;
};

struct PACKET_AH_USER_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char ID[24];
  /* 001E */ char Birthday[24];
  /* 0036 */ char Email[40];
  /* 005E */ int unknown_005E;
};

struct PACKET_HA_LOGON_REFUSED {
  /* 0000 */ short PacketType;
  /* 0002 */ int unknown_0002;
  /* 0006 */ DWORD AID;
  /* 000A */ char unknown_000A;
};

struct PACKET_NOTIFY_BAN {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

struct PACKET_CHECK_SERVER {
  /* 0000 */ short PacketType;
  /* 0002 */ int SID;
};

struct PACKET_DISCONNECT {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ unsigned char ErrorCode;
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

struct PACKET_LIMIT_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ int unknown_0006;
  /* 000A */ int unknown_000A;
  /* 000E */ char unknown_000E[20];
  /* 0022 */ float unknown_0022;
  /* 0026 */ float unknown_0026;
  /* 002A */ float unknown_002A;
  /* 002E */ short unknown_002E;
  /* 0030 */ char unknown_0030[6];
};

struct PACKET_REQ_LIMIT_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned short Result;
  /* 0004 */ DWORD AID;
  /* 0008 */ int unknown_0008;
  /* 000C */ int unknown_000C;
  /* 0010 */ int unknown_0010;
};

struct PACKET_ACK_LIMIT_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ unsigned int unknown_0006;
};

struct PACKET_LIMIT_LEVEL {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ int unknown_0006;
};
#pragma pack(pop)

C_ASSERT(sizeof(PACKET_AH_MOVE_SERVER) == 0x70);
C_ASSERT(sizeof(PACKET_AH_USER_INFO) == 0x62);
C_ASSERT(sizeof(PACKET_HA_LOGON_REFUSED) == 0x0B);
C_ASSERT(sizeof(PACKET_NOTIFY_BAN) == 0x03);
C_ASSERT(sizeof(PACKET_CHECK_SERVER) == 0x06);
C_ASSERT(sizeof(PACKET_DISCONNECT) == 0x07);
C_ASSERT(sizeof(PACKET_REMAINTIME) == 0x12);
C_ASSERT(sizeof(PACKET_LIVING_ACCOUNT) == 0x0E);
C_ASSERT(sizeof(PACKET_LIMIT_INFO) == 0x36);
C_ASSERT(sizeof(PACKET_REQ_LIMIT_INFO) == 0x14);
C_ASSERT(sizeof(PACKET_ACK_LIMIT_INFO) == 0x0A);
C_ASSERT(sizeof(PACKET_LIMIT_LEVEL) == 0x0A);

// GLOBAL: gl_00089
bool g_bAccountConnected;

// OFFSET: 0x004126C8
// FUNCTION: fn_00590
CAccountProcess::CAccountProcess() {
  m_BeforePKT = 0;
  m_BeforePKTRecvSize = 0;
  m_BeforePKTOrgSize = 0;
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
bool CAccountProcess::OnConnect() {
  char szIP[100];
  memset(szIP, 0, sizeof(szIP));
  CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
  NOutputTextMgr::m_cpSelf->InsertFmt("account server[%s] connected.", CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());
  CCriticalErrorLog::m_cpSelf->WriteFmtAlways("AccountProcess.cpp", 145, "[ASVR] account server[%s]  connected", szIP);
  g_bAccountConnected = true;
  return true;
}

// OFFSET: 0x00412967
// FUNCTION: fn_00597
bool CAccountProcess::OnRecv(char* buffer, int* len) {
  DWORD dwSessionID;
  if (m_pStream == NULL || (dwSessionID = m_pStream->m_dwSessionID) == 0) {
    return false;
  }

  int nTotal = *len;
  int nRead = 0;
  int nRemain;
  while (nRead < nTotal) {
    nRemain = nTotal - nRead;
    if (nRemain < 2) {
      break;
    }
    WORD wPacketType = *reinterpret_cast<WORD*>(buffer);
    int nPacketSize;
    CPacketLengthMap::lcFindResult length;
    length = g_PacketLengthMap.Find(wPacketType);
    if (length.m_Type == CPacketLengthMap::lcFindResult::TYPE_FIXED) {
      nPacketSize = length.m_Length;
    } else if (length.m_Type == CPacketLengthMap::lcFindResult::TYPE_VARIABLE) {
      if (nRemain < 4) {
        break;
      }
      nPacketSize = *reinterpret_cast<WORD*>(buffer + 2);
      if (nPacketSize < length.m_Length) {
        return false;
      }
    } else {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "AccountProcess.cpp", 203, "recv not defined [pkt: %d] [len: %d] [BeforePKT: %d] [BeforePKTRecvSize: %d] [BeforePKTOrgSize: %d]", wPacketType, *len,
        m_BeforePKT, m_BeforePKTRecvSize, m_BeforePKTOrgSize);
      return false;
    }
    if (nPacketSize > 1024 || nPacketSize < 2) {
      return false;
    }
    if (nPacketSize > nRemain) {
      break;
    }

    if (wPacketType == 0x29BA || wPacketType == 0x29D0 || wPacketType == 0x29B6 || wPacketType == 0x2906 || wPacketType == 0x2AE0 ||
        wPacketType == 0x2995 || wPacketType == 0x2A3A) {
      DWORD AID;
      if (wPacketType == 0x2995) {
        AID = reinterpret_cast<PACKET_AH_MOVE_SERVER*>(buffer)->AID;
      } else {
        AID = reinterpret_cast<PACKET_AH_LOGON*>(buffer)->AID;
      }
      ASYNCPACKET* pPacket = g_AsyncProcessMgr.m_async_packet_pool.Allocate();
      if (pPacket != NULL) {
        memset(pPacket, 0, sizeof(ASYNCPACKET));
        pPacket->dwSessionID = dwSessionID;
        pPacket->nPacketSize = nPacketSize;
        memcpy(pPacket->packet, buffer, nPacketSize);
        pPacket->pProcessPtr = this;
        pPacket->wPacketType = wPacketType;
        g_AsyncProcessMgr.PushPacket(pPacket, AID);
      } else {
        CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 291, "%s - g_AsyncProcessMgr.AllocPacket() failed\n", __FUNCTION__);
      }
    } else if (!ProcessPacket(dwSessionID, buffer, wPacketType, nPacketSize)) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 296, "ProcessPacket Failed. [PKTType: %d], [PKTSize: %d]", wPacketType, nPacketSize);
      return false;
    }

    buffer += nPacketSize;
    nRead += nPacketSize;
    m_BeforePKT = wPacketType;
    m_BeforePKTRecvSize = *len;
    m_BeforePKTOrgSize = nPacketSize;
  }
  *len = nRead;
  return true;
}

// OFFSET: 0x00412B91
// FUNCTION: fn_00598
bool CAccountProcess::ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize) {
  switch (wPacketType) {
  case 0x0186:
    return ProcessPacket_CheckServer(dwSessionID, pPacket);
  case 0x2906:
  case 0x29B6:
  case 0x29BA:
  case 0x29D0:
  case 0x2A3A:
  case 0x2ACA:
  case 0x2AE0:
    return ProcessPacket_Logon(dwSessionID, pPacket);
  case 0x2907:
    return ProcessPacket_Relogon(dwSessionID, pPacket);
  case 0x290D:
  case 0x2973:
    return ProcessPacket_Disconnect(dwSessionID, pPacket);
  case 0x297D:
    return true;
  case 0x2A01:
    return true;
  case 0x2A9D:
    return true;
  case 0x2980:
    return ProcessPacket_ack_RemainTime(dwSessionID, pPacket);
  case 0x2982:
    return ProcessPacket_LivingAccount(dwSessionID, pPacket);
  case 0x2995:
    return ProcessPacket_MoveServer(dwSessionID, pPacket);
  case 0x2996:
    return ProcessPacket_ReturnServer(dwSessionID, pPacket);
  case 0x29B9:
    return ProcessPacket_ack_LimitInfo(dwSessionID, pPacket);
  case 0x29C2:
    return ProcessPacket_ack_LimitLevel(dwSessionID, pPacket);
  case 0x29E6:
    return ProcessPacket_LimitInfo(dwSessionID, pPacket);
  case 0x29EC:
    return ProcessPacket_CheckAccount(dwSessionID, pPacket);
  default:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 429, "Header not found, sent from Account Server %d\n", wPacketType);
    return false;
  }
}

// OFFSET: 0x00412D45
// FUNCTION: fn_00599
bool CAccountProcess::ProcessPacket_CheckAccount(DWORD dwSessionID, char* pPacket) {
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

// OFFSET: 0x00412DC5
// FUNCTION: fn_00601
bool CAccountProcess::ProcessPacket_Disconnect(DWORD dwSessionID, char* pPacket) {
  PACKET_DISCONNECT* p = reinterpret_cast<PACKET_DISCONNECT*>(pPacket);
  PACKET_DISCONNECT zonePacket;
  zonePacket.AID = p->AID;
  zonePacket.ErrorCode = p->ErrorCode;
  if (0x2973 == p->PacketType) {
    zonePacket.PacketType = 0x2974;
  } else {
    zonePacket.PacketType = 0x290E;
  }
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket));

  CUserVerify::m_cpSelf->DeleteUserVerify(p->AID);
  if (g_bUseCharacterPassword) {
    ClearCharPasswdMap(p->AID);
  }

  CLoginRequestMgr::lcRequest request;
  memset(&request, 0, sizeof(request));
  const BOOL bRequest = CLoginRequestMgr::m_cpSelf->Pop(p->AID, &request);
  USERINFO userInfo = {0};
  const BOOL bUser = CUserList::m_cpSelf->Pop(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo));
  if (!bRequest && !bUser) {
    return true;
  }

  PACKET_NOTIFY_BAN packet = {0x81};
  packet.ErrorCode = p->ErrorCode;
  switch (packet.ErrorCode) {
  case BAN_IP_OVERFLOW:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1629, "ProcessPacket_Disconnect - %s  reason: BAN_IP_OVERFLOW(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_PAY_OUT:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1640, "ProcessPacket_Disconnect - %s  reason: BAN_PAY_OUT(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_PAY_SUSPEND:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1651, "ProcessPacket_Disconnect - %s  reason: BAN_PAY_SUSPEND(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_PAY_CHANGE:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1662, "ProcessPacket_Disconnect - %s  reason: BAN_PAY_CHANGE(%d)\n", userInfo.ID, packet.ErrorCode);
    packet.ErrorCode = p->ErrorCode;
    break;
  case BAN_PAY_WRONGIP:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1680, "ProcessPacket_Disconnect - %s  reason: BAN_PAY_WRONGIP(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_PAY_PNGAMEROOM:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1691, "ProcessPacket_Disconnect - %s  reason: BAN_PAY_PNGAMEROOM(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_NOT_SETTLED:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1702, "ProcessPacket_Disconnect - %s  reason: BAN_NOT_SETTLED(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_PC_IP_UNFAIR:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1713, "ProcessPacket_Disconnect - %s  reason: BAN_PC_IP_UNFAIR(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_SHUTDOWN_TEENAGER:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1739, "ProcessPacket_Disconnect - %s  reason: (BAN_SHUTDOWN_TEENAGER || BAN_PLANNED_TIME_SHUTDOWN) - (%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  case BAN_BILLING_SERVER_ERROR:
    CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 1751, "ProcessPacket_Disconnect - %s  reason: BAN_BILLING_SERVER_ERROR(%d)\n", userInfo.ID, packet.ErrorCode);
    break;
  }

  if (bRequest) {
    if (request.m_pProcess != NULL) {
      request.m_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), request.unknown_0004, false);
      request.m_pProcess->CloseOuter(request.unknown_0004, 5000);
    }
  } else if (bUser) {
    if (userInfo.pProcess != NULL) {
      userInfo.pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), userInfo.dwSessionID, false);
      userInfo.pProcess->CloseOuter(userInfo.dwSessionID, 5000);
    }
  }
  return true;
}

// OFFSET: 0x00413083
// FUNCTION: fn_00602
bool CAccountProcess::ProcessPacket_LimitInfo(DWORD dwSessionID, char* pPacket) {
  PACKET_REQ_LIMIT_INFO* p = reinterpret_cast<PACKET_REQ_LIMIT_INFO*>(pPacket);
  switch (p->Result) {
  case 1: {
    USERINFO userInfo = {0};
    if (CUserList::m_cpSelf->Pop(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true) {
      userInfo.unknown_00DC = p->unknown_000C;
      userInfo.unknown_00E9 = false;

      PACKET_LIMIT_INFO packet;
      memset(&packet, 0, sizeof(packet));
      MakePacketLimitInfo(&packet, &userInfo, userInfo.unknown_0008);
      packet.unknown_000A = 1;
      CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
      CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
    }
    break;
  }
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

// OFFSET: 0x0041316B
// FUNCTION: fn_00604
bool CAccountProcess::ProcessPacket_Logon(DWORD dwSessionID, char* pPacket) {
  PACKET_AH_LOGON* p = reinterpret_cast<PACKET_AH_LOGON*>(pPacket);
  CEnterTraceLog::GetObj()->WriteFmt("AccountProcess.cpp", 871, NIPAddr(0), "[%d] recv AH_LOGON", p->AID);

  CLoginRequestMgr::lcRequest request;
  if (!CLoginRequestMgr::m_cpSelf->Pop(p->AID, &request)) {
    CEnterTraceLog::GetObj()->WriteFmt("AccountProcess.cpp", 878, NIPAddr(0), "[%d] fail not request LOGIN at ASVR", p->AID);
    return true;
  }

  if (g_nAdultCheck) {
    const int nAge = GetAge(p->Birthday);
    if (nAge <= 17) {
      CEnterTraceLog::GetObj()->WriteFmt("AccountProcess.cpp", 901, NIPAddr(0), "[%d] fail adult world age(%d)", p->AID, nAge);
      PACKET_NOTIFY_BAN packet;
      packet.PacketType = 0x81;
      packet.ErrorCode = BAN_ADULT;
      if (request.m_pProcess != NULL) {
        request.m_pProcess->Send(reinterpret_cast<char*>(&p->AID), sizeof(p->AID), request.unknown_0004, false);
        request.m_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), request.unknown_0004, false);
        request.m_pProcess->SetDisconnectTime(request.unknown_0004, 5000);

        PACKET_HA_LOGON_REFUSED refused = {0};
        refused.PacketType = 0x290C;
        refused.AID = p->AID;
        refused.unknown_000A = 0;
        CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&refused), sizeof(refused));
      }
      return true;
    }
  }

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Pop(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true) {
    PACKET_NOTIFY_BAN packet;
    packet.PacketType = 0x81;
    packet.ErrorCode = BAN_DUPLICATE;
    if (userInfo.pProcess != NULL) {
      userInfo.pProcess->unknown_003D = false;
      userInfo.pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), userInfo.dwSessionID, false);
      userInfo.pProcess->SetDisconnectTime(userInfo.dwSessionID, 5000);
    }
    CEnterTraceLog::GetObj()->WriteFmt("AccountProcess.cpp", 978, NIPAddr(0), "[%d] fail duplicate UserList", p->AID);
  }

  PACKET_DISCONNECT zonePacket;
  zonePacket.PacketType = 0x2974;
  zonePacket.AID = p->AID;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket));

  memset(&userInfo, 0, sizeof(userInfo));
  userInfo.unknown_007C = request.unknown_0008;
  userInfo.dwSessionID = request.unknown_0004;
  userInfo.pProcess = request.m_pProcess;
  SetUserInfoServerID(&userInfo, -1);
  userInfo.AID = p->AID;
  memcpy(userInfo.Birthday, p->Birthday, sizeof(p->Birthday));
  memcpy(userInfo.Email, p->Email, sizeof(p->Email));
  _snprintf_s(userInfo.ID, sizeof(userInfo.ID), _TRUNCATE, "%s", p->ID);
  if (0x2A9B != p->PacketType) {
    if (p->PacketType == 0x29D0 || p->PacketType == 0x2AC1 || p->PacketType == 0x2AE0) {
      userInfo.RateType = p->RateType;
    } else if (p->PacketType == 0x29B6) {
      userInfo.RateType = p->unknown_006A;
    }
  }
  userInfo.bAuthSecondPW = CSecondPasswdMgr::m_cpSelf->GetMoveServerUser(p->AID);
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
  CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);
  userInfo.pProcess->OnAccountPacket(pPacket, userInfo.dwSessionID, userInfo.RateType);
  return true;
}

// OFFSET: 0x00413513
// FUNCTION: fn_00605
bool CAccountProcess::ProcessPacket_MoveServer(DWORD dwSessionID, char* pPacket) {
  PACKET_AH_MOVE_SERVER* p = reinterpret_cast<PACKET_AH_MOVE_SERVER*>(pPacket);
  CLoginRequestMgr::lcRequest request;
  if (!CLoginRequestMgr::m_cpSelf->Pop(static_cast<unsigned long>((static_cast<__int64>(p->AIDHigh) << 32) | p->AID), &request)) {
    return true;
  }

  if (g_nAdultCheck) {
    if (GetAge(p->Birthday) <= 17) {
      PACKET_NOTIFY_BAN packet;
      packet.PacketType = 0x81;
      packet.ErrorCode = BAN_ADULT;
      if (request.m_pProcess != NULL) {
        request.m_pProcess->Send(reinterpret_cast<char*>(&p->AID), sizeof(p->AID), request.unknown_0004, false);
        request.m_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), request.unknown_0004, false);
        request.m_pProcess->SetDisconnectTime(request.unknown_0004, 5000);
      }
      return true;
    }
  }

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Pop(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true) {
    PACKET_NOTIFY_BAN packet;
    packet.PacketType = 0x81;
    packet.ErrorCode = BAN_DUPLICATE;
    if (userInfo.pProcess != NULL) {
      userInfo.pProcess->unknown_003D = false;
      userInfo.pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), userInfo.dwSessionID, false);
      userInfo.pProcess->SetDisconnectTime(userInfo.dwSessionID, 5000);
    }
  }

  PACKET_DISCONNECT zonePacket;
  zonePacket.PacketType = 0x2974;
  zonePacket.AID = p->AID;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket));

  memset(&userInfo, 0, sizeof(userInfo));
  userInfo.AID = p->AID;
  userInfo.unknown_007C = request.unknown_0008;
  userInfo.dwSessionID = request.unknown_0004;
  userInfo.pProcess = request.m_pProcess;
  SetUserInfoServerID(&userInfo, -1);
  memcpy(userInfo.Email, p->Email, sizeof(p->Email));
  memcpy(userInfo.ID, p->ID, sizeof(p->ID));
  memcpy(userInfo.Birthday, p->Birthday, sizeof(p->Birthday) - 1);
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
  if (userInfo.pProcess != NULL) {
    PACKET_AH_USER_INFO packet;
    packet.AID = p->AID;
    memcpy(packet.Email, p->Email, sizeof(packet.Email));
    memcpy(packet.ID, p->ID, sizeof(packet.ID));
    memcpy(packet.Birthday, p->Birthday, sizeof(packet.Birthday));
    packet.unknown_005E = p->unknown_0068;
    if (p->PacketType == 0x2995) {
      packet.PacketType = 0x2906;
    } else {
      packet.PacketType = 0x2907;
    }
    userInfo.pProcess->OnAccountPacket(reinterpret_cast<char*>(&packet), userInfo.dwSessionID, 0);
  }
  return true;
}

// OFFSET: 0x004137B8
// FUNCTION: fn_00606
bool CAccountProcess::ProcessPacket_Relogon(DWORD dwSessionID, char* pPacket) {
  PACKET_AH_LOGON* p = reinterpret_cast<PACKET_AH_LOGON*>(pPacket);
  CLoginRequestMgr::lcRequest request;
  if (CLoginRequestMgr::m_cpSelf->Pop(p->AID, &request) && request.m_pProcess != NULL) {
    request.m_pProcess->OnAccountPacket(pPacket, request.unknown_0004, 0);
  }
  return true;
}

// OFFSET: 0x004137F1
// FUNCTION: fn_00607
bool CAccountProcess::ProcessPacket_ReturnServer(DWORD dwSessionID, char* pPacket) {
  PACKET_AH_MOVE_SERVER* p = reinterpret_cast<PACKET_AH_MOVE_SERVER*>(pPacket);
  CLoginRequestMgr::lcRequest request;
  if (CLoginRequestMgr::m_cpSelf->Pop(static_cast<unsigned long>((static_cast<__int64>(p->AIDHigh) << 32) | p->AID), &request) && request.m_pProcess != NULL) {
    PACKET_AH_USER_INFO packet;
    packet.AID = p->AID;
    memcpy(packet.Email, p->Email, sizeof(packet.Email));
    memcpy(packet.ID, p->ID, sizeof(packet.ID));
    memcpy(packet.Birthday, p->Birthday, sizeof(packet.Birthday));
    packet.unknown_005E = p->unknown_0068;
    if (p->PacketType == 0x2995) {
      packet.PacketType = 0x2906;
    } else {
      packet.PacketType = 0x2907;
    }
    request.m_pProcess->OnAccountPacket(reinterpret_cast<char*>(&packet), request.unknown_0004, 0);
  }
  return true;
}

// OFFSET: 0x0041388E
// FUNCTION: fn_00608
bool CAccountProcess::ProcessPacket_ack_LimitInfo(DWORD dwSessionID, char* pPacket) {
  PACKET_ACK_LIMIT_INFO* p = reinterpret_cast<PACKET_ACK_LIMIT_INFO*>(pPacket);
  CCriticalErrorLog::m_cpSelf->WriteFmt("AccountProcess.cpp", 442, "Recv - ACC ProcessPacket_ack_LimitInfo\n");

  PACKET_LIMIT_INFO packet;
  memset(&packet, 0, sizeof(packet));
  switch (g_nLimitLevel) {
  case 4:
  case 7: {
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    const float rate = static_cast<float>(1.0 - static_cast<float>(p->unknown_0006 - 1) * 0.5);
    packet.unknown_0022 = rate;
    packet.unknown_002A = rate;
    packet.unknown_0026 = 1.0f;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  }
  case 5:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_002A = 1.0f;
    packet.unknown_0022 = 1.0f;
    packet.unknown_002E = 3;
    packet.unknown_0026 = 1.0f;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  case 15:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_002A = 1.5f;
    packet.unknown_0026 = 0.5f;
    packet.unknown_0022 = 1.5f;
    packet.unknown_002E = 4;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  case 22:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_000A = 1;
    packet.unknown_0026 = 1.0f;
    packet.unknown_0022 = 1.0f;
    packet.unknown_002A = 1.0f;
    if (p->unknown_0006 != 0) {
      if (p->unknown_0006 & 4) {
        packet.unknown_002A = 1.0f;
        packet.unknown_0022 = 1.168f;
        packet.unknown_0026 = 0.4f;
      }
      packet.unknown_002E = 1;
    }
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  case 25:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_002A = 1.5f;
    packet.unknown_0026 = 0.5f;
    packet.unknown_0022 = 1.5f;
    packet.unknown_002E = 3;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  case 26: {
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    const float rate = static_cast<float>(1.0 - static_cast<float>(p->unknown_0006 - 1) * 0.5);
    packet.unknown_0022 = rate;
    packet.unknown_002A = rate;
    packet.unknown_0026 = 1.0f;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  }
  case 31:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_000A = 1;
    if (p->unknown_0006 != 0) {
      packet.unknown_002A = 1.5f;
      packet.unknown_0022 = 1.5f;
      packet.unknown_0026 = 0.2f;
      packet.unknown_002E = 3;
    } else {
      packet.unknown_002A = 1.0f;
      packet.unknown_0022 = 1.0f;
      packet.unknown_0026 = 1.0f;
      packet.unknown_002E = 0;
    }
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  case 35:
    packet.PacketType = 0x29B5;
    packet.AID = p->AID;
    packet.unknown_002E = 3;
    packet.unknown_002A = 2.0f;
    packet.unknown_0026 = 0.2f;
    packet.unknown_0022 = 1.5f;
    packet.unknown_000A = 1;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  }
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

// OFFSET: 0x00413B4F
// FUNCTION: fn_00611
void CAccountProcess::Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast) {
  if (m_pClient != NULL) {
    m_pClient->Send(in_pBuf, in_dwLen);
  }
}

// OFFSET: 0x00413B68
// FUNCTION: fn_00612
void CAccountProcess::SetClient(CAccountClient* in_pClient) {
  m_pClient = in_pClient;
}
