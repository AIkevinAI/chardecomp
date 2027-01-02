#define _USE_32BIT_TIME_T
#include <winsock2.h>

#include "UserProcess.h"

#include "CAccessibleMapInfoList.h"
#include "CZoneServerInfoList.h"
#include "RagnarokLobbyServer/common/Crypton.h"
#include "RagnarokLobbyServer/common/Network.h"
#include "CharacterConfig.h"
#include "CharacterLogDB.h"
#include "AccountProcess.h"
#include "RagnarokLobbyServer/common/InfoScript.h"
#include "CUserVerify.h"
#include "RagnarokLobbyServer/common/CPacketLengthMap.h"
#include "RagnarokLobbyServer/Network3/Stream.h"

#include <time.h>
#include <utility>
#include <vector>
#include <stdarg.h>

#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/CharacterDB.h"
#include "RagnarokLobbyServer/CharacterServer/UserList.h"
#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/CharacterServer/CharacterDB.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserSessionObject.h"
#include "Character.h"
#include "RagnarokLobbyServer/CharacterServer/CLoginRequestMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Client/Account/CAccountClient.h"
#include "RagnarokLobbyServer/CharacterServer/CForbiddenWord.h"
#include "RagnarokLobbyServer/CharacterServer/CPreventNameList.h"
#include "RagnarokLobbyServer/CharacterServer/CharSlotChange.h"
#include "RagnarokLobbyServer/CharacterServer/Server/ZoneServer/CZoneServer.h"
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
#include <iterator>
#include <malloc.h>
#include <string>

#include <string.h>

extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();

enum {
  HEADER_CH_ENTER = 0x65,
  HEADER_CH_SELECT_CHAR = 0x66,
  HEADER_CH_PING = 0x187,
  HEADER_CH_CHARACTER_PASSWORD = 0x23B,
  HEADER_CH_DELETE_CHAR3_RESERVED = 0x827,
  HEADER_CH_DELETE_CHAR3 = 0x829,
  HEADER_CH_DELETE_CHAR3_CANCEL = 0x82B,
  HEADER_CH_SELECT_ACCESSIBLE_MAPNAME = 0x841,
  HEADER_CH_SECOND_PASSWD_ACK = 0x8B8,
  HEADER_CH_MAKE_SECOND_PASSWD = 0x8BA,
  HEADER_CH_DELETE_SECOND_PASSWD = 0x8BC,
  HEADER_CH_EDIT_SECOND_PASSWD = 0x8BE,
  HEADER_CH_AVAILABLE_SECOND_PASSWD = 0x8C5,
  HEADER_CH_REQ_CHANGE_CHARACTER_SLOT = 0x8D4,
  HEADER_CH_REQ_CHANGE_CHARACTERNAME = 0x8FC,
  HEADER_CH_DELETE_CHAR3_EXT = 0x98F,
  HEADER_CH_CHARLIST_REQ = 0x9A1,
  HEADER_CH_MAKE_CHAR = 0xA39,
  HEADER_CH_DELETE_CHAR = 0x68,
  HEADER_HC_REFUSE_ENTER = 0x6C,
  HEADER_HC_NOTIFY_ZONESVR = 0x71,
  HEADER_CH_DELETE_CHAR2 = 0x1FB,
  HEADER_HC_CHARACTER_PASSWORD = 0x23E,
  HEADER_HC_DELETE_CHAR3 = 0x82A,
  HEADER_HC_DELETE_CHAR3_CANCEL = 0x82C,
  HEADER_HC_ACCEPT_ENTER = 0x82D,
  HEADER_HC_NOTIFY_ACCESSIBLE_MAPNAME = 0x840,
  HEADER_HC_SECOND_PASSWD_LOGIN = 0x8B9,
  HEADER_HC_MAKE_SECOND_PASSWD = 0x8BB,
  HEADER_HC_DELETE_SECOND_PASSWD = 0x8BD,
  HEADER_HC_EDIT_SECOND_PASSWD = 0x8BF,
  HEADER_CH_NOT_AVAILABLE_SECOND_PASSWD = 0x8C3,
  HEADER_HC_NOT_AVAILABLE_SECOND_PASSWD = 0x8C4,
  HEADER_HC_ACK_CHANGE_CHARACTER_SLOT = 0x8D5,
  HEADER_HC_CHAR_INFO = 0x8E3,
  HEADER_HC_ACK_CHARINFO_PER_PAGE = 0x99D,
  HEADER_HC_REFUSE_SELECTCHAR = 0x2CA,
  HEADER_HC_DELETE_CHAR3_RESERVED = 0x828,
  HEADER_HA_LOGIN = 0x2905,
  HEADER_HC_ACK_CHANGE_CHARACTERNAME = 0x8FD,
  HEADER_CH_MAKE_CHAR_NOT_STATS = 0x970,
  HEADER_HC_CHARLIST_NOTIFY = 0x9A0,
  HEADER_HZ_CHANGE_CHARACTERNAME = 0x29E7,
  HEADER_HZ_DELETE_CHAR = 0x2F16,
  HEADER_HA_PING_LIVE = 0x2932,
  HEADER_HC_AVAILABLE_SECOND_PASSWD = 0x8C6,
  HEADER_SC_NOTIFY_BAN = 0x81,
  HEADER_HA_LOGON_REFUSED = 0x290C,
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
  /* 0004 */ int Seed;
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

struct PACKET_CH_DELETE_CHAR3 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ char Birthday[6];
};

struct PACKET_CH_DELETE_CHAR3_EXT {
  /* 0000 */ short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ DWORD GID;
  /* 0008 */ char Email[1];
};

struct PACKET_HC_DELETE_CHAR3 {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ int Result;
};

struct PACKET_HZ_DELETE_CHAR {
  /* 0000 */ short PacketType;
  /* 0002 */ DWORD GID;
};

struct PACKET_HC_REFUSE_ENTER {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

struct PACKET_ACCOUNT_RESULT {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ char ID[24];
  /* 001E */ char Birthday[24];
  /* 0036 */ char Email[40];
  /* 005E */ unsigned char ErrorCode;
};

C_ASSERT(offsetof(PACKET_ACCOUNT_RESULT, ErrorCode) == 0x5E);

struct PACKET_HC_ACCEPT_ENTER {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned short PacketLength;
  /* 0004 */ char NormalSlot;
  /* 0005 */ char PremiumSlot;
  /* 0006 */ char BillSlot;
  /* 0007 */ char ProducibleSlot;
  /* 0008 */ char ValidSlot;
  /* 0009 */ char dummy1_beginbilling;
  /* 000A */ DWORD code;
  /* 000E */ DWORD time1;
  /* 0012 */ DWORD time2;
  /* 0016 */ char dummy2_endbilling[7];
};

C_ASSERT(sizeof(PACKET_HC_ACCEPT_ENTER) == 0x1D);

struct PACKET_HC_CHAR_INFO {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ CHARACTER_INFO CharacterInfo;
};

struct PACKET_HC_ACK_CHARINFO_PER_PAGE {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ short PacketLength;
};

C_ASSERT(sizeof(PACKET_HC_ACK_CHARINFO_PER_PAGE) == 4);

struct PACKET_CH_SELECT_ACCESSIBLE_MAPNAME {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char CharNum;
  /* 0003 */ unsigned char MapIndex;
};

C_ASSERT(sizeof(PACKET_CH_SELECT_ACCESSIBLE_MAPNAME) == 4);

struct PACKET_CH_ENTER {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD AuthCode;
  /* 000A */ DWORD UserLevel;
  /* 000E */ unsigned short ClientType;
  /* 0010 */ unsigned char Sex;
};

C_ASSERT(sizeof(PACKET_CH_ENTER) == 17);

struct PACKET_HA_LOGIN {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
  /* 0006 */ DWORD AuthCode;
  /* 000A */ bool Sex;
  /* 000B */ DWORD UserCount;
  /* 000F */ int ServerSID;
  /* 0013 */ DWORD IP;
};

C_ASSERT(sizeof(PACKET_HA_LOGIN) == 23);

struct PACKET_CH_DELETE_CHAR3_RESERVED {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD GID;
};

C_ASSERT(sizeof(PACKET_CH_DELETE_CHAR3_RESERVED) == 6);

struct PACKET_HC_DELETE_CHAR3_RESERVED {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ int Result;
  /* 000A */ int RemainTime;
};

C_ASSERT(sizeof(PACKET_HC_DELETE_CHAR3_RESERVED) == 14);

struct PACKET_CH_SELECT_CHAR {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char CharNum;
};

C_ASSERT(sizeof(PACKET_CH_SELECT_CHAR) == 3);

struct PACKET_HC_REFUSE_SELECTCHAR {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

C_ASSERT(sizeof(PACKET_HC_REFUSE_SELECTCHAR) == 3);

struct PACKET_CH_REQ_CHANGE_CHARACTER_SLOT {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ short SourceSlot;
  /* 0004 */ short DestSlot;
  /* 0006 */ short RemainCount;
};

C_ASSERT(sizeof(PACKET_CH_REQ_CHANGE_CHARACTER_SLOT) == 8);

struct PACKET_HC_ACK_CHANGE_CHARACTER_SLOT {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ short PacketLength;
  /* 0004 */ short Result;
  /* 0006 */ short RemainCount;
};

C_ASSERT(sizeof(PACKET_HC_ACK_CHANGE_CHARACTER_SLOT) == 8);

struct PACKET_HC_CHARLIST_NOTIFY {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ int PageCount;
};

C_ASSERT(sizeof(PACKET_HC_CHARLIST_NOTIFY) == 6);

struct PACKET_CH_REQ_CHANGE_CHARACTERNAME {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD GID;
  /* 0006 */ char CharName[24];
};

C_ASSERT(sizeof(PACKET_CH_REQ_CHANGE_CHARACTERNAME) == 30);

struct PACKET_HC_ACK_CHANGE_CHARACTERNAME {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ int Result;
};

C_ASSERT(sizeof(PACKET_HC_ACK_CHANGE_CHARACTERNAME) == 6);

struct PACKET_HZ_CHANGE_CHARACTERNAME {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD GID;
};

C_ASSERT(sizeof(PACKET_HZ_CHANGE_CHARACTERNAME) == 6);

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

struct PACKET_HA_LOGON_REFUSED {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD TotalUsingTime;
  /* 0006 */ DWORD AID;
  /* 000A */ unsigned char ExitType;
};

C_ASSERT(sizeof(PACKET_HA_LOGON_REFUSED) == 11);

struct PACKET_NOTIFY_BAN {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};

C_ASSERT(sizeof(PACKET_NOTIFY_BAN) == 3);

struct PACKET_CH_AVAILABLE_SECOND_PASSWD {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
};

C_ASSERT(sizeof(PACKET_CH_AVAILABLE_SECOND_PASSWD) == 6);

struct PACKET_HC_AVAILABLE_SECOND_PASSWD {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ short Result;
};

C_ASSERT(sizeof(PACKET_HC_AVAILABLE_SECOND_PASSWD) == 4);

struct PACKET_CH_PING {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
};

C_ASSERT(sizeof(PACKET_CH_PING) == 6);

struct PACKET_HA_PING_LIVE {
  /* 0000 */ unsigned short PacketType;
  /* 0002 */ DWORD AID;
};

C_ASSERT(sizeof(PACKET_HA_PING_LIVE) == 6);
#pragma pack(pop)

namespace {
  class lcSortCharSlotData {
  public:
    /* 0004 */ int m_CharNum;
    /* 0008 */ DWORD m_GID;

