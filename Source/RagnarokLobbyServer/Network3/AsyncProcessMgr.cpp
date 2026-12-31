#include "AsyncProcessMgr.h"

#include <errno.h>
#include <process.h>

class CProcess {
public:
  virtual ~CProcess() = 0;
  virtual bool CloseOuter(DWORD dwSessionID, DWORD dwTime) = 0;
};

template <typename T>
struct MEMBER_THREAD_PARAM {
  /* 0000 */ T* pInstance;
  /* 0004 */ void (T::*pFunc)(void*);
  /* 0008 */ void* pParam;
};

// OFFSET: 0x0045901D
// FUNCTION: fn_02567
template <typename T>
unsigned int __stdcall MemberThreadProc(void* lpParam) {
  MEMBER_THREAD_PARAM<T> param = *static_cast<MEMBER_THREAD_PARAM<T>*>(lpParam);
  delete static_cast<MEMBER_THREAD_PARAM<T>*>(lpParam);
  (param.pInstance->*param.pFunc)(param.pParam);
  return 0;
}

// OFFSET: 0x00458926
// FUNCTION: fn_02552
template <typename T>
uintptr_t CreateMemberThread(T* pInstance, void (T::*pFunc)(void*), void* pParam) {
  MEMBER_THREAD_PARAM<T>* p = new MEMBER_THREAD_PARAM<T>;
  p->pInstance = pInstance;
  p->pFunc = pFunc;
  p->pParam = pParam;
  return _beginthreadex(NULL, 0, MemberThreadProc<T>, p, 0, NULL);
}

// OFFSET: 0x0045899A
// FUNCTION: fn_02554
CAsyncProcessMgr::CAsyncProcessMgr() {
  m_pPacketQueue = NULL;
  m_nThreadNum = 0;
  m_bProcessPermit = true;
}

// OFFSET: 0x00458A30
// FUNCTION: fn_02557
CAsyncProcessMgr::~CAsyncProcessMgr() {
  Destroy();
  if (m_pPacketQueue != NULL) {
    delete[] m_pPacketQueue;
    m_pPacketQueue = NULL;
  }
}

// OFFSET: 0x00458BD0
// FUNCTION: fn_02561
bool CAsyncProcessMgr::Create(int nThreadNum, int nPacketPoolCount) {
  if (m_nThreadNum > 0) {
    return false;
  }

  if (nThreadNum <= 0) {
    return false;
  }

  m_pPacketQueue = new PACKET_QUEUE[nThreadNum];
  if (m_pPacketQueue == NULL) {
    return false;
  }

  if (!m_async_packet_pool.Create(nPacketPoolCount)) {
    CCriticalErrorLog::m_cpSelf->WriteFmt("AsyncProcessMgr.cpp", 50, "%s - m_async_packet_pool creation failed", "CAsyncProcessMgr::Create");
    return false;
  }

  m_bProcessPermit = true;

  for (int i = 0; i < nThreadNum; ++i) {
    if (CreateMemberThread<CAsyncProcessMgr>(this, &CAsyncProcessMgr::ProcessThread, reinterpret_cast<void*>(i)) == static_cast<uintptr_t>(-1)) {
      if (errno == EAGAIN) {
        CCriticalErrorLog* pLog = CCriticalErrorLog::m_cpSelf;
        pLog->WriteFmt("AsyncProcessMgr.cpp", 64, "CreateMemberThread< CAsyncProcessMgr > ProcessThread fail! errno EAGAIN(%d)", errno);
      } else if (errno == EINVAL) {
        CCriticalErrorLog* pLog = CCriticalErrorLog::m_cpSelf;
        pLog->WriteFmt("AsyncProcessMgr.cpp", 70, "CreateMemberThread< CAsyncProcessMgr > ProcessThread fail! errno EINVAL(%d)", errno);
      } else {
        CCriticalErrorLog* pLog = CCriticalErrorLog::m_cpSelf;
        pLog->WriteFmt("AsyncProcessMgr.cpp", 76, "CreateMemberThread< CAsyncProcessMgr > ProcessThread fail! errno %d", errno);
      }
      return false;
    }
  }

  m_nThreadNum = nThreadNum;
  return true;
}

// OFFSET: 0x00458D4E
// FUNCTION: fn_02563
void CAsyncProcessMgr::Destroy() {
  m_bProcessPermit = false;
  Sleep(500);
  if (m_pPacketQueue == NULL) {
    return;
  }

  for (int i = 0; i < m_nThreadNum; ++i) {
    m_pPacketQueue[i].m_cs.Enter();
    while (!m_pPacketQueue[i].m_list.empty()) {
      ASYNCPACKET* pPacket = m_pPacketQueue[i].m_list.front();
      m_pPacketQueue[i].m_list.pop_front();
      m_async_packet_pool.Free(pPacket);
    }
    m_pPacketQueue[i].m_cs.Leave();
  }
}

// OFFSET: 0x00458E92
// FUNCTION: fn_02565
void CAsyncProcessMgr::ProcessThread(void* lpParam) {
  int nIndex = reinterpret_cast<int>(lpParam);
  while (m_bProcessPermit) {
    m_pPacketQueue[nIndex].m_cs.Enter();
    int nCount = static_cast<int>(m_pPacketQueue[nIndex].m_list.size());
    m_pPacketQueue[nIndex].m_cs.Leave();

    for (int i = 0; i < nCount; ++i) {
      if (!m_bProcessPermit) {
        break;
      }

      m_pPacketQueue[nIndex].m_cs.Enter();
      if (m_pPacketQueue[nIndex].m_list.empty()) {
        m_pPacketQueue[nIndex].m_cs.Leave();
        break;
      }
      ASYNCPACKET* pPacket = m_pPacketQueue[nIndex].m_list.front();
      m_pPacketQueue[nIndex].m_list.pop_front();
      m_pPacketQueue[nIndex].m_cs.Leave();

      if (!pPacket->pProcessPtr->ProcessPacket(pPacket->dwSessionID, pPacket->packet, pPacket->wPacketType, pPacket->nPacketSize)) {
        CProcess* pProcess = dynamic_cast<CProcess*>(pPacket->pProcessPtr);
        if (pProcess != NULL) {
          pProcess->CloseOuter(pPacket->dwSessionID, 0);
        }
      }

      m_async_packet_pool.Free(pPacket);
    }

    Sleep(1);
  }

  CCriticalErrorLog::m_cpSelf->WriteFmt("AsyncProcessMgr.cpp", 176, "%s out", "CAsyncProcessMgr::ProcessThread");
}

// OFFSET: 0x00458FCB
// FUNCTION: fn_02566
bool CAsyncProcessMgr::PushPacket(ASYNCPACKET* pPacket, DWORD dwIndex) {
  int nIndex = dwIndex % m_nThreadNum;
  if (m_nThreadNum <= 0) {
    return false;
  }

  if (m_pPacketQueue == NULL) {
    return false;
  }

  m_pPacketQueue[nIndex].m_cs.Enter();
  m_pPacketQueue[nIndex].m_list.push_back(pPacket);
  m_pPacketQueue[nIndex].m_cs.Leave();
  return true;
}
