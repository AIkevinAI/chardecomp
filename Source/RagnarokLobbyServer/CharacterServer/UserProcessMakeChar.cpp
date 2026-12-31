#include "UserProcessMakeChar.h"

#include "AsyncDBLog/CAsyncDBLogMgr.h"
#include "CForbiddenWord.h"
#include "CPreventNameList.h"
#include "CStartMapMgr.h"
#include "Character.h"
#include "CharacterDB.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/SyncObject.h"
#include "UserList.h"
#include "UserProcess.h"

#include <string.h>

enum {
  HEADER_HC_REFUSE_ENTER = 0x6C,
  HEADER_HC_ACCEPT_MAKECHAR = 0x6D,
  HEADER_HC_REFUSE_MAKECHAR = 0x6E,
};

#pragma pack(push, 1)
struct PACKET_CH_MAKE_CHAR {
  /* 0000 */ short PacketType;
  /* 0002 */ char CharName[24];
  /* 001A */ unsigned char CharNum;
  /* 001B */ short HeadPalette;
  /* 001D */ short Head;
  /* 001F */ int Job;
  /* 0023 */ unsigned char Sex;
};

struct PACKET_HC_ACCEPT_MAKECHAR {
  /* 0000 */ short PacketType;
  /* 0002 */ CHARACTER_INFO CharacterInfo;
};

struct PACKET_HC_REFUSE_ENTER {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

struct PACKET_HC_REFUSE_MAKECHAR {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};
#pragma pack(pop)

// OFFSET: 0x00411528
// FUNCTION: fn_00550
CHARINFO& CCharInfoList::operator[](size_t in_Index) {
  // GLOBAL: gl_00121
  static CHARINFO dummy;

  if (in_Index >= size()) {
    return dummy;
  }
  return std::vector<CHARINFO>::operator[](in_Index);
}

// OFFSET: 0x00411557
// FUNCTION: fn_00551
bool CUserProcess::OnMakeChar(DWORD in_dwSessionID, const char* in_pPacket) {
  const PACKET_CH_MAKE_CHAR* pPacket = reinterpret_cast<const PACKET_CH_MAKE_CHAR*>(in_pPacket);
  char szCharName[24] = {0};
  memcpy_s(szCharName, sizeof(szCharName), pPacket->CharName, sizeof(pPacket->CharName));
  szCharName[sizeof(szCharName) - 1] = '\0';
  return MakeChar(
    in_dwSessionID, szCharName, pPacket->CharNum, pPacket->Head, static_cast<unsigned char>(pPacket->HeadPalette), pPacket->Job, pPacket->Sex
  );
}

// OFFSET: 0x004115CE
// FUNCTION: fn_00552
NIPAddr CUserProcess::GetIPAddr() {
  return NIPAddr(m_dwIP);
}

// OFFSET: 0x004115FF
// FUNCTION: fn_00553
bool CheckMakeCharJob(int in_nJob) {
  if (in_nJob != 0 && in_nJob != 4218) {
    return false;
  }
  return true;
}

// OFFSET: 0x00411619
// FUNCTION: fn_00554
std::pair<bool, bool> CheckMakeCharSlot(
  DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, CCharInfoList in_CharInfoList, int in_nCharCount, int in_nCharNum
) {
  int nCount = 0;
  for (CCharInfoList::iterator it = in_CharInfoList.begin(); it != in_CharInfoList.end(); ++it) {
    if (it->GID == 0) {
      continue;
    }

    if (it->CharNum == in_nCharNum) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcessMakeChar.cpp", 265, "[%d] REFUSE_MAKECHAR:Slot_Count %d", in_UserInfo.AID, in_nCharNum);
      SendRefuseMakeChar(in_dwSessionID, in_pProcess, 0);
      return std::pair<bool, bool>(false, true);
    }
    ++nCount;
  }