    // OFFSET: 0x0041466D
    // FUNCTION: fn_00644
    virtual ~lcSortCharSlotData() {}

    // INLINED
    lcSortCharSlotData(const int in_CharNum, const DWORD in_GID) : m_CharNum(in_CharNum), m_GID(in_GID) {}

    // INLINED
    bool operator<(const lcSortCharSlotData& in_Data) const {
      return m_CharNum < in_Data.m_CharNum;
    }
  };
}

// OFFSET: 0x00413B75
// FUNCTION: fn_00613
void AdjustCharSlotHeap(lcSortCharSlotData* in_pFirst, int in_Hole, int in_Bottom, lcSortCharSlotData& in_Val) {
  int top = in_Hole;
  int idx = 2 * in_Hole + 2;
  for (; idx < in_Bottom; idx = 2 * idx + 2) {
    if (in_pFirst[idx] < in_pFirst[idx - 1]) {
      --idx;
    }
    in_pFirst[in_Hole] = in_pFirst[idx];
    in_Hole = idx;
  }
  if (idx == in_Bottom) {
    in_pFirst[in_Hole] = in_pFirst[in_Bottom - 1];
    in_Hole = in_Bottom - 1;
  }
  std::_Push_heap(in_pFirst, in_Hole, top, std::move(in_Val));
}

struct lcNonscalarTag {};

// OFFSET: 0x00413F1B
// FUNCTION: fn_00621
lcSortCharSlotData* CopyCharSlotBackward(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, lcSortCharSlotData* in_pDestEnd, lcNonscalarTag) {
  while (in_pFirst != in_pLast) {
    --in_pLast;
    --in_pDestEnd;
    *in_pDestEnd = *in_pLast;
  }
  return in_pDestEnd;
}

// OFFSET: 0x00413D1F
// FUNCTION: fn_00617
void InsertionSortCharSlot(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast) {
  if (in_pFirst != in_pLast) {
    for (lcSortCharSlotData* next = in_pFirst; ++next != in_pLast;) {
      lcSortCharSlotData* next1 = next;
      lcSortCharSlotData val = *next;
      if (val < *in_pFirst) {
        lcNonscalarTag tag;
        CopyCharSlotBackward(in_pFirst, next, ++next1, tag);
        *in_pFirst = val;
      } else {
        for (lcSortCharSlotData* first1 = next1; val < *--first1; next1 = first1) {
          *next1 = *first1;
        }
        *next1 = val;
      }
    }
  }
}

// OFFSET: 0x00413DDC
// FUNCTION: fn_00618
void MakeCharSlotHeap(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast) {
  int bottom = static_cast<int>(in_pLast - in_pFirst);
  for (int hole = bottom / 2; 0 < hole; ) {
    --hole;
    lcSortCharSlotData val = in_pFirst[hole];
    AdjustCharSlotHeap(in_pFirst, hole, bottom, val);
  }
}

// OFFSET: 0x00413E4E
// FUNCTION: fn_00619
void MedianOfThreeCharSlot(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pMid, lcSortCharSlotData* in_pLast) {
  if (*in_pMid < *in_pFirst) {
    std::iter_swap(in_pMid, in_pFirst);
  }
  if (*in_pLast < *in_pMid) {
    std::iter_swap(in_pLast, in_pMid);
    if (*in_pMid < *in_pFirst) {
      std::iter_swap(in_pMid, in_pFirst);
    }
  }
}

// OFFSET: 0x00413E93
// FUNCTION: fn_00620
void MedianCharSlot(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pMid, lcSortCharSlotData* in_pLast) {
  if (40 < in_pLast - in_pFirst) {
    int step = static_cast<int>((in_pLast - in_pFirst + 1) / 8);
    MedianOfThreeCharSlot(in_pFirst, in_pFirst + step, in_pFirst + 2 * step);
    MedianOfThreeCharSlot(in_pMid - step, in_pMid, in_pMid + step);
    MedianOfThreeCharSlot(in_pLast - 2 * step, in_pLast - step, in_pLast);
    MedianOfThreeCharSlot(in_pFirst + step, in_pMid, in_pLast - step);
  } else {
    MedianOfThreeCharSlot(in_pFirst, in_pMid, in_pLast);
  }
}

// OFFSET: 0x00413F49
// FUNCTION: fn_00622
void PopCharSlotHeapTo(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, lcSortCharSlotData* in_pDest, lcSortCharSlotData& in_Val, int* in_pTag) {
  *in_pDest = *in_pFirst;
  AdjustCharSlotHeap(in_pFirst, 0, static_cast<int>(in_pLast - in_pFirst), in_Val);
}

// OFFSET: 0x00413F7C
// FUNCTION: fn_00623
void PopCharSlotHeap(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast) {
  lcSortCharSlotData val = *(in_pLast - 1);
  PopCharSlotHeapTo(in_pFirst, in_pLast - 1, in_pLast - 1, val, static_cast<int*>(NULL));
}

// OFFSET: 0x00413FC6
// FUNCTION: fn_00624
void PushCharSlotHeap(lcSortCharSlotData* in_pFirst, int in_Hole, int in_Top, const lcSortCharSlotData& in_Val) {
  int idx = (in_Hole - 1) / 2;
  while (in_Top < in_Hole && in_pFirst[idx].m_CharNum < in_Val.m_CharNum) {
    in_pFirst[in_Hole] = in_pFirst[idx];
    in_Hole = idx;
    idx = (in_Hole - 1) / 2;
  }
  in_pFirst[in_Hole] = in_Val;
}

// OFFSET: 0x00414028
// FUNCTION: fn_00625
void RotateChars(char* in_pFirst, char* in_pMid, char* in_pLast, int* in_pDiffType, char* in_pValType) {
  int shift = static_cast<int>(in_pMid - in_pFirst);
  int count = static_cast<int>(in_pLast - in_pFirst);
  for (int factor = shift; factor != 0; ) {
    int tmp = count % factor;
    count = factor;
    factor = tmp;
  }
  if (count < static_cast<int>(in_pLast - in_pFirst)) {
    for (; 0 < count; --count) {
      char* hole = in_pFirst + count;
      char* next = hole;
      char* next1 = next + shift == in_pLast ? in_pFirst : next + shift;
      for (;;) {
        char tmp = *next;
        *next = *next1;
        *next1 = tmp;
        next = next1;
        next1 = shift < in_pLast - next1 ? next1 + shift : in_pFirst + (shift - (in_pLast - next1));
        if (next1 == hole) {
          break;
        }
      }
    }
  }
}

// OFFSET: 0x00414171
// FUNCTION: fn_00627
void SortCharSlotHeap(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast) {
  for (; 1 < in_pLast - in_pFirst; --in_pLast) {
    std::_Pop_heap(in_pFirst, in_pLast);
  }
}

// OFFSET: 0x004141E7
// FUNCTION: fn_00630
std::pair<lcSortCharSlotData*, lcSortCharSlotData*> PartitionCharSlot(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast) {
  lcSortCharSlotData* mid = in_pFirst + (in_pLast - in_pFirst) / 2;
  MedianCharSlot(in_pFirst, mid, in_pLast - 1);
  lcSortCharSlotData* pfirst = mid;
  lcSortCharSlotData* plast = pfirst + 1;

  while (in_pFirst < pfirst && !(*(pfirst - 1) < *pfirst) && !(*pfirst < *(pfirst - 1))) {
    --pfirst;
  }
  while (plast < in_pLast && !(*plast < *pfirst) && !(*pfirst < *plast)) {
    ++plast;
  }

  lcSortCharSlotData* gfirst = plast;
  lcSortCharSlotData* glast = pfirst;

  for (;;) {
    for (; gfirst < in_pLast; ++gfirst) {
      if (*pfirst < *gfirst) {
        continue;
      } else if (*gfirst < *pfirst) {
        break;
      } else {
        std::iter_swap(plast++, gfirst);
      }
    }
    for (; in_pFirst < glast; --glast) {
      if (*(glast - 1) < *pfirst) {
        continue;
      } else if (*pfirst < *(glast - 1)) {
        break;
      } else {
        std::iter_swap(--pfirst, glast - 1);
      }
    }
    if (glast == in_pFirst && gfirst == in_pLast) {
      return std::pair<lcSortCharSlotData*, lcSortCharSlotData*>(pfirst, plast);
    }

    if (glast == in_pFirst) {
      if (plast != gfirst) {
        std::iter_swap(pfirst, plast);
      }
      ++plast;
      std::iter_swap(pfirst++, gfirst++);
    } else if (gfirst == in_pLast) {
      if (--glast != --pfirst) {
        std::iter_swap(glast, pfirst);
      }
      std::iter_swap(pfirst, --plast);
    } else {
      std::iter_swap(gfirst++, --glast);
    }
  }
}

// OFFSET: 0x004140A6
// FUNCTION: fn_00626
void SortCharSlotData(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, int in_Ideal) {
  int count = static_cast<int>(in_pLast - in_pFirst);
  for (; 0x20 < count && 0 < in_Ideal; ) {
    std::pair<lcSortCharSlotData*, lcSortCharSlotData*> mid = PartitionCharSlot(in_pFirst, in_pLast);
    in_Ideal /= 2;
    in_Ideal += in_Ideal / 2;
    if (mid.first - in_pFirst < in_pLast - mid.second) {
      SortCharSlotData(in_pFirst, mid.first, in_Ideal);
      in_pFirst = mid.second;
    } else {
      SortCharSlotData(mid.second, in_pLast, in_Ideal);
      in_pLast = mid.first;
    }
    count = static_cast<int>(in_pLast - in_pFirst);
  }
  if (0x20 < count) {
    std::make_heap(in_pFirst, in_pLast);
    std::sort_heap(in_pFirst, in_pLast);
  } else if (1 < count) {
    std::_Insertion_sort(in_pFirst, in_pLast);
  }
}

struct CSortDataAllocator {
  void Construct(lcSortCharSlotData* in_pDest, lcSortCharSlotData&& in_Src);

