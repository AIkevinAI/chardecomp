#pragma once

#include "RagnarokLobbyServer/Network3/AsyncProcessMgr.h"
#include "RagnarokLobbyServer/Network3/Process.h"

class CUserSessionObject;

class CUserProcess : public CProcess, public CAsyncProcess {
public:
  /* 003C */ char unknown_003C[0x54];
  /* 0090 */ CUserSessionObject* m_pSession;

  CUserProcess();
  virtual ~CUserProcess();

  virtual void Slot08();
  virtual void Slot0C();
  virtual void OnOpen();
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize);
};

static_assert(sizeof(CUserProcess) == 0x94, "");
