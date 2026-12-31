#pragma once

#include <winsock2.h>

#include "RagnarokLobbyServer/CharacterServer/Server/CServer.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"

#include <map>

class CUserServerAcceptThread;
class CUserSessionObject;
class CUserSessionObjectMgr;

class CUserServer : public CServer {
public:
  typedef std::map<__int64, CUserSessionObject*> SESSIONCONTAINER;

  static CUserServer* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0024 */ bool m_bOK;
  /* 0028 */ NMessageQueue m_MessageQueue;
  /* 0060 */ CUserServerAcceptThread* m_pAcceptThread;
  /* 0064 */ CUserSessionObjectMgr* m_pSessionObjectMgr;
  /* 0068 */ SESSIONCONTAINER m_SessionContainer;
  /* 0070 */ unsigned int m_UserCount;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CUserServer();
  virtual bool Start();
  virtual void Stop();
  virtual void Process();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  CUserServer(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize);
  bool Create(const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize);
  void Destroy();
  void ProcessMessage();
  void Accept(const SOCKET in_Socket, const unsigned long in_IP);
};

static_assert(sizeof(CUserServer) == 0x74, "");
static_assert(offsetof(CUserServer, m_SessionContainer) == 0x68, "");
