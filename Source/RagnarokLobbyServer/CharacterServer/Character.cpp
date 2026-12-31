#define _USE_32BIT_TIME_T
#include <winsock2.h>

#include "Character.h"

#include "AsyncWork/CAsyncWorkMgr.h"
#include "CAccessibleMapInfoList.h"
#include "CEnterTraceLog.h"
#include "CForbiddenWord.h"
#include "CHsvrSchedulerIdentity.h"
#include "CLoginRequestMgr.h"
#include "CProcessMgr.h"
#include "CStartMapMgr.h"
#include "CUserVerify.h"
#include "CZoneServerInfoList.h"
#include "CharInfo.h"
#include "CharSlotChange.h"
#include "CharacterConfig.h"
#include "CharacterDB.h"
#include "CharacterLogDB.h"
#include "CIdentifyEnterTraceLog.h"
#include "Client/Account/CAccountClient.h"
#include "Client/CClientMgr.h"
#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/InfoScript.h"
#include "RagnarokLobbyServer/common/CGlobalInfoDB.h"
#include "RagnarokLobbyServer/common/CMyMiniDumpUnhandledExceptionHandler.h"
#include "RagnarokLobbyServer/common/CServerInfoList.h"
#include "RagnarokLobbyServer/common/IPInfoDB.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NDataTransferMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionMgr.h"
#include "RagnarokLobbyServer/common/NToggleButton.h"
#include "RagnarokLobbyServer/common/Network.h"
#include "RagnarokLobbyServer/common/ServerIdentity.h"
#include "RagnarokLobbyServer/common/ThreadSafeBuffer.h"
#include "SecondPasswdMgr.h"
#include "Server/CServerMgr.h"
#include "Server/UserServer/CUserServer.h"
#include "Server/ZoneServer/CZoneServer.h"
#include "UserList.h"

#include <process.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <fstream>
#include <locale>
#include <new>
#include <stdexcept>
#include <string>
#include <time.h>
#include <tuple>
#include <utility>
#include <vector>
#include <utility>

typedef UINT MMRESULT;
extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();
extern "C" __declspec(dllimport) MMRESULT WINAPI timeBeginPeriod(UINT uPeriod);
extern "C" __declspec(dllimport) MMRESULT WINAPI timeEndPeriod(UINT uPeriod);

enum {
  IDC_CRITICAL_ERROR_LOG = 20,
  IDC_ENTER_TRACE_LOG = 21,
  IDC_PERMISSION_IP = 22,
  IDC_IDENTIFY_ENTER_TRACE_LOG = 24,
};

// GLOBAL: gl_00199
const char* g_szGlobalDBName = "global";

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

// GLOBAL: gl_00152
SSERVERINFO g_ServerInfo;

// GLOBAL: gl_00174
int g_nServerSID;

// GLOBAL: gl_00177
int g_nMaxLineCnt = -1;

// GLOBAL: gl_00175
bool g_bShowPermissionIP = false;

// GLOBAL: gl_00211
CInfoScript g_PermissionIPList;

// GLOBAL: gl_00176
bool g_bCheckPermissionIP;

// GLOBAL: gl_00169
NToggleButton g_CriticalErrorLogButton(IDC_CRITICAL_ERROR_LOG);

// GLOBAL: gl_00170
NToggleButton g_EnterTraceLogButton(IDC_ENTER_TRACE_LOG);

// GLOBAL: gl_00171
NToggleButton g_IdentifyEnterTraceLogButton(IDC_IDENTIFY_ENTER_TRACE_LOG);

// GLOBAL: gl_00172
NToggleButton g_PermissionIPButton(IDC_PERMISSION_IP);

// GLOBAL: gl_00173
DWORD g_dwStartTime = timeGetTime();

// GLOBAL: gl_00197
CAsyncProcessMgr g_AsyncProcessMgr;

class CSingleInstance {
public:
  /* 0000 */ HANDLE m_hMutex;

  CSingleInstance();

  // INLINED
  ~CSingleInstance() {
    if (m_hMutex != NULL) {
      CloseHandle(m_hMutex);
    }
    m_hMutex = NULL;
  }
};

// GLOBAL: gl_00196
CSingleInstance g_SingleInstance;

// GLOBAL: gl_00198
MMRESULT g_uTimePeriodResult;

// GLOBAL: gl_00063
std::map<int, std::map<int, int> > g_CharPasswdMap;

// GLOBAL: gl_00210
bool g_bDeleteCharacter;

// GLOBAL: gl_00206
CRestrictedMapNameList g_RestrictedMapNameList;

// GLOBAL: gl_00094
bool g_bMakeCharacter = false;

// GLOBAL: gl_00147
unsigned int g_nLimitLevel;

// GLOBAL: gl_00179
bool g_bUseCharacterPassword;

// GLOBAL: gl_00180
int g_nAdultCheck;

// GLOBAL: gl_00178
DWORD g_dwServerIP;

// GLOBAL: gl_00140
DWORD g_dwUserVerifyInterval;

// GLOBAL: gl_00203
int g_nMaxConnectWorldUser;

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

// GLOBAL: gl_00200
CInfoTextList g_InfoTextList;

// GLOBAL: gl_00201
HANDLE g_hStopEvent = INVALID_HANDLE_VALUE;

// GLOBAL: gl_00202
int g_nLogAID;

// GLOBAL: gl_00204
bool g_b3thJob;

// GLOBAL: gl_00205
int g_nPremiumServiceType;

// GLOBAL: gl_00207
DWORD g_dwPublicIP;

