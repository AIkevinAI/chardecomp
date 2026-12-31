#include "InfoScript.h"

#include "CCriticalErrorLog.h"

#include <stdio.h>
#include <string.h>

// OFFSET: 0x0042FA6B
// FUNCTION: fn_01591
CInfoScript::CInfoScript() {}

// OFFSET: 0x0042FB2A
// FUNCTION: fn_01595
CInfoScript::~CInfoScript() {}

// OFFSET: 0x0042FC2A
// FUNCTION: fn_01598
const char* CInfoScript::GetInfo(const char* lpszColumnName) {
  m_cs.Enter();

  char szKey[256];
  memset(szKey, 0, sizeof(szKey));
  strncpy(szKey, lpszColumnName, sizeof(szKey) - 1);
  _strupr(szKey);

  std::map<std::string, std::string>::iterator it = m_mapInfo.find(szKey);
  const char* pszResult = NULL;
  if (m_mapInfo.end() != it) {
    pszResult = it->second.c_str();
  }

  m_cs.Leave();
  return pszResult;
}

// OFFSET: 0x0042FCE1
// FUNCTION: fn_01599
void CInfoScript::Open(const char* pszScript) {
  m_mapInfo.clear();

  FILE* fp = fopen(pszScript, "r");
  if (fp == NULL) {
    CCriticalErrorLog::m_cpSelf->FatalError("InfoScript.cpp", 35, "%s open failed!", pszScript);
    return;
  }

  char szBuf[256] = {0};
  char szKey[256] = {0};
  char szVal[256] = {0};

  while (!feof(fp)) {
    memset(szBuf, 0, sizeof(szBuf));
    fgets(szBuf, sizeof(szBuf), fp);
    if (strlen(szBuf) < 3) {
      continue;
    }
    if (strstr(szBuf, "//") != NULL) {
      continue;
    }

    sscanf(szBuf, "%s %s", szKey, szVal);
    _strupr(szKey);
    printf("%s %s\n", szKey, szVal);
    std::string strKey = szKey;
    m_mapInfo[strKey] = szVal;
  }

  fclose(fp);
  _flushall();
}