  // INLINED
  void Destroy(lcSortCharSlotData* in_pDest) {
    in_pDest->~lcSortCharSlotData();
  }
};

struct CVectorUcopy {
  SACCESSIBLEMAPINFO* Umove(SACCESSIBLEMAPINFO* in_pFirst, SACCESSIBLEMAPINFO* in_pLast, SACCESSIBLEMAPINFO* in_pDest);
  lcSortCharSlotData* Umove(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, lcSortCharSlotData* in_pDest);
};

// OFFSET: 0x00414343
// FUNCTION: fn_00631
SACCESSIBLEMAPINFO* UninitializedMoveAccessibleMapInfo(
  std::move_iterator<SACCESSIBLEMAPINFO*> in_pFirst,
  std::move_iterator<SACCESSIBLEMAPINFO*> in_pLast,
  SACCESSIBLEMAPINFO* in_pDest,
  void* in_pAlloc,
  SACCESSIBLEMAPINFO* in_pTag) {
  try {
    for (; in_pFirst != in_pLast; ++in_pDest, ++in_pFirst) {
      if (in_pDest != NULL) {
        *in_pDest = *in_pFirst;
      }
    }
  } catch (...) {
    throw;
  }
  return in_pDest;
}

// OFFSET: 0x004141A5
// FUNCTION: fn_00628
SACCESSIBLEMAPINFO* CVectorUcopy::Umove(SACCESSIBLEMAPINFO* in_pFirst, SACCESSIBLEMAPINFO* in_pLast, SACCESSIBLEMAPINFO* in_pDest) {
  char alloc;
  return UninitializedMoveAccessibleMapInfo(std::make_move_iterator(in_pFirst), std::make_move_iterator(in_pLast), in_pDest, &alloc, in_pDest);
}

// OFFSET: 0x0041440B
// FUNCTION: fn_00634
void CSortDataAllocator::Construct(lcSortCharSlotData* in_pDest, lcSortCharSlotData&& in_Src) {
  ::new (static_cast<void*>(in_pDest)) lcSortCharSlotData(std::forward<lcSortCharSlotData>(in_Src));
}

// OFFSET: 0x00414390
// FUNCTION: fn_00632
lcSortCharSlotData* UninitializedMoveCharSlot(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, lcSortCharSlotData* in_pDest, CSortDataAllocator& in_Alloc, int in_Tag, lcSortCharSlotData* in_pTag2) {
  lcSortCharSlotData* next = in_pDest;
  try {
    for (; in_pFirst != in_pLast; ++in_pDest, ++in_pFirst) {
      in_Alloc.Construct(in_pDest, std::move(*in_pFirst));
    }
  } catch (...) {
    for (; next != in_pDest; ++next) {
      in_Alloc.Destroy(next);
    }
    throw;
  }
  return in_pDest;
}

// OFFSET: 0x004141C5
// FUNCTION: fn_00629
lcSortCharSlotData* CVectorUcopy::Umove(lcSortCharSlotData* in_pFirst, lcSortCharSlotData* in_pLast, lcSortCharSlotData* in_pDest) {
  CSortDataAllocator alloc;
  return UninitializedMoveCharSlot(in_pFirst, in_pLast, in_pDest, alloc, 0, in_pDest);
}

// OFFSET: 0x004143EF
// FUNCTION: fn_00633
void FormatChar64(char* in_pBuffer, size_t in_Size, const char* in_pFmt, ...) {
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(in_pBuffer, 0x40, in_Size, in_pFmt, va);
  va_end(va);
}

// OFFSET: 0x0041459B
// FUNCTION: fn_00641
CUserProcess::CUserProcess() {
  m_bAuthed = false;
  m_nAccessibleMapGID = 0;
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
    m_nAccessibleMapGID = in_GID;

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

// OFFSET: 0x00415105
// FUNCTION: fn_00666
void CUserProcess::OnAccountPacket(char* in_pPacket, DWORD in_dwSessionID, int in_RateType) {
  // GLOBAL: gl_00216
  static CCharacterDB* pDB = CCharacterDB::m_cpSelf;

  PACKET_ACCOUNT_RESULT* p = reinterpret_cast<PACKET_ACCOUNT_RESULT*>(in_pPacket);
  if (m_dwSessionID != in_dwSessionID) {
    return;
  }

  if (p->PacketType != 0x29D0 && p->PacketType != 0x2906 && p->PacketType != 0x2AE0 && p->PacketType != 0x2A3A) {
    const unsigned char ErrorCode = p->ErrorCode;
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 4298, "  Recv [HEADER_HC_REFUSE_ENTER] ErrCode[%d]", ErrorCode);
    DWORD AID = p->AID;
    Send(reinterpret_cast<char*>(&AID), sizeof(AID), m_dwSessionID, false);

    PACKET_HC_REFUSE_ENTER refusePacket;
    refusePacket.PacketType = HEADER_HC_REFUSE_ENTER;
    refusePacket.ErrorCode = ErrorCode;
    Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 4310, NIPAddr(0), "[%d] fail unknwon header receive source hard coding", p->AID);
    return;
  }

  m_CS.Enter();
  const int nCount = pDB->GetCharInfo(p->AID, m_CharInfoList, 1).second;
  m_CS.Leave();
  UpdateCharStartMap(nCount);

  char buffer[100] = {0};
  PACKET_HC_ACCEPT_ENTER* pAccept = reinterpret_cast<PACKET_HC_ACCEPT_ENTER*>(buffer);
  pAccept->PacketType = HEADER_HC_ACCEPT_ENTER;
  pAccept->NormalSlot = g_ServerConfig.NormalUserSlot;
  pAccept->PremiumSlot = g_ServerConfig.PremiumUserSlot;
  pAccept->BillSlot = g_ServerConfig.BillUserSlot;
  pAccept->ProducibleSlot = g_ServerConfig.DefaultProducibleSlot;
  pAccept->ValidSlot = g_ServerConfig.NormalUserSlot;

  m_dwAID = p->AID;
  m_bAuthed = true;
  m_nAccessibleMapGID = 0;

  const int nPacketLength = sizeof(PACKET_HC_ACCEPT_ENTER);
  pAccept->PacketLength = nPacketLength;
  Send(reinterpret_cast<char*>(&m_dwAID), sizeof(m_dwAID), m_dwSessionID, false);
  Send(buffer, nPacketLength, m_dwSessionID, false);

  PACKET_HC_CHARLIST_NOTIFY notifyPacket = {HEADER_HC_CHARLIST_NOTIFY};
  notifyPacket.PageCount = (g_ServerConfig.MaxUserSlot + 2) / 3;
  Send(reinterpret_cast<char*>(&notifyPacket), sizeof(notifyPacket), m_dwSessionID, false);
  m_SendChar.Reset();
}

// OFFSET: 0x00414E43
// FUNCTION: fn_00665
void CUserProcess::SendSecondPasswdLogin(DWORD in_dwAID, DWORD in_dwSessionID, bool in_bAuthSecondPW, bool in_bSkipSecondPW) {
  PACKET_HC_SECOND_PASSWD_LOGIN packet = {0};
  packet.PacketType = HEADER_HC_SECOND_PASSWD_LOGIN;
  packet.Seed = CSecondPasswdMgr::m_cpSelf->SetUserSeed(in_dwAID);
  packet.AID = in_dwAID;
  std::pair<bool, int> status = CSecondPasswdMgr::m_cpSelf->GetUserStatusInfo(in_dwAID);

  if (CSecondPasswdMgr::m_cpSelf->GetSecondPWNoCheckIP(m_dwIP) != true && CSecondPasswdMgr::m_cpSelf->GetEnableSecondPW() && in_bAuthSecondPW != true &&
      in_bSkipSecondPW != true) {
    if (!status.first) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xFAE, "[STEP] GetUserStatusInfo DB Error. AID[%d]", in_dwAID);
      packet.Seed = 0;
      packet.Result = 8;
    } else if (status.second == -1 || status.second == 0) {
      packet.Result = 2;
    } else if (status.second == 1) {
      packet.Result = 1;
    } else if (status.second == 2) {
      packet.Result = 3;
    } else if (status.second == 3) {
      USERINFO userInfo = {0};
      if (!CUserList::m_cpSelf->Get(packet.AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
        PACKET_HC_REFUSE_ENTER refusePacket = {HEADER_HC_REFUSE_ENTER, BAN_UNFAIR};
        Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
        CloseOuter(in_dwSessionID, 5000);
        CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xFD1, "SecondPW_Error - (BAN_UNFAIR:%d) AID(%d)", BAN_UNFAIR, userInfo.AID);
        return;
      }
      userInfo.bAuthSecondPW = true;
      userInfo.bNotAvailSecondPW = true;
      CUserList::m_cpSelf->Insert(packet.AID, reinterpret_cast<SUSER_DATA&>(userInfo));
      packet.Seed = 0;
      packet.Result = 7;
    }
  } else {
    USERINFO userInfo = {0};
    if (!CUserList::m_cpSelf->Get(packet.AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xF8D, "[STEP] SecondPW_Error - (BAN_UNFAIR:%d) AID(%d)", BAN_UNFAIR, in_dwAID);
      PACKET_HC_REFUSE_ENTER refusePacket = {HEADER_HC_REFUSE_ENTER, BAN_UNFAIR};
      Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
      CloseOuter(in_dwSessionID, 5000);
      return;
    }
    if (status.first == true && status.second == 3) {
      userInfo.bNotAvailSecondPW = true;
    }
    userInfo.bAuthSecondPW = true;
    CUserList::m_cpSelf->Insert(packet.AID, reinterpret_cast<SUSER_DATA&>(userInfo));
    packet.Seed = 0;
    if (userInfo.bNotAvailSecondPW == true) {
      packet.Result = 7;
    } else if (in_bAuthSecondPW == true || in_bSkipSecondPW == true) {
      packet.Result = 0;
    }
  }
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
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

