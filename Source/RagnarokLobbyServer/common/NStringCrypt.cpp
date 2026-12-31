#include "NStringCrypt.h"

#include <vector>

namespace {

class CStringModulatorPseudoRandom {
public:
  /* 0004 */ unsigned long m_Seed;
  /* 0008 */ const unsigned long m_Multiplier;
  /* 000C */ const unsigned long m_Increment;

  // INLINED
  CStringModulatorPseudoRandom(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment)
      : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment) {}

  // OFFSET: 0x00436A15
  // FUNCTION: fn_01817
  virtual ~CStringModulatorPseudoRandom() {}

  // INLINED
  unsigned char Get() {
    m_Seed = m_Seed * m_Multiplier + m_Increment;
    return static_cast<unsigned char>(m_Seed);
  }
};

}

// OFFSET: 0x004369C6
// FUNCTION: fn_01816
NStringCrypt::NStringCrypt(const unsigned long in_Seed, const unsigned long in_Multiplier, const unsigned long in_Increment, const std::string in_Key)
    : m_Seed(in_Seed), m_Multiplier(in_Multiplier), m_Increment(in_Increment), m_Key(in_Key) {}

// OFFSET: 0x00436A1C
// FUNCTION: fn_01818
NStringCrypt::~NStringCrypt() {}

// OFFSET: 0x00436A82
// FUNCTION: fn_01821
std::pair<bool, std::string> NStringCrypt::Decrypt(const std::string in_Text) const {
  if (in_Text.size() % 3 != 0) {
    return std::make_pair(false, "radix error");
  }

  CStringModulatorPseudoRandom modulator(m_Seed, m_Multiplier, m_Increment);
  std::vector<unsigned long> digits;
  for (std::string::const_iterator iter = in_Text.begin(); iter != in_Text.end(); ++iter) {
    for (unsigned int i = 0; i < m_Key.size(); ++i) {
      if (m_Key[i] == *iter) {
        digits.push_back(i);
        break;
      }
    }
  }

  std::string text;
  const unsigned int radix = m_Key.size() - 1;
  const unsigned int count = digits.size() / 3;
  for (unsigned int i = 1; i <= count; ++i) {
    const unsigned long random = modulator.Get();
    const unsigned long* pDigit = &digits[(i - 1) * 3];
    unsigned long value = (pDigit[0] * radix + pDigit[1]) * radix + pDigit[2];
    value ^= random;
    text.push_back(static_cast<char>(value));
  }
  return std::make_pair(true, text);
}
