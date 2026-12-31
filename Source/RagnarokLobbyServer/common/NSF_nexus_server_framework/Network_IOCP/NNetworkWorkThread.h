#pragma once

#include <winsock2.h>
#include <windows.h>

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class NNetworkWorkThread : public NThread, public NInter, public NObject {
public:
  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;

  virtual ~NNetworkWorkThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  NNetworkWorkThread();

  bool Start();
  void Stop();
};
