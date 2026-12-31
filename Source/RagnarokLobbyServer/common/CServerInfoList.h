#pragma once

#include <windows.h>

#include <string>
#include <tuple>
#include <vector>

struct SSERVERINFO {
  /* 0000 */ int SID;
  /* 0004 */ int Type;
  /* 0008 */ unsigned long IP;
  /* 000C */ char ipstr[20];
  /* 0020 */ int Port;
  /* 0024 */ int DestinationOneSID;
  /* 0028 */ int DestinationTwoSID;
  /* 002C */ char Name[25];
  /* 0048 */ unsigned long PrivateIP;
  /* 004C */ char PrivateIPStr[20];
  /* 0060 */ int PrivatePort;
};

class CServerInfoList {
public:
  static CServerInfoList* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ std::vector<SSERVERINFO> m_ServerInfoList;
  /* 0014 */ std::tuple<bool, std::string, std::string, int> m_LastError;

  virtual ~CServerInfoList();

  CServerInfoList();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  int GetSID(unsigned long in_IP, int in_Type);
  std::vector<SSERVERINFO> GetServerInfoList(const int in_Type, const int in_DestinationOneSID);
  BOOL GetServerInfo(SSERVERINFO* out_pServerInfo, int in_SID);
  std::tuple<bool, std::string, std::string, int> Init();
};

// INLINED
inline CServerInfoList* InstanceCServerInfoList() {
  return CServerInfoList::m_cpSelf;
}
