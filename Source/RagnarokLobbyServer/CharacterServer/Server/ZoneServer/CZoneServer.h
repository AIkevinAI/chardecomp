#pragma once

#include "CZoneServerAcceptThread.h"
#include "CZoneSessionObjectMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Server/CServer.h"

#include <map>

class CZoneServer : public CServer {
public:
  typedef std::map<__int64, CZoneSessionObject*> SESSIONCONTAINER;

  static CZoneServer* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0024 */ bool m_bOK;
  /* 0028 */ NMessageQueue m_MessageQueue;
  /* 0060 */ CZoneServerAcceptThread* m_pAcceptThread;
  /* 0064 */ CZoneSessionObjectMgr* m_pSessionObjectMgr;
  /* 0068 */ SESSIONCONTAINER m_SessionContainer;
  /* 0070 */ unsigned int m_SessionCount;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CZoneServer();
  virtual bool Start();
  virtual void Stop();
  virtual void Process();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  CZoneServer(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize);
  void SendAll(const char* in_pBuf, const unsigned int in_Size);
  bool Create(const NIPAddr in_IPAddr, const int in_Port, const unsigned int in_MinSize);
  void Destroy();
  void ProcessMessage();
  void Accept(const SOCKET in_Socket, const unsigned long in_IP);
};
