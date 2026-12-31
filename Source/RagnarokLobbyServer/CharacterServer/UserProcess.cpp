#include <winsock2.h>

#include "UserProcess.h"

#include "CAccessibleMapInfoList.h"
#include "CZoneServerInfoList.h"
#include "RagnarokLobbyServer/common/Crypton.h"
#include "RagnarokLobbyServer/common/CPacketLengthMap.h"
#include "RagnarokLobbyServer/Network3/Stream.h"

#include <utility>
#include <vector>

#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/CharacterDB.h"
#include "RagnarokLobbyServer/CharacterServer/UserList.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/CharacterDB.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserSessionObject.h"
#include "Character.h"
#include "RagnarokLobbyServer/CharacterServer/SecondPasswdMgr.h"

#include <string.h>
#include "RagnarokLobbyServer/common/SyncObject.h"
#include "RagnarokLobbyServer/CharacterServer/CEnterTraceLog.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/CharacterDB.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/SyncObject.h"

#include <algorithm>
#include <string>

#include <string.h>

extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();

enum {
  HEADER_CH_DELETE_CHAR = 0x68,
  HEADER_HC_REFUSE_ENTER = 0x6C,
  HEADER_HC_NOTIFY_ZONESVR = 0x71,
  HEADER_CH_DELETE_CHAR2 = 0x1FB,
  HEADER_HC_CHARACTER_PASSWORD = 0x23E,
  HEADER_HC_DELETE_CHAR3_CANCEL = 0x82C,
  HEADER_HC_NOTIFY_ACCESSIBLE_MAPNAME = 0x840,
  HEADER_HC_CHAR_INFO = 0x8E3,
  HEADER_HC_SECOND_PASSWD_LOGIN = 0x8B9,
  HEADER_HC_MAKE_SECOND_PASSWD = 0x8BB,
  HEADER_HC_DELETE_SECOND_PASSWD = 0x8BD,
  HEADER_HC_EDIT_SECOND_PASSWD = 0x8BF,
  HEADER_CH_NOT_AVAILABLE_SECOND_PASSWD = 0x8C3,
  HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD = 0x8C4,
  HEADER_CH_MAKE_CHAR_NOT_STATS = 0x970,
};

enum {
  BAN_UNFAIR = 0,
};

#pragma pack(push, 1)
struct PACKET_CH_CHARACTER_PASSWORD {
  /* 0000 */ short PacketType;
  /* 0002 */ short Type;
  /* 0004 */ u4byte Password[4];
  /* 0014 */ u4byte NewPassword[4];
};

struct PACKET_CH_DELETE_CHAR3_CANCEL {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
};

struct PACKET_HC_NOTIFY_ZONESVR {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ char MapName[16];
  /* 0016 */ DWORD IP;
  /* 001A */ short Port;
};

struct PACKET_HC_CHARACTER_PASSWORD {
  /* 0000 */ short PacketType;
  /* 0002 */ short Result;
  /* 0004 */ int unknown_0004;
};

struct PACKET_HC_DELETE_CHAR3_CANCEL {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ int Result;
};

struct PACKET_HC_NOTIFY_ACCESSIBLE_MAPNAME {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
};