  if (nCount >= g_ServerConfig.MaxUserSlot) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcessMakeChar.cpp", 297, "[%d] REFUSE_MAKECHAR:Over Character Slot_Count %d/%d", in_UserInfo.AID, nCount, g_ServerConfig.MaxUserSlot
    );
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 3);
    return std::pair<bool, bool>(false, true);
  }

  if (in_nCharNum >= g_ServerConfig.MaxUserSlot) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcessMakeChar.cpp", 305, "[%d] REFUSE_MAKECHAR:Over Character Slot_Count %d >= %d", in_UserInfo.AID, in_nCharNum, g_ServerConfig.MaxUserSlot
    );
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 3);
    return std::pair<bool, bool>(false, true);
  }

  return std::pair<bool, bool>(true, true);
}

// OFFSET: 0x00411732
// FUNCTION: fn_00555
std::pair<bool, bool> CheckMakeCharEnable(DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess) {
  if (!g_bMakeCharacter) {
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 99);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcessMakeChar.cpp", 62, "[%d] [HEADER_HC_REFUSE_MAKECHAR] Disabled Make Character Option", in_UserInfo.AID
    );
    return std::pair<bool, bool>(false, true);
  }

  if (!in_UserInfo.bAuthSecondPW) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcessMakeChar.cpp", 70, "[%d] reason:Not Authenticate SecondPW", in_UserInfo.AID);
    SendRefuseEnter(in_dwSessionID, in_pProcess, 0);
    in_pProcess->CloseOuter(in_dwSessionID, 5000);
    return std::pair<bool, bool>(false, true);
  }

  return std::pair<bool, bool>(true, true);
}

// OFFSET: 0x004117D7
// FUNCTION: fn_00556
void LogMakeChar(DWORD in_dwIP, const USERINFO& in_UserInfo, const CHARINFO* in_pCharInfo) {
  InstanceCAsyncDBLogMgr()->CharacterCreate(in_pCharInfo->AID, in_pCharInfo->GID, in_pCharInfo->charname, in_dwIP);
}

// OFFSET: 0x0041182B
// FUNCTION: fn_00557
std::pair<bool, bool> CheckMakeCharName(DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, char* in_pCharName) {
  if (strlen(in_pCharName) < 4) {
    return std::pair<bool, bool>(false, false);
  }

  if (CPreventNameList::m_cpSelf->IsPreventName(in_pCharName) == 1) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcessMakeChar.cpp", 216, "[%d] REFUSE_MAKECHAR:IsPreventName [%s]", in_UserInfo.AID, in_pCharName);
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 0);
    return std::pair<bool, bool>(false, true);
  }

  if (CForbiddenWord::m_cpSelf->IsForbidden(in_pCharName)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcessMakeChar.cpp", 224, "[%d] REFUSE_MAKECHAR:IsForbidden [%s]", in_UserInfo.AID, in_pCharName);
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 0);
    return std::pair<bool, bool>(false, true);
  }

  return std::pair<bool, bool>(true, true);
}

// OFFSET: 0x004118CE
// FUNCTION: fn_00558
std::tuple<bool, bool, CHARINFO*> CUserProcess::AddMakeCharInfo(DWORD in_dwSessionID, const USERINFO& in_UserInfo, int in_nCharNum) {
  SyncObject sync(&m_CS.m_cs);

  CHARINFO charInfo = {0};
  int nIndex = -1;
  int nCount = 0;
  for (std::vector<CHARINFO>::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end(); ++it, ++nCount) {
    if (it->GID != 0 && it->CharNum == in_nCharNum) {
      charInfo = *it;
      nIndex = nCount;
      break;
    }
  }

  if (nIndex >= g_ServerConfig.MaxUserSlot) {
    SendRefuseMakeChar(in_dwSessionID, this, 3);
    return std::tuple<bool, bool, CHARINFO*>(false, false, &charInfo);
  }

  SendAcceptMakeChar(in_dwSessionID, this, &charInfo);
  return std::tuple<bool, bool, CHARINFO*>(true, true, &m_CharInfoList[nIndex]);
}

