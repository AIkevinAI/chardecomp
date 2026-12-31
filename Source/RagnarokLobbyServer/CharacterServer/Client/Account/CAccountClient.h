#pragma once

#include "RagnarokLobbyServer/CharacterServer/Client/CClient.h"

class CAccountClient : public CClient {
public:
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CAccountClient();
  virtual void Process();
  virtual bool Send(const char* in_pBuf, const unsigned int in_Size);
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual void Slot18(SOCKET in_hSocket);
  virtual void Reset();
};
