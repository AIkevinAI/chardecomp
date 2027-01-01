#include "ZoneSvrProcess.h"

#include "CUserVerify.h"
#include "CZoneServerInfoList.h"
#include "Character.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountClient.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneServer.h"
#include "Character.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneSessionObject.h"
#include "RagnarokLobbyServer/Network3/Stream.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/CPacketLengthMap.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/CGlobalInfoDB.h"
#include "RagnarokLobbyServer/common/Network.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "SecondPasswdMgr.h"
#include "UserList.h"
#include "UserProcess.h"

#include <utility>
#include "UserList.h"

#include <vector>
#include <vector>

#pragma pack(push, 1)
struct PACKET_290B {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ BYTE unknown_0006;
};

struct PACKET_290C {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD unknown_0002;
  /* 0006 */ DWORD AID;
  /* 000A */ BYTE unknown_000A;
};

struct PACKET_290F {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_2910 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_2913 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_2914 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD unknown_0006;
  /* 000A */ int ServerID;
};

struct PACKET_2915 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD unknown_0006;
};

struct PACKET_2932 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_HZ_PING_LIVE {
  /* 0000 */ short PacketType;
};

struct PACKET_ZH_REQ_REMAINTIME {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_2974 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char unknown_0006;
};

struct PACKET_29B8 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_2A24 {
  /* 0000 */ short PacketType;
  /* 0002 */ int ServerID;
  /* 0006 */ bool bConnected;
  /* 0007 */ bool bFull;
};

struct PACKET_2A25 {
  /* 0000 */ short PacketType;
  /* 0002 */ int MaxUserCount;
  /* 0006 */ int UserCount;
};

struct PACKET_2A33 {
  /* 0000 */ short PacketType;
  /* 0002 */ int UserCount;
};

struct PACKET_2A34 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ BYTE unknown_0006;
  /* 0007 */ int UserCount;
};

struct PACKET_2A84 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD unknown_0006;
  /* 000A */ DWORD unknown_000A;
};

struct PACKET_2A85 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD unknown_0006;
  /* 000A */ DWORD unknown_000A;
  /* 000E */ int UserCount;
};

struct PACKET_2A9C {
  /* 0000 */ short PacketType;
  /* 0002 */ bool bResult;
  /* 0003 */ char unknown_0003[24];
  /* 001B */ DWORD AID;
  /* 001F */ DWORD unknown_001F;
  /* 0023 */ DWORD unknown_0023;
  /* 0027 */ DWORD unknown_0027;
  /* 002B */ bool unknown_002B;
};

struct PACKET_2ABB {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ DWORD AID;
  /* 0008 */ bool unknown_0008;
  /* 0009 */ int unknown_0009;
  /* 000D */ int unknown_000D;
  /* 0011 */ int unknown_0011;
  /* 0015 */ int unknown_0015;
};

struct PACKET_2A35 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ int UserCount;
};

struct PACKET_2A3D {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD IP;
  /* 0006 */ short Port;
  /* 0008 */ int ServerID;
};

struct PACKET_2A3E {
  /* 0000 */ short PacketType;
};
#pragma pack(pop)

C_ASSERT(sizeof(PACKET_2A9C) == 0x2C);
C_ASSERT(sizeof(PACKET_2ABB) == 0x19);

// OFFSET: 0x00419385
// FUNCTION: fn_00700
CZoneSvrProcess::CZoneSvrProcess() {
  m_BeforePKT = 0;
  m_BeforePKTRecvSize = 0;
  m_BeforePKTOrgSize = 0;
  m_cpZoneSessionObject = NULL;
}

// OFFSET: 0x004193CF
// FUNCTION: fn_00701
CZoneSvrProcess::~CZoneSvrProcess() {}

// OFFSET: 0x00419419
// FUNCTION: fn_00703
void CZoneSvrProcess::OnClose(const char* in_pSourceFileName, int in_SourceLineNum) {
  CCriticalErrorLog::m_cpSelf->WriteFmt(in_pSourceFileName, in_SourceLineNum, "Zone server %s disconnected.", NIPAddrc(m_dwIP));
  NOutputTextMgr::m_cpSelf->InsertFmt("Zone server %s disconnected.", CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());

  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  CZoneServerInfoList::m_cpSelf->SetConnect(nServerID, 0);

  PACKET_2A24 packet;
  packet.PacketType = 0x2A24;
  packet.ServerID = nServerID;
  packet.bConnected = false;
  packet.bFull = false;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
}

