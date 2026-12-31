#include "NUtil.h"

#include <regex>

// OFFSET: 0x0042B64A
// FUNCTION: fn_01456
std::string MaskODBCConnectionPassword(std::string in_ConnStr) {
  std::regex pattern("PWD=.*?;");
  std::string replacement("PWD=XXX;");
  return std::regex_replace(in_ConnStr, pattern, replacement);
}
