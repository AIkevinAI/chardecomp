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
struct PACKET_ZH_CHAR_EXIT {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ BYTE DisconnectType;
};

struct PACKET_HA_CHAR_EXIT {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD TotalUsingTime;
  /* 0006 */ DWORD AID;
  /* 000A */ BYTE ExitType;
};

struct PACKET_HZ_ACK_RESTART {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_ZH_RESTART {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_ZH_SAVECHARINFO {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_ZH_MAPMOVE {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD NAID;
  /* 000A */ int ServerID;
};

struct PACKET_HZ_ACK_MAPMOVE {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD NAID;
};

struct PACKET_HA_PCINFOUPDATE {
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

struct PACKET_HZ_DISCONNECT_RIGHTNOW {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char ErrorCode;
};

struct PACKET_HA_REQ_PLAYING_LIMITINFO {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
};

struct PACKET_HZ_ZSVR_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ int ServerID;
  /* 0006 */ bool bConnected;
  /* 0007 */ bool bFull;
};

struct PACKET_ZH_ZSVR_INFO {
  /* 0000 */ short PacketType;
  /* 0002 */ int MaxUserCount;
  /* 0006 */ int UserCount;
};

struct PACKET_ZH_USER_COUNT_ACK {
  /* 0000 */ short PacketType;
  /* 0002 */ int UserCount;
};

struct PACKET_ZH_CHAR_EXIT2 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ BYTE DisconnectType;
  /* 0007 */ int UserCount;
};

struct PACKET_ZH_LOGON2RD {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD GID;
  /* 000A */ DWORD AuthCode;
};

struct PACKET_ZH_START2RD {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD GID;
  /* 000A */ DWORD AuthCode;
  /* 000E */ int UserCount;
};

struct PACKET_HZ_LOGON_TW {
  /* 0000 */ short PacketType;
  /* 0002 */ bool bResult;
  /* 0003 */ char ID[24];
  /* 001B */ DWORD AID;
  /* 001F */ DWORD GID;
  /* 0023 */ DWORD TotalUsingTime;
  /* 0027 */ DWORD CharNum;
  /* 002B */ bool bWorldEntrance;
};

struct PACKET_HZ_PERSONAL_INFORMATION_TW {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ DWORD AID;
  /* 0008 */ bool bWorldEntrance;
  /* 0009 */ int Exp;
  /* 000D */ int Death;
  /* 0011 */ int Drop;
  /* 0015 */ int MaxStoreCnt;
};

struct PACKET_ZH_RESTART2 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ int UserCount;
};

struct PACKET_ZH_AUTH_REQ {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD IP;
  /* 0006 */ short Port;
  /* 0008 */ int ServerID;
};

struct PACKET_HZ_AUTH_ACK {
  /* 0000 */ short PacketType;
};
#pragma pack(pop)

C_ASSERT(sizeof(PACKET_HZ_LOGON_TW) == 0x2C);
C_ASSERT(sizeof(PACKET_HZ_PERSONAL_INFORMATION_TW) == 0x19);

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

  PACKET_HZ_ZSVR_INFO packet;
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
    PACKET_HA_CHAR_EXIT packet = {0};
    packet.PacketType = 0x290C;
    packet.ExitType = 0;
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

