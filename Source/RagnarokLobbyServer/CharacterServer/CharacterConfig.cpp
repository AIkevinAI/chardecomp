#include "CharacterConfig.h"
#include "CStringCrypt.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: gl_00082
CCharacterConfig* CCharacterConfig::m_cpSelf = NULL;

// OFFSET: 0x00408FE0
// FUNCTION: fn_00291
CCharacterConfig::CCharacterConfig()
    : m_nCharDeleteDelaySecond(60), m_bGravityIndoorVer(false), m_bOutputCriticalLog(false), m_nDefaultMaxStoreCnt(300) {
  m_bOK = false;
  _snprintf_s(m_szFolderName, sizeof(m_szFolderName), _TRUNCATE, "%s", GetExecutableFolderName().c_str());
  if (Create()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0040913B
// FUNCTION: fn_00292
CCharacterConfig::~CCharacterConfig() {}

// OFFSET: 0x0040920C
// FUNCTION: fn_00294
bool CCharacterConfig::Create() {
  Open("character.config.txt");
  const std::pair<bool, std::string> result = InitDBPW();
  if (!result.first) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("CharacterConfig.cpp", 211, "%s", result.second.c_str());
    MessageBoxA(NULL, result.second.c_str(), "database password fail", MB_OK);
    return false;
  }
  return true;
}

// OFFSET: 0x00409332
// FUNCTION: fn_00296
void CCharacterConfig::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040934A
// FUNCTION: fn_00297
int CCharacterConfig::GetCharacterDeleteDelaySecond(const NIPAddr in_IPAddr) {
  return m_nCharDeleteDelaySecond;
}

// OFFSET: 0x00409373
// FUNCTION: fn_00298
std::string CCharacterConfig::GetExecutableFolderName() {
  char szBuf[MAX_PATH] = {0};
  GetModuleFileNameA(NULL, szBuf, sizeof(szBuf) - 1);

  char* p = szBuf;
  int nSlashCount = 0;
  while (strchr(p, '\\') != NULL) {
    ++nSlashCount;
    p = strchr(p, '\\') + 1;
  }

  if (nSlashCount >= 4) {
    char* p2 = szBuf;
    for (int i = 1; i <= nSlashCount - 3; ++i) {
      p2 = strchr(p2, '\\') + 1;
    }
    _snprintf_s(szBuf, sizeof(szBuf), "%s", p2);
  }

  return szBuf;
}

// OFFSET: 0x00409451
// FUNCTION: fn_00299
std::pair<bool, std::string> CCharacterConfig::InitDBPW() {
  CStringCrypt crypt(0x0A5C0A01, 0x40B00502, 0x030ED253, "G1F2AEBJKNHLCD3IM");

  const char* gamePassword = GetInfo("GAME_DBPW");
  if (gamePassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->GAME_DBPW");
  }
  const std::pair<bool, std::string> gameResult = crypt.Decrypt(gamePassword);
  if (!gameResult.first) {
    return std::make_pair(false, gameResult.second + std::string("\n") + std::string("db password fail character.config.txt->GAME_DBPW"));
  }
  m_CharacterDBPW = gameResult.second;
  m_CharacterLogDBPW = gameResult.second;
  m_IPInfoDBPW = gameResult.second;
  m_unknown_01B0 = gameResult.second;
  m_unknown_01C8 = gameResult.second;
  m_unknown_01E0 = gameResult.second;

  const char* userPassword = GetInfo("USER_DBPW");
  if (userPassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->USER_DBPW");
  }
  const std::pair<bool, std::string> userResult = crypt.Decrypt(userPassword);
  if (!userResult.first) {
    return std::make_pair(false, userResult.second + std::string("\n") + std::string("db password fail character.config.txt->USER_DBPW"));
  }
  m_UserDBPW = userResult.second;

  const char* globalPassword = GetInfo("GLOBAL_DBPW");
  if (globalPassword == NULL) {
    return std::make_pair(false, "db password fail character.config.txt->GLOBAL_DBPW");
  }
  const std::pair<bool, std::string> globalResult = crypt.Decrypt(globalPassword);
  if (!globalResult.first) {
    return std::make_pair(false, globalResult.second + std::string("\n") + std::string("db password fail character.config.txt->GLOBAL_DBPW"));
  }
  m_GlobalDBPW = globalResult.second;

  return std::make_pair(true, "good");
}

// OFFSET: 0x00409C44
// FUNCTION: fn_00301
void CCharacterConfig::Open(const char* pszScript) {
  CInfoScript::Open(pszScript);

  const char* pInfo = GetInfo("CHARACTER_DELETE_DELAY_SECOND");
  if (pInfo != NULL) {
    m_nCharDeleteDelaySecond = atoi(pInfo);
  }
}
