#include "CharacterConfig.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: gl_00082
CCharacterConfig* CCharacterConfig::m_cpSelf = NULL;

// OFFSET: 0x0040913B
// FUNCTION: fn_00292
CCharacterConfig::~CCharacterConfig() {}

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

// OFFSET: 0x00409C44
// FUNCTION: fn_00301
void CCharacterConfig::Open(const char* pszScript) {
  CInfoScript::Open(pszScript);

  const char* pInfo = GetInfo("CHARACTER_DELETE_DELAY_SECOND");
  if (pInfo != NULL) {
    m_nCharDeleteDelaySecond = atoi(pInfo);
  }
}
