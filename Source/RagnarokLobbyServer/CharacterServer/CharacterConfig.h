#pragma once

#include "RagnarokLobbyServer/common/InfoScript.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

#include <windows.h>

#include <string>
#include <utility>

class CCharacterConfig : public CInfoScript {
public:
  static CCharacterConfig* m_cpSelf;

  static void DestroyInstance();
  static std::string GetExecutableFolderName();

  /* 0024 */ bool m_bOK;
  /* 0028 */ int m_nCharDeleteDelaySecond;
  /* 002C */ char m_szFolderName[MAX_PATH];
  /* 0130 */ bool m_bGravityIndoorVer;
  /* 0131 */ bool m_bOutputCriticalLog;
  /* 0134 */ int m_nDefaultMaxStoreCnt;
  /* 0138 */ std::string m_CharacterDBPW;
  /* 0150 */ std::string m_CharacterLogDBPW;
  /* 0168 */ std::string m_UserDBPW;
  /* 0180 */ std::string m_IPInfoDBPW;
  /* 0198 */ std::string m_GlobalDBPW;
  /* 01B0 */ std::string m_unknown_01B0;
  /* 01C8 */ std::string m_unknown_01C8;
  /* 01E0 */ std::string m_unknown_01E0;
  /* 01F8 */ std::string m_unknown_01F8;

  CCharacterConfig();
  virtual ~CCharacterConfig();
  virtual void Open(const char* pszScript);

  bool Create();
  std::pair<bool, std::string> InitDBPW();
  int GetCharacterDeleteDelaySecond(const NIPAddr in_IPAddr);
  std::string GetCharacterDBPW();
  std::string GetCharacterLogDBPW();
  std::string GetGlobalDBPW();
  std::string GetIPInfoDBPW();

  // INLINED
  bool IsGravityIndoorVer() const {
    return m_bGravityIndoorVer;
  }
};

// INLINED
inline CCharacterConfig* InstanceCCharacterConfig() {
  return CCharacterConfig::m_cpSelf;
}