// OFFSET: 0x004194E9
// FUNCTION: fn_00704
bool CZoneSvrProcess::OnConnect() {
  char szIP[100];
  CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
  CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 89, "Zone server %s connected.", szIP);
  NOutputTextMgr::m_cpSelf->InsertFmt("Zone server %s connected.", CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());
  return true;
}

// OFFSET: 0x00419573
// FUNCTION: fn_00705
bool CZoneSvrProcess::OnRecv(char* buffer, int* len) {
  DWORD dwSessionID;
  if (m_pStream == NULL || (dwSessionID = m_pStream->m_dwSessionID) == 0) {
    return false;
  }

  int nTotalSize = *len;
  int nProcessedSize = 0;
  int nRemainSize;
  while (nProcessedSize < nTotalSize) {
    nRemainSize = nTotalSize - nProcessedSize;
    if (nRemainSize < 2) {
      break;
    }

    int wPacketType = *reinterpret_cast<WORD*>(buffer);
    int nPacketSize;
    CPacketLengthMap::lcFindResult result;
    result = g_PacketLengthMap.Find(wPacketType);
    if (result.m_Type == CPacketLengthMap::lcFindResult::TYPE_FIXED) {
      nPacketSize = result.m_Length;
    } else if (result.m_Type == CPacketLengthMap::lcFindResult::TYPE_VARIABLE) {
      if (nRemainSize < 4) {
        break;
      }
      nPacketSize = *reinterpret_cast<WORD*>(buffer + 2);
      if (nPacketSize < result.m_Length) {
        return false;
      }
    } else {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "ZoneSvrProcess.cpp",
        196,
        "recv not defined [pkt: %d] [len: %d] [BeforePKT: %d] [BeforePKTRecvSize: %d] [BeforePKTOrgSize: %d]",
        wPacketType,
        *len,
        m_BeforePKT,
        m_BeforePKTRecvSize,
        m_BeforePKTOrgSize
      );
      return false;
    }

    if (nPacketSize > 1024 || nPacketSize < 2) {
      return false;
    }
    if (nPacketSize > nRemainSize) {
      break;
    }

    if (static_cast<WORD>(wPacketType) == 0x211) {
      ASYNCPACKET* pAsyncPacket = g_AsyncProcessMgr.m_async_packet_pool.Allocate();
      if (pAsyncPacket != NULL) {
        memset(pAsyncPacket, 0, sizeof(ASYNCPACKET));
        pAsyncPacket->dwSessionID = dwSessionID;
        pAsyncPacket->nPacketSize = nPacketSize;
        memcpy(pAsyncPacket->packet, buffer, nPacketSize);
        pAsyncPacket->pProcessPtr = this;
        pAsyncPacket->wPacketType = wPacketType;
        g_AsyncProcessMgr.PushPacket(pAsyncPacket, dwSessionID);
      } else {
        CCriticalErrorLog::m_cpSelf->WriteFmt(
          "ZoneSvrProcess.cpp", 254, "%s - g_AsyncProcessMgr.AllocPacket() failed\n", "CZoneSvrProcess::OnRecv"
        );
      }
    } else if (!this->ProcessPacket(dwSessionID, buffer, wPacketType, nPacketSize)) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "ZoneSvrProcess.cpp", 259, "ProcessPacket Failed. [PKTType: %d], [PKTSize: %d]", wPacketType, nPacketSize
      );
      return false;
    }

    buffer += nPacketSize;
    nProcessedSize += nPacketSize;
    m_BeforePKT = wPacketType;
    m_BeforePKTRecvSize = *len;
    m_BeforePKTOrgSize = nPacketSize;
  }

  *len = nProcessedSize;
  return true;
}