  PACKET_HZ_ACK_RESTART packet;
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
    return OnLogon(dwSessionID, pPacket);
  case 0x290B:
    return OnDisconnectUser(dwSessionID, pPacket);
  case 0x2910: {
    PACKET_ZH_RESTART* p = reinterpret_cast<PACKET_ZH_RESTART*>(pPacket);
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
    return OnPlayerAlive(dwSessionID, pPacket);
  case 0x29EB:
    return true;
  case 0x2A25:
    return OnMaxUserCount(dwSessionID, pPacket);
  case 0x2A33:
    return OnUserCount(dwSessionID, pPacket);
  case 0x2A34:
    return OnDisconnectUserWithCount(dwSessionID, pPacket);
  case 0x2A35: {
    PACKET_ZH_RESTART2* p = reinterpret_cast<PACKET_ZH_RESTART2*>(pPacket);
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
  PACKET_ZH_CHAR_EXIT* p = reinterpret_cast<PACKET_ZH_CHAR_EXIT*>(pPacket);
  DisconnectUser(p->AID, p->DisconnectType, -1);
  return true;
}

// OFFSET: 0x00419A82
// FUNCTION: fn_00711
bool CZoneSvrProcess::OnMoveServerUser(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_MAPMOVE* p = reinterpret_cast<PACKET_ZH_MAPMOVE*>(pPacket);

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true) {
    SetUserInfoServerID(&userInfo, p->ServerID);
    userInfo.unknown_0014 = 0;
    userInfo.bMovedServer = true;
    CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
  }

  PACKET_HZ_ACK_MAPMOVE packet;
  packet.PacketType = 0x2915;
  packet.AID = p->AID;
  packet.NAID = p->NAID;
  this->Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
  return true;
}

// OFFSET: 0x00419B3C
// FUNCTION: fn_00712
bool CZoneSvrProcess::OnUpdateUserVerify(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_SAVECHARINFO* p = reinterpret_cast<PACKET_ZH_SAVECHARINFO*>(pPacket);
  CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);

  PACKET_HA_PCINFOUPDATE packet;
  packet.PacketType = 0x2932;
  packet.AID = p->AID;
  CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  return true;
}

// FOLDED: fn_00712
bool CZoneSvrProcess::OnPlayerAlive(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_SAVECHARINFO* p = reinterpret_cast<PACKET_ZH_SAVECHARINFO*>(pPacket);
  CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);

  PACKET_HA_PCINFOUPDATE packet;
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
  PACKET_ZH_CHAR_EXIT2* p = reinterpret_cast<PACKET_ZH_CHAR_EXIT2*>(pPacket);
  DisconnectUser(p->AID, p->DisconnectType, p->UserCount);
  return true;
}

// OFFSET: 0x00419BBD
// FUNCTION: fn_00715
bool CZoneSvrProcess::OnZoneAuth(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_AUTH_REQ* p = reinterpret_cast<PACKET_ZH_AUTH_REQ*>(pPacket);
  CZoneServerInfoList* pZoneServerInfoList = CZoneServerInfoList::m_cpSelf;
  int nServerID = pZoneServerInfoList->GetSID(p->IP, p->Port);
  if (nServerID != p->ServerID) {
    NOutputTextMgr::m_cpSelf->InsertFmt("Zone Auth Failed. (ZSID:%d, ZoneListenPort:%d)", nServerID, p->Port);
    CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 2247, "Zone Auth Failed. (ZSID:%d, ZoneListenPort:%d)", nServerID, p->Port);
    return false;
  }

  m_nPort = p->Port;
  if (!CGlobalInfoDB::m_cpSelf->IsZoneServerCheckSkipped() && !pZoneServerInfoList->IsZoneServer(m_dwIP, m_nPort)) {
    char szIP[100] = {0};
    CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
    CCriticalErrorLog::m_cpSelf->WriteFmt("ZoneSvrProcess.cpp", 2260, "not zone server connected %s\n", szIP);
    NOutputTextMgr::m_cpSelf->InsertFmt("not zone server connected %s\n", szIP);
    return false;
  }

  m_cpZoneSessionObject->m_ServerID = nServerID;
  unsigned int nUpdateSeq = CZoneServerInfoList::m_cpSelf->SetConnect(nServerID, 1);

  PACKET_HZ_ZSVR_INFO packet;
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
    PACKET_HZ_AUTH_ACK authPacket;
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
  PACKET_ZH_ZSVR_INFO* p = reinterpret_cast<PACKET_ZH_ZSVR_INFO*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  CZoneServerInfoList::m_cpSelf->SetMaxUserCount(nServerID, p->MaxUserCount);
  UpdateUserCount(nServerID, p->UserCount);
  return true;
}

