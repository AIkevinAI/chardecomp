#pragma once

#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"

class CAccountClient;

class CAccountProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ short m_BeforePKT;
  /* 0040 */ int m_BeforePKTRecvSize;
  /* 0044 */ int m_BeforePKTOrgSize;
  /* 0048 */ CAccountClient* m_pClient;

  CAccountProcess();
  virtual ~CAccountProcess();

  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual bool OnRecv(char* buffer, int* len);
  virtual bool OnConnect();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);

  bool ProcessPacket_CheckAccount(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_CheckServer(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_Disconnect(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_LimitInfo(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_LivingAccount(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_Logon(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_MoveServer(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_Relogon(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_ReturnServer(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_ack_LimitInfo(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_ack_LimitLevel(DWORD dwSessionID, char* pPacket);
  bool ProcessPacket_ack_RemainTime(DWORD dwSessionID, char* pPacket);
  void SetClient(CAccountClient* in_pClient);
};

static_assert(sizeof(CAccountProcess) == 0x4C, "");
