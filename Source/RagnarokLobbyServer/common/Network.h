#pragma once

#include <winsock2.h>

#include <string>

class CNetwork {
public:
  static CNetwork* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0000 */ WSADATA m_wsaData;
  /* 0190 */ LONG m_RefCounter;

  CNetwork();
  ~CNetwork();

  bool InitializeNetwork();
  void CleanupNetwork();
  DWORD GetDWORDIP(const char* lpszIP);
  DWORD GetDWORDIP2(const char* lpszIP);
  DWORD GetLocalIP(bool bPublic);
  void GetTextIP(DWORD dwIP, char* lpszIP);
  std::string GetTextIP(DWORD dwIP);
  bool IsPrivateIP(DWORD dwIP);
};
