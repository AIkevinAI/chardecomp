#pragma once

#include "CClient.h"
#include "RagnarokLobbyServer/CharacterServer/Server/UserServer/CUserSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

#include <hash_map>
#include <string>

class CClientMgr : public NInter, public NObject {
public:
  typedef stdext::hash_map<std::string, CClient*> CLIENTCONTAINER;

  static CClientMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CClientMgr();

  /* 000C */ bool m_bOK;
  /* 0010 */ NMessageQueue m_MessageQueue;
  /* 0048 */ CLIENTCONTAINER m_ClientContainer;
  /* 0068 */ NScheduler<CClientMgr> m_Scheduler;

  CClientMgr();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  bool Create();
  void Destroy();
  CClient* GetClient(const unsigned int in_ClientID);
  bool Insert(CClient* in_pClient);
  void ProcessMessage();
  void OnConnectFail(const unsigned int in_ClientID);
  void OnCreateSocketFail(const unsigned int in_ClientID);
  void OnConnect(const unsigned int in_ClientID, const SOCKET in_hSocket);
  void OnRequestConnect(const unsigned int in_ClientID);
  void Process();
  bool Start();
  void Stop();
};
