#pragma once

#include "CServer.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <hash_map>
#include <string>

class CServerMgr : public NInter, public NObject {
public:
  typedef stdext::hash_map<std::string, CServer*> SERVERCONTAINER;

  static CServerMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CServerMgr();

  /* 000C */ bool m_bOK;
  /* 0010 */ NMessageQueue m_MessageQueue;
  /* 0048 */ SERVERCONTAINER m_ServerContainer;

  CServerMgr();
  bool Create();
  bool Insert(CServer* in_pServer);
  void Process();
  void Destroy();
  bool Start();
  void Stop();
};