struct PACKET_HC_REFUSE_ENTER {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

struct PACKET_HC_CHAR_INFO {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ CHARACTER_INFO CharacterInfo;
};

struct PACKET_CH_SECOND_PASSWD {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char KeyIndex[4];
};

C_ASSERT(sizeof(PACKET_CH_SECOND_PASSWD) == 10);

struct PACKET_CH_EDIT_SECOND_PASSWD {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char OldKeyIndex[4];
  /* 000A */ char NewKeyIndex[4];
};

C_ASSERT(sizeof(PACKET_CH_EDIT_SECOND_PASSWD) == 14);

struct PACKET_HC_SECOND_PASSWD_RESULT {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ short Result;
  /* 0004 */ DWORD Seed;
};

C_ASSERT(sizeof(PACKET_HC_SECOND_PASSWD_RESULT) == 8);

struct PACKET_HC_SECOND_PASSWD_LOGIN {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD Seed;
  /* 0006 */ DWORD AID;
  /* 000A */ short Result;
};

C_ASSERT(sizeof(PACKET_HC_SECOND_PASSWD_LOGIN) == 12);
#pragma pack(pop)

// OFFSET: 0x0041459B
// FUNCTION: fn_00641
CUserProcess::CUserProcess() {
  unknown_003D = false;
  unknown_0058 = 0;
}

// OFFSET: 0x0041461A
// FUNCTION: fn_00643
CUserProcess::~CUserProcess() {}

// OFFSET: 0x0041480F
// FUNCTION: fn_00649
bool CUserProcess::CheckAccessibleMap(DWORD in_dwSessionID, int in_GID, const char* in_pMapName, int in_ZSID) {
  if (!CAccessibleMapInfoList::m_cpSelf->IsAccessible(in_pMapName, in_ZSID)) {
    PACKET_HC_NOTIFY_ACCESSIBLE_MAPNAME header = {HEADER_HC_NOTIFY_ACCESSIBLE_MAPNAME};
    std::vector<SACCESSIBLEMAPINFO> mapList = CAccessibleMapInfoList::m_cpSelf->GetAccessibleMapList();
    unknown_0058 = in_GID;

    std::vector<char> buffer;
    buffer.insert(buffer.end(), reinterpret_cast<char*>(&header), reinterpret_cast<char*>(&header + 1));
    if (!mapList.empty()) {
      buffer.insert(buffer.end(), reinterpret_cast<char*>(&mapList[0]), reinterpret_cast<char*>(&mapList[0] + mapList.size()));
    }
    reinterpret_cast<PACKET_HC_NOTIFY_ACCESSIBLE_MAPNAME*>(&buffer[0])->PacketLength = static_cast<short>(buffer.size());
    Send(&buffer[0], buffer.size(), in_dwSessionID, false);
    return false;
  }
  return true;
}

// OFFSET: 0x00414903
// FUNCTION: fn_00651
bool CUserProcess::CloseOuter(DWORD in_dwSessionID, DWORD in_dwTime) {
  if (m_pSession != NULL) {
    m_pSession->SetDisconnectTime(timeGetTime() + in_dwTime, 0);
  }
  return true;
}

// OFFSET: 0x00414930
// FUNCTION: fn_00652
void DecryptCharacterPassword(const u4byte* in_pEncrypted, int* out_pPassword) {
  // GLOBAL: gl_00232
  static int bInitKey = FALSE;
  u4byte key[8] = {0x50B6F79, 0x202C179, 0xE20120, 0x4FA43E3, 0x179B6C8, 0x5973DF2, 0x7D8D6B, 0x8CB9ED9};
  u4byte decrypted[4];

  if (!bInitKey) {
    set_key(key, sizeof(key));
    bInitKey = TRUE;
  }
  decrypt(in_pEncrypted, decrypted);
  *out_pPassword = decrypted[0];
}

// OFFSET: 0x004149BF
// FUNCTION: fn_00653
BOOL CRestrictedMapNameList::IsExist(const char* in_pMapName, int in_Unused) {
  for (std::list<SMapName>::iterator it = m_List.begin(); it != m_List.end(); ++it) {
    if (_strnicmp(it->name, in_pMapName, 16) == 0) {
      return TRUE;
    }
  }
  return FALSE;
}

// OFFSET: 0x004149F6
// FUNCTION: fn_00654
CHARINFO* CUserProcess::FindCharInfo(DWORD in_dwGID) {
  SyncObject sync(&m_CS.m_cs);
  return GetCharInfoByGID(in_dwGID);
}

// OFFSET: 0x00415338
// FUNCTION: fn_00667
bool CUserProcess::OnRecv(char* buffer, int* len) {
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

    WORD wPacketType = *reinterpret_cast<WORD*>(buffer);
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
      CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x195, "recv not defined pkt %d", wPacketType);
      return false;
    }

    if (nPacketSize > 1024 || nPacketSize < 2) {
      return false;
    }
    if (nPacketSize > nRemainSize) {
      break;
    }

    if (wPacketType != HEADER_CH_MAKE_CHAR_NOT_STATS && wPacketType != HEADER_CH_DELETE_CHAR && wPacketType != HEADER_CH_DELETE_CHAR2) {
      if (!ProcessPacket(dwSessionID, buffer, wPacketType, nPacketSize)) {
        return false;
      }
    } else {
      ASYNCPACKET* pPacket = g_AsyncProcessMgr.m_async_packet_pool.Allocate();
      if (pPacket != NULL) {
        memset(pPacket, 0, sizeof(ASYNCPACKET));
        pPacket->dwSessionID = dwSessionID;
        pPacket->nPacketSize = nPacketSize;
        memcpy(pPacket->packet, buffer, nPacketSize);
        pPacket->pProcessPtr = this;
        pPacket->wPacketType = wPacketType;
        g_AsyncProcessMgr.PushPacket(pPacket, dwSessionID);
      } else {
        CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1E0, "%s - g_AsyncProcessMgr.AllocPacket() failed\n", __FUNCTION__);
      }
    }

    nProcessedSize += nPacketSize;
    buffer += nPacketSize;
  }
  *len = nProcessedSize;
  return true;
}

