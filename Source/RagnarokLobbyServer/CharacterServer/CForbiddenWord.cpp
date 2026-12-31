#include "CForbiddenWord.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// GLOBAL: gl_00101
CForbiddenWord* CForbiddenWord::m_cpSelf = NULL;

// OFFSET: 0x0040D52E
// FUNCTION: fn_00402
CForbiddenWord::CForbiddenWord() {
  m_bUseCharacterTable = true;
  memset(m_cCharacterTable, 1, sizeof(m_cCharacterTable));
}

// OFFSET: 0x0040D635
// FUNCTION: fn_00406
CForbiddenWord::~CForbiddenWord() {
  for (std::vector<char*>::iterator it = m_vecForbiddenWord.begin(); it != m_vecForbiddenWord.end(); ++it) {
    if (*it != NULL) {
      delete[] *it;
    }
  }
  m_vecForbiddenWord.clear();
}

// OFFSET: 0x0040D830
// FUNCTION: fn_00417
static bool ReadFileWithoutComments(const char* pFileName, std::ostream& output, char separator) {
  std::ifstream file(pFileName);
  if (file.is_open()) {
    std::string line;
    while (!file.eof()) {
      std::getline(file, line);
      std::string::size_type comment = line.find_first_of("//");
      if (comment != std::string::npos) {
        line.erase(comment);
      }
      output << line << separator;
    }
    file.close();
    return true;
  }
  return false;
}
// OFFSET: 0x0040D965
// FUNCTION: fn_00420
bool CForbiddenWord::IsForbidden(char* pWord) {
  std::string strFiltered;
  unsigned int nLength = strlen(pWord);
  bool bResult = true;
  if (m_bUseCharacterTable == 1) {
    for (unsigned int i = 0; i < nLength; ++i) {
      char cType = m_cCharacterTable[static_cast<unsigned char>(pWord[i])];
      if (cType == 3) {
        return bResult;
      }
      if (cType != 2 && cType == 1) {
        strFiltered += static_cast<char>(tolower(pWord[i]));
      }
    }
  } else {
    for (unsigned int i = 0; i < nLength; ++i) {
      strFiltered += static_cast<char>(tolower(pWord[i]));
    }
  }
  if (strFiltered.size() == 0) {
    return bResult;
  }
  bResult = ContainsForbidden(strFiltered.c_str());
  return bResult;
}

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

// OFFSET: 0x0040E345
// FUNCTION: fn_00432
void CForbiddenWord::SortForbiddenWord() {
  std::sort(m_vecForbiddenWord.begin(), m_vecForbiddenWord.end(), CompareWordLength);
  std::unique(m_vecForbiddenWord.begin(), m_vecForbiddenWord.end());
  for (std::vector<char*>::iterator it = m_vecForbiddenWord.begin(); it != m_vecForbiddenWord.end(); ++it) {
    std::cout << "Forbidden Word : " << *it << std::endl;
  }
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

// OFFSET: 0x0040DDE5
// FUNCTION: fn_00427
bool CForbiddenWord::LoadCharacterTable(const char* pFileName) {
  std::ostringstream contents;
  if (!ReadFileWithoutComments(pFileName, contents, ' ')) {
    m_bUseCharacterTable = false;
    return false;
  }

  std::vector<std::string> tokens;
  if (Tokenize(contents.str(), tokens, " ,\t\n\r") != 256) {
    return false;
  }

  for (unsigned int i = 0; i < 256; ++i) {
    unsigned char index = static_cast<unsigned char>(i);
    char type = tokens[i].at(0);
    switch (type) {
    case '0':
      m_cCharacterTable[index] = 1;
      break;
    case '1':
      m_cCharacterTable[index] = 2;
      break;
    case '2':
      m_cCharacterTable[index] = 3;
      break;
    default:
      return false;
    }
  }
  return true;
}

// OFFSET: 0x0040DF1E
// FUNCTION: fn_00428
bool CForbiddenWord::LoadForbiddenWord(const char* pFileName) {
  std::ostringstream contents;
  if (!ReadFileWithoutComments(pFileName, contents, ' ')) {
    return false;
  }

  std::vector<std::string> tokens;
  if (Tokenize(contents.str(), tokens, " \t\n\r") == 0) {
    return true;
  }

  for (std::vector<std::string>::iterator it = tokens.begin(); it != tokens.end(); ++it) {
    AddForbiddenWord(it->c_str());
  }
  SortForbiddenWord();
  return true;
}
