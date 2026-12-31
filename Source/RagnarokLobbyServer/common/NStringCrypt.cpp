#include "NStringCrypt.h"

// OFFSET: 0x004369C6
// FUNCTION: fn_01816
NStringCrypt::NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment), m_Key(in_Key) {}

// OFFSET: 0x00436A1C
// FUNCTION: fn_01818
NStringCrypt::~NStringCrypt() {}
