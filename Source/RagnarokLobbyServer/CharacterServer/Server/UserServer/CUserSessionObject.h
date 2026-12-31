#pragma once

#include <windows.h>

#include <memory>
#include <set>

#include "CUserSessionObjectPacketHandler.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class NStreamObject;

class CSessionIdentityKeyGenerator {
public:
  /* 0004 */ unsigned int m_Key;

  // INLINED
  virtual ~CSessionIdentityKeyGenerator() {}

  unsigned int operator()();
};

template <typename T>
class NSchedulerTask {
public:
  /* 0004 */ unsigned int m_Identity;
  /* 0008 */ unsigned long m_Time;

  virtual bool operator()(T* in_cpOwner) = 0;

  // INLINED
  virtual ~NSchedulerTask() {}

  // INLINED
  __forceinline unsigned long GetTime() const {
    return m_Time;
  }
};

template <typename T>
class NScheduler {
public:
  class lcTaskCompare {
  public:
    // INLINED
    bool operator()(const std::tr1::shared_ptr<NSchedulerTask<T> >& in_lhs, const std::tr1::shared_ptr<NSchedulerTask<T> >& in_rhs) const {
      return in_lhs->GetTime() < in_rhs->GetTime();
    }
  };

  typedef std::multiset<std::tr1::shared_ptr<NSchedulerTask<T> >, lcTaskCompare> TASKCONTAINER;

  /* 0004 */ TASKCONTAINER m_Tasks;

  virtual ~NScheduler();

  NScheduler();
  void Insert(std::tr1::shared_ptr<NSchedulerTask<T> >& in_Task);
  bool Process(T* in_cpOwner);
};

// OFFSET: 0x00422DBC
// FUNCTION: fn_01046
template <typename T>
NScheduler<T>::NScheduler() {}

// OFFSET: 0x00422EE6
// FUNCTION: fn_01049
template <typename T>
NScheduler<T>::~NScheduler() {
  m_Tasks.clear();
}

// OFFSET: 0x00423158
// FUNCTION: fn_01063
template <typename T>
void NScheduler<T>::Insert(std::tr1::shared_ptr<NSchedulerTask<T> >& in_Task) {
  if (in_Task.get() != NULL) {
    m_Tasks.insert(in_Task);
  }
}

// OFFSET: 0x00423265
// FUNCTION: fn_01066
template <typename T>
bool NScheduler<T>::Process(T* in_cpOwner) {
  typename TASKCONTAINER::iterator iter = m_Tasks.begin();
  if (iter == m_Tasks.end()) {
    return false;
  }

  std::tr1::shared_ptr<NSchedulerTask<T> > Task = *iter;
  if (Task->GetTime() > timeGetTime()) {
    return false;
  }

  m_Tasks.erase(iter);
  if (!(*Task)(in_cpOwner)) {
    this->Insert(Task);
  }
  return true;
}

class CUserSessionObject : public NInter, public NRecycleObject, public NObject {
public:
  enum {
    MSG_CLOSE = 0x20000,
  };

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

    // OFFSET: 0x00422FD7
    // FUNCTION: fn_01051
    virtual ~lcProcessStep() {}

    lcProcessStep();
  };

  /* 0028 */ lcProcessStep m_ProcessStep;
  /* 0034 */ int unknown_0034;
  /* 0038 */ CUserSessionObjectPacketHandler m_PacketHandler;
  /* 00D8 */ NStreamObject* m_pStreamObject;
  /* 00DC */ NScheduler<CUserSessionObject> m_Scheduler;
  /* 00E8 */ NMessageQueue m_MessageQueue;
  /* 0120 */ NIPAddr m_IPAddr;
  /* 0128 */ int m_DisconnectReqCnt;
  /* 012C */ unsigned long m_DisconnectTime;
  /* 0130 */ int m_DisconnectType;
  /* 0134 */ unsigned int m_SessionIdentityKey;
  /* 0138 */ bool unknown_0138;

  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  virtual ~CUserSessionObject();
  virtual void AddDisconnectReqCnt(const char* in_pFileName, const int in_Line);
  virtual int GetDisconnectReqCnt();
  virtual void Reset();

  CUserSessionObject();
  const NIPAddr GetIPAddr() const;
  void Open(NStreamObject* in_pStreamObject, const unsigned long in_IPAddr);
  bool Process();
  void ProcessClose();
  void ProcessMessage();
  void RefuseEnter(const unsigned long in_AID, const unsigned char in_ErrorCode);
  bool Send(const char* in_pBuf, const unsigned int in_Size);
  void SetDisconnectTime(const unsigned long in_Time, const int in_Type);
};
