#pragma once

#include <windows.h>

#include <map>
#include <string>
#include <vector>

class NOutputTextMgr {
public:
  static NOutputTextMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ unsigned int m_LineCnt;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ std::map<unsigned int, std::vector<char> > m_Note;

  NOutputTextMgr();
  virtual ~NOutputTextMgr();

  unsigned int GetMaxLineCnt();
  std::string GetText(const unsigned int in_LineCnt);
  void Insert(std::string in_Text);
  void InsertFmt(const char* in_pFmt, ...);
};
