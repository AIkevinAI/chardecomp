#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class NAsyncWorkThread : public NObject, public NInter, public NThread {
public:
  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;

  virtual ~NAsyncWorkThread();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  bool Start();
  void Stop();
};
