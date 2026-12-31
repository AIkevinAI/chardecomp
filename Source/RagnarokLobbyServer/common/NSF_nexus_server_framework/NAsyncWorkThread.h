#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class NAsyncWorkRequestQueue;
class NAsyncWorkResponseQueue;

class NAsyncWorkThread : public NObject, public NInter, public NThread {
public:
  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;
  /* 0074 */ NAsyncWorkRequestQueue* m_pRequestQueue;
  /* 0078 */ NAsyncWorkResponseQueue* m_pResponseQueue;

  virtual ~NAsyncWorkThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  NAsyncWorkThread(NAsyncWorkRequestQueue* in_pRequestQueue, NAsyncWorkResponseQueue* in_pResponseQueue);
  bool Start();
  void Stop();
};
