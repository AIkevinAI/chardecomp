#pragma once

#include "RagnarokLobbyServer/common/CServerInfoList.h"

#include <windows.h>

#include <list>
#include <map>
#include <string>
#include <utility>

class NIPAddr;
struct CHARACTER_INFO;
struct CHARINFO;

struct SMapName {
  /* 0000 */ char name[25];
};

class CRestrictedMapNameList {
public:
  /* 0000 */ std::list<SMapName> m_List;

  int Load(const char* in_pFileName, int in_Unused);
  BOOL IsExist(const char* in_pMapName, int in_Unused);
};

class CAsyncProcessMgr;
class CInfoScript;

struct SSERVERCONFIG {
  /* 0000 */ bool b3thJob;
  /* 0004 */ int ServerType;
  /* 0008 */ int MaxUserSlot;
  /* 000C */ int NormalUserSlot;
  /* 0010 */ int PremiumUserSlot;
  /* 0014 */ int BillUserSlot;
  /* 0018 */ int DefaultProducibleSlot;
  /* 001C */ int PremiumServiceType;
  /* 0020 */ int unknown_0020;
};

C_ASSERT(sizeof(SSERVERCONFIG) == 0x24);

extern CAsyncProcessMgr g_AsyncProcessMgr;
extern const char* g_szGlobalDBName;
extern const char* g_szIPInfoDBName;
extern const char* g_szCharacterLogDBName;
extern const char* g_szCharacterDBName;
extern char szTitle[];
extern char szWindowClass[];
extern HWND g_hWnd;
extern HINSTANCE g_hInst;
extern SSERVERINFO g_ServerInfo;
extern std::map<int, std::map<int, int> > g_CharPasswdMap;
extern bool g_bDeleteCharacter;
extern CRestrictedMapNameList g_RestrictedMapNameList;
extern bool g_bMakeCharacter;
extern bool g_bTimeThreadRun;
extern bool g_bCheckPermissionIP;
extern CInfoScript g_PermissionIPList;
extern int g_nServerSID;
extern bool g_bUseCharacterPassword;
extern unsigned int g_nLimitLevel;
extern int g_nAdultCheck;
extern DWORD g_dwServerIP;
extern DWORD g_dwUserVerifyInterval;
extern int g_nMaxConnectWorldUser;
extern SSERVERCONFIG g_ServerConfig;
extern char g_szCurrentTime[1024];

void CleanUp();
void ClearCharPasswdMap(int in_AID);
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow);
BOOL IsCharPasswdAuthed(int in_AID, int in_GID);
void lcSetWindowTitle();
void MakeCharacterInfo(const NIPAddr in_IPAddr, const CHARINFO* in_pCharInfo, CHARACTER_INFO* out_pCharacterInfo);
ATOM MyRegisterClass(HINSTANCE hInstance);
void OnPaint(HWND hWnd);
void OutputODBCLog(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pFmt, ...);
void OutputServerIdentityLog(const char* in_pText);
void SetCharPasswdAuthed(int in_AID, int in_GID);
std::pair<bool, std::string> StartUp1();
std::pair<bool, std::string> StartUp2();
void TextOutFmt(HDC hdc, int x, int y, const char* fmt, ...);
void TimeThread(void* in_pParam);
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
void WriteServerIdentityLog();