// OFFSET: 0x004154E2
// FUNCTION: fn_00668
bool CUserProcess::ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize) {
  if (HEADER_CH_ENTER == wPacketType) {
    return ProcessPacket_CH_ENTER(dwSessionID, pPacket);
  }
  if (!m_bAuthed) {
    return false;
  }

  switch (wPacketType) {
    case HEADER_CH_SELECT_CHAR:
      return ProcessPacket_CH_SELECT_CHAR(dwSessionID, pPacket);
    case HEADER_CH_PING:
      return ProcessPacket_CH_PING(dwSessionID, pPacket);
    case HEADER_CH_CHARACTER_PASSWORD:
      return ProcessPacket_CH_CHARACTER_PASSWORD(dwSessionID, pPacket);
    case HEADER_CH_DELETE_CHAR3_RESERVED:
      return ProcessPacket_CH_DELETE_CHAR3_RESERVED(dwSessionID, pPacket);
    case HEADER_CH_DELETE_CHAR3:
      return ProcessPacket_CH_DELETE_CHAR3(dwSessionID, pPacket);
    case HEADER_CH_DELETE_CHAR3_CANCEL:
      return ProcessPacket_CH_DELETE_CHAR3_CANCEL(dwSessionID, pPacket);
    case HEADER_CH_SELECT_ACCESSIBLE_MAPNAME:
      return ProcessPacket_CH_SELECT_ACCESSIBLE_MAPNAME(dwSessionID, pPacket);
    case HEADER_CH_SECOND_PASSWD_ACK:
      return ProcessPacket_CH_Second_Passwd_Ack(dwSessionID, pPacket);
    case HEADER_CH_MAKE_SECOND_PASSWD:
      return ProcessPacket_CH_MAKE_Second_Passwd(dwSessionID, pPacket);
    case HEADER_CH_DELETE_SECOND_PASSWD:
      return ProcessPacket_CH_DELETE_Second_Passwd(dwSessionID, pPacket);
    case HEADER_CH_EDIT_SECOND_PASSWD:
      return ProcessPacket_CH_EDIT_Second_Passwd(dwSessionID, pPacket);
    case HEADER_CH_NOT_AVAILABLE_SECOND_PASSWD:
      return ProcessPacket_CH_NOT_Available_Second_Passwd(dwSessionID, pPacket);
    case HEADER_CH_AVAILABLE_SECOND_PASSWD:
      return ProcessPacket_CH_Available_Second_Passwd(dwSessionID, pPacket);
    case HEADER_CH_REQ_CHANGE_CHARACTER_SLOT:
      return ProcessPacket_CH_REQ_CHANGE_CHARACTER_SLOT(dwSessionID, pPacket);
    case HEADER_CH_REQ_CHANGE_CHARACTERNAME:
      return ProcessPacket_ChangeCharacterName(dwSessionID, pPacket);
    case HEADER_CH_DELETE_CHAR3_EXT:
      return ProcessPacket_CH_DELETE_CHAR3_EXT(dwSessionID, pPacket);
    case HEADER_CH_CHARLIST_REQ:
      return SendCharInfoPerPage();
    case HEADER_CH_MAKE_CHAR:
      return OnMakeChar(dwSessionID, pPacket);
  }
  return false;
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
  packet.Seed = m_nPasswordSeed;
  int password = 0;
  int newPassword = 0;
  DecryptCharacterPassword(pPacket->Password, &password);
  DecryptCharacterPassword(pPacket->NewPassword, &newPassword);
  if (password > 1) {
    password -= m_nPasswordSeed;
  }
  newPassword -= m_nPasswordSeed;
  packet.PacketType = HEADER_HC_CHARACTER_PASSWORD;

  switch (pPacket->Type) {
    case 2: {
      if (newPassword >= 400000000 && newPassword < 900000000) {
        if (pCharDB->UpdateCharacterPassword(m_CharInfoList[m_nSelectedCharIndex].GID, password, newPassword)) {
          packet.Result = 2;
        } else {
          packet.Result = 3;
        }
      }
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      break;
    }
    case 3: {
      if (pCharDB->CheckCharacterPassword(m_CharInfoList[m_nSelectedCharIndex].GID, password) && password >= 400000000 && password < 900000000) {
        CHARINFO charInfo = m_CharInfoList[m_nSelectedCharIndex];
        int nZSID = pMapList->GetServerID(charInfo.mapname, charInfo.ZSID);
        if (nZSID == -1) {
          return false;
        }
        if (!CheckAccessibleMap(in_dwSessionID, charInfo.GID, charInfo.mapname, charInfo.ZSID)) {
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
        userInfo.GID = charInfo.GID;
        userInfo.CharNum = charInfo.CharNum;
        SetUserInfoServerID(&userInfo, nZSID);
        userInfo.IP = m_dwIP;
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
        ++m_PasswordFailCount;
        if (m_PasswordFailCount >= 3) {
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

// OFFSET: 0x00415B45
// FUNCTION: fn_00671
bool CUserProcess::ProcessPacket_CH_DELETE_CHAR3(DWORD in_dwSessionID, char* in_pPacket) {
  PACKET_CH_DELETE_CHAR3* pPacket = reinterpret_cast<PACKET_CH_DELETE_CHAR3*>(in_pPacket);
  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC1E, "[CDF]-Not Find! AID(%d)\n", m_dwAID);
    return false;
  }
  if (!userInfo.bAuthSecondPW) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC25, "%s - (reason:Not Authenticate SecondPW) AID(%d)", __FUNCTION__, userInfo.AID);
    PACKET_HC_REFUSE_ENTER refusePacket = {HEADER_HC_REFUSE_ENTER, BAN_UNFAIR};
    Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }
  if (!g_bDeleteCharacter) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 2;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  for (int i = 0; i < 6; ++i) {
    if (pPacket->Birthday[i] != userInfo.Birthday[i]) {
      PACKET_HC_DELETE_CHAR3 packet = {0};
      packet.PacketType = HEADER_HC_DELETE_CHAR3;
      packet.GID = pPacket->GID;
      packet.Result = 5;
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      return true;
    }
  }

  CHARINFO* pCharInfo = GetCharInfoByGID(pPacket->GID);
  if (pCharInfo == NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC72, "[CDF]-mismatch  Delete Character AID(%d) GID(%d)\n", m_dwAID, pPacket->GID);
    return false;
  }
  if (pCharInfo->DeleteReservedDate <= 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC79, "[CDF]-Not DeleteReservedDate AID(%d) GID(%d)\n", m_dwAID, pPacket->GID);
    return false;
  }
  int nDelaySecond = InstanceCCharacterConfig()->GetCharacterDeleteDelaySecond(GetIPAddr());
  if (pCharInfo->DeleteReservedDate + nDelaySecond > _time32(NULL)) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 4;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (pCharInfo->GuildID != 0) {
    return false;
  }
  std::pair<bool, int> grid = CCharacterDB::m_cpSelf->GetGrid(pCharInfo->GID);
  if (!grid.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC90, "[CDF]-Include Group ID#1 -  AID(%d) GID(%d)\n", m_dwAID, pPacket->GID);
    return false;
  }
  if (grid.second != 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xC95, "[CDF]-Include Group ID#2 -  AID(%d) GID(%d)\n", m_dwAID, pPacket->GID);
    return false;
  }
  if (!CCharacterDB::m_cpSelf->DeleteCharInfo(pCharInfo->GID)) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 3;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  CCharacterLogDB::m_cpSelf->DeleteCharLog(pCharInfo->GID, m_dwAID, pCharInfo->charname, CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());
  SortCharSlot(pCharInfo->CharNum);

  PACKET_HC_DELETE_CHAR3 packet = {0};
  packet.PacketType = HEADER_HC_DELETE_CHAR3;
  packet.GID = pPacket->GID;
  packet.Result = 1;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);

  PACKET_HZ_DELETE_CHAR zonePacket = {0};
  zonePacket.PacketType = HEADER_HZ_DELETE_CHAR;
  zonePacket.GID = pPacket->GID;
  CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket));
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
void CUserProcess::Open(unsigned int in_dwSessionID, unsigned int in_dwIP) {
  m_pSession = NULL;
  CProcess::Open(in_dwSessionID, in_dwIP);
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

// OFFSET: 0x00415FB7
// FUNCTION: fn_00673
bool CUserProcess::ProcessPacket_CH_DELETE_CHAR3_EXT(DWORD in_dwSessionID, char* in_pPacket) {
  PACKET_CH_DELETE_CHAR3_EXT* pPacket = reinterpret_cast<PACKET_CH_DELETE_CHAR3_EXT*>(in_pPacket);
  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }
  if (!userInfo.bAuthSecondPW) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xD35, "%s - (reason:Not Authenticate SecondPW) AID(%d)", __FUNCTION__, userInfo.AID);
    PACKET_HC_REFUSE_ENTER refusePacket = {HEADER_HC_REFUSE_ENTER, BAN_UNFAIR};
    Send(reinterpret_cast<char*>(&refusePacket), sizeof(refusePacket), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }
  if (!g_bDeleteCharacter) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 2;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  CHARINFO* pCharInfo = FindCharInfo(pPacket->GID);
  if (pCharInfo == NULL) {
    return false;
  }
  std::string email(static_cast<const char*>(pPacket->Email), static_cast<const char*>(in_pPacket + pPacket->PacketLength));
  if (email != userInfo.Email) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 7;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (pCharInfo->DeleteReservedDate <= 0) {
    return false;
  }
  int nDelaySecond = InstanceCCharacterConfig()->GetCharacterDeleteDelaySecond(GetIPAddr());
  if (pCharInfo->DeleteReservedDate + nDelaySecond > _time32(NULL)) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 4;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (pCharInfo->GuildID != 0) {
    return false;
  }
  std::pair<bool, int> grid = CCharacterDB::m_cpSelf->GetGrid(pCharInfo->GID);
  if (!grid.first) {
    return false;
  }
  if (grid.second != 0) {
    return false;
  }
  if (!CCharacterDB::m_cpSelf->DeleteCharInfo(pCharInfo->GID)) {
    PACKET_HC_DELETE_CHAR3 packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3;
    packet.GID = pPacket->GID;
    packet.Result = 3;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  CCharacterLogDB::m_cpSelf->DeleteCharLog(pCharInfo->GID, m_dwAID, pCharInfo->charname, CNetwork::m_cpSelf->GetTextIP(m_dwIP).c_str());
  SortCharSlot(pCharInfo->CharNum);

  PACKET_HC_DELETE_CHAR3 packet = {0};
  packet.PacketType = HEADER_HC_DELETE_CHAR3;
  packet.GID = pPacket->GID;
  packet.Result = 1;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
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
  if (m_CharInfoList.end() == it) {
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
  if (in_CharNum < 0 || in_CharNum >= g_ServerConfig.MaxUserSlot) {
    return false;
  }
  CHARINFO& src = m_CharInfoList[in_CharNum];
  char* pDest = m_CharInfoList[in_CharNum].mapname;
  memcpy(pDest, src.restartMapname, 16);
  return true;
}

struct IsSameChangeNameGID {
  /* 0000 */ PACKET_CH_REQ_CHANGE_CHARACTERNAME m_Packet;

  // INLINED
  IsSameChangeNameGID(const PACKET_CH_REQ_CHANGE_CHARACTERNAME& in_Packet) : m_Packet(in_Packet) {}

  // INLINED
  bool operator()(const CHARINFO& in_CharInfo) const {
    return in_CharInfo.GID == m_Packet.GID;
  }
};

struct IsSameGID {
  DWORD m_dwGID;

  // INLINED
  bool operator()(const CHARINFO& in_CharInfo) const {
    return in_CharInfo.GID == m_dwGID;
  }
};

// OFFSET: 0x00413BF7
// FUNCTION: fn_00614
CHARINFO* FindCharInfoByGID(CHARINFO* in_pBegin, CHARINFO* in_pEnd, DWORD in_dwGID) {
  while (in_pBegin != in_pEnd && in_pBegin->GID != in_dwGID) {
    ++in_pBegin;
  }
  return in_pBegin;
}

// OFFSET: 0x00413C15
// FUNCTION: fn_00615
CHARINFO* FindChangeNameCharInfo(CHARINFO* in_pBegin, CHARINFO* in_pEnd, IsSameChangeNameGID in_Finder) {
  while (in_pBegin != in_pEnd && in_pBegin->GID != in_Finder.m_Packet.GID) {
    ++in_pBegin;
  }
  return in_pBegin;
}

// OFFSET: 0x00414B25
// FUNCTION: fn_00660
bool CUserProcess::IsExistChar(DWORD in_dwGID) {
  IsSameGID isSameGID = {in_dwGID};
  CCharInfoList::iterator it = std::find_if(m_CharInfoList.begin(), m_CharInfoList.end(), isSameGID);
  if (m_CharInfoList.end() == it) {
    return false;
  }
  return true;
}

// OFFSET: 0x00414B45
// FUNCTION: fn_00661
bool CUserProcess::LoadCharInfo(DWORD in_dwAID) {
  SyncObject sync(&m_CS.m_cs);
  m_CharInfoList.clear();
  std::pair<bool, int> result = CCharacterDB::m_cpSelf->GetCharInfo(in_dwAID, m_CharInfoList, 1);
  if (!result.first) {
    return false;
  }
  return true;
}

// OFFSET: 0x00414AB5
// FUNCTION: fn_00658
int GetProducibleSlot(DWORD in_dwAID) {
  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(in_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return 0;
  }
  return g_ServerConfig.DefaultProducibleSlot;
}

// OFFSET: 0x004146D3
// FUNCTION: fn_00648
bool CUserProcess::UpdateCharStartMap(int in_nCount) {
  if (in_nCount < 1 || in_nCount > g_ServerConfig.MaxUserSlot) {
    return false;
  }
  // GLOBAL: gl_00214
  static CMapInfoList* pMapInfoList = CMapInfoList::m_cpSelf;
  // GLOBAL: gl_00215
  static CCharacterDB* pCharacterDB = CCharacterDB::m_cpSelf;
  bool result = false;
  int index = 0;
  for (CCharInfoList::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end() &&
       index < (in_nCount < g_ServerConfig.MaxUserSlot ? in_nCount : g_ServerConfig.MaxUserSlot); ++it, ++index) {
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
    if (m_CharInfoList[i].GID != 0 && static_cast<DWORD>(in_GID) == m_CharInfoList[i].GID) {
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
  userInfo.bNotAvailSecondPW = true;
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

// OFFSET: 0x00417304
// FUNCTION: fn_00679
bool CUserProcess::ProcessPacket_CH_REQ_CHANGE_CHARACTER_SLOT(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_REQ_CHANGE_CHARACTER_SLOT* p = reinterpret_cast<const PACKET_CH_REQ_CHANGE_CHARACTER_SLOT*>(in_pPacket);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x196C, "[STEP] CHR Slot Change - Not Exists User. AID(%d)", m_dwAID);
    return false;
  }

  int nSourceGID = GetGIDByCharNum(m_CharInfoList, p->SourceSlot);
  if (nSourceGID == 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1978, "[STEP] CHR Slot Change - Not Exists Slot(%d) AID(%d)", p->SourceSlot, m_dwAID);
    CloseOuter(m_dwSessionID, 1000);
    return false;
  }

  int nDestGID = GetGIDByCharNum(m_CharInfoList, p->DestSlot);
  if (nDestGID == 0) {
    int nProducibleSlot = GetProducibleSlot(m_dwAID);
    if (0 > p->SourceSlot || p->SourceSlot >= nProducibleSlot || 0 > p->DestSlot || p->DestSlot >= nProducibleSlot) {
      PACKET_HC_ACK_CHANGE_CHARACTER_SLOT packet = {0};
      packet.PacketType = HEADER_HC_ACK_CHANGE_CHARACTER_SLOT;
      packet.PacketLength = sizeof(packet);
      packet.Result = 1;
      Send(reinterpret_cast<char*>(&packet), packet.PacketLength, in_dwSessionID, false);
      CloseOuter(m_dwSessionID, 1000);
      return false;
    }
  }

  if (!CCharSlotChange::m_cpSelf->ChangeCharSlot(userInfo.AID, nSourceGID, nDestGID, p->RemainCount, p->SourceSlot, p->DestSlot)) {
    PACKET_HC_ACK_CHANGE_CHARACTER_SLOT packet = {0};
    packet.PacketType = HEADER_HC_ACK_CHANGE_CHARACTER_SLOT;
    packet.PacketLength = sizeof(packet);
    packet.Result = 1;
    Send(reinterpret_cast<char*>(&packet), packet.PacketLength, in_dwSessionID, false);
    return true;
  }

  m_CharInfoList.clear();
  if (!CCharacterDB::m_cpSelf->GetCharInfo(m_dwAID, m_CharInfoList, 1).first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x19AD, "[STEP] CHR Slot Change - GetCharInfo AID(%d)", m_dwAID);
    CloseOuter(m_dwSessionID, 1000);
    return false;
  }

  PACKET_HC_ACK_CHANGE_CHARACTER_SLOT packet = {0};
  packet.PacketType = HEADER_HC_ACK_CHANGE_CHARACTER_SLOT;
  packet.PacketLength = sizeof(packet);
  packet.Result = 0;
  Send(reinterpret_cast<char*>(&packet), packet.PacketLength, in_dwSessionID, false);

  PACKET_HC_CHARLIST_NOTIFY notifyPacket = {HEADER_HC_CHARLIST_NOTIFY};
  notifyPacket.PageCount = (g_ServerConfig.MaxUserSlot + 2) / 3;
  Send(reinterpret_cast<char*>(&notifyPacket), sizeof(notifyPacket), m_dwSessionID, false);
  m_SendChar.Reset();
  return true;
}

