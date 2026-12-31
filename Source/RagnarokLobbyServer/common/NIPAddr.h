#pragma once

#include <string>

class NIPAddr {
public:
  /* 0004 */ unsigned long m_IPAddr;

  NIPAddr();
  NIPAddr(const unsigned long in_IPAddr);
  NIPAddr(const std::string in_IPAddr);
  virtual ~NIPAddr();

  void Set(const std::string in_IPAddr);
};

const char* NIPAddrc(const NIPAddr in_IPAddr);
