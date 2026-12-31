#pragma once

#include <winsock2.h>

#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"

class CStream;
class CZoneSessionObject;

class CProcess {
public:
  /* 0004 */ CCritSec m_cs;
  /* 001C */ char m_szIP[16];
  /* 002C */ DWORD m_dwIP;
  /* 0030 */ DWORD m_dwSessionID;
  /* 0034 */ CStream* m_pStream;

  CProcess();
  virtual ~CProcess();
  virtual bool CloseOuter(DWORD dwSessionID, DWORD dwTime);
  virtual void Send(char* buf, int len, DWORD dwSessionID, bool bBroadcast) = 0;
  virtual bool OnRecv(char* buffer, int* len) = 0;
  virtual bool OnConnect() = 0;
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum) = 0;
  virtual void Slot18();
};

class CZoneSvrProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ int m_nPort;
  /* 0040 */ short m_BeforePKT;
  /* 0044 */ int m_BeforePKTRecvSize;
  /* 0048 */ int m_BeforePKTOrgSize;
  /* 004C */ CZoneSessionObject* m_cpZoneSessionObject;

  CZoneSvrProcess();
  virtual ~CZoneSvrProcess();
  virtual void Send(char* buf, int len, DWORD dwSessionID, bool bBroadcast);
  virtual bool OnRecv(char* buffer, int* len);
  virtual bool OnConnect();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  void DisconnectUser(DWORD dwAID, BYTE byType, int nUserCount);
  void MoveServerUser(DWORD dwSessionID, DWORD dwAID, int nUserCount);
  void OnPingLive(DWORD dwSessionID, char* pPacket);
  bool OnDisconnectUser(DWORD dwSessionID, char* pPacket);
  bool OnUpdateUserVerify(DWORD dwSessionID, char* pPacket);
  bool OnReqRemainTime(DWORD dwSessionID, char* pPacket);
  bool OnDisconnectUserWithCount(DWORD dwSessionID, char* pPacket);
  bool OnMaxUserCount(DWORD dwSessionID, char* pPacket);
  bool OnUserCount(DWORD dwSessionID, char* pPacket);
  void UpdateUserCount(int nServerID, int nUserCount);
  bool OnPacket2908(DWORD dwSessionID, char* pPacket);
};