// GLOBAL: gl_00208
DWORD g_dwPrivateIP;

// GLOBAL: gl_00209
DWORD g_dwGravityPublicIP = 0xCB92C077;

// INLINED
inline bool IsOutput(const NFileLog* in_pLog) {
  return in_pLog != NULL ? in_pLog->m_bOutput : false;
}

// OFFSET: 0x00403C61
// FUNCTION: fn_00126
CSingleInstance::CSingleInstance() : m_hMutex(NULL) {
  m_hMutex = CreateMutexA(NULL, TRUE, "CharacterServerMutexOnlyOne");
  if (GetLastError() == ERROR_ALREADY_EXISTS) {
    MessageBoxA(NULL, " CharacterServer already running!!", "CharacterServer", MB_OK);
    exit(1);
  }
}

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

// OFFSET: 0x00404A05
// FUNCTION: fn_00189
void CleanUp() {
  HDC hdc;

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed...UserStreamMgr.Destory()");
  ReleaseDC(g_hWnd, hdc);
  g_bTimeThreadRun = false;

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed......");
  ReleaseDC(g_hWnd, hdc);
  Sleep(10);

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed.........AccountStreamMgr.Destroy()");
  ReleaseDC(g_hWnd, hdc);

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed............");
  Sleep(10);

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed..............ZoneSvrStreamMgr.Destroy()");
  ReleaseDC(g_hWnd, hdc);

  hdc = GetDC(g_hWnd);
  SetTextColor(hdc, RGB(255, 0, 0));
  TextOutFmt(hdc, 10, 480, "Waiting for all objects to be destroyed..........................................");
  ReleaseDC(g_hWnd, hdc);
  Sleep(10);

  g_AsyncProcessMgr.Destroy();
  CNetwork::m_cpSelf->CleanupNetwork();

  g_uTimePeriodResult = timeEndPeriod(1);
  if (g_uTimePeriodResult != 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2723, "timeEndPeriod failed, ret %u\n", g_uTimePeriodResult);
  }
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2725, "server terminated -------------------");

  CAccessibleMapInfoList::DestroyInstance();
  CCharSlotChange::DestroyInstance();
  CCharacterDB::DestroyInstance();
  CCharacterLogDB::DestroyInstance();
  CIPInfoDB::DestroyInstance();
  CGlobalInfoDB::DestroyInstance();
  InstanceNODBCSessionMgr()->Stop();
  NODBCSessionMgr::DestroyInstance();
  CUserVerify::DestroyInstance();
  CUserList::DestroyInstance();
  CLoginRequestMgr::DestroyInstance();
  CNetwork::DestroyInstance();
  CAsyncWorkMgr::DestroyInstance();
  CProcessMgr::DestroyInstance();
  CClientMgr::DestroyInstance();
  CServerMgr::DestroyInstance();
  NNetworkMgr::DestroyInstance();
  CStartMapMgr::DestroyInstance();
  CServerInfoList::DestroyInstance();
  CIdentifyEnterTraceLog::DestroyInstance();
  CEnterTraceLog::DestroyInstance();
  CCriticalErrorLog::DestroyInstance();
  CHsvrSchedulerIdentity::DestroyInstance();
  NOutputTextMgr::DestroyInstance();
  CMyMiniDumpUnhandledExceptionHandler::DestroyInstance();
  CSecondPasswdMgr::DestroyInstance();
  CCharacterConfig::DestroyInstance();
  NMessageMgr::DestroyInstance();
  NDataTransferMgr::DestroyInstance();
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

// OFFSET: 0x00405191
// FUNCTION: fn_00198
ATOM MyRegisterClass(HINSTANCE hInstance) {
  WNDCLASSEXA wcex;
  wcex.cbSize = sizeof(WNDCLASSEXA);
  wcex.style = CS_HREDRAW | CS_VREDRAW;
  wcex.lpfnWndProc = WndProc;
  wcex.cbClsExtra = 0;
  wcex.cbWndExtra = 0;
  wcex.hInstance = hInstance;
  wcex.hIcon = LoadIconA(hInstance, NULL);
  wcex.hCursor = LoadCursorA(NULL, IDC_ARROW);
  wcex.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
  wcex.lpszMenuName = NULL;
  wcex.lpszClassName = szWindowClass;
  wcex.hIconSm = LoadIconA(wcex.hInstance, NULL);
  return RegisterClassExA(&wcex);
}