// OFFSET: 0x00419DF4
// FUNCTION: fn_00717
bool CZoneSvrProcess::OnUserCount(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_USER_COUNT_ACK* p = reinterpret_cast<PACKET_ZH_USER_COUNT_ACK*>(pPacket);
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
    PACKET_HZ_ZSVR_INFO packet;
    packet.PacketType = 0x2A24;
    packet.ServerID = nServerID;
    packet.bConnected = true;
    packet.bFull = result.second;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
}

// OFFSET: 0x00419E95
// FUNCTION: fn_00721
int MakePacketLimitInfo(PACKET_LIMIT_INFO* out_pPacket, USERINFO* in_pUserInfo, DWORD in_dwGID) {
  return 0;
}

// OFFSET: 0x00419E98
// FUNCTION: fn_00722
std::vector<char> MakePersonalInformationTW(const SUSER_DATA& in_UserData, bool in_bWorldEntrance) {
  PACKET_HZ_PERSONAL_INFORMATION_TW packet = {0};
  packet.PacketType = 0x2ABB;
  packet.Exp = 100;
  packet.Death = 100;
  packet.Drop = 100;
  int value = 300;
  packet.bWorldEntrance = in_bWorldEntrance;
  packet.AID = in_UserData.AID;
  if (g_ServerConfig.ServerType) {
    value = 600;
  }
  packet.MaxStoreCnt = value;

  std::vector<char> buffer;
  buffer.insert(buffer.end(), reinterpret_cast<char*>(&packet), reinterpret_cast<char*>(&packet) + sizeof(packet));
  reinterpret_cast<PACKET_HZ_PERSONAL_INFORMATION_TW*>(&buffer[0])->PacketLength = static_cast<short>(buffer.size());
  return buffer;
}

// OFFSET: 0x00419F38
// FUNCTION: fn_00723
bool CZoneSvrProcess::OnLogon(DWORD dwSessionID, char* pPacket) {
  return true;
}

// OFFSET: 0x00419F3D
// FUNCTION: fn_00724
bool CZoneSvrProcess::OnReqUserData(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_LOGON2RD* p = reinterpret_cast<PACKET_ZH_LOGON2RD*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  SUSER_DATA userData = {0};
  if (CUserList::m_cpSelf->Get(p->AID, &userData) == true && p->AuthCode == userData.AuthCode && userData.GID == p->GID &&
      userData.ServerID == nServerID) {
    std::vector<char> buffer = MakePersonalInformationTW(userData, !userData.bMovedServer);
    Send(&buffer[0], buffer.size(), dwSessionID, false);

    PACKET_HZ_LOGON_TW packet = {0};
    packet.PacketType = 0x2A9C;
    packet.AID = userData.AID;
    memcpy_s(packet.ID, sizeof(packet.ID), userData.ID, sizeof(packet.ID) - 1);
    packet.CharNum = userData.CharNum;
    packet.bResult = true;
    packet.TotalUsingTime = 0;
    packet.GID = p->GID;
    packet.bWorldEntrance = !userData.bMovedServer;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
    return true;
  }

  PACKET_HZ_LOGON_TW packet = {0};
  packet.PacketType = 0x2A9C;
  packet.AID = p->AID;
  packet.bResult = false;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), dwSessionID, false);
  return true;
}

// OFFSET: 0x0041A0BE
// FUNCTION: fn_00725
bool CZoneSvrProcess::OnVerifyUser(DWORD dwSessionID, char* pPacket) {
  PACKET_ZH_START2RD* p = reinterpret_cast<PACKET_ZH_START2RD*>(pPacket);
  int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_dwIP, m_nPort);
  UpdateUserCount(nServerID, p->UserCount);

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo)) == true && p->AuthCode == userInfo.AuthCode &&
      p->GID == userInfo.GID && nServerID == userInfo.ServerID) {
    CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);
    if (g_nLimitLevel != 0) {
      PACKET_HA_REQ_PLAYING_LIMITINFO packet = {0x29B8};
      packet.AID = p->AID;
      CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
    }
  } else {
    PACKET_HZ_DISCONNECT_RIGHTNOW packet = {0x2974};
    packet.AID = p->AID;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
  return true;
}
