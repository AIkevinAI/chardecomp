#define _USE_32BIT_TIME_T
#include "Character.h"

#include "CharInfo.h"
#include "CharacterConfig.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/ServerIdentity.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <string>
#include <time.h>

extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();

// GLOBAL: gl_00103
const char* g_szIPInfoDBName = "ipinfo";

// GLOBAL: gl_00104
const char* g_szCharacterLogDBName = "characterlog";

// GLOBAL: gl_00105
const char* g_szCharacterDBName = "character";

// GLOBAL: gl_00059
char szTitle[] = "CHARACTER SERVER - (Feb  5 202008:55:01)";

// GLOBAL: gl_00060
char szWindowClass[] = "CHARACTER SERVER";

// GLOBAL: gl_00061
HWND g_hWnd = NULL;

// GLOBAL: gl_00062
HINSTANCE g_hInst = NULL;

// GLOBAL: gl_00063
std::map<int, std::map<int, int> > g_CharPasswdMap;

// GLOBAL: gl_00094
bool g_bMakeCharacter = false;

// GLOBAL: gl_00095
int g_nServerType;

// GLOBAL: gl_00096
int g_nMaxUserSlot;

// GLOBAL: gl_00097
int g_nNormalUserSlot;

// GLOBAL: gl_00098
int g_nPremiumUserSlot;

// GLOBAL: gl_00099
int g_nBillUserSlot;

// GLOBAL: gl_00100
int g_nDefaultProducibleSlot;

struct INFO_TEXT {
  /* 0000 */ char text[100];
  /* 0064 */ COLORREF color;
};

class CInfoTextList {
public:
  /* 0000 */ INFO_TEXT m_List[100];
  /* 28A0 */ int m_nCount;

  void AddFmt(COLORREF in_Color, const char* in_pFmt, ...);
};

C_ASSERT(sizeof(CInfoTextList) == 0x28A4);

// OFFSET: 0x004048D0
// FUNCTION: fn_00186
void CInfoTextList::AddFmt(COLORREF in_Color, const char* in_pFmt, ...) {
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, va);
  va_end(va);

  if (strlen(buffer) < sizeof(m_List[0].text)) {
    strncpy(m_List[m_nCount].text, buffer, strlen(buffer));
    m_List[m_nCount].color = in_Color;
    ++m_nCount;
  }
}

// OFFSET: 0x0040496C
// FUNCTION: fn_00187
void WriteServerIdentityLog() {
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 470, "start---------- server identity -----------------------------\n");
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 471, "BULID DATE [%s %s] \n", "Feb  5 2020", "08:55:01");
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 477, "[SOURCE_CODE_VER][MAJOR_VER] %d.%d\n", 14, 2);
  OutputServerIdentity(OutputServerIdentityLog);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 504, "end----------------------------------------------------------\n");
}

// OFFSET: 0x004049EC
// FUNCTION: fn_00188
void ClearCharPasswdMap(int in_AID) {
  g_CharPasswdMap[in_AID].clear();
}

// OFFSET: 0x00404C64
// FUNCTION: fn_00190
std::string CCharacterConfig::GetCharacterDBPW() {
  return m_CharacterDBPW;
}

// OFFSET: 0x00404C99
// FUNCTION: fn_00191
std::string CCharacterConfig::GetCharacterLogDBPW() {
  return m_CharacterLogDBPW;
}

// OFFSET: 0x00404CCE
// FUNCTION: fn_00192
std::string CCharacterConfig::GetGlobalDBPW() {
  return m_GlobalDBPW;
}

// OFFSET: 0x00404D03
// FUNCTION: fn_00193
std::string CCharacterConfig::GetIPInfoDBPW() {
  return m_IPInfoDBPW;
}

// OFFSET: 0x00404D38
// FUNCTION: fn_00194
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow) {
  HWND hWnd;

  g_hInst = hInstance;
  hWnd = CreateWindowA(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 700, 450, NULL, NULL, hInstance, NULL);
  if (!hWnd) {
    return FALSE;
  }

  g_hWnd = hWnd;
  ShowWindow(hWnd, nCmdShow);
  UpdateWindow(hWnd);
  return TRUE;
}

// OFFSET: 0x00404D94
// FUNCTION: fn_00195
int CRestrictedMapNameList::Load(const char* in_pFileName, int in_Unused) {
  FILE* fp = fopen(in_pFileName, "rt");
  if (fp == NULL) {
    return -1;
  }

  char szLine[129];
  SMapName mapName;
  memset(szLine, 0, sizeof(szLine));
  memset(&mapName, 0, sizeof(mapName));

  while (fgets(szLine, 128, fp) != NULL) {
    char* pComment = strstr(szLine, "//");
    if (pComment != NULL) {
      if (pComment == szLine) {
        memset(szLine, 0, sizeof(szLine));
        continue;
      }
      *pComment = '\0';
    }

    int ret = sscanf(szLine, "%s", mapName.name);
    mapName.name[24] = '\0';
    if (ret != -1) {
      m_List.push_back(mapName);
    }

    memset(szLine, 0, sizeof(szLine));
    memset(&mapName, 0, sizeof(mapName));
  }

  fclose(fp);
  return m_List.size();
}

