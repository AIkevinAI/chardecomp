#pragma once

#include <winsock2.h>

#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"

class CZoneSessionObject;
struct PACKET_LIMIT_INFO;
struct USERINFO;

class CZoneSvrProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ int m_nPort;
  /* 0040 */ short m_BeforePKT;
  /* 0044 */ int m_BeforePKTRecvSize;
  /* 0048 */ int m_BeforePKTOrgSize;
  /* 004C */ CZoneSessionObject* m_cpZoneSessionObject;

  CZoneSvrProcess();
  virtual ~CZoneSvrProcess();
  virtual void Send(char* buf, DWORD len, DWORD dwSessionID, bool bBroadcast);
  virtual bool OnRecv(char* buffer, int* len);
  virtual bool OnConnect();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  void SetSession(CZoneSessionObject* in_pSession);
  void DisconnectUser(DWORD dwAID, BYTE byType, int nUserCount);
  void MoveServerUser(DWORD dwSessionID, DWORD dwAID, int nUserCount);
  void OnPingLive(DWORD dwSessionID, char* pPacket);
  bool OnDisconnectUser(DWORD dwSessionID, char* pPacket);
  bool OnMoveServerUser(DWORD dwSessionID, char* pPacket);
  bool OnUpdateUserVerify(DWORD dwSessionID, char* pPacket);
  bool OnPacket29DA(DWORD dwSessionID, char* pPacket);
  bool OnReqRemainTime(DWORD dwSessionID, char* pPacket);
  bool OnDisconnectUserWithCount(DWORD dwSessionID, char* pPacket);
  bool OnZoneAuth(DWORD dwSessionID, char* pPacket);
  bool OnMaxUserCount(DWORD dwSessionID, char* pPacket);
  bool OnUserCount(DWORD dwSessionID, char* pPacket);
  void UpdateUserCount(int nServerID, int nUserCount);
  bool OnPacket2908(DWORD dwSessionID, char* pPacket);
  bool OnReqUserData(DWORD dwSessionID, char* pPacket);
  bool OnVerifyUser(DWORD dwSessionID, char* pPacket);
};

int MakePacketLimitInfo(PACKET_LIMIT_INFO* out_pPacket, USERINFO* in_pUserInfo, DWORD in_dwUnknown);
