#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/InfoScript.h"

#include <vector>

struct SZONESERVERINFO {
  /* 0000 */ int ZSID;
  /* 0004 */ int unknown_0004;
  /* 0008 */ unsigned long IP;
  /* 000C */ int UserCount;
  /* 0010 */ int Port;
  /* 0014 */ unsigned long PrivateIP;
  /* 0018 */ int PrivatePort;
  /* 001C */ int unknown_001C;
  /* 0020 */ int unknown_0020;
  /* 0024 */ bool IsBusy;
};

class CZoneServerInfoList : public CSingleton<CZoneServerInfoList> {
public:
  enum enumStatus {
    enumStatus_Unknown = -1,
    enumStatus_Normal = 0,
    enumStatus_Disconnected = 2,
    enumStatus_Busy = 4,
  };

  static CZoneServerInfoList* m_cpSelf;

  /* 0000 */ std::vector<SZONESERVERINFO> m_List;
  /* 000C */ CCriticalSection m_cs;

  SZONESERVERINFO* Find(int nZSID);
  int GetStatus(int nZSID);
  bool IsAvailable(int nZSID);
};
