#pragma once

#include "RagnarokLobbyServer/common/NStringCrypt.h"

#include <string>

class CStringCrypt : public NStringCrypt {
public:
  virtual ~CStringCrypt();

  CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key);
};