// OFFSET: 0x0041975D
// FUNCTION: fn_00706
void CZoneSvrProcess::DisconnectUser(DWORD dwAID, BYTE byType, int nUserCount) {
  if (nUserCount >= 0) {
    int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
    UpdateUserCount(nServerID, nUserCount);
  }

  if (byType != 1) {
    CUserList::m_cpSelf->Delete(dwAID);
    CUserVerify::m_cpSelf->DeleteUserVerify(dwAID);
    ClearCharPasswdMap(dwAID);
  }

  if (byType == 0) {
    PACKET_290C packet = {0};
    packet.PacketType = 0x290C;
    packet.unknown_000A = 0;
    packet.AID = dwAID;
    CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
}

// OFFSET: 0x004197FC
// FUNCTION: fn_00707
void CZoneSvrProcess::MoveServerUser(DWORD dwSessionID, DWORD dwAID, int nUserCount) {
  if (nUserCount >= 0) {
    int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
    UpdateUserCount(nServerID, nUserCount);
  }

  CUserList::m_cpSelf->Delete(dwAID);
  CUserVerify::m_cpSelf->DeleteUserVerify(dwAID);
  CSecondPasswdMgr::m_cpSelf->SetMoveServerUser(dwAID);

  PACKET_290F packet;
  packet.PacketType = 0x290F;
  packet.AID = dwAID;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
}

// OFFSET: 0x00419872
// FUNCTION: fn_00708
void CZoneSvrProcess::OnPingLive(DWORD dwSessionID, char* pPacket) {
  PACKET_HZ_PING_LIVE packet;
  packet.PacketType = 0x2A92;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
}

// OFFSET: 0x00419893
// FUNCTION: fn_00709
bool CZoneSvrProcess::ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize) {
  switch (wPacketType) {
  case 0x211:
    return true;
  case 0x2904:
    return true;
  case 0x2908:
    return OnPacket2908(dwSessionID, pPacket);
  case 0x290B:
    return OnDisconnectUser(dwSessionID, pPacket);
  case 0x2910: {
    PACKET_2910* p = reinterpret_cast<PACKET_2910*>(pPacket);
    MoveServerUser(dwSessionID, p->AID, -1);
    return true;
  }
  case 0x2912:
    return true;
  case 0x2913:
    return OnUpdateUserVerify(dwSessionID, pPacket);
  case 0x2914:
    return OnMoveServerUser(dwSessionID, pPacket);
  case 0x297E:
    return OnReqRemainTime(dwSessionID, pPacket);
  case 0x29BB:
    return true;
  case 0x29DA:
    return OnPacket29DA(dwSessionID, pPacket);
  case 0x29EB:
    return true;
  case 0x2A25:
    return OnMaxUserCount(dwSessionID, pPacket);
  case 0x2A33:
    return OnUserCount(dwSessionID, pPacket);
  case 0x2A34:
    return OnDisconnectUserWithCount(dwSessionID, pPacket);
  case 0x2A35: {
    PACKET_2A35* p = reinterpret_cast<PACKET_2A35*>(pPacket);
    MoveServerUser(dwSessionID, p->AID, p->UserCount);
    return true;
  }
  case 0x2A3D:
    return OnZoneAuth(dwSessionID, pPacket);
  case 0x2A7F:
    return true;
  case 0x2A84:
    return OnReqUserData(dwSessionID, pPacket);
  case 0x2A85:
    return OnVerifyUser(dwSessionID, pPacket);
  case 0x2A91:
    OnPingLive(dwSessionID, pPacket);
    return true;
  }

  CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 414, "Header not found, sent from Zone Server %d\n", wPacketType);
  return false;
}

// OFFSET: 0x00419A67
// FUNCTION: fn_00710
bool CZoneSvrProcess::OnDisconnectUser(DWORD dwSessionID, char* pPacket) {
  PACKET_290B* p = reinterpret_cast<PACKET_290B*>(pPacket);
  DisconnectUser(p->AID, p->unknown_0006, -1);
  return true;
}

// OFFSET: 0x00419A82
// FUNCTION: fn_00711
bool CZoneSvrProcess::OnMoveServerUser(DWORD dwSessionID, char* pPacket) {
  PACKET_2914* p = reinterpret_cast<PACKET_2914*>(pPacket);

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true) {
    SetUserInfoServerID(&userInfo, p->ServerID);
    userInfo.unknown_0014 = 0;
    userInfo.unknown_00E9 = true;
    CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
  }

  PACKET_2915 packet;
  packet.PacketType = 0x2915;
  packet.AID = p->AID;
  packet.unknown_0006 = p->unknown_0006;
  this->Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
  return true;
}

// OFFSET: 0x00419B3C
// FUNCTION: fn_00712
bool CZoneSvrProcess::OnUpdateUserVerify(DWORD dwSessionID, char* pPacket) {
  PACKET_2913* p = reinterpret_cast<PACKET_2913*>(pPacket);
  CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);

  PACKET_2932 packet;
  packet.PacketType = 0x2932;
  packet.AID = p->AID;
  CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  return true;
}

