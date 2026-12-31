#pragma once

#include <winsock2.h>

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class CUserServerAcceptThread : public NThread, public NInter, public NObject {
public:
  enum {
    MSG_ACCEPT = 0x670000,
    MSG_THREAD_QUIT = 0x680000,
  };

  /* 0038 */ const unsigned int m_ParentObj;
  /* 003C */ bool m_bOK;
  /* 0040 */ NMessageQueue m_MessageQueue;
  /* 0078 */ const NIPAddr m_IPAddr;
  /* 0080 */ const int m_Port;
  /* 0084 */ SOCKET m_ListenSocket;

  virtual ~CUserServerAcceptThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  CUserServerAcceptThread(const unsigned int in_ParentObj, const NIPAddr in_IPAddr, const int in_Port);
  bool Create();
  bool Start();
  void End();
};