// OFFSET: 0x00404F2C
// FUNCTION: fn_00197
void MakeCharacterInfo(const NIPAddr in_IPAddr, const CHARINFO* in_pCharInfo, CHARACTER_INFO* out_pCharacterInfo) {
  memset(out_pCharacterInfo, 0, sizeof(CHARACTER_INFO));
  memcpy(out_pCharacterInfo->charname, in_pCharInfo->charname, sizeof(out_pCharacterInfo->charname));
  out_pCharacterInfo->exp = in_pCharInfo->exp;
  out_pCharacterInfo->jobexp = in_pCharInfo->jobexp;
  out_pCharacterInfo->money = in_pCharInfo->money;
  out_pCharacterInfo->Str = in_pCharInfo->Str;
  out_pCharacterInfo->Agi = in_pCharInfo->Agi;
  out_pCharacterInfo->Vit = in_pCharInfo->Vit;
  out_pCharacterInfo->Int = in_pCharInfo->Int;
  out_pCharacterInfo->Dex = in_pCharInfo->Dex;
  out_pCharacterInfo->Luk = in_pCharInfo->Luk;
  out_pCharacterInfo->job = in_pCharInfo->job;
  out_pCharacterInfo->sppoint = in_pCharInfo->sppoint;
  out_pCharacterInfo->jobpoint = in_pCharInfo->jobpoint;
  out_pCharacterInfo->clevel = in_pCharInfo->clevel;
  out_pCharacterInfo->joblevel = in_pCharInfo->joblevel;
  out_pCharacterInfo->CharNum = in_pCharInfo->CharNum;
  out_pCharacterInfo->GID = in_pCharInfo->GID;
  out_pCharacterInfo->speed = in_pCharInfo->speed;
  out_pCharacterInfo->head = in_pCharInfo->head;
  out_pCharacterInfo->body = in_pCharInfo->body;
  out_pCharacterInfo->weapon = in_pCharInfo->weapon;
  out_pCharacterInfo->accessory = in_pCharInfo->accessory;
  out_pCharacterInfo->bodystate = in_pCharInfo->bodystate;
  out_pCharacterInfo->healthstate = in_pCharInfo->healthstate;
  out_pCharacterInfo->effectstate = in_pCharInfo->effectstate;
  out_pCharacterInfo->accessory2 = in_pCharInfo->accessory2;
  out_pCharacterInfo->accessory3 = in_pCharInfo->accessory3;
  out_pCharacterInfo->headpalette = in_pCharInfo->headpalette;
  out_pCharacterInfo->bodypalette = in_pCharInfo->bodypalette;
  out_pCharacterInfo->shield = in_pCharInfo->shield;
  out_pCharacterInfo->sp = in_pCharInfo->sp;
  out_pCharacterInfo->hp = in_pCharInfo->hp;
  out_pCharacterInfo->maxhp = in_pCharInfo->maxhp + out_pCharacterInfo->Vit * in_pCharInfo->maxhp / 100;
  out_pCharacterInfo->maxsp = in_pCharInfo->maxsp + out_pCharacterInfo->Int * in_pCharInfo->maxsp / 100;

  if (out_pCharacterInfo->sp > out_pCharacterInfo->maxsp) {
    out_pCharacterInfo->sp = out_pCharacterInfo->maxsp;
  }
  if (out_pCharacterInfo->hp > out_pCharacterInfo->maxhp) {
    out_pCharacterInfo->hp = out_pCharacterInfo->maxhp;
  }

  memcpy(out_pCharacterInfo->mapname, in_pCharInfo->mapname, sizeof(out_pCharacterInfo->mapname));

  out_pCharacterInfo->DeleteReservedDate = in_pCharInfo->DeleteReservedDate;
  if (out_pCharacterInfo->DeleteReservedDate != 0) {
    out_pCharacterInfo->DeleteReservedDate =
      max(1, InstanceCCharacterConfig()->GetCharacterDeleteDelaySecond(in_IPAddr) - time(NULL) + in_pCharInfo->DeleteReservedDate);
  }

  out_pCharacterInfo->unknown_008E = in_pCharInfo->unknown_0100;
  out_pCharacterInfo->unknown_0092 = in_pCharInfo->unknown_0104;
  out_pCharacterInfo->unknown_0096 = in_pCharInfo->unknown_0108;
  out_pCharacterInfo->sex = in_pCharInfo->sex;
}

// OFFSET: 0x00405625
// FUNCTION: fn_00200
void OutputODBCLog(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pFmt, ...) {
  char buffer[2048] = {0};
  va_list va;
  va_start(va, in_pFmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, in_pFmt, va);
  va_end(va);
  CCriticalErrorLog::m_cpSelf->WriteFmt(in_pSourceFileName, in_SourceLineNum, "%s", buffer);
}

// OFFSET: 0x0040569B
// FUNCTION: fn_00201
void OutputServerIdentityLog(const char* in_pText) {
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 465, in_pText);
}

// OFFSET: 0x004056BB
// FUNCTION: fn_00202
void SetCharPasswdAuthed(int in_AID, int in_GID) {
  g_CharPasswdMap[in_AID][in_GID] = 1;
}

// OFFSET: 0x004056DF
// FUNCTION: fn_00203
void TextOutFmt(HDC hdc, int x, int y, const char* fmt, ...) {
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  va_list va;
  va_start(va, fmt);
  _vsnprintf_s(buffer, sizeof(buffer), _TRUNCATE, fmt, va);
  va_end(va);
  TextOutA(hdc, x, y, buffer, strlen(buffer));
}

// GLOBAL: gl_00075
bool g_bTimeThreadRun;

// GLOBAL: gl_00076
char g_szCurrentTime[1024];

// OFFSET: 0x00406E6A
// FUNCTION: fn_00206
void TimeThread() {
  timeGetTime();
  timeGetTime();
  while (g_bTimeThreadRun) {
    DWORD dwStart = timeGetTime();
    __time32_t t;
    _time32(&t);
    strftime(g_szCurrentTime, sizeof(g_szCurrentTime), "%Y-%m-%d %H:%M:%S", _localtime32(&t));
    timeGetTime();
    timeGetTime();
    DWORD dwElapsed = dwStart - timeGetTime();
    if (dwElapsed < 10) {
      Sleep(10 - dwElapsed);
    }
  }
}
