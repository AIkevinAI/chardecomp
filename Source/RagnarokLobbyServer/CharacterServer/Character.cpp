#define _USE_32BIT_TIME_T
#include "Character.h"

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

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

class CCharacterConfig {
public:
  /* 0000 */ char unknown_0000[0x138];
  /* 0138 */ std::string m_CharacterDBPW;
  /* 0150 */ std::string m_CharacterLogDBPW;
  /* 0168 */ std::string m_UserDBPW;
  /* 0180 */ std::string m_IPInfoDBPW;
  /* 0198 */ std::string m_GlobalDBPW;

  std::string GetCharacterDBPW();
  std::string GetCharacterLogDBPW();
  std::string GetGlobalDBPW();
  std::string GetIPInfoDBPW();
};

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
