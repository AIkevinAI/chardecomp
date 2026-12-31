#include "CStringCrypt.h"

// OFFSET: 0x0040C03D
// FUNCTION: fn_00359
CStringCrypt::CStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : NStringCrypt(in_Seed, in_Multiplier, in_Increment, in_Key) {}

// OFFSET: 0x0040C0A4
// FUNCTION: fn_00360
CStringCrypt::~CStringCrypt() {}
