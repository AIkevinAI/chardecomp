#include "NStringCrypt.h"

namespace {

class CStringModulatorPseudoRandom {
public:
  /* 0004 */ unsigned long m_Seed;
  /* 0008 */ const unsigned long m_Multiplier;
  /* 000C */ const unsigned long m_Increment;

  // INLINED
  CStringModulatorPseudoRandom(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment)
      : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment) {}

  virtual ~CStringModulatorPseudoRandom();
};

}

// OFFSET: 0x004369C6
// FUNCTION: fn_01816
NStringCrypt::NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment), m_Key(in_Key) {}

// OFFSET: 0x00436A15
// FUNCTION: fn_01817
CStringModulatorPseudoRandom::~CStringModulatorPseudoRandom() {}

// OFFSET: 0x00436A1C
// FUNCTION: fn_01818
NStringCrypt::~NStringCrypt() {}
