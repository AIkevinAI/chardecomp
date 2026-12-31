#include "CHostIPAddr.h"

#include <winsock2.h>

// GLOBAL: gl_00163
CHostIPAddr g_NullIPAddress("0.0.0.0");

// OFFSET: 0x00431F05
// FUNCTION: fn_01633
CHostIPAddr::CHostIPAddr(const char* in_pIPAddr) {
  unsigned long netIP = inet_addr(in_pIPAddr);
  m_IPAddr = (netIP << 24) | ((netIP & 0xFF00) << 8) | ((netIP & 0xFF0000) >> 8) | (netIP >> 24);
}