// FOLDED: fn_00712
bool CZoneSvrProcess::OnPacket29DA(DWORD dwSessionID, char* pPacket) {
  PACKET_2913* p = reinterpret_cast<PACKET_2913*>(pPacket);
  CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);

  PACKET_2932 packet;
  packet.PacketType = 0x2932;
  packet.AID = p->AID;
  CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  return true;
}

// OFFSET: 0x00419B7F
// FUNCTION: fn_00713
bool CZoneSvrProcess::OnReqRemainTime(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_REQ_REMAINTIME* p = reinterpret_cast<PACKET_ZH_REQ_REMAINTIME*>(pPacket);
  p->PacketType = 0x297F;
  CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(p), sizeof(PACKET_ZH_REQ_REMAINTIME));
  return true;
}

// OFFSET: 0x00419BA1
// FUNCTION: fn_00714
bool CZoneSvrProcess::OnDisconnectUserWithCount(DWORD dwSessionID, char* pPacket) {
  PACKET_2A34* p = reinterpret_cast<PACKET_2A34*>(pPacket);
  DisconnectUser(p->AID, p->unknown_0006, p->UserCount);
  return true;
}

// OFFSET: 0x00419BBD
// FUNCTION: fn_00715
bool CZoneSvrProcess::OnZoneAuth(DWORD dwSessionID, char* pPacket) {
  PACKET_2A3D* p = reinterpret_cast<PACKET_2A3D*>(pPacket);
  CZoneServerInfoList* pZoneServerInfoList = CZoneServerInfoList::m_cpSelf;
  int nServerID = pZoneServerInfoList->GetSID(p->IP, p->Port);
  if (nServerID != p->ServerID) {
    NOutputTextMgr::m_cpSelf->InsertFmt("Zone Auth Failed. (ZSID:%d, ZoneListenPort:%d)", nServerID, p->Port);
    CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 2247, "Zone Auth Failed. (ZSID:%d, ZoneListenPort:%d)", nServerID, p->Port);
    return false;
  }

  m_nPort = p->Port;
  if (!CGlobalInfoDB::m_cpSelf->GetUnknown0004() && !pZoneServerInfoList->IsZoneServer(m_dwIP, m_nPort)) {
    char szIP[100] = {0};
    CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
    CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 2260, "not zone server connected %s\n", szIP);
    NOutputTextMgr::m_cpSelf->InsertFmt("not zone server connected %s\n", szIP);
    return false;
  }

  m_cpZoneSessionObject->m_ServerID = nServerID;
  unsigned int nUpdateSeq = CZoneServerInfoList::m_cpSelf->SetConnect(nServerID, 1);

  PACKET_2A24 packet;
  packet.PacketType = 0x2A24;
  packet.ServerID = nServerID;
  packet.bConnected = true;
  packet.bFull = false;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));

  std::vector<SZONESERVERINFO> updateList = CZoneServerInfoList::m_cpSelf->GetZoneServerUpdateList(nUpdateSeq);
  for (std::vector<SZONESERVERINFO>::iterator iter = updateList.begin(); iter != updateList.end(); ++iter) {
    if (iter->bConnect) {
      packet.ServerID = iter->ZSID;
      packet.bConnected = true;
      packet.bFull = iter->IsBusy;
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), m_dwSessionID, false);
    }
  }

  {
    PACKET_2A3E authPacket;
    authPacket.PacketType = 0x2A3E;
    Send(reinterpret_cast<char*>(&authPacket), sizeof(authPacket), dwSessionID, false);
  }

  CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 2293, "Zone Auth Completed. (ZSID:%d, Port:%d)", nServerID, p->Port);
  NOutputTextMgr::m_cpSelf->InsertFmt("Zone Auth Completed. (ZSID:%d, Port:%d)", nServerID, p->Port);
  return true;
}

// OFFSET: 0x00419DB3
// FUNCTION: fn_00716
bool CZoneSvrProcess::OnMaxUserCount(DWORD dwSessionID, char* pPacket) {
  PACKET_2A25* p = reinterpret_cast<PACKET_2A25*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  CZoneServerInfoList::m_cpSelf->SetMaxUserCount(nServerID, p->MaxUserCount);
  UpdateUserCount(nServerID, p->UserCount);
  return true;
}

// OFFSET: 0x00419DF4
// FUNCTION: fn_00717
bool CZoneSvrProcess::OnUserCount(DWORD dwSessionID, char* pPacket) {
  PACKET_2A33* p = reinterpret_cast<PACKET_2A33*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  UpdateUserCount(nServerID, p->UserCount);
  return true;
}

