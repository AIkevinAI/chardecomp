#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <string>
#include <unordered_map>

class CClient;

class CClientMgr : public NInter, public NObject {
public:
  typedef std::unordered_map<std::string, CClient*> CLIENTCONTAINER;

  static CClientMgr* m_cpSelf;

  /* 000C */ bool m_bOK;
  /* 0010 */ NMessageQueue m_MessageQueue;
  /* 0048 */ CLIENTCONTAINER m_ClientContainer;

  void Process();
  bool Start();
  void Stop();
};