// OFFSET: 0x00417963
// FUNCTION: fn_00681
bool CUserProcess::ProcessPacket_ChangeCharacterName(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_REQ_CHANGE_CHARACTERNAME* p = reinterpret_cast<const PACKET_CH_REQ_CHANGE_CHARACTERNAME*>(in_pPacket);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }

  char szCharName[24] = {0};
  memcpy_s(szCharName, sizeof(szCharName), p->CharName, sizeof(p->CharName));
  szCharName[sizeof(szCharName) - 1] = '\0';
  if (!IsExistChar(p->GID)) {
    CloseOuter(m_dwSessionID, 1000);
    return true;
  }
  if (CPreventNameList::m_cpSelf->IsPreventName(szCharName) == 1) {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 8;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (CForbiddenWord::m_cpSelf->IsForbidden(szCharName) == true) {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 9;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  std::string beforeCharName;
  CCharInfoList::iterator it = std::find_if(m_CharInfoList.begin(), m_CharInfoList.end(), IsSameChangeNameGID(*p));
  if (it != m_CharInfoList.end()) {
    const CHARINFO& charInfo = *it;
    beforeCharName = std::string(std::string(charInfo.charname, charInfo.charname + sizeof(charInfo.charname)).c_str());
  }

  switch (CCharacterDB::m_cpSelf->UpdateCharName(p->GID, szCharName)) {
  case 1: {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    if (!SendCharInfo(p->GID)) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcess.cpp", 0x14BD, "%s -UpdateCharInfoFromGID(%d) return false", __FUNCTION__, p->GID);
      CloseOuter(m_dwSessionID, 1000);
      return true;
    }

    PACKET_HZ_CHANGE_CHARACTERNAME zonePacket = {0};
    zonePacket.GID = p->GID;
    zonePacket.PacketType = HEADER_HZ_CHANGE_CHARACTERNAME;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket));

    SYSTEMTIME localTime;
    GetLocalTime(&localTime);
    char szFileName[64] = {0};
    char szServerName[26] = {0};
    memcpy_s(szServerName, sizeof(szServerName), g_ServerInfo.Name, sizeof(g_ServerInfo.Name));
    std::string serverName(szServerName);
    _snprintf_s(
      szFileName,
      sizeof(szFileName),
      "ChangeCharName_Log_[%s]_%d%d%d.txt",
      serverName.c_str(),
      localTime.wYear,
      localTime.wMonth,
      localTime.wDay);
    CCriticalErrorLog::m_cpSelf->WriteLogFile(
      szFileName,
      "AID[%d] | GID[%d] | BeforeCharName[%s] | AfterCharName[%s] | Date[%d-%d-%d %d:%d:%d )",
      userInfo.AID,
      p->GID,
      beforeCharName.c_str(),
      szCharName,
      localTime.wYear,
      localTime.wMonth,
      localTime.wDay,
      localTime.wHour,
      localTime.wMinute,
      localTime.wMilliseconds);
    break;
  }
  case 2: {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 4;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    break;
  }
  case 3: {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 5;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    break;
  }
  case 4: {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 6;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    break;
  }
  case 5:
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x14F3, " \xC4\xC9\xB8\xAF\xB8\xED \xBA\xAF\xB0\xE6\xC8\xBD\xBC\xF6 \xBF\xC0\xB7\xF9 AID(%d) GID(%d)", m_dwAID, p->GID);
    CloseOuter(m_dwSessionID, 1000);
    break;
  default: {
    PACKET_HC_ACK_CHANGE_CHARACTERNAME packet = {HEADER_HC_ACK_CHANGE_CHARACTERNAME};
    packet.Result = 10;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x14FF, " \xBE\xCB \xBC\xF6 \xBE\xF8\xB4\xC2 \xBF\xC0\xB7\xF9 AID(%d) GID(%d)", m_dwAID, p->GID);
    break;
  }
  }
  return true;
}