// OFFSET: 0x004156DA
// FUNCTION: fn_00669
bool CUserProcess::ProcessPacket_CH_CHARACTER_PASSWORD(DWORD in_dwSessionID, char* in_pPacket) {
  // GLOBAL: gl_00233
  static CCharacterDB* pCharDB = CCharacterDB::m_cpSelf;
  // GLOBAL: gl_00234
  static CZoneServerInfoList* pZoneServerList = CZoneServerInfoList::m_cpSelf;
  // GLOBAL: gl_00235
  static CMapInfoList* pMapList = CMapInfoList::m_cpSelf;

  PACKET_CH_CHARACTER_PASSWORD* pPacket = reinterpret_cast<PACKET_CH_CHARACTER_PASSWORD*>(in_pPacket);
  PACKET_HC_CHARACTER_PASSWORD packet;
  packet.unknown_0004 = unknown_0064;
  int password = 0;
  int newPassword = 0;
  DecryptCharacterPassword(pPacket->Password, &password);
  DecryptCharacterPassword(pPacket->NewPassword, &newPassword);
  if (password > 1) {
    password -= unknown_0064;
  }
  newPassword -= unknown_0064;
  packet.PacketType = HEADER_HC_CHARACTER_PASSWORD;

  switch (pPacket->Type) {
    case 2: {
      if (newPassword >= 400000000 && newPassword < 900000000) {
        if (pCharDB->UpdateCharacterPassword(m_CharInfoList[unknown_0078].GID, password, newPassword)) {
          packet.Result = 2;
        } else {
          packet.Result = 3;
        }
      }
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      break;
    }
    case 3: {
      if (pCharDB->CheckCharacterPassword(m_CharInfoList[unknown_0078].GID, password) && password >= 400000000 && password < 900000000) {
        CHARINFO charInfo = m_CharInfoList[unknown_0078];
        int nZSID = pMapList->GetServerID(charInfo.mapname, charInfo.unknown_0110);
        if (nZSID == -1) {
          return false;
        }
        if (!CheckAccessibleMap(in_dwSessionID, charInfo.GID, charInfo.mapname, charInfo.unknown_0110)) {
          return true;
        }

        SZONESERVERINFO zoneServerInfo;
        if (!pZoneServerList->GetZoneServerInfo(nZSID, &zoneServerInfo)) {
          return false;
        }
        USERINFO userInfo;
        if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
          return false;
        }
        userInfo.unknown_0008 = charInfo.GID;
        userInfo.unknown_000C = charInfo.CharNum;
        SetUserInfoServerID(&userInfo, nZSID);
        userInfo.unknown_0080 = m_dwIP;
        CUserList::m_cpSelf->Insert(m_dwAID, reinterpret_cast<SUSER_DATA&>(userInfo));

        PACKET_HC_NOTIFY_ZONESVR zonePacket = {0};
        zonePacket.PacketType = HEADER_HC_NOTIFY_ZONESVR;
        zonePacket.GID = charInfo.GID;
        zonePacket.IP = zoneServerInfo.IP;
        zonePacket.Port = static_cast<short>(zoneServerInfo.Port);
        memcpy(zonePacket.MapName, charInfo.mapname, sizeof(zonePacket.MapName));
        Send(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket), in_dwSessionID, false);
        CloseOuter(in_dwSessionID, 5000);
        SetCharPasswdAuthed(charInfo.AID, charInfo.CharNum);
      } else {
        ++unknown_007C;
        if (unknown_007C >= 3) {
          packet.Result = 5;
          Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
          CloseOuter(in_dwSessionID, 2000);
        } else {
          packet.Result = 4;
          Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
        }
      }
      break;
    }
  }
  return true;
}

