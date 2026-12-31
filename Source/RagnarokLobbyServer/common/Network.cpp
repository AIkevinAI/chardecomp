#include "Network.h"

#include "CCriticalErrorLog.h"

#include <stdio.h>
#include <string.h>

#include <new>
#include <tuple>

// GLOBAL: gl_00032
CNetwork* CNetwork::m_cpSelf = NULL;

static std::tuple<bool, DWORD, DWORD> GetMyIP();

// OFFSET: 0x0042ED30
// FUNCTION: fn_01564
CNetwork::CNetwork() : m_RefCounter(0) {
  memset(&m_wsaData, 0, sizeof(m_wsaData));
}

// OFFSET: 0x0042ED4E
// FUNCTION: fn_01565
CNetwork::~CNetwork() {
  if (m_RefCounter != 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Network.cpp", 37, "CNetwork::m_RefCounter is not zero(%d)!!", m_RefCounter);
    if (m_RefCounter > 0) {
      while (m_RefCounter--) {
        WSACleanup();
      }
    }
  }
}

// OFFSET: 0x0042ED9C
// FUNCTION: fn_01566
void CNetwork::CleanupNetwork() {
  InterlockedDecrement(&m_RefCounter);
  if (m_RefCounter < 0) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("Network.cpp", 100, "CNetwork::m_RefCounter is minus(%d)!!", m_RefCounter);
  }
}

// OFFSET: 0x0042EDCD
// FUNCTION: fn_01567
bool CNetwork::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CNetwork();
  if (m_cpSelf == NULL) {
    return false;
  }
  return true;
}

// OFFSET: 0x0042EE1E
// FUNCTION: fn_01568
void CNetwork::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0042EE40
// FUNCTION: fn_01569
DWORD CNetwork::GetDWORDIP2(const char* lpszIP) {
  int a;
  int b;
  int c;
  int d;
  sscanf(lpszIP, "%d.%d.%d.%d", &a, &b, &c, &d);
  return MAKELONG(MAKEWORD(d, c), MAKEWORD(b, a));
}

// OFFSET: 0x0042EE91
// FUNCTION: fn_01570
DWORD CNetwork::GetDWORDIP(const char* lpszIP) {
  int d;
  int c;
  int b;
  int a;
  a = 0;
  b = 0;
  c = 0;
  d = 0;
  sscanf(lpszIP, "%d.%d.%d.%d", &a, &b, &c, &d);
  return MAKELONG(MAKEWORD(a, b), MAKEWORD(c, d));
}


// OFFSET: 0x0042F054
// FUNCTION: fn_01572
void CNetwork::GetTextIP(DWORD dwIP, char* lpszIP) {
  sprintf(lpszIP, "%d.%d.%d.%d", LOBYTE(LOWORD(dwIP)), HIBYTE(LOWORD(dwIP)), LOBYTE(HIWORD(dwIP)), HIBYTE(HIWORD(dwIP)));
}


// OFFSET: 0x0042F108
// FUNCTION: fn_01574
bool CNetwork::InitializeNetwork() {
  InterlockedIncrement(&m_RefCounter);
  return true;
}

// OFFSET: 0x0042F118
// FUNCTION: fn_01575
bool CNetwork::IsPrivateIP(DWORD dwIP) {
  DWORD dwIP2 = MAKELONG(
    MAKEWORD(HIBYTE(HIWORD(dwIP)), LOBYTE(HIWORD(dwIP))),
    MAKEWORD(HIBYTE(LOWORD(dwIP)), LOBYTE(LOWORD(dwIP)))
  );

  DWORD dwMinIP = this->GetDWORDIP2("10.0.0.0");
  DWORD dwMaxIP = this->GetDWORDIP2("10.255.255.255");
  if (dwIP2 >= dwMinIP && dwIP2 <= dwMaxIP) {
    return true;
  }

  dwMinIP = this->GetDWORDIP2("172.16.0.0");
  dwMaxIP = this->GetDWORDIP2("172.31.255.255");
  if (dwIP2 >= dwMinIP && dwIP2 <= dwMaxIP) {
    return true;
  }

  dwMinIP = this->GetDWORDIP2("192.168.0.0");
  dwMaxIP = this->GetDWORDIP2("192.168.255.255");
  if (dwIP2 >= dwMinIP && dwIP2 <= dwMaxIP) {
    return true;
  }

  return false;
}

