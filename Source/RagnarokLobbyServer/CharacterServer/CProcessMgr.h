#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

#include <string>
#include <tuple>

class CProcessMgr : public NThread, public NInter, public NObject {
public:
  enum {
    MSG_THREAD_QUIT = 0x640000,
  };

  static CProcessMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;

  virtual ~CProcessMgr();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  CProcessMgr();
  void Shutdown();
  bool Start();
  std::tuple<bool, std::string, std::string, int> Startup();
  void Stop();
};
