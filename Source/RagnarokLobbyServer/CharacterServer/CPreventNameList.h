#pragma once

class CPreventNameList {
public:
  static CPreventNameList* m_cpSelf;

  /* 0000 */ int m_nCount;
  /* 0004 */ char m_szName[10000][26];

  int IsPreventName(const char* in_pName);
};
