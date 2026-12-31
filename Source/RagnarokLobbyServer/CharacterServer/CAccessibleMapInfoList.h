#pragma once

#include "RagnarokLobbyServer/common/InfoScript.h"

#include <string>
#include <utility>
#include <vector>

struct SESCAPEINFO {
  /* 0000 */ int ZSID;
  /* 0004 */ int X;
  /* 0008 */ int Y;
  /* 000C */ std::string MapName;

  // OFFSET: 0x00401B7C
  // FUNCTION: fn_00050
  SESCAPEINFO() : ZSID(0), X(0), Y(0), MapName("") {}

  // OFFSET: 0x00401B34
  // FUNCTION: fn_00049
  SESCAPEINFO(int in_ZSID, std::string in_MapName, int in_X, int in_Y) : ZSID(in_ZSID), X(in_X), Y(in_Y), MapName(in_MapName) {}
};

struct SACCESSIBLEMAPINFO {
  /* 0000 */ int Status;
  /* 0004 */ char MapName[16];
};

struct lua_State;

class CAccessibleMapInfoList {
public:
  static CAccessibleMapInfoList* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();
  static int InsertEscape(lua_State* L);
  static int InsertJail(lua_State* L);

  /* 0000 */ bool m_bOK;
  /* 0004 */ std::vector<SESCAPEINFO> m_EscapeList;
  /* 0010 */ std::vector<std::string> m_JailList;
  /* 001C */ std::vector<SACCESSIBLEMAPINFO> m_AccessibleMapList;
  /* 0028 */ CCriticalSection m_cs;

  CAccessibleMapInfoList();
  ~CAccessibleMapInfoList();

  std::vector<SACCESSIBLEMAPINFO> GetAccessibleMapList();
  std::pair<bool, SESCAPEINFO> GetEscapeInfo(int in_Index);
  std::pair<bool, std::string> GetMapName(int in_Index);
  int GetMapStatus(const char* in_pMapName);
  void InsertEscape(int in_ZSID, std::string in_MapName, int in_X, int in_Y);
  void InsertJail(std::string in_MapName);
  bool IsAccessible(int in_Index);
  bool IsAccessible(const char* in_pMapName, int in_ZSID);
  bool IsJail(std::string in_MapName);
  bool UpdateStatus();
  bool Init();
  bool LoadAccessibleMapListFromFile();
};

// INLINED
inline CAccessibleMapInfoList* InstanceCAccessibleMapInfoList() {
  return CAccessibleMapInfoList::m_cpSelf;
}
