#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

#include <map>
#include <vector>

class CClientConnectThread : public NThread, public NInter, public NObject {
public:
  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;
  /* 0074 */ std::map<unsigned int, std::vector<unsigned int>> unknown_0074;

  virtual ~CClientConnectThread();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  bool Start();
};
