#pragma once

#include "RagnarokLobbyServer/common/CMapInfoList.h"
#include "RagnarokLobbyServer/common/CServerInfoList.h"
#include "RagnarokLobbyServer/common/InfoScript.h"

#include <utility>
#include <vector>

struct SZONESERVERINFO {
  /* 0000 */ int ZSID;
  /* 0004 */ int bConnect;
  /* 0008 */ unsigned long IP;
  /* 000C */ int UserCount;
  /* 0010 */ int Port;
  /* 0014 */ unsigned long PrivateIP;
  /* 0018 */ int PrivatePort;
  /* 001C */ unsigned int MaxUserCount;
  /* 0020 */ unsigned int UpdateSeq;
  /* 0024 */ bool IsBusy;

  // INLINED
  SZONESERVERINFO() : bConnect(0), MaxUserCount(0), UpdateSeq(0), IsBusy(false) {}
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

  CZoneServerInfoList();
  ~CZoneServerInfoList();

  void AddZoneServerInfo(SSERVERINFO* in_pServerInfo);
  SZONESERVERINFO* Find(int nZSID);
  int GetSID(unsigned long in_IP, int in_Port);
  int GetStatus(int nZSID);
  int GetTotalUserCount();
  BOOL GetZoneServerInfo(int in_SID, SZONESERVERINFO* out_pInfo);
  std::vector<SZONESERVERINFO> GetZoneServerUpdateList(unsigned int in_UpdateSeq);
  bool IsAvailable(int nZSID);
  BOOL IsZoneServer(unsigned long in_IP, int in_Port);
  unsigned int SetConnect(int in_SID, int in_bConnect);
  void SetMaxUserCount(int in_SID, unsigned int in_MaxUserCount);
  std::pair<bool, bool> SetUserCount(int in_SID, unsigned int in_UserCount);
};
