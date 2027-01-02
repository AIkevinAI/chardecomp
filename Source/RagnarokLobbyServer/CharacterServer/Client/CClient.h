#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <winsock2.h>

#include <string>

class CClient : public NInter, public NObject {
public:
  /* 000C */ const std::string m_Name;
  /* 0024 */ const NIPAddr m_IPAddr;
  /* 002C */ const int m_Port;
  /* 0030 */ int m_DisconnectReqCnt;

  CClient(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port);
  virtual ~CClient();
  virtual void Process() = 0;
  virtual bool Send(const char* in_pBuf, const unsigned int in_Size) = 0;
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual int GetDisconnectReqCnt();
  virtual void OnConnect(SOCKET in_hSocket) = 0;
  virtual void Reset() = 0;

  std::string GetIPAddr();
  std::string GetName();

  // INLINED
  int GetPort() const {
    return m_Port;
  }
};