// OFFSET: 0x00405200
// FUNCTION: fn_00199
void OnPaint(HWND hWnd) {
  PAINTSTRUCT ps;
  RECT rect;
  BeginPaint(hWnd, &ps);
  GetClientRect(hWnd, &rect);
  FillRect(ps.hdc, &rect, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));

  char buffer[1024] = {0};
  if (InstanceCCharacterConfig() != NULL) {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "%s HSVR(%d)", InstanceCCharacterConfig()->m_szFolderName, g_nServerSID);
    TextOutA(ps.hdc, 5, 5, buffer, strlen(buffer));
  }

  _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "no");
  if (g_bShowPermissionIP) {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "yes");
  }
  TextOutA(ps.hdc, g_PermissionIPButton.m_nX + g_PermissionIPButton.m_nWidth + 5, g_PermissionIPButton.m_nY, buffer, strlen(buffer));

  _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "no");
  if (IsOutput(CCriticalErrorLog::m_cpSelf)) {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "yes");
  }
  TextOutA(ps.hdc, g_CriticalErrorLogButton.m_nX + g_CriticalErrorLogButton.m_nWidth + 5, g_CriticalErrorLogButton.m_nY, buffer, strlen(buffer));

  _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "no");
  if (IsOutput(CEnterTraceLog::m_cpSelf)) {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "yes");
  }
  TextOutA(ps.hdc, g_EnterTraceLogButton.m_nX + g_EnterTraceLogButton.m_nWidth + 5, g_EnterTraceLogButton.m_nY, buffer, strlen(buffer));

  _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "no");
  if (IsOutput(CIdentifyEnterTraceLog::m_cpSelf)) {
    _snprintf_s(buffer, sizeof(buffer), _TRUNCATE, "yes");
  }
  TextOutA(
    ps.hdc, g_IdentifyEnterTraceLogButton.m_nX + g_IdentifyEnterTraceLogButton.m_nWidth + 5, g_IdentifyEnterTraceLogButton.m_nY, buffer, strlen(buffer));

  if (NOutputTextMgr::m_cpSelf != NULL) {
    g_nMaxLineCnt = NOutputTextMgr::m_cpSelf->GetMaxLineCnt();
    int nLine = 0;
    for (int y = 300; y > 60; y -= 16, ++nLine) {
      std::string text = NOutputTextMgr::m_cpSelf->GetText(g_nMaxLineCnt - nLine);
      if (text.empty()) {
        break;
      }
      TextOutA(ps.hdc, 10, y, text.c_str(), text.length());
    }
  }

  DWORD dwHour = 0;
  DWORD dwMinute = 0;
  DWORD dwElapsed = timeGetTime() - g_dwStartTime;
  if (dwElapsed > 60 * 60 * 1000) {
    dwHour = dwElapsed / (60 * 60 * 1000);
  }
  dwElapsed -= dwHour * (60 * 60 * 1000);
  if (dwElapsed > 60 * 1000) {
    dwMinute = dwElapsed / (60 * 1000);
  }
  dwElapsed -= dwMinute * (60 * 1000);
  DWORD dwSecond = dwElapsed / 1000;

  char szStatus[256];
  sprintf(
    szStatus,
    "%04d:%02d:%02d [User Count: %d ][ User Connected: %d / %d ]  [ Acc Connected: %d ]  [ Zone Connected: %d ]",
    dwHour,
    dwMinute,
    dwSecond,
    CUserList::m_cpSelf->m_UserMap.size(),
    CUserServer::m_cpSelf != NULL ? CUserServer::m_cpSelf->m_UserCount : 0,
    0,
    CAccountClient::m_cpSelf != NULL ? CAccountClient::m_cpSelf->m_bConnected : 0,
    CZoneServer::m_cpSelf != NULL ? CZoneServer::m_cpSelf->m_SessionCount : 0
  );
  TextOutA(ps.hdc, 10, 356, szStatus, strlen(szStatus));
  EndPaint(hWnd, &ps);
}
// OFFSET: 0x00404ED0
// FUNCTION: fn_00196
BOOL IsCharPasswdAuthed(int in_AID, int in_GID) {
  if (g_CharPasswdMap.find(in_AID) == g_CharPasswdMap.end()) {
    return FALSE;
  }
  std::map<int, int>::const_iterator iter = g_CharPasswdMap[in_AID].find(in_GID);
  if (iter == g_CharPasswdMap[in_AID].end()) {
    return FALSE;
  }
  return TRUE;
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

// OFFSET: 0x00405759
// FUNCTION: fn_00204
std::pair<bool, std::string> StartUp1() {
  if (!CMyMiniDumpUnhandledExceptionHandler::CreateInstance(NULL)) {
    return std::make_pair(false, "CMyMiniDumpUnhandledExceptionHandler::CreateInstance()");
  }
  if (!CCriticalErrorLog::CreateInstance()) {
    return std::make_pair(false, "CCriticalErrorLog::CreateInstance()");
  }
  if (!CEnterTraceLog::CreateInstance()) {
    return std::make_pair(false, "CEnterTraceLog::CreateInstance()");
  }
  if (!CIdentifyEnterTraceLog::CreateInstance()) {
    return std::make_pair(false, "CIdentifyEnterTraceLog::CreateInstance()");
  }
  if (!NOutputTextMgr::CreateInstance()) {
    return std::make_pair(false, "NOutputTextMgr::CreateInstnace()");
  }
  if (!NDataTransferMgr::CreateInstance()) {
    return std::make_pair(false, "NDataTransferMgr::CreateInstance()");
  }
  if (!NMessageMgr::CreateInstance()) {
    return std::make_pair(false, "NMessageMgr::CreateInstance()");
  }
  if (!CCharacterConfig::CreateInstance()) {
    return std::make_pair(false, "CCharacterConfig::CreateInstance()");
  }
  if (!NODBCSessionMgr::CreateInstance(OutputODBCLog)) {
    return std::make_pair(false, "NODBCSessionMgr::CreateInstance()");
  }
  if (!InstanceNODBCSessionMgr()->Start()) {
    return std::make_pair(false, "InstanceNODBCSessionMgr()->Start()");
  }

  const std::string globalConnectionStr = std::string("FILEDSN=.\\") + std::string("global.dsn") + std::string(";PWD=") + InstanceCCharacterConfig()->GetGlobalDBPW() + std::string(";");
  const std::tuple<bool, std::string, std::string, int> globalResult = InstanceNODBCSessionMgr()->InsertSession(g_szGlobalDBName, globalConnectionStr, 10);
  if (!std::get<0>(globalResult)) {
    return std::make_pair(false, FormatResult(globalResult));
  }

  const std::string ipInfoConnectionStr = std::string("FILEDSN=.\\") + std::string("ipinfo.dsn") + std::string(";PWD=") + InstanceCCharacterConfig()->GetIPInfoDBPW() + std::string(";");
  const std::tuple<bool, std::string, std::string, int> ipInfoResult = InstanceNODBCSessionMgr()->InsertSession(g_szIPInfoDBName, ipInfoConnectionStr, 10);
  if (!std::get<0>(ipInfoResult)) {
    return std::make_pair(false, FormatResult(ipInfoResult));
  }

  const std::string characterLogConnectionStr = std::string("FILEDSN=.\\") + std::string("characterlog.dsn") + std::string(";PWD=") + InstanceCCharacterConfig()->GetCharacterLogDBPW() + std::string(";");
  const std::tuple<bool, std::string, std::string, int> characterLogResult = InstanceNODBCSessionMgr()->InsertSession(g_szCharacterLogDBName, characterLogConnectionStr, 10);
  if (!std::get<0>(characterLogResult)) {
    return std::make_pair(false, FormatResult(characterLogResult));
  }

  const std::string characterConnectionStr = std::string("FILEDSN=.\\") + std::string("character.dsn") + std::string(";PWD=") + InstanceCCharacterConfig()->GetCharacterDBPW() + std::string(";");
  const std::tuple<bool, std::string, std::string, int> characterResult = InstanceNODBCSessionMgr()->InsertSession(g_szCharacterDBName, characterConnectionStr, 10);
  if (!std::get<0>(characterResult)) {
    return std::make_pair(false, FormatResult(characterResult));
  }

  if (!CUserList::CreateInstance()) {
    return std::make_pair(false, "CUserList::CreateInstance()");
  }
  if (!CLoginRequestMgr::CreateInstance()) {
    return std::make_pair(false, "CUserAuthenticate::CreateInstance()");
  }
  if (!CUserVerify::CreateInstance()) {
    return std::make_pair(false, "CUserVerify::CreateInstance()");
  }
  return std::make_pair(true, "good");
}

// OFFSET: 0x0040625B
// FUNCTION: fn_00205
std::pair<bool, std::string> StartUp2() {
  CCriticalErrorLog::m_cpSelf->m_bOutput = true;
  WriteServerIdentityLog();

  if (!CHsvrSchedulerIdentity::CreateInstance()) {
    return std::make_pair(false, "CHsvrSchedulerIdentity::CreateInstance()");
  }
  if (!NNetworkMgr::CreateInstance()) {
    return std::make_pair(false, "NNetworkMgr::CreateInstance()");
  }
  if (!CNetwork::CreateInstance()) {
    return std::make_pair(false, "CNetwork::CreateInstance()");
  }
  if (!CAccessibleMapInfoList::CreateInstance()) {
    return std::make_pair(false, "CAccessibleMapInfoList::CreateInstance()");
  }

  SetTimer(g_hWnd, 0, 1000, NULL);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1340, "==================================================");

  char szModuleFileName[MAX_PATH] = {0};
  SecureZeroMemory(szModuleFileName, sizeof(szModuleFileName));
  GetModuleFileNameA(NULL, szModuleFileName, sizeof(szModuleFileName) - 1);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1355, "build date(%s %s) \nModuleFileName - %s \n", "Feb  5 2020", "08:55:01", szModuleFileName);

  g_uTimePeriodResult = timeBeginPeriod(1);
  if (g_uTimePeriodResult != 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1423, "timeBeginPeriod failed, ret %u\n", g_uTimePeriodResult);
  }
  if (!CNetwork::m_cpSelf->InitializeNetwork()) {
    MessageBoxA(NULL, FormatText("%s\n gNetwork.InitializeNetwork failed", FormatFileLine("Character.cpp", 1428)), "FatalError", MB_OK);
    ExitProcess(0);
  }

  g_hStopEvent = CreateEventA(NULL, TRUE, FALSE, NULL);
  if (g_hStopEvent == NULL) {
    MessageBoxA(NULL, FormatText("%s\n Create Stop Event fail! gle - %d", FormatFileLine("Character.cpp", 1437), GetLastError()), "FatalError", MB_OK);
    ExitProcess(0);
  }

  g_InfoTextList.AddFmt(RGB(0, 0, 0), "bulid date [%s %s]  ", "Feb  5 2020", "08:55:01");
  g_InfoTextList.AddFmt(RGB(0, 0, 0), "ModuleFileName - %s", szModuleFileName);

  const char* pInfo;
  pInfo = InstanceCCharacterConfig()->GetInfo("LOGAID");
  if (pInfo != NULL) {
    g_nLogAID = atoi(pInfo);
  } else {
    g_nLogAID = 0;
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("ADULT_CHECK");
  if (pInfo != NULL) {
    g_nAdultCheck = atoi(pInfo);
  } else {
    g_nAdultCheck = 0;
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("MAX_CONNECT_WORLD_USER");
  if (pInfo != NULL) {
    g_nMaxConnectWorldUser = atoi(pInfo);
  } else {
    g_nMaxConnectWorldUser = 0;
  }
  g_InfoTextList.AddFmt(RGB(0, 0, 0), "ADULT_CHECK %s", g_nAdultCheck ? "(On)" : "(Off)");
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1499, "ADULT_CHECK %s\n", g_nAdultCheck ? "(On)" : "(Off)");

  pInfo = InstanceCCharacterConfig()->GetInfo("USERKEEP_BY_CH_PING");
  g_dwUserVerifyInterval = pInfo != NULL ? atoi(pInfo) * 60000 : 600000;
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1506, "USERKEEP_BY_CH_PING  %d min\n", g_dwUserVerifyInterval / 60000);

  g_b3thJob = false;
  g_nServerType = 0;
  g_nMaxUserSlot = 0;
  g_nNormalUserSlot = 0;
  g_nPremiumUserSlot = 0;
  g_nBillUserSlot = 0;
  g_nDefaultProducibleSlot = 0;
  g_nPremiumServiceType = 0;

  pInfo = InstanceCCharacterConfig()->GetInfo("3TH_JOB");
  g_b3thJob = pInfo != NULL ? atoi(pInfo) != 0 : false;
  g_InfoTextList.AddFmt(RGB(0, 0, 12), "3TH_JOB %s", g_b3thJob ? "(On)" : "(Off)");

  pInfo = InstanceCCharacterConfig()->GetInfo("SERVER_TYPE");
  if (pInfo != NULL) {
    g_nServerType = atoi(pInfo);
  } else {
    MessageBoxA(NULL, FormatText("%s\n failed! - Read [ SERVER_TYPE ] Field(character.config.txt)", FormatFileLine("Character.cpp", 1532)), "FatalError", MB_OK);
    ExitProcess(0);
  }

  g_nMaxUserSlot = g_nNormalUserSlot = g_nPremiumUserSlot = g_nBillUserSlot = g_nDefaultProducibleSlot = 0;
  pInfo = InstanceCCharacterConfig()->GetInfo("MAX_USER_SLOT");
  if (pInfo != NULL) {
    g_nMaxUserSlot = atoi(pInfo);
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("NORMAL_USER_SLOT");
  if (pInfo != NULL) {
    g_nNormalUserSlot = atoi(pInfo);
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("PREMIUM_USER_SLOT");
  if (pInfo != NULL) {
    g_nPremiumUserSlot = atoi(pInfo);
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("BILL_USER_SLOT");
  if (pInfo != NULL) {
    g_nBillUserSlot = atoi(pInfo);
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("DEFAULT_PRODUCIBLE_SLOT");
  if (pInfo != NULL) {
    g_nDefaultProducibleSlot = atoi(pInfo);
  }
  CCriticalErrorLog::m_cpSelf->WriteFmt(
    "Character.cpp",
    1576,
    "USER SLOT (Max: %d) (Normal: %d) (Bill: %d) (Premium: %d) (Producible: %d)",
    g_nMaxUserSlot,
    g_nNormalUserSlot,
    g_nBillUserSlot,
    g_nPremiumUserSlot,
    g_nDefaultProducibleSlot
  );

  pInfo = InstanceCCharacterConfig()->GetInfo("PREMIUM_SERVICE_TYPE");
  g_nPremiumServiceType = 0;
  if (pInfo != NULL) {
    g_nPremiumServiceType = atoi(pInfo);
  }

  if (!CStartMapMgr::CreateInstance()) {
    return std::make_pair(false, "CStartMapMgr::CreateInstance(), startmap.lua is not valid format. Please check it.");
  }

  if (g_RestrictedMapNameList.Load("character.RestrictedMapNameList.txt", 0) < 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1618, "failed - read character.RestrictedMapNameList.txt file.");
  } else {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1620, "read character.RestrictedMapNameList.txt file (%d)", g_RestrictedMapNameList.m_List.size());
  }

  CForbiddenWord* pForbiddenWord = CForbiddenWord::m_cpSelf;
  if (!pForbiddenWord->LoadForbiddenWord("character.preventName.txt")) {
    MessageBoxA(NULL, FormatText("%s\n cannot read character.preventName.txt or invalid format", FormatFileLine("Character.cpp", 1841)), "FatalError", MB_OK);
    ExitProcess(0);
  }
  if (!pForbiddenWord->LoadCharacterTable("character.preventAscii.txt")) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 1845, "FORBIDDEN_NAME disabled\n");
  }

  g_dwPublicIP = CNetwork::m_cpSelf->GetLocalIP(true);
  g_dwPrivateIP = CNetwork::m_cpSelf->GetLocalIP(false);
  g_dwServerIP = g_dwPublicIP != 0 ? g_dwPublicIP : g_dwPrivateIP;
  if (g_dwServerIP == 0) {
    MessageBoxA(NULL, FormatText("%s\n there's no IP address in this machine", FormatFileLine("Character.cpp", 2057)), "FatalError", MB_OK);
    ExitProcess(0);
  }

  char szServerIP[100];
  memset(szServerIP, 0, sizeof(szServerIP));
  CNetwork::m_cpSelf->GetTextIP(g_dwServerIP, szServerIP);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2063, "CHARACTER SERVER LOCAL IP : %s", szServerIP);

  if (!CIPInfoDB::CreateInstance()) {
    return std::make_pair(false, "CIPInfoDB::CreateInstance()");
  }
  CIPInfoDB::m_cpSelf->LoadMapInfo();
  if (!CAccessibleMapInfoList::m_cpSelf->Init()) {
    return std::make_pair(false, "InstanceCAccessibleMapInfoList()->Init()");
  }
  if (!CGlobalInfoDB::CreateInstance()) {
    return std::make_pair(false, "CGlobalInfoDB::CreateInstance()");
  }
  if (!CServerInfoList::CreateInstance()) {
    return std::make_pair(false, "CServerInfoList::CreateInstance()");
  }

  g_nServerSID = InstanceCServerInfoList()->GetSID(g_dwServerIP, 2);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2145, "CHARACTER SERVER Local SID : %d", g_nServerSID);
  if (!InstanceCServerInfoList()->GetServerInfo(&g_ServerInfo, g_nServerSID)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2148, "Cannot read local server information\n");
  }

  {
    std::vector<SSERVERINFO> zoneServerList = InstanceCServerInfoList()->GetServerInfoList(3, g_nServerSID);
    for (std::vector<SSERVERINFO>::iterator iter = zoneServerList.begin(); iter != zoneServerList.end(); ++iter) {
      CZoneServerInfoList::m_cpSelf->AddZoneServerInfo(&*iter);
      CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2158, "Zone Info: %s", iter->ipstr);
    }
  }

  if (!CCharacterDB::CreateInstance()) {
    return std::make_pair(false, "CCharacterDB::CreateInstance()");
  }
  if (!CSecondPasswdMgr::CreateInstance()) {
    MessageBoxA(NULL, FormatText("%s\n CSecondPasswdMgr::CreateInstance()", FormatFileLine("Character.cpp", 2244)), "FatalError", MB_OK);
    ExitProcess(0);
  }
  if (!CSecondPasswdMgr::m_cpSelf->Connect("global.dsn", InstanceCCharacterConfig()->GetGlobalDBPW().c_str())) {
    CCriticalErrorLog::m_cpSelf->FatalError("Character.cpp", 2252, "SecondPW in GlobalInfo DB connect failed.");
  }
  if (!CSecondPasswdMgr::m_cpSelf->Init()) {
    MessageBoxA(NULL, FormatText("%s\n InstanceCSecondPasswdMgr()->Init()", FormatFileLine("Character.cpp", 2262)), "FatalError", MB_OK);
    ExitProcess(0);
  }
  if (!CCharSlotChange::CreateInstance()) {
    return std::make_pair(false, "CCharSlotChange::CreateInstance()");
  }

  g_bUseCharacterPassword = CCharacterDB::m_cpSelf->HasCharacterPasswordColumn();
  g_InfoTextList.AddFmt(RGB(0, 0, 0), "USING CHARACTER PASSWORD (%s)", g_bUseCharacterPassword ? "ENABLE" : "DISALBE");
  if (InstanceCCharacterConfig()->GetInfo("MODEPVP") != NULL) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2383, "MODE : MOVE TO PVP");
  }

  if (!CCharacterLogDB::CreateInstance()) {
    return std::make_pair(false, "CCharacterLogDB::CreateInstance()");
  }

  pInfo = InstanceCCharacterConfig()->GetInfo("GRAVITY_PUBLIC_IP");
  if (pInfo != NULL) {
    g_dwGravityPublicIP = CNetwork::m_cpSelf->GetDWORDIP(pInfo);
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2411, "Gravity Public IP: %s (%d)", pInfo, g_dwGravityPublicIP);
  } else {
    g_dwGravityPublicIP = CNetwork::m_cpSelf->GetDWORDIP("119.192.146.203");
    CCriticalErrorLog::m_cpSelf->WriteFmt("Character.cpp", 2416, "Gravity Public IP: 119.192.146.203 (%d)", g_dwGravityPublicIP);
  }

  pInfo = InstanceCCharacterConfig()->GetInfo("ENABLE_DELETE_CHARACTER");
  if (pInfo != NULL) {
    g_bDeleteCharacter = atoi(pInfo) != 0;
  } else {
    g_bDeleteCharacter = true;
  }
  pInfo = InstanceCCharacterConfig()->GetInfo("ENABLE_MAKE_CHARACTER");
  if (pInfo != NULL) {
    g_bMakeCharacter = atoi(pInfo) != 0;
  } else {
    g_bMakeCharacter = true;
  }
  g_InfoTextList.AddFmt(
    RGB(0, 0, 0), "%s_DELETE_CHARACTER , %s_MAKE_CHARACTER", g_bDeleteCharacter ? "ENBALE" : "DISABLE", g_bMakeCharacter ? "ENBALE" : "DISABLE");

  g_nLimitLevel = 5;
  g_InfoTextList.AddFmt(RGB(255, 0, 0), "LIMIT_LEVEL[%d]", g_nLimitLevel);
  g_PermissionIPList.Open("character.PermissionIpList.txt");
  g_AsyncProcessMgr.Create(5, 100000);

  if (!CServerMgr::CreateInstance()) {
    return std::make_pair(false, "CServerMgr::CreateInstance()");
  }
  if (!CClientMgr::CreateInstance()) {
    return std::make_pair(false, "CClientMgr::CreateInstance()");
  }
  if (!CProcessMgr::CreateInstance()) {
    return std::make_pair(false, "CProcessMgr::CreateInstance()");
  }
  if (!CAsyncWorkMgr::CreateInstance(32)) {
    return std::make_pair(false, "CAsyncWorkMgr::CreateInstance()");
  }

  g_InfoTextList.AddFmt(RGB(255, 128, 128), "#ACCEPT_ENTER:%3d #CHARACTER_INFO:%3d", 29, sizeof(CHARACTER_INFO));
  g_InfoTextList.AddFmt(RGB(30, 70, 70), "######## ready to accept clients ########");
  InvalidateRect(g_hWnd, NULL, FALSE);
  _beginthread(TimeThread, 0, NULL);
  CCriticalErrorLog::m_cpSelf->m_bOutput = InstanceCCharacterConfig()->m_bOutputCriticalLog;
  return std::make_pair(true, "good");
}