// OFFSET: 0x004119CB
// FUNCTION: fn_00559
std::pair<bool, bool> CheckMakeCharRateType(
  DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, int in_nCharNum, const char* in_pCharName
) {
  if (g_ServerConfig.ServerType == 2) {
    if ((in_UserInfo.RateType == 0 && in_nCharNum >= g_ServerConfig.DefaultProducibleSlot) || in_nCharNum >= g_ServerConfig.MaxUserSlot
        || ((in_UserInfo.RateType & 4) != 0 && in_nCharNum >= g_ServerConfig.NormalUserSlot + g_ServerConfig.PremiumUserSlot)) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcessMakeChar.cpp", 114, "[%d] PREMIUM REFUSE_MAKECHAR:IsForbidden [%s] RateType[%d] Slot[%d]", in_UserInfo.AID, in_pCharName,
        in_UserInfo.RateType, in_nCharNum
      );
      SendRefuseMakeChar(in_dwSessionID, in_pProcess, 3);
      return std::pair<bool, bool>(false, true);
    }
  } else if (g_ServerConfig.ServerType == 1) {
    if (in_nCharNum >= g_ServerConfig.NormalUserSlot + g_ServerConfig.BillUserSlot) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcessMakeChar.cpp", 133, "[%d] BILL REFUSE_MAKECHAR:IsForbidden [%s] RateType[%d] Slot[%d]", in_UserInfo.AID, in_pCharName,
        in_UserInfo.RateType, in_nCharNum
      );
      SendRefuseMakeChar(in_dwSessionID, in_pProcess, 3);
      return std::pair<bool, bool>(false, true);
    }
  } else if (g_ServerConfig.ServerType == 0) {
    if (in_nCharNum >= g_ServerConfig.NormalUserSlot) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcessMakeChar.cpp", 148, "[%d] FREE REFUSE_MAKECHAR:IsForbidden [%s] RateType[%d] Slot[%d]", in_UserInfo.AID, in_pCharName,
        in_UserInfo.RateType, in_nCharNum
      );
      SendRefuseMakeChar(in_dwSessionID, in_pProcess, 3);
      return std::pair<bool, bool>(false, true);
    }
  }

  return std::pair<bool, bool>(true, true);
}

// OFFSET: 0x00411AC5
// FUNCTION: fn_00560
bool CUserProcess::MakeChar(
  DWORD in_dwSessionID, char* in_pCharName, int in_nCharNum, short in_Head, unsigned char in_HeadPalette, int in_nJob, unsigned char in_Sex
) {
  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return true;
  }

  if (!CheckMakeCharJob(in_nJob)) {
    return false;
  }

  int sex = in_Sex;
  switch (sex) {
  case 0:
  case 1:
    break;
  default:
    return false;
  }

  std::pair<bool, bool> result = CheckMakeCharEnable(in_dwSessionID, userInfo, this);
  if (!result.first) {
    return result.second;
  }

  result = CheckMakeCharRateType(in_dwSessionID, userInfo, this, in_nCharNum, in_pCharName);
  if (!result.first) {
    return result.second;
  }

  result = CheckMakeCharName(in_dwSessionID, userInfo, this, in_pCharName);
  if (!result.first) {
    return result.second;
  }

  result = CheckMakeCharSlot(in_dwSessionID, userInfo, this, m_CharInfoList, m_CharInfoList.size(), in_nCharNum);
  if (!result.first) {
    return result.second;
  }

  result = InsertMakeChar(in_dwSessionID, userInfo, this, in_nCharNum, in_pCharName, in_Head, in_HeadPalette, in_nJob, in_Sex);
  if (!result.first) {
    return result.second;
  }

  if (!LoadCharInfo(m_dwAID)) {
    return false;
  }

  std::tuple<bool, bool, CHARINFO*> charInfo = AddMakeCharInfo(in_dwSessionID, userInfo, in_nCharNum);
  if (!std::get<0>(charInfo)) {
    return std::get<1>(charInfo);
  }
  if (std::get<2>(charInfo) == NULL) {
    return false;
  }

  LogMakeChar(m_dwIP, userInfo, std::get<2>(charInfo));
  return true;
}