// OFFSET: 0x00418E29
// FUNCTION: fn_00689
bool CUserProcess::SortCharSlot(int in_nExceptCharNum) {
  SyncObject sync(&m_CS.m_cs);
  int nProducibleSlot = GetProducibleSlot(m_dwAID);
  for (CCharInfoList::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end(); ++it) {
    if (nProducibleSlot - 1 < it->CharNum) {
      std::vector<lcSortCharSlotData> sortList;
      for (CCharInfoList::iterator iter = m_CharInfoList.begin(); iter != m_CharInfoList.end(); ++iter) {
        if (in_nExceptCharNum != iter->CharNum) {
          sortList.push_back(lcSortCharSlotData(iter->CharNum, iter->GID));
        }
      }
      std::sort(sortList.begin(), sortList.end());

      int nCharNum = 0;
      for (std::vector<lcSortCharSlotData>::iterator iter = sortList.begin(); iter != sortList.end(); ++iter) {
        CCharacterDB::m_cpSelf->UpdateCharNum(iter->m_GID, nCharNum++);
      }
      break;
    }
  }

  m_CharInfoList.clear();
  std::pair<bool, int> result = CCharacterDB::m_cpSelf->GetCharInfo(m_dwAID, m_CharInfoList, 1);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1A74, "CCharacterDBBase::GetCharInfo failed with AID[%d]", m_dwAID);
    return false;
  }

  PACKET_HC_CHARLIST_NOTIFY notifyPacket = {HEADER_HC_CHARLIST_NOTIFY};
  notifyPacket.PageCount = (g_ServerConfig.MaxUserSlot + 2) / 3;
  Send(reinterpret_cast<char*>(&notifyPacket), sizeof(notifyPacket), m_dwSessionID, false);
  m_SendChar.Reset();
  return true;
}

// OFFSET: 0x00416273
// FUNCTION: fn_00674
bool CUserProcess::ProcessPacket_CH_DELETE_CHAR3_RESERVED(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_DELETE_CHAR3_RESERVED* p = reinterpret_cast<const PACKET_CH_DELETE_CHAR3_RESERVED*>(in_pPacket);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xB67, "[CDRF]-Not Find! AID(%d)\n", m_dwAID);
    return false;
  }
  if (!userInfo.bAuthSecondPW) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0xB6E, "%s - (reason:Not Authenticate SecondPW) AID(%d)", __FUNCTION__, userInfo.AID);
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0};
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (!g_bDeleteCharacter) {
    PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
    packet.GID = p->GID;
    packet.Result = 2;
    packet.RemainTime = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  CHARINFO* pCharInfo = FindCharInfo(p->GID);
  if (pCharInfo == NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0xB98, "[CDRF]-MistMatch  AID(%d) GID(%d)\n", m_dwAID, p->GID);
    return false;
  }

  __time32_t now = _time32(NULL);
  std::pair<bool, int> result = CCharacterDB::m_cpSelf->UpdateDeleteReservedDate(pCharInfo->AID, pCharInfo->GID, now);
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0xBA2, "reason:DelReserved DB Problem!! AID(%d), GID(%d)", pCharInfo->AID, pCharInfo->GID);
    PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
    packet.GID = p->GID;
    packet.Result = 3;
    packet.RemainTime = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 1) {
    PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
    packet.GID = p->GID;
    packet.Result = 4;
    packet.RemainTime = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 2) {
    PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
    packet.GID = p->GID;
    packet.Result = 5;
    packet.RemainTime = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }
  if (result.second == 3) {
    PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
    packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
    packet.GID = p->GID;
    packet.Result = 6;
    packet.RemainTime = 0;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  pCharInfo->DeleteReservedDate = now;
  PACKET_HC_DELETE_CHAR3_RESERVED packet = {0};
  packet.PacketType = HEADER_HC_DELETE_CHAR3_RESERVED;
  packet.GID = p->GID;
  packet.Result = 1;
  packet.RemainTime = max(1, InstanceCCharacterConfig()->GetCharacterDeleteDelaySecond(GetIPAddr()) - time(NULL) + pCharInfo->DeleteReservedDate);
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x00417E14
// FUNCTION: fn_00682
bool CUserProcess::ProcessPacket_CH_ENTER(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_ENTER* p = reinterpret_cast<const PACKET_CH_ENTER*>(in_pPacket);

  if (m_pSession->m_DisconnectTime > 0 && m_pSession->m_DisconnectType == 1) {
    m_pSession->SetDisconnectTime(0, 0);
  }

  // GLOBAL: gl_00236
  static CZoneServerInfoList* pZoneServerInfoList = CZoneServerInfoList::m_cpSelf;
  // GLOBAL: gl_00237
  static int nServerSID = CServerInfoList::m_cpSelf->GetSID(g_dwServerIP, 2);

  CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x46C, GetIPAddr(), "recv HEADER_CH_ENTER");
  if (m_bAuthRequested) {
    CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x487, GetIPAddr(), "fail duplicate auth request");
    return false;
  }
  m_CS.Enter();
  m_bAuthRequested = 1;
  m_CS.Leave();

  DWORD dwUserCount = pZoneServerInfoList->GetTotalUserCount();

  CLoginRequestMgr::lcRequest request = {0};
  request.m_AuthCode = p->AuthCode;
  request.m_IP = m_dwIP;
  request.m_SessionID = in_dwSessionID;
  request.m_pProcess = this;
  CLoginRequestMgr::m_cpSelf->Push(p->AID, request);

  if (g_nMaxConnectWorldUser > 0 && dwUserCount >= static_cast<DWORD>(g_nMaxConnectWorldUser)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp",
      0x4E3,
      "BAN_MAX_CONNECT_USER_COUNT : AID[%d], CurUserCount[%d], SetUserCount[%d]",
      p->AID,
      dwUserCount,
      g_nMaxConnectWorldUser);

    DWORD dwAID = p->AID;
    Send(reinterpret_cast<char*>(&dwAID), sizeof(dwAID), in_dwSessionID, false);

    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0x6F};
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  PACKET_HA_LOGIN packet;
  memset(&packet, 0, sizeof(packet));
  packet.PacketType = HEADER_HA_LOGIN;
  packet.AID = p->AID;
  packet.AuthCode = p->AuthCode;
  packet.IP = m_dwIP;
  packet.ServerSID = nServerSID;
  packet.UserCount = dwUserCount;
  packet.Sex = p->Sex ? true : false;
  CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x520, GetIPAddr(), "send ASVR HA_LOGIN AID(%d)", packet.AID);
  return true;
}

