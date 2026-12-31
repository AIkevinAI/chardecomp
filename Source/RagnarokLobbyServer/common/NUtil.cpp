#include "NUtil.h"

#include <regex>

// OFFSET: 0x0042B64A
// FUNCTION: fn_01456
std::string MaskODBCConnectionPassword(std::string in_ConnStr) {
  std::regex pattern("PWD=.*?;");
  return std::regex_replace(in_ConnStr, pattern, std::string("PWD=XXX;"));
}