// OFFSET: 0x00411CBD
// FUNCTION: fn_00561
std::pair<bool, bool> InsertMakeChar(
  DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, int in_nCharNum, const char* in_pCharName, short in_Head,
  unsigned char in_HeadPalette, int in_nJob, unsigned char in_Sex
) {
  CHARINFO charInfo = {0};
  charInfo.Str = 1;
  charInfo.Agi = 1;
  charInfo.Vit = 1;
  charInfo.Int = 1;
  charInfo.Dex = 1;
  charInfo.Luk = 1;
  charInfo.job = in_nJob;
  charInfo.sex = in_Sex;
  charInfo.CharNum = in_nCharNum;
  charInfo.AID = in_UserInfo.AID;
  memcpy_s(charInfo.charname, sizeof(charInfo.charname), in_pCharName, 24);
  charInfo.charname[sizeof(charInfo.charname) - 1] = '\0';

  charInfo.head = in_Head;
  if (charInfo.head < 0 || charInfo.head >= 100) {
    charInfo.head = 1;
  }

  charInfo.headpalette = in_HeadPalette;
  if (charInfo.headpalette < 0 || charInfo.headpalette >= 9) {
    charInfo.headpalette = 0;
  }
  charInfo.unknown_0110 = 0;

  std::pair<bool, const SStartMap*> startMap = CStartMapMgr::m_cpSelf->GetStartMap(charInfo.job);
  if (!startMap.first) {
    return std::pair<bool, bool>(false, false);
  }

  strncpy_s(charInfo.mapname, startMap.second->mapname, _TRUNCATE);
  strncpy_s(charInfo.restartMapname, startMap.second->restartMapname, _TRUNCATE);
  charInfo.xPos = startMap.second->xPos;
  charInfo.yPos = startMap.second->yPos;
  charInfo.restartXPos = startMap.second->restartXPos;
  charInfo.restartYPos = startMap.second->restartYPos;

  if (!CCharacterDB::m_cpSelf->MakeCharInfo(charInfo)) {
    SendRefuseMakeChar(in_dwSessionID, in_pProcess, 0);
    return std::pair<bool, bool>(false, true);
  }
  return std::pair<bool, bool>(true, true);
}

// OFFSET: 0x00411E36
// FUNCTION: fn_00562
void SendAcceptMakeChar(DWORD in_dwSessionID, CUserProcess* in_pProcess, const CHARINFO* in_pCharInfo) {
  PACKET_HC_ACCEPT_MAKECHAR packet;
  packet.PacketType = HEADER_HC_ACCEPT_MAKECHAR;
  MakeCharacterInfo(in_pProcess->GetIPAddr(), in_pCharInfo, &packet.CharacterInfo);
  in_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
}

// OFFSET: 0x00411E9D
// FUNCTION: fn_00563
void SendRefuseEnter(DWORD in_dwSessionID, CUserProcess* in_pProcess, unsigned char in_ErrorCode) {
  PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER};
  packet.ErrorCode = in_ErrorCode;
  in_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
}

// OFFSET: 0x00411EC7
// FUNCTION: fn_00564
void SendRefuseMakeChar(DWORD in_dwSessionID, CUserProcess* in_pProcess, unsigned char in_ErrorCode) {
  PACKET_HC_REFUSE_MAKECHAR packet = {HEADER_HC_REFUSE_MAKECHAR};
  packet.ErrorCode = in_ErrorCode;
  in_pProcess->Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
}