// OFFSET: 0x004180EA
// FUNCTION: fn_00684
bool CUserProcess::ProcessPacket_CH_SELECT_CHAR(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_SELECT_CHAR* p = reinterpret_cast<const PACKET_CH_SELECT_CHAR*>(in_pPacket);

  // GLOBAL: gl_00241
  static CMapInfoList* pMapServerList = CMapInfoList::m_cpSelf;
  // GLOBAL: gl_00242
  static CZoneServerInfoList* pZoneInfoList = CZoneServerInfoList::m_cpSelf;
  // GLOBAL: gl_00243
  static CCharacterDB* pSelectCharDB = CCharacterDB::m_cpSelf;

  CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x53B, GetIPAddr(), "[%d] recv CH_SELECT_CHAR", m_dwAID);

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }
  if (!m_SendChar.m_bComplete) {
    return false;
  }
  if (!userInfo.bAuthSecondPW) {
    PACKET_HC_REFUSE_ENTER packet = {HEADER_HC_REFUSE_ENTER, 0};
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    CloseOuter(in_dwSessionID, 5000);
    return true;
  }

  if (g_ServerConfig.ServerType == 0 || g_ServerConfig.ServerType == 2) {
    if (p->CharNum >= g_ServerConfig.MaxUserSlot) {
      PACKET_HC_REFUSE_SELECTCHAR packet = {HEADER_HC_REFUSE_SELECTCHAR, 0};
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcess.cpp",
        0x595,
        "HEADER_HC_REFUSE_SELECTCHAR(%d) by over slotNum(%d:%d:%d) in free",
        userInfo.AID,
        p->CharNum,
        g_ServerConfig.NormalUserSlot,
        g_ServerConfig.PremiumUserSlot);
      return true;
    }
  } else if (g_ServerConfig.ServerType == 1) {
    if (p->CharNum >= g_ServerConfig.NormalUserSlot + g_ServerConfig.BillUserSlot) {
      PACKET_HC_REFUSE_SELECTCHAR packet = {HEADER_HC_REFUSE_SELECTCHAR, 0};
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x5A6, GetIPAddr(), "[%d] fail selected character slot over", m_dwAID);
      return true;
    }
  }

  int nCharIndex = 0;
  m_bCharSelected = true;
  for (CCharInfoList::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end(); ++it) {
    if (it->GID != 0 && it->CharNum == p->CharNum) {
      break;
    }
    ++nCharIndex;
  }
  if (nCharIndex >= g_ServerConfig.MaxUserSlot) {
    CEnterTraceLog::GetObj()->WriteFmt("UserProcess.cpp", 0x5D8, GetIPAddr(), "[%d] fail max character slot over", m_dwAID);
    return false;
  }

  CHARINFO charInfo = m_CharInfoList[nCharIndex];
  if (charInfo.DeleteReservedDate != 0) {
    return false;
  }
  charInfo.mapname[16] = '\0';
  if (g_RestrictedMapNameList.IsExist(charInfo.mapname, 16)) {
    pSelectCharDB->UpdateMapName(charInfo.GID, charInfo.restartMapname);
    if (!UpdateMapnameByRestart(nCharIndex)) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "UserProcess.cpp", 0x610, "%s(%d) - nSelCharIdx < 0 || nSelCharIdx > CHARINFO_SLOT_COUNT  => [%d]", nCharIndex);
    }
    memcpy(charInfo.mapname, charInfo.restartMapname, 16);
    charInfo.mapname[15] = '\0';
  }

  if (g_bUseCharacterPassword) {
    if (IsCharPasswdAuthed(charInfo.AID, charInfo.CharNum) == 1) {
      int nServerID = pMapServerList->GetServerID(charInfo.mapname, charInfo.ZSID);
      if (nServerID == -1) {
        m_bCharSelected = false;
        return false;
      }
      SZONESERVERINFO zoneServerInfo;
      if (!pZoneInfoList->GetZoneServerInfo(nServerID, &zoneServerInfo)) {
        return false;
      }
      USERINFO currentUserInfo;
      if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&currentUserInfo))) {
        return false;
      }
      currentUserInfo.GID = charInfo.GID;
      currentUserInfo.CharNum = charInfo.CharNum;
      SetUserInfoServerID(&currentUserInfo, nServerID);
      currentUserInfo.IP = m_dwIP;
      CUserList::m_cpSelf->Insert(m_dwAID, reinterpret_cast<SUSER_DATA&>(currentUserInfo));

      PACKET_HC_NOTIFY_ZONESVR packet = {0};
      packet.PacketType = HEADER_HC_NOTIFY_ZONESVR;
      packet.GID = charInfo.GID;
      packet.IP = zoneServerInfo.IP;
      packet.Port = zoneServerInfo.Port;
      memcpy(packet.MapName, charInfo.mapname, sizeof(packet.MapName));
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
      CloseOuter(in_dwSessionID, 5000);
      return true;
    }

    m_nSelectedCharIndex = nCharIndex;
    m_PasswordFailCount = 0;
    PACKET_HC_CHARACTER_PASSWORD packet;
    packet.PacketType = HEADER_HC_CHARACTER_PASSWORD;
    packet.Result = 1;
    packet.Seed = rand() % 100000000;
    m_nPasswordSeed = packet.Seed;
    if (pSelectCharDB->CheckCharacterPassword(charInfo.GID, -1) == true) {
      packet.Result = 0;
    } else {
      packet.Result = 1;
    }
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  int nServerID = pMapServerList->GetServerID(charInfo.mapname, charInfo.ZSID);
  if (nServerID == -1) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp", 0x72F, "SelectCharacter - %s: Get Map SID Error MapName(%s)\n", charInfo.charname, charInfo.mapname);
    return false;
  }
  if (!CheckAccessibleMap(in_dwSessionID, charInfo.GID, charInfo.mapname, charInfo.ZSID)) {
    return true;
  }
  SZONESERVERINFO zoneServerInfo;
  memset(&zoneServerInfo, 0, sizeof(zoneServerInfo));
  if (!pZoneInfoList->GetZoneServerInfo(nServerID, &zoneServerInfo)) {
    return false;
  }
  userInfo.GID = charInfo.GID;
  userInfo.CharNum = charInfo.CharNum;
  SetUserInfoServerID(&userInfo, nServerID);
  userInfo.IP = m_dwIP;
  CUserList::m_cpSelf->Insert(m_dwAID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_NOTIFY_ZONESVR packet = {0};
  packet.PacketType = HEADER_HC_NOTIFY_ZONESVR;
  packet.GID = charInfo.GID;
  packet.IP = zoneServerInfo.IP;
  packet.Port = zoneServerInfo.Port;
  memcpy(packet.MapName, charInfo.mapname, sizeof(packet.MapName));
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  CEnterTraceLog::GetObj()->WriteFmt(
    "UserProcess.cpp", 0x786, GetIPAddr(), "[%d] send ZSVR info %s(%d)", m_dwAID, NIPAddrc(NIPAddr(packet.IP)), packet.Port);
  CloseOuter(in_dwSessionID, 5000);
  return true;
}

// OFFSET: 0x00414B9D
// FUNCTION: fn_00662
void CUserProcess::OnClose(const char* in_pSourceFileName, int in_SourceLineNum) {
  if (!m_bCharSelected && m_dwAID != 0 && m_bAuthed) {
    CUserList::m_cpSelf->Delete(m_dwAID);
    CUserVerify::m_cpSelf->DeleteUserVerify(m_dwAID);
    if (g_bUseCharacterPassword) {
      ClearCharPasswdMap(m_dwAID);
    }

    PACKET_HA_LOGON_REFUSED packet = {0};
    packet.PacketType = HEADER_HA_LOGON_REFUSED;
    packet.AID = m_dwAID;
    packet.ExitType = 4;
    CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  }

  USERINFO userInfo = {0};
  if (CUserList::m_cpSelf->Pop(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    userInfo.pProcess = NULL;
    userInfo.dwSessionID = 0;
    CUserList::m_cpSelf->Insert(m_dwAID, reinterpret_cast<SUSER_DATA&>(userInfo));
  }

  m_CS.Enter();
  m_bAuthed = false;
  m_bCharSelected = false;
  m_dwAID = 0;
  m_CharInfoList.clear();
  m_CS.Leave();
  if (m_pSession != NULL) {
    m_pSession->unknown_0034 = 0;
  }
}

// OFFSET: 0x00414CBB
// FUNCTION: fn_00663
bool CUserProcess::OnConnect() {
  m_CS.Enter();
  m_bAuthRequested = 0;
  m_bAuthed = false;
  m_bCharSelected = false;
  m_dwAID = 0;
  m_CharInfoList.clear();
  m_CharInfoList.reserve(1);
  m_nSelectedCharIndex = 0;
  unknown_0068 = false;
  m_CS.Leave();

  if (!g_bAccountConnected) {
    return false;
  }
  if (g_bCheckPermissionIP) {
    char szIP[256];
    WORD wLow = LOWORD(m_dwIP);
    WORD wHigh = HIWORD(m_dwIP);
    sprintf(szIP, "%d.%d.%d.%d", LOBYTE(wLow), HIBYTE(wLow), LOBYTE(wHigh), HIBYTE(wHigh));
    if (g_PermissionIPList.GetInfo(szIP) == NULL) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x130, "insied IP %s  ", szIP);
      PACKET_NOTIFY_BAN packet;
      packet.PacketType = HEADER_SC_NOTIFY_BAN;
      packet.ErrorCode = 7;
      Send(reinterpret_cast<char*>(&m_dwAID), sizeof(m_dwAID), m_dwSessionID, false);
      Send(reinterpret_cast<char*>(&packet), sizeof(packet), m_dwSessionID, false);
      CloseOuter(m_dwSessionID, 0);
    }
  }
  m_SendChar.Reset();
  if (m_pSession != NULL) {
    m_pSession->unknown_0034 = 0;
  }
  return true;
}

