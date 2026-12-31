#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NThread.h"

class NODBCSessionThread : public NObject, public NThread, public NInter {
public:
  typedef void (*ERRORCALLBACK)(const char* in_pSourceFileName, const int in_SourceLineNum, const char* in_pFmt, ...);

  enum enumMessage {
    MSG_THREAD_QUIT = 0x40000,
    MSG_CONNECT = 0x40001,
  };

  /* 0038 */ bool m_bOK;
  /* 003C */ NMessageQueue m_MessageQueue;
  /* 0074 */ ERRORCALLBACK m_pErrorCallBack;

  virtual ~NODBCSessionThread();
  virtual unsigned int ThreadFunction();
  virtual void PostThreadQuitMessage();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  NODBCSessionThread(ERRORCALLBACK in_pErrorCallBack);

  bool Start();
  void Stop();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};
