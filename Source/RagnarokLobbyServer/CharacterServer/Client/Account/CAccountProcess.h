#pragma once

#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"

class CAccountClient;

class CAccountProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ unsigned short unknown_003C;
  /* 0040 */ int unknown_0040;
  /* 0044 */ int unknown_0044;
  /* 0048 */ CAccountClient* m_pClient;

  CAccountProcess();
  virtual ~CAccountProcess();

  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual void Slot0C();
  virtual void OnOpen();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);
};

static_assert(sizeof(CAccountProcess) == 0x4C, "");