// OFFSET: 0x00415E5E
// FUNCTION: fn_00672
bool CUserProcess::ProcessPacket_CH_DELETE_CHAR3_CANCEL(DWORD in_dwSessionID, char* in_pPacket) {
  PACKET_CH_DELETE_CHAR3_CANCEL* pPacket = reinterpret_cast<PACKET_CH_DELETE_CHAR3_CANCEL*>(in_pPacket);
  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }
  if (!userInfo.bAuthSecondPW) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xCDB, "%s - (reason:Not Authenticate SecondPW) AID(%d)", __FUNCTION__, userInfo.AID);
    PACKET_HC_REFUSE_ENTER refusePacket = {HEADER_HC_REFUSE_ENTER, BAN_UNFAIR};
    Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  CHARINFO* pCharInfo = GetCharInfoByGID(pPacket->GID);
  if (pCharInfo == NULL) {
    return false;
  }
  if (!CCharacterDB::m_cpSelf->UpdateDeleteReservedDate(pCharInfo->AID, pCharInfo->GID, 0).first) {
    PACKET_HC_DELETE_CHAR3_CANCEL packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_CANCEL;
    packet.GID = pPacket->GID;
    packet.Result = 2;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  pCharInfo->DeleteReservedDate = 0;
  PACKET_HC_DELETE_CHAR3_CANCEL packet = {0};
  packet.PacketType = HEADER_HC_DELETE_CHAR3_CANCEL;
  packet.GID = pPacket->GID;
  packet.Result = 1;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x004148E1
// FUNCTION: fn_00650
void CUserProcess::SetDisconnectTime(DWORD in_dwSessionID, DWORD in_dwTime) {
  m_pSession->SetDisconnectTime(timeGetTime() + in_dwTime, 0);
}

// OFFSET: 0x00414B15
// FUNCTION: fn_00659
void CUserProcess::Open(unsigned int in_0030, unsigned int in_002C) {
  m_pSession = NULL;
  CProcess::Open(in_0030, in_002C);
}

// OFFSET: 0x00414E09
// FUNCTION: fn_00664
void SendRefuseEnterAndClose(CUserProcess* in_pProcess, DWORD in_dwSessionID) {
  if (in_pProcess != NULL) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0};
    in_pProcess->Send(reinterpret_cast<char*>(&packet), 3, in_dwSessionID, false);
    in_pProcess->CloseOuter(in_dwSessionID, 5000);
  }
}

// OFFSET: 0x00418BCC
// FUNCTION: fn_00686
void CUserProcess::Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast) {
  if (m_pSession != NULL) {
    m_pSession->Send(in_pBuf, in_dwLen);
  }
}

// OFFSET: 0x00418E19
// FUNCTION: fn_00688
void CUserProcess::SetSession(CUserSessionObject* in_pSession) {
  m_pSession = in_pSession;
}

