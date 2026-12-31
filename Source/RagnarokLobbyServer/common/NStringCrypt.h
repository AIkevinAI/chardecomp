#pragma once

#include <string>
#include <utility>

class NStringCrypt {
public:
  /* 0004 */ const unsigned long m_Seed;
  /* 0008 */ const unsigned long m_Multiplier;
  /* 000C */ const unsigned long m_Increment;
  /* 0010 */ const std::string m_Key;

  NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key);
  virtual ~NStringCrypt();

  std::pair<bool, std::string> Decrypt(const std::string in_Text) const;
};