// OFFSET: 0x00406E6A
// FUNCTION: fn_00206
void TimeThread(void* in_pParam) {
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

// OFFSET: 0x00406ED7
// FUNCTION: fn_00207
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
    case WM_CREATE: {
      int cxChar = LOWORD(GetDialogBaseUnits());
      int y = HIWORD(GetDialogBaseUnits()) + 10;
      g_CriticalErrorLogButton.Create(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, cxChar + 450, y, 160, 21, "CriticalErrorLog");
      y += 22;
      g_EnterTraceLogButton.Create(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, cxChar + 450, y, 160, 21, "EnterTraceLog");
      y += 22;
      g_IdentifyEnterTraceLogButton.Create(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, cxChar + 450, y, 160, 21, "IdentifyEnterTraceLog");
      y += 22;
      g_PermissionIPButton.Create(hWnd, reinterpret_cast<LPCREATESTRUCTA>(lParam)->hInstance, cxChar + 450, y, 160, 21, "PermissionIP");
      break;
    }
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_CRITICAL_ERROR_LOG:
          CCriticalErrorLog::m_cpSelf->m_bOutput = !IsOutput(CCriticalErrorLog::m_cpSelf);
          InvalidateRect(hWnd, NULL, FALSE);
          break;
        case IDC_ENTER_TRACE_LOG:
          CEnterTraceLog::m_cpSelf->m_bOutput = !IsOutput(CEnterTraceLog::m_cpSelf);
          InvalidateRect(hWnd, NULL, FALSE);
          break;
        case IDC_PERMISSION_IP:
          if (MessageBoxA(hWnd, "Need to Change?", "Warnning", MB_YESNO) == IDYES) {
            g_bCheckPermissionIP ^= true;
            g_bShowPermissionIP = !g_bShowPermissionIP;
            InvalidateRect(hWnd, NULL, FALSE);
          }
          break;
        case IDC_IDENTIFY_ENTER_TRACE_LOG:
          CIdentifyEnterTraceLog::m_cpSelf->m_bOutput = !IsOutput(CIdentifyEnterTraceLog::m_cpSelf);
          InvalidateRect(hWnd, NULL, FALSE);
          break;
      }
      break;
    case WM_TIMER:
      if (g_nMaxLineCnt != NOutputTextMgr::m_cpSelf->GetMaxLineCnt()) {
        InvalidateRect(hWnd, NULL, TRUE);
      }
      break;
    case WM_RBUTTONDOWN:
      InvalidateRect(hWnd, NULL, TRUE);
      break;
    case WM_PAINT:
      OnPaint(hWnd);
      break;
    case WM_CLOSE:
      PostQuitMessage(0);
      break;
    default:
      return DefWindowProcA(hWnd, message, wParam, lParam);
  }
  return 0;
}

