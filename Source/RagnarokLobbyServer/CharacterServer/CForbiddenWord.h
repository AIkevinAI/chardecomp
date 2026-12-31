#pragma once

#include <vector>

class CForbiddenWord {
public:
  static CForbiddenWord* m_cpSelf;

  /* 0000 */ char m_cCharacterTable[256];
  /* 0100 */ std::vector<char*> m_vecForbiddenWord;
  /* 010C */ char m_bUseCharacterTable;

  bool LoadCharacterTable(const char* pFileName);
  bool LoadForbiddenWord(const char* pFileName);
  bool IsForbidden(char* pWord);
  bool ContainsForbidden(const char* pWord);
  void AddForbiddenWord(const char* pWord);
  void SortForbiddenWord();
};
