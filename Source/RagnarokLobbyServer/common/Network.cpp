#include "Network.h"

#include "CCriticalErrorLog.h"

#include <stdio.h>
#include <string.h>

#include <new>
#include <tuple>

// GLOBAL: gl_00032
CNetwork* CNetwork::m_cpSelf = NULL;

std::tuple<bool, DWORD, DWORD> GetMyIP();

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

// OFFSET: 0x0042EEF0
// FUNCTION: fn_01571
DWORD CNetwork::GetLocalIP(bool bPublic) {
  std::tuple<bool, DWORD, DWORD> myIP = GetMyIP();
  if (std::get<0>(myIP) == true) {
    return bPublic == true ? std::get<1>(myIP) : std::get<2>(myIP);
  }

  char hostName[255];
  memset(hostName, 0, sizeof(hostName));
  if (gethostname(hostName, sizeof(hostName)) == SOCKET_ERROR) {
    InstanceCCriticalErrorLog()->WriteFmt("Network.cpp", 221, "Failed to get host name. GLE: %d", WSAGetLastError());
    return 0;
  }

  PHOSTENT h = gethostbyname(hostName);
  if (h == NULL) {
    InstanceCCriticalErrorLog()->WriteFmt("Network.cpp", 230, "Failed to get PHOSTENT. GLE: %d", WSAGetLastError());
    return 0;
  }

  char**& addresses = h->h_addr_list;
  DWORD dwIP = 0;
  for (int i = 0; h->h_addr_list[i] != NULL; ++i) {
    dwIP = reinterpret_cast<const in_addr*>(addresses[i])->s_addr;
    if (this->IsPrivateIP(dwIP)) {
      if (bPublic == false) {
        return reinterpret_cast<const in_addr*>(addresses[i])->s_addr;
      }
    } else {
      if (bPublic == true) {
        return reinterpret_cast<const in_addr*>(addresses[i])->s_addr;
      }
    }
  }

  InstanceCCriticalErrorLog()->WriteFmt(
    "Network.cpp", 280, "Can't get requested IP. request: %d(%s)", bPublic, bPublic == true ? "public" : "private"
  );
  return dwIP;
}

// OFFSET: 0x0042F054
// FUNCTION: fn_01572
void CNetwork::GetTextIP(DWORD dwIP, char* lpszIP) {
  sprintf(lpszIP, "%d.%d.%d.%d", LOBYTE(LOWORD(dwIP)), HIBYTE(LOWORD(dwIP)), LOBYTE(HIWORD(dwIP)), HIBYTE(HIWORD(dwIP)));
}

// OFFSET: 0x0042F08D
// FUNCTION: fn_01573
std::string CNetwork::GetTextIP(DWORD dwIP) {
  char buf[20] = {0};
  sprintf_s(buf, sizeof(buf), "%d.%d.%d.%d", LOBYTE(LOWORD(dwIP)), HIBYTE(LOWORD(dwIP)), LOBYTE(HIWORD(dwIP)), HIBYTE(HIWORD(dwIP)));
  return buf;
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

// OFFSET: 0x0042F1C4
// FUNCTION: fn_01576
std::tuple<bool, DWORD, DWORD> GetMyIP() {
  char szCurrentDir[MAX_PATH] = {0};
  GetCurrentDirectoryA(sizeof(szCurrentDir), szCurrentDir);

  char szFileName[MAX_PATH] = "myversion.ini";
  _snprintf(szFileName, sizeof(szFileName), "%s\\myip.ini", szCurrentDir);

  char szPublicIP[MAX_PATH] = {0};
  GetPrivateProfileStringA("ip", "public", "xxx.xxx.xxx.xxx", szPublicIP, sizeof(szPublicIP), szFileName);

  char szPrivateIP[MAX_PATH] = {0};
  GetPrivateProfileStringA("ip", "private", "xxx.xxx.xxx.xxx", szPrivateIP, sizeof(szPrivateIP), szFileName);

  if (strcmp(szPublicIP, "xxx.xxx.xxx.xxx") == 0 || strcmp(szPrivateIP, "xxx.xxx.xxx.xxx") == 0) {
    return std::tuple<bool, DWORD, DWORD>(false, 0, 0);
  }

  return std::tuple<bool, DWORD, DWORD>(
    true, CNetwork::m_cpSelf->GetDWORDIP(szPublicIP), CNetwork::m_cpSelf->GetDWORDIP(szPrivateIP)
  );
}

