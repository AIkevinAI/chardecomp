#pragma once

#include <winsock2.h>

#include "CAccountClientPacketHandler.h"
#include "RagnarokLobbyServer/CharacterServer/Client/CClient.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NScheduler.h"

class NStreamObject;

class CAccountClient : public CClient {
public:
  class lcProcessStep {
  public:
    enum enumStep {
      STEP_NONE = 0,
      STEP_CONNECT = 1,
      STEP_CLOSE_REQ = 2,
      STEP_WAIT_IOCP = 3,
      STEP_WAIT_CLOSE = 4,
    };

    /* 0004 */ enumStep m_Step;
    /* 0008 */ unsigned long m_Time;

    // OFFSET: 0x0041EF4C
    // FUNCTION: fn_00864
    virtual ~lcProcessStep() {}

    lcProcessStep();

    // INLINED
    void Set(const enumStep in_Step) {
      m_Step = in_Step;
      m_Time = timeGetTime();
    }
  };

  static CAccountClient* m_cpSelf;

  static bool CreateInstance(const NIPAddr in_IPAddr, const int in_Port);
  static void DestroyInstance();

  /* 0034 */ lcProcessStep m_ProcessStep;
  /* 0040 */ NScheduler<CAccountClient> m_Scheduler;
  /* 004C */ NMessageQueue m_MessageQueue;
  /* 0084 */ CAccountClientPacketHandler m_PacketHandler;
  /* 00E0 */ NStreamObject* m_pStreamObject;
  /* 00E4 */ bool m_bConnected;
  /* 00E5 */ bool m_bOK;
  /* 00E8 */ unsigned long m_LastSendTime;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CAccountClient();
  virtual void Process();
  virtual bool Send(const char* in_pBuf, const unsigned int in_Size);
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual void OnConnect(SOCKET in_hSocket);
  virtual void Reset();

  CAccountClient(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port);

  // INLINED
  bool isOK() const {
    return m_bOK;
  }

  bool AsyncSend(const char* in_pBuf, const unsigned int in_Size);
  void Destroy();
  bool Init();
  void ProcessClose();
  void ProcessMessage();
};

static_assert(offsetof(CAccountClient, m_bConnected) == 0xE4, "");
static_assert(sizeof(CAccountClient) == 0xEC, "");
