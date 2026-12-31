#pragma once

#include <windows.h>
#include <time.h>
#include <utility>

struct CHARINFO;
class CCharInfoList;

class CCharacterDB {
public:
  static CCharacterDB* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  bool CheckCharacterPassword(int in_AID, int in_Password);
  BOOL DeleteCharInfo(int in_GID);
  std::pair<bool, int> GetCharInfo(int in_AID, CCharInfoList& in_Characters, int in_Unused);
  std::pair<bool, int> GetGrid(int in_GID);
  bool HasCharacterPasswordColumn();
  BOOL MakeCharInfo(CHARINFO& in_Info);
  bool UpdateAccessibleMapInfo(int in_GID, const char* in_MapName, int in_X, int in_Y);
  int UpdateCharName(int in_GID, char* in_CharName);
  void UpdateCharNum(int in_GID, int in_CharNum);
  void UpdateCharStartMap(int in_GID);
  bool UpdateCharacterPassword(int in_AID, int in_Password, int in_NewPassword);
  std::pair<bool, int> UpdateDeleteReservedDate(int in_AID, int in_GID, __time32_t in_Date);
  void UpdateMapName(int in_GID, const char* in_MapName);

  /* 0004 */ bool m_bOK;

  // INLINED
  virtual ~CCharacterDB() {}

  // INLINED
  CCharacterDB() : m_bOK(true) {}

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};