// OFFSET: 0x00414A68
// FUNCTION: fn_00656
CHARINFO* CUserProcess::GetCharInfoByGID(DWORD in_dwGID) {
  struct FindCharInfo {
    DWORD m_dwGID;
    bool operator()(const CHARINFO& in_Info) const {
      return in_Info.GID == m_dwGID;
    }
  } finder;
  finder.m_dwGID = in_dwGID;
  CCharInfoList::iterator it = std::find_if(m_CharInfoList.begin(), m_CharInfoList.end(), finder);
  if (it == m_CharInfoList.end()) {
    return NULL;
  }
  return &*it;
}

// OFFSET: 0x00414A8A
// FUNCTION: fn_00657
DWORD GetGIDByCharNum(CCharInfoList& in_CharInfoList, int in_CharNum) {
  for (CCharInfoList::iterator it = in_CharInfoList.begin(); it != in_CharInfoList.end(); ++it) {
    if (it->CharNum == in_CharNum) {
      return it->GID;
    }
  }
  return 0;
}

// OFFSET: 0x004190E2
// FUNCTION: fn_00691
bool CUserProcess::UpdateMapnameByRestart(int in_CharNum) {
  if (in_CharNum >= 0 && in_CharNum < g_nMaxUserSlot) {
    memcpy(m_CharInfoList[in_CharNum].mapname, m_CharInfoList[in_CharNum].restartMapname, 16);
    return true;
  }
  return false;
}

struct IsSameGID {
  DWORD m_dwGID;

  // INLINED
  bool operator()(const CHARINFO& in_CharInfo) const {
    return in_CharInfo.GID == m_dwGID;
  }
};

// OFFSET: 0x00414B25
// FUNCTION: fn_00660
bool CUserProcess::IsExistChar(DWORD in_dwGID) {
  IsSameGID isSameGID = {in_dwGID};
  return std::find_if(m_CharInfoList.begin(), m_CharInfoList.end(), isSameGID) != m_CharInfoList.end();
}

// OFFSET: 0x00414B45
// FUNCTION: fn_00661
bool CUserProcess::LoadCharInfo(DWORD in_dwAID) {
  SyncObject sync(&m_CS.m_cs);
  m_CharInfoList.clear();
  return CCharacterDB::m_cpSelf->GetCharInfo(in_dwAID, m_CharInfoList, 1).first;
}

// OFFSET: 0x00414AB5
// FUNCTION: fn_00658
int GetProducibleSlot(DWORD in_dwAID) {
  USERINFO userInfo;
  memset(&userInfo, 0, sizeof(userInfo));
  return CUserList::m_cpSelf->Get(in_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo)) ? g_nDefaultProducibleSlot : 0;
}

// OFFSET: 0x004146D3
// FUNCTION: fn_00648
bool CUserProcess::UpdateCharStartMap(int in_nCount) {
  if (in_nCount < 1 || g_nMaxUserSlot < in_nCount) {
    return false;
  }
  // GLOBAL: gl_00214
  static CMapInfoList* pMapInfoList = CMapInfoList::m_cpSelf;
  // GLOBAL: gl_00215
  static CCharacterDB* pCharacterDB = CCharacterDB::m_cpSelf;
  bool result = false;
  int index = 0;
  for (CCharInfoList::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end(); ++it) {
    int count = g_nMaxUserSlot;
    if (in_nCount < g_nMaxUserSlot) {
      count = in_nCount;
    }
    if (count <= index) {
      break;
    }
    if (pMapInfoList->GetMapType(it->mapname) == 8) {
      result = true;
      EnterCriticalSection(&m_CS.m_cs);
      memset(it->mapname, 0, sizeof(it->mapname));
      strncpy(it->mapname, it->restartMapname, strlen(it->restartMapname) + 1);
      it->xPos = it->restartXPos;
      it->yPos = it->restartYPos;
      LeaveCriticalSection(&m_CS.m_cs);
      pCharacterDB->UpdateCharStartMap(it->GID);
    }
    ++index;
  }
  return result;
}