// OFFSET: 0x00408049
// FUNCTION: fn_00263
void lcSetWindowTitle() {
  std::string title;
  char szVersion[MAX_PATH] = {0};
  _snprintf(szVersion, sizeof(szVersion), "CHR - INTERNATIONAL SC%d.%d", 14, 2);
  title = std::string(szVersion);

  std::string serverType("NORMAL");
  if (g_nServerType == 0) {
    serverType = "FREE";
  } else if (g_nServerType == 1) {
    serverType = "BILL";
  } else if (g_nServerType == 2) {
    serverType = "PREMIUM";
  } else if (g_nServerType == 3) {
    serverType = "UNION";
  }

  char szServerName[sizeof(g_ServerInfo.Name) + 1] = {0};
  memcpy_s(szServerName, sizeof(szServerName), g_ServerInfo.Name, sizeof(g_ServerInfo.Name));
  std::string serverName(szServerName);

  std::string unused;
  std::string indoor;
  if (CCharacterConfig::m_cpSelf->IsGravityIndoorVer()) {
    indoor = "INDOOR";
  }

  title += std::string(" ") + serverType;
  if (!serverName.empty()) {
    title += std::string(" ") + serverName;
  }
  if (!unused.empty()) {
    title += std::string(" ") + unused;
  }
  if (!indoor.empty()) {
    title += std::string(" - ") + indoor;
  }
  title += std::string(" (") + std::string("Feb  5 2020 08:55:01") + std::string(")");
  SetWindowTextA(g_hWnd, title.c_str());
}

