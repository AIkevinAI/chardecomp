#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <winsock2.h>

class CClient : public NInter, public NObject {
public:
  /* 000C */ char unknown_000C[0x24];
  /* 0030 */ int m_DisconnectReqCnt;

  virtual ~CClient();
  virtual void Process() = 0;
  virtual bool Send(const char* in_pBuf, const unsigned int in_Size) = 0;
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual int GetField30();
  virtual void Slot18(SOCKET in_hSocket) = 0;
  virtual void Reset() = 0;
};