// OFFSET: 0x00415A02
// FUNCTION: fn_00670
bool CUserProcess::ProcessPacket_CH_Available_Second_Passwd(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_AVAILABLE_SECOND_PASSWD* p = reinterpret_cast<const PACKET_CH_AVAILABLE_SECOND_PASSWD*>(in_pPacket);

  USERINFO userInfo;
  memset(&userInfo, 0, sizeof(userInfo));
  if (!CUserList::m_cpSelf->Get(p->AID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    SendRefuseEnterAndClose(this, in_dwSessionID);
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x192B, "%s - Not Exists User. AID(%d)", __FUNCTION__, p->AID);
    return true;
  }

  if (!CSecondPasswdMgr::m_cpSelf->AvailSecondPW(p->AID).first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("UserProcess.cpp", 0x1932, "%s - Delete SecondPWD DB FAILED, AID[%d]", __FUNCTION__, p->AID);
    PACKET_HC_AVAILABLE_SECOND_PASSWD packet = {HEADER_HC_AVAILABLE_SECOND_PASSWD};
    packet.Result = 1;
    Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
    return true;
  }

  userInfo.bAuthSecondPW = true;
  userInfo.bNotAvailSecondPW = false;
  CUserList::m_cpSelf->Insert(p->AID, reinterpret_cast<SUSER_DATA&>(userInfo));
  PACKET_HC_AVAILABLE_SECOND_PASSWD packet = {HEADER_HC_AVAILABLE_SECOND_PASSWD};
  packet.Result = 0;
  Send(reinterpret_cast<char*>(&packet), sizeof(packet), in_dwSessionID, false);
  return true;
}

// OFFSET: 0x0041806E
// FUNCTION: fn_00683
bool CUserProcess::ProcessPacket_CH_PING(DWORD in_dwSessionID, char* in_pPacket) {
  const PACKET_CH_PING* p = reinterpret_cast<const PACKET_CH_PING*>(in_pPacket);

  Send(in_pPacket, sizeof(PACKET_CH_PING), in_dwSessionID, false);
  std::pair<bool, unsigned long> result = CUserVerify::m_cpSelf->GetLastUpdateTime(p->AID);
  if (result.first == true && g_dwUserVerifyInterval <= timeGetTime() - result.second) {
    CUserVerify::m_cpSelf->UpdateUserVerify(p->AID, 1500000);
    PACKET_HA_PING_LIVE packet;
    packet.PacketType = HEADER_HA_PING_LIVE;
    packet.AID = p->AID;
    CAccountClient::m_cpSelf->AsyncSend(reinterpret_cast<char*>(&packet), sizeof(packet));
  }
  return true;
}

// OFFSET: 0x00418BE8
// FUNCTION: fn_00687
bool CUserProcess::SendCharInfoPerPage() {
  int nMaxPage = (g_ServerConfig.MaxUserSlot + 2) / 3;
  if (m_SendChar.m_SendCount >= nMaxPage) {
    CloseOuter(m_dwSessionID, 0);
    return false;
  }
  ++m_SendChar.m_SendCount;
  if (m_SendChar.m_bComplete) {
    return true;
  }

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }

  PACKET_HC_ACK_CHARINFO_PER_PAGE* pPacket =
    static_cast<PACKET_HC_ACK_CHARINFO_PER_PAGE*>(_malloca(sizeof(PACKET_HC_ACK_CHARINFO_PER_PAGE) + sizeof(CHARACTER_INFO) * 3));
  if (pPacket != NULL) {
    pPacket->PacketType = HEADER_HC_ACK_CHARINFO_PER_PAGE;
    CHARACTER_INFO* pCharacterInfo = reinterpret_cast<CHARACTER_INFO*>(pPacket + 1);
    int nCount = 0;
    int nIndex = m_SendChar.m_Index;
    for (CCharInfoList::iterator it = m_CharInfoList.begin() + nIndex; it != m_CharInfoList.end(); ++it, ++pCharacterInfo) {
      if (nIndex >= g_ServerConfig.MaxUserSlot || it->GID == 0) {
        break;
      }
      CHARINFO charInfo = *it;
      MakeCharacterInfo(GetIPAddr(), &charInfo, pCharacterInfo);
      ++nIndex;
      m_SendChar.m_Index = nIndex;
      if (++nCount >= 3) {
        break;
      }
    }
    pPacket->PacketLength = static_cast<short>(sizeof(PACKET_HC_ACK_CHARINFO_PER_PAGE) + sizeof(CHARACTER_INFO) * nCount);
    Send(reinterpret_cast<char*>(pPacket), pPacket->PacketLength, m_dwSessionID, false);

    if (static_cast<size_t>(m_SendChar.m_Index) >= m_CharInfoList.size()) {
      m_SendChar.m_bComplete = true;
      if (nCount >= 3) {
        PACKET_HC_ACK_CHARINFO_PER_PAGE packet = {0};
        packet.PacketType = HEADER_HC_ACK_CHARINFO_PER_PAGE;
        packet.PacketLength = sizeof(packet);
        Send(reinterpret_cast<char*>(&packet), packet.PacketLength, m_dwSessionID, false);
      }
    }
    _freea(pPacket);
  }
  if (m_SendChar.m_bComplete) {
    SendSecondPasswdLogin(m_dwAID, m_dwSessionID, userInfo.bAuthSecondPW, userInfo.bSkipSecondPW);
  }
  return true;
}

// OFFSET: 0x004187BC
// FUNCTION: fn_00685
bool CUserProcess::ProcessPacket_CH_SELECT_ACCESSIBLE_MAPNAME(DWORD in_dwSessionID, char* in_pPacket) {
  // GLOBAL: gl_00238
  static CCharacterDB* pAccessibleCharDB = CCharacterDB::m_cpSelf;
  // GLOBAL: gl_00239
  static CMapInfoList* pAccessibleMapList = CMapInfoList::m_cpSelf;
  // GLOBAL: gl_00240
  static CZoneServerInfoList* pAccessibleZoneList = CZoneServerInfoList::m_cpSelf;

  USERINFO userInfo = {0};
  if (!CUserList::m_cpSelf->Get(m_dwAID, reinterpret_cast<SUSER_DATA*>(&userInfo))) {
    return false;
  }

  PACKET_CH_SELECT_ACCESSIBLE_MAPNAME packet = *reinterpret_cast<const PACKET_CH_SELECT_ACCESSIBLE_MAPNAME*>(in_pPacket);
  int nCharIndex = -1;
  int nIndex = 0;
  for (CCharInfoList::iterator it = m_CharInfoList.begin(); it != m_CharInfoList.end() && nIndex < g_ServerConfig.MaxUserSlot; ++it, ++nIndex) {
    if (it->GID != 0 && it->CharNum == packet.CharNum) {
      nCharIndex = nIndex;
      break;
    }
  }
  if (nCharIndex == -1) {
    return false;
  }

  int nMapIndex = packet.MapIndex;
  bool bAccessible = CAccessibleMapInfoList::m_cpSelf->IsAccessible(nMapIndex);
  if (m_nAccessibleMapGID == 0 || static_cast<int>(m_CharInfoList[nCharIndex].GID) != m_nAccessibleMapGID) {
    std::string ip = CNetwork::m_cpSelf->GetTextIP(m_dwIP);
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "UserProcess.cpp",
      0x12C7,
      "Unexpected PACKET_CH_SELECT_ACCESSIBLE_MAPNAME %s[%d] by Client[AID:%d IP:%s]\n",
      bAccessible ? "Y" : "N",
      nMapIndex,
      m_dwAID,
      ip.c_str());
    return false;
  }

  if (!bAccessible) {
    CAccessibleMapInfoList::m_cpSelf->UpdateStatus();
    PACKET_HC_NOTIFY_ACCESSIBLE_MAPNAME mapPacket;
    mapPacket.PacketType = HEADER_HC_NOTIFY_ACCESSIBLE_MAPNAME;
    std::vector<SACCESSIBLEMAPINFO> mapList = CAccessibleMapInfoList::m_cpSelf->GetAccessibleMapList();
    int nMapListSize = mapList.size() * sizeof(SACCESSIBLEMAPINFO);
    mapPacket.PacketLength = static_cast<short>(sizeof(mapPacket) + nMapListSize);
    Send(reinterpret_cast<char*>(&mapPacket), sizeof(mapPacket), in_dwSessionID, false);
    Send(reinterpret_cast<char*>(mapList.data()), nMapListSize, in_dwSessionID, false);
    return true;
  }

  if (nCharIndex >= g_ServerConfig.MaxUserSlot) {
    return false;
  }
  std::pair<bool, SESCAPEINFO> escapeInfo = CAccessibleMapInfoList::m_cpSelf->GetEscapeInfo(nMapIndex);
  if (!escapeInfo.first) {
    return false;
  }
  if (!pAccessibleCharDB->UpdateAccessibleMapInfo(
        m_CharInfoList[nCharIndex].GID, escapeInfo.second.MapName.c_str(), escapeInfo.second.X, escapeInfo.second.Y)) {
    return false;
  }
  strncpy_s(m_CharInfoList[nCharIndex].mapname, sizeof(m_CharInfoList[nCharIndex].mapname), escapeInfo.second.MapName.c_str(), _TRUNCATE);

  int nServerID = escapeInfo.second.ZSID;
  if (nServerID == -1) {
    return false;
  }
  SZONESERVERINFO zoneServerInfo;
  SecureZeroMemory(&zoneServerInfo, sizeof(zoneServerInfo));
  if (!pAccessibleZoneList->GetZoneServerInfo(nServerID, &zoneServerInfo)) {
    return false;
  }

  const CHARINFO& charInfo = m_CharInfoList[nCharIndex];
  userInfo.GID = charInfo.GID;
  userInfo.CharNum = charInfo.CharNum;
  SetUserInfoServerID(&userInfo, nServerID);
  userInfo.IP = m_dwIP;
  CUserList::m_cpSelf->Insert(m_dwAID, reinterpret_cast<SUSER_DATA&>(userInfo));

  PACKET_HC_NOTIFY_ZONESVR zonePacket = {0};
  zonePacket.PacketType = HEADER_HC_NOTIFY_ZONESVR;
  zonePacket.GID = charInfo.GID;
  zonePacket.IP = zoneServerInfo.IP;
  zonePacket.Port = zoneServerInfo.Port;
  memcpy(zonePacket.MapName, charInfo.mapname, sizeof(zonePacket.MapName));
  Send(reinterpret_cast<char*>(&zonePacket), sizeof(zonePacket), in_dwSessionID, false);
  return true;
}