// OFFSET: 0x00408DD2
// FUNCTION: fn_00287
int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
  MyRegisterClass(hInstance);

  std::pair<bool, std::string> result(std::move(StartUp1()));
  if (!result.first) {
    MessageBoxA(NULL, result.second.c_str(), "StartUp1", MB_OK);
    return FALSE;
  }

  if (!InitInstance(hInstance, nCmdShow)) {
    return FALSE;
  }

  result = StartUp2();
  if (!result.first) {
    MessageBoxA(NULL, result.second.c_str(), "StartUp2", MB_OK);
    CleanUp();
    return FALSE;
  }

  lcSetWindowTitle();
  if (!CProcessMgr::m_cpSelf->Start()) {
    MessageBoxA(NULL, "CProcessMgr Start failed...", "error", MB_OK);
    return FALSE;
  }

  MSG msg;
  while (GetMessageA(&msg, NULL, 0, 0)) {
    if (!TranslateAcceleratorA(msg.hwnd, NULL, &msg)) {
      TranslateMessage(&msg);
      DispatchMessageA(&msg);
    }
  }

  CProcessMgr::m_cpSelf->Stop();
  CleanUp();
  return static_cast<int>(msg.wParam);
}

struct SCharStringHolder {
  /* 0000 */ std::string m_String;
  ~SCharStringHolder();
};

