#pragma once

#include <string>
#include <tuple>

const char* FormatText(const char* in_pFmt, ...);
const char* FormatFileLine(std::string in_FileName, int in_LineNum);
const char* FormatResult(const std::tuple<bool, std::string, std::string, int>& in_Result);
