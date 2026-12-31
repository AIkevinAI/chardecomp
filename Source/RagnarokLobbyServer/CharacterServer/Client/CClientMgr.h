#pragma once

#include "CClient.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <string>
#include <unordered_map>

class CClientMgr : public NInter, public NObject {
public:
  typedef std::unordered_map<std::string, CClient*> CLIENTCONTAINER;

  static CClientMgr* m_cpSelf;

  static void DestroyInstance();

  /* 000C */ bool m_bOK;
  /* 0010 */ NMessageQueue m_MessageQueue;
  /* 0048 */ CLIENTCONTAINER m_ClientContainer;

  CClient* GetClient(const unsigned int in_ClientID);
  void OnConnect(const unsigned int in_ClientID, const SOCKET in_hSocket);
  void Process();
  bool Start();
  void Stop();
};