// OFFSET: 0x00418FB2
// FUNCTION: fn_00690
bool CUserProcess::SendCharInfo(int in_GID) {
  SyncObject sync(&m_CS.m_cs);
  m_CharInfoList.clear();
  std::pair<bool, int> result = CCharacterDB::m_cpSelf->GetCharInfo(m_dwAID, m_CharInfoList, 1);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1A05, "CCharacterDBBase::GetCharInfo failed with AID[%d]", m_dwAID);
    return false;
  }
  for (int i = 0; i < result.second; ++i) {
    if (m_CharInfoList[i].GID != 0 && m_CharInfoList[i].GID == static_cast<DWORD>(in_GID)) {
      PACKET_HC_CHAR_INFO packet;
      memset(&packet.CharacterInfo, 0, sizeof(packet.CharacterInfo));
      packet.PacketType = HEADER_HC_CHAR_INFO;
      MakeCharacterInfo(GetIPAddr(), &m_CharInfoList[i], &packet.CharacterInfo);
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), m_dwSessionID, false);
      return true;
    }
  }
  return false;
}

// OFFSET: 0x00416542
// FUNCTION: fn_00675
bool CUserProcess::ProcessPacket_CH_DELETE_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_SECOND_PASSWD*>(in_pPacket);

  USERINFO userInfo;
  memset(&userInfo, 0, sizeof(userInfo));
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER};
    packet.ErrorCode = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1781, "%s - Not Exists User. AID(%d)", __FUNCTION__, p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  char szSecondPW[5] = {0};
  DWORD dwSeed = CSecondPasswdMgr::m_cpSelf->GetUserSeed(p->AID, true);
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->KeyIndex, sizeof(p->KeyIndex))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x178A, "%s - Make SecondPWD Failed, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {HEADER_HC_DELETE_SECOND_PASSWD};
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::pair<bool, int> result = CSecondPasswdMgr::m_cpSelf->ConfirmSecondPW(p->AID, szSecondPW);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1797, "%s - SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {HEADER_HC_DELETE_SECOND_PASSWD};
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 0) {
    PACKET_HC_SECOND_PASSWD_RESULT packet = {HEADER_HC_DELETE_SECOND_PASSWD};
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  if (!CSecondPasswdMgr::m_cpSelf->DeleteSecondPW(p->AID, szSecondPW).first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x17B1, "%s - Delete SecondPWD DB FAILED, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {HEADER_HC_DELETE_SECOND_PASSWD};
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
  PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
  packet.PacketType = HEADER_HC_DELETE_SECOND_PASSWD;
  packet.Result = 0;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x004167A3
// FUNCTION: fn_00676
bool CUserProcess::ProcessPacket_CH_EDIT_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_EDIT_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_EDIT_SECOND_PASSWD*>(in_pPacket);

  USERINFO userInfo;
  memset(&userInfo, 0, sizeof(userInfo));
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER};
    packet.ErrorCode = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x17EE, "%s - Not Exists User. AID(%d)", __FUNCTION__, p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  char szSecondPW[5] = {0};
  DWORD dwSeed = CSecondPasswdMgr::m_cpSelf->GetUserSeed(p->AID, true);
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->OldKeyIndex, sizeof(p->OldKeyIndex))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x17F8, "%s - Make SecondPWD Failed, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  std::pair<bool, int> result = CSecondPasswdMgr::m_cpSelf->ConfirmSecondPW(p->AID, szSecondPW);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1808, "%s - SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 0) {
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  memset(szSecondPW, 0, sizeof(szSecondPW));
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->NewKeyIndex, sizeof(p->NewKeyIndex))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1825, "%s - Make SecondPWD Failed, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (CSecondPasswdMgr::m_cpSelf->GetRestrictSecondPW(szSecondPW) == true) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1833, "%s - Input the Restrict SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 2;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::string birthday(userInfo.Birthday);
  if (strstr(birthday.c_str(), szSecondPW) != NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1847, "%s - Input SecondPWD same User Birth Data, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 3;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    return true;
  }
  result = CSecondPasswdMgr::m_cpSelf->EditSecondPW(p->AID, szSecondPW);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x185C, "%s - Edit SecondPWD DB FAILED, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  userInfo.bAuthSecondPW = true;
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_SECOND_PASSWD_RESULT resultPacket = {0};
  resultPacket.PacketType = HEADER_HC_EDIT_SECOND_PASSWD;
  resultPacket.Result = 0;
  Send(reinterpret_cast<char*>(&resultPacket), sizeof(resultPacket), in_dwSessionID, false);

  PACKET_HC_SECOND_PASSWD_LOGIN loginPacket = {0};
  loginPacket.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
  loginPacket.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
  loginPacket.AID = p->AID;
  loginPacket.Result = 1;
  Send(reinterpret_cast<char*>(&loginPacket), sizeof(loginPacket), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x00416C52
// FUNCTION: fn_00677
bool CUserProcess::ProcessPacket_CH_MAKE_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_SECOND_PASSWD*>(in_pPacket);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER};
    packet.ErrorCode = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x170A, "%s - Not Exists User. AID(%d)", __FUNCTION__, p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  char szSecondPW[5] = {0};
  DWORD dwSeed = CSecondPasswdMgr::m_cpSelf->GetUserSeed(p->AID, true);
  if (dwSeed == 0) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0};
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1718, "%s - User Random Seed Value Not Found. AID(%d)", __FUNCTION__, p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->KeyIndex, sizeof(p->KeyIndex))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x171F, "%s - Make SecondPWD Failed, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
    packet.Result = 4;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (CSecondPasswdMgr::m_cpSelf->GetRestrictSecondPW(szSecondPW) == true) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x172B, "%s - Input the Restrict SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
    packet.Result = 2;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::string birthday(userInfo.Birthday);
  if (strstr(birthday.c_str(), szSecondPW) != NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x173E, "%s - Input SecondPWD same User Birth Data, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
    packet.Result = 3;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::pair<bool, int> result = CSecondPasswdMgr::m_cpSelf->MakeSecondPW(p->AID, szSecondPW, true);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x174C, "%s - Make SecondPWD DB FAILED, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
    packet.Result = 4;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 0) {
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  userInfo.bAuthSecondPW = true;
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_SECOND_PASSWD_RESULT resultPacket = {0};
  resultPacket.PacketType = HEADER_HC_MAKE_SECOND_PASSWD;
  resultPacket.Result = 0;
  Send(reinterpret_cast<char*>(&resultPacket), sizeof(resultPacket), in_dwSessionID, false);

  PACKET_HC_SECOND_PASSWD_LOGIN loginPacket = {0};
  loginPacket.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
  loginPacket.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
  loginPacket.AID = p->AID;
  loginPacket.Result = 1;
  Send(reinterpret_cast<char*>(&loginPacket), sizeof(loginPacket), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x00417048
// FUNCTION: fn_00678
bool CUserProcess::ProcessPacket_CH_NOT_Available_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_SECOND_PASSWD*>(in_pPacket);

  if (!CSecondPasswdMgr::m_cpSelf->GetUsedSecondPWNotAvail()) {
    SendRefuseEnterAndClose(this, in_dwSessionID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp",
      0x18D7,
      "\xBA\xBB\xBC\xB7\xBF\xA1\xBC\xAD \xBC\xBC\xC4\xC1\xB5\xE5 \xBA\xF1\xB9\xF8 \xC0\xCC\xBF\xEB\xBE\xC8\xC7\xCF\xB1\xE2 \xB1\xE2\xB4\xC9\xC0\xBB \xBB\xE7\xBF\xEB\xC7\xD2 \xBC\xF6 \xBE\xF8\xC0\xBD. AID[%d]",
      p->AID);
    return false;
  }

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    SendRefuseEnterAndClose(this, in_dwSessionID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x18DF, "%s - Not Exists User. AID(%d)", __FUNCTION__, p->AID);
    return true;
  }

  char szSecondPW[5] = {0};
  DWORD dwSeed = CSecondPasswdMgr::m_cpSelf->GetUserSeed(p->AID, true);
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->KeyIndex, sizeof(p->KeyIndex))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x18E7, "%s - Make SecondPWD Failed, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::pair<bool, int> result = CSecondPasswdMgr::m_cpSelf->ConfirmSecondPW(p->AID, szSecondPW);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x18F5, "%s - SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 0) {
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  if (!CSecondPasswdMgr::m_cpSelf->NotAvailSecondPW(p->AID, szSecondPW).first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1910, "%s - Delete SecondPWD DB FAILED, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
    packet.PacketType = HEADER_CH_NOT_AVAILABLE_SECOND_PASSWD;
    packet.Result = 1;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  userInfo.bAuthSecondPW = true;
  userInfo.unknown_00E6 = true;
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_SECOND_PASSWD_RESULT packet = {0};
  packet.PacketType = HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD;
  packet.Result = 0;
  packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x004175D6
// FUNCTION: fn_00680
bool CUserProcess::ProcessPacket_CH_Second_Passwd_Ack(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_SECOND_PASSWD*>(in_pPacket);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER};
    packet.ErrorCode = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1604, "CH_SecondPW_ACK : g_UserList.Get() Failed. AID(%d)", p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  DWORD dwSeed = CSecondPasswdMgr::m_cpSelf->GetUserSeed(p->AID, true);
  if (dwSeed == 0) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0};
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1613, "%s - Wrong SecondPW Seed Value, AID[%d]", __FUNCTION__, p->AID);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  char szSecondPW[5] = {0};
  if (!CSecondPasswdMgr::m_cpSelf->RandNumSeq(szSecondPW, sizeof(szSecondPW), dwSeed, p->KeyIndex, sizeof(p->KeyIndex))) {
    bool bClose = CSecondPasswdMgr::m_cpSelf->CheckFailCount(p->AID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1630, "%s - SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
    packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
    packet.Result = 8;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (bClose == true) {
      CloseOuter(in_dwSessionID, 5000);
    }
    return true;
  }
  if (CSecondPasswdMgr::m_cpSelf->GetRestrictSecondPW(szSecondPW) == true) {
    bool bClose = CSecondPasswdMgr::m_cpSelf->CheckFailCount(p->AID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1644, "%s - Input the Restrict SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
    packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
    packet.Result = 5;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (bClose == true) {
      CloseOuter(in_dwSessionID, 5000);
    }
    return true;
  }

  std::string birthday(userInfo.Birthday);
  if (strstr(birthday.c_str(), szSecondPW) != NULL) {
    bool bClose = CSecondPasswdMgr::m_cpSelf->CheckFailCount(p->AID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x165F, "%s - Input SecondPWD same User Birth Data, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
    packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
    packet.Result = 6;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (bClose == true) {
      CloseOuter(in_dwSessionID, 5000);
    }
    return true;
  }

  std::pair<bool, int> result = CSecondPasswdMgr::m_cpSelf->ConfirmSecondPW(p->AID, szSecondPW);
  if (!result.first) {
    bool bClose = CSecondPasswdMgr::m_cpSelf->CheckFailCount(p->AID);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x1672, "%s - SecondPWD Error, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
    packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
    packet.Result = 8;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (bClose == true) {
      CloseOuter(in_dwSessionID, 5000);
    }
    return true;
  }
  if (result.second == 0) {
    bool bClose = CSecondPasswdMgr::m_cpSelf->CheckFailCount(p->AID);
    PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
    packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
    packet.Result = 8;
    packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(p->AID);
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (bClose == true) {
      CloseOuter(in_dwSessionID, 5000);
    }
    return true;
  }

  userInfo.bAuthSecondPW = true;
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
  packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
  packet.Result = 0;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}
