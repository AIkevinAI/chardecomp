#pragma once

#include <map>
#include <string>
#include <vector>

class CStringListMap {
public:
  /* 0000 */ std::map<std::string, std::vector<std::string> > m_StringListMap;

  CStringListMap();
  ~CStringListMap();
};
