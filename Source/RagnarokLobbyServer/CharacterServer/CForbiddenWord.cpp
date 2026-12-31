#include "CForbiddenWord.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

// GLOBAL: gl_00101
CForbiddenWord* CForbiddenWord::m_cpSelf = NULL;

// OFFSET: 0x0040DA46
// FUNCTION: fn_00421
bool CForbiddenWord::ContainsForbidden(const char* pWord) {
  for (std::vector<char*>::iterator it = m_vecForbiddenWord.begin(); it != m_vecForbiddenWord.end(); ++it) {
    if (strstr(pWord, *it) != NULL) {
      return true;
    }
  }
  return false;
}


// OFFSET: 0x0040DA7C
// FUNCTION: fn_00422
bool CompareWordLength(char* pLeft, char* pRight) {
  return strlen(pLeft) < strlen(pRight);
}

// OFFSET: 0x0040E2D9
// FUNCTION: fn_00431
void CForbiddenWord::AddForbiddenWord(const char* pWord) {
  unsigned int nLength = strlen(pWord);
  char* pCopy = new char[nLength + 1];
  for (unsigned int i = 0; i < nLength; ++i) {
    pCopy[i] = static_cast<char>(tolower(pWord[i]));
  }
  pCopy[nLength] = '\0';
  m_vecForbiddenWord.push_back(pCopy);
}

// OFFSET: 0x0040E51F
// FUNCTION: fn_00436
int Tokenize(const std::string& in_str, std::vector<std::string>& out_tokens, const std::string& in_delimiters) {
  const int nOldCount = out_tokens.size();
  std::string::size_type begin = in_str.find_first_not_of(in_delimiters, 0);
  std::string::size_type end = in_str.find_first_of(in_delimiters, begin);
  while (end != std::string::npos || begin != std::string::npos) {
    out_tokens.push_back(in_str.substr(begin, end - begin));
    begin = in_str.find_first_not_of(in_delimiters, end);
    end = in_str.find_first_of(in_delimiters, begin);
  }
  return out_tokens.size() - nOldCount;
}
