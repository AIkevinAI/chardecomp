#include "NIPAddr.h"

#include <winsock2.h>
#include <stdio.h>

#include <map>

// OFFSET: 0x004282E5
// FUNCTION: fn_01313
NIPAddr::NIPAddr(const unsigned long in_IPAddr) : m_IPAddr(in_IPAddr) {}

// OFFSET: 0x004282FA
// FUNCTION: fn_01314
NIPAddr::NIPAddr(const std::string in_IPAddr) {
  this->Set(in_IPAddr);
}

// OFFSET: 0x00428348
// FUNCTION: fn_01315
NIPAddr::NIPAddr() : m_IPAddr(0) {}

// OFFSET: 0x00428355
// FUNCTION: fn_01316
NIPAddr::~NIPAddr() {}


// OFFSET: 0x0042845B
// FUNCTION: fn_01319
void NIPAddr::Set(const std::string in_IPAddr) {
  m_IPAddr = inet_addr(in_IPAddr.c_str());
}