// OFFSET: 0x00419E20
// FUNCTION: fn_00718
void CZoneSvrProcess::Send(char* buf, DWORD len, DWORD dwSessionID, bool bBroadcast) {
  if (m_cpZoneSessionObject != NULL) {
    m_cpZoneSessionObject->Send(buf, len);
  }
}

// OFFSET: 0x00419E46
// FUNCTION: fn_00720
void CZoneSvrProcess::UpdateUserCount(int nServerID, int nUserCount) {
  std::pair<bool, bool> result = CZoneServerInfoList::m_cpSelf->SetUserCount(nServerID, nUserCount);
  if (result.first == true) {
    PACKET_2A24 packet;
    packet.PacketType = 0x2A24;
    packet.ServerID = nServerID;
    packet.bConnected = true;
    packet.bFull = result.second;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
}

// OFFSET: 0x00419E95
// FUNCTION: fn_00721
int MakePacketLimitInfo(PACKET_LIMIT_INFO* out_pPacket, USERINFO* in_pUserInfo, DWORD in_dwUnknown) {
  return 0;
}

// OFFSET: 0x00419E98
// FUNCTION: fn_00722
std::vector<char> MakePacket2ABB(const SUSER_DATA& in_UserData, bool in_b0008) {
  PACKET_2ABB packet = {0};
  packet.PacketType = 0x2ABB;
  packet.unknown_0009 = 100;
  packet.unknown_000D = 100;
  packet.unknown_0011 = 100;
  int value = 300;
  packet.unknown_0008 = in_b0008;
  packet.AID = in_UserData.AID;
  if (g_ServerConfig.ServerType) {
    value = 600;
  }
  packet.unknown_0015 = value;

  std::vector<char> buffer;
  buffer.insert(buffer.end(), reinterpret_cast<char*>(&packet), reinterpret_cast<char*>(&packet) + sizeof(packet));
  reinterpret_cast<PACKET_2ABB*>(&buffer[0])->PacketLength = static_cast<short>(buffer.size());
  return buffer;
}

// OFFSET: 0x00419F38
// FUNCTION: fn_00723
bool CZoneSvrProcess::OnPacket2908(DWORD dwSessionID, char* pPacket) {
  return true;
}

// OFFSET: 0x00419F3D
// FUNCTION: fn_00724
bool CZoneSvrProcess::OnReqUserData(DWORD dwSessionID, char* pPacket) {
  PACKET_2A84* p = reinterpret_cast<PACKET_2A84*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  SUSER_DATA userData = {0};
  if (CUserList::m_cpSelf->Get(p->AID, &userData) == true && p->unknown_000A == userData.unknown_007C && userData.unknown_0008 == p->unknown_0006 &&
      userData.ServerID == nServerID) {
    std::vector<char> buffer = MakePacket2ABB(userData, !userData.unknown_00E9);
    Send(&buffer[0], buffer.size(), dwSessionID, false);

    PACKET_2A9C packet = {0};
    packet.PacketType = 0x2A9C;
    packet.AID = userData.AID;
    memcpy_s(packet.unknown_0003, sizeof(packet.unknown_0003), userData.unknown_002E, sizeof(packet.unknown_0003) - 1);
    packet.unknown_0027 = userData.unknown_000C;
    packet.bResult = true;
    packet.unknown_0023 = 0;
    packet.unknown_001F = p->unknown_0006;
    packet.unknown_002B = !userData.unknown_00E9;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
    return true;
  }

  PACKET_2A9C packet = {0};
  packet.PacketType = 0x2A9C;
  packet.AID = p->AID;
  packet.bResult = false;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
  return true;
}

// OFFSET: 0x0041A0BE
// FUNCTION: fn_00725
bool CZoneSvrProcess::OnVerifyUser(DWORD dwSessionID, char* pPacket) {
  PACKET_2A85* p = reinterpret_cast<PACKET_2A85*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  UpdateUserCount(nServerID, p->UserCount);

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true && p->unknown_000A == userInfo.unknown_007C &&
      p->unknown_0006 == userInfo.unknown_0008 && nServerID == userInfo.ServerID) {
    CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);
    if (g_nLimitLevel != 0) {
      PACKET_29B8 packet = {0x29B8};
      packet.AID = p->AID;
      CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
    }
  } else {
    PACKET_2974 packet = {0x2974};
    packet.AID = p->AID;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
  return true;
}
