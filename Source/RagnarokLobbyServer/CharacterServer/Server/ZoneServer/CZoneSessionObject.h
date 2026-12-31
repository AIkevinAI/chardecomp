#pragma once

#include <winsock2.h>
#include <windows.h>

#include "CZoneSessionObjectPacketHandler.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include <memory>
#include <set>

template <typename T>
class NSchedulerTask {
public:
  /* 0004 */ unsigned int m_Identity;
  /* 0008 */ unsigned long m_Time;

  virtual bool operator()(T* in_pOwner) = 0;

  // INLINED
  virtual ~NSchedulerTask() {}

  // INLINED
  unsigned long GetTime() const {
    return m_Time;
  }
};

template <typename T>
class NScheduler {
public:
  class lcCompare {
  public:
    // INLINED
    bool operator()(const std::shared_ptr<NSchedulerTask<T> >& in_lhs, const std::shared_ptr<NSchedulerTask<T> >& in_rhs) const {
      return in_lhs->GetTime() < in_rhs->GetTime();
    }
  };

  typedef std::multiset<std::shared_ptr<NSchedulerTask<T> >, lcCompare> TASK_CONTAINER;
  typedef typename TASK_CONTAINER::iterator TASK_CONTAINER_ITER;

  /* 0004 */ TASK_CONTAINER m_TaskContainer;

  virtual ~NScheduler();

  NScheduler();
  void Insert(std::shared_ptr<NSchedulerTask<T> >& in_Task);
  bool Process(T* in_pOwner);

  // INLINED
  void Init() {
    m_TaskContainer.clear();
  }
};

// OFFSET: 0x00424957
// FUNCTION: fn_01127
template <typename T>
NScheduler<T>::NScheduler() {}

// OFFSET: 0x00424A96
// FUNCTION: fn_01131
template <typename T>
NScheduler<T>::~NScheduler() {
  m_TaskContainer.clear();
}

class CZoneSessionObject : public NInter, public NRecycleObject, public NObject {
public:
  class lcProcessStep {
  public:
    enum enumStep {
      STEP_NONE = 0,
      STEP_CONNECT = 1,
      STEP_DISCONNECT_1 = 2,
      STEP_DISCONNECT_2 = 3,
      STEP_DISCONNECT_3 = 4,
    };

    /* 0004 */ enumStep m_Step;
    /* 0008 */ unsigned long m_Time;

    // OFFSET: 0x00424B93
    // FUNCTION: fn_01133
    virtual ~lcProcessStep() {}

    lcProcessStep();

    // INLINED
    void Set(const enumStep in_Step) {
      m_Step = in_Step;
      m_Time = timeGetTime();
    }
  };

  /* 0028 */ lcProcessStep m_ProcessStep;
  /* 0034 */ CZoneSessionObjectPacketHandler m_PacketHandler;
  /* 0090 */ NStreamObject* m_pStreamObject;
  /* 0094 */ NScheduler<CZoneSessionObject> m_Scheduler;
  /* 00A0 */ NMessageQueue m_MessageQueue;
  /* 00D8 */ NIPAddr m_IPAddr;
  /* 00E0 */ int m_DisconnectReqCnt;
  /* 00E4 */ unsigned long m_DisconnectTime;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CZoneSessionObject();
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);

  // INLINED
  virtual int GetDisconnectReqCnt() {
    return m_DisconnectReqCnt;
  }

  virtual void Reset();

  CZoneSessionObject();
  const NIPAddr GetIPAddr() const;
  void Init(NStreamObject* in_pStreamObject, const unsigned long in_IP);
  bool Process();
  void ProcessClose();
  void ProcessMessage();
  bool Send(const char* in_pBuf, const unsigned int in_Size);
};
