#pragma once

#include <winsock2.h>
#include <windows.h>

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"

#include <map>
#include <vector>

class CClientConnectThread : public NThread, public NInter, public NObject {
public:
  static CClientConnectThread* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;
  /* 0074 */ std::map<unsigned int, std::vector<unsigned int>> m_ConnectParamMap;

  CClientConnectThread();
  virtual ~CClientConnectThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  void Connect(const unsigned int in_ClientID, const NIPAddr in_IPAddr, const int in_Port);
  bool Start();
  void Stop();
};
