#pragma once

#include <winsock2.h>
#include <windows.h>

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class CZoneServerAcceptThread : public NThread, public NInter, public NObject {
public:
  /* 0038 */ unsigned int m_ServerID;
  /* 003C */ bool m_bOK;
  /* 0040 */ NMessageQueue m_MessageQueue;
  /* 0078 */ NIPAddr m_IPAddr;
  /* 0080 */ int m_Port;
  /* 0084 */ SOCKET m_Socket;

  virtual ~CZoneServerAcceptThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  CZoneServerAcceptThread(const unsigned int in_ServerID, const NIPAddr in_IPAddr, const int in_Port);
  bool Create();
  bool Start();
  void Stop();
};