// OFFSET: 0x00404026
// FUNCTION: fn_00140
inline SCharStringHolder::~SCharStringHolder() {}

struct SCharPasswdPair {
  /* 0000 */ int m_Key;
  /* 0004 */ std::map<int, int> m_Value;
  ~SCharPasswdPair();
};

// OFFSET: 0x004041DD
// FUNCTION: fn_00148
SCharPasswdPair::~SCharPasswdPair() {}

struct SCharStringPairBase {
  /* 0000 */ int m_Value;
  /* 0004 */ SCharStringHolder m_Holder;
  ~SCharStringPairBase();
};

// OFFSET: 0x00404205
// FUNCTION: fn_00149
SCharStringPairBase::~SCharStringPairBase() {}

struct SCharStringPair {
  /* 0000 */ SCharStringPairBase m_Base;
  /* 001C */ SCharStringHolder m_Extra;
  ~SCharStringPair();
};

// OFFSET: 0x0040422D
// FUNCTION: fn_00150
SCharStringPair::~SCharStringPair() {}

struct SCharStringPairDerived : SCharStringPair {
  ~SCharStringPairDerived();
};

// OFFSET: 0x00404262
// FUNCTION: fn_00151
SCharStringPairDerived::~SCharStringPairDerived() {}

// OFFSET: 0x00404280
// FUNCTION: fn_00152
void __fastcall fn_00152(std::_Facet_base* in_pThis) {
  in_pThis->std::_Facet_base::~_Facet_base();
}

// OFFSET: 0x0040434C
// FUNCTION: fn_00155
void __fastcall fn_00155(std::codecvt_base* in_pThis) {
  in_pThis->std::codecvt_base::~codecvt_base();
}

// OFFSET: 0x00404142
// FUNCTION: fn_00145
void __fastcall fn_00145(std::basic_streambuf<char>* in_pThis) {
  in_pThis->std::basic_streambuf<char>::~basic_streambuf();
}

struct CCharCodecvtAccess : std::codecvt<char, char, int> {
  // INLINED
  static void Destroy(std::codecvt<char, char, int>* in_pThis) {
    static_cast<CCharCodecvtAccess*>(in_pThis)->std::codecvt<char, char, int>::~codecvt();
  }
};

// OFFSET: 0x00404160
// FUNCTION: fn_00146
void __fastcall fn_00146(std::codecvt<char, char, int>* in_pThis) {
  CCharCodecvtAccess::Destroy(in_pThis);
}

struct CCharCtypeAccess : std::ctype<char> {
  // INLINED
  static void Destroy(std::ctype<char>* in_pThis) {
    static_cast<CCharCtypeAccess*>(in_pThis)->std::ctype<char>::~ctype();
  }
};

// OFFSET: 0x00404199
// FUNCTION: fn_00147
void __fastcall fn_00147(std::ctype<char>* in_pThis) {
  CCharCtypeAccess::Destroy(in_pThis);
}


// OFFSET: 0x00404059
// FUNCTION: fn_00141
void __fastcall fn_00141(std::basic_filebuf<char>* in_pThis) {
  in_pThis->std::basic_filebuf<char>::~basic_filebuf();
}

template <class T, class U>
// INLINED
__forceinline void Construct(T* in_pPtr, U&& in_pArg) {
  ::new (static_cast<void*>(in_pPtr)) T(std::forward<U>(in_pArg));
}

struct SCharSystemError : std::runtime_error {
  /* 000C */ int m_CodeValue;
  /* 0010 */ const void* m_Category;

  SCharSystemError(const SCharSystemError& in_Other);
  SCharSystemError(int in_CodeValue, const void* in_Category, const std::string& in_Message);
};

// OFFSET: 0x00403F76
// FUNCTION: fn_00137
SCharSystemError::SCharSystemError(const SCharSystemError& in_Other)
  : std::runtime_error(in_Other), m_CodeValue(in_Other.m_CodeValue), m_Category(in_Other.m_Category) {}

// OFFSET: 0x00403FB4
// FUNCTION: fn_00138
SCharSystemError::SCharSystemError(int in_CodeValue, const void* in_Category, const std::string& in_Message)
  : std::runtime_error(in_Message), m_CodeValue(in_CodeValue), m_Category(in_Category) {}

// OFFSET: 0x00403731
// FUNCTION: fn_00114
void __stdcall fn_00114(std::pair<int, std::map<int, int> >* in_pDest, std::pair<int, std::map<int, int> >* in_pSrc) {
  Construct(in_pDest, std::move(*in_pSrc));
}

// OFFSET: 0x00403761
// FUNCTION: fn_00115
void __stdcall fn_00115(SMapName* in_pDest, const SMapName* in_pSrc) {
  Construct(in_pDest, *in_pSrc);
}

struct SCharMapTreeMove {
  /* 0000 */ std::map<int, int> m_Map;

  SCharMapTreeMove* MoveFrom(std::map<int, int>* in_pOther, const void* in_pAlloc);
};

// OFFSET: 0x00403A2A
// FUNCTION: fn_00120
SCharMapTreeMove* SCharMapTreeMove::MoveFrom(std::map<int, int>* in_pOther, const void* in_pAlloc) {
  ::new (static_cast<void*>(&m_Map)) std::map<int, int>(std::move(*in_pOther));
  return this;
}

// OFFSET: 0x00403FF1
// FUNCTION: fn_00139
void __fastcall fn_00139(std::map<int, std::map<int, int> >* in_pThis) {
  in_pThis->std::map<int, std::map<int, int> >::~map();
}
