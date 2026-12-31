#pragma once

#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"

#include <windows.h>

#include <list>

class CAsyncProcess {
public:
  virtual bool ProcessPacket(DWORD dwSessionID, char* pPacket, WORD wPacketType, int nPacketSize) = 0;
};

struct ASYNCPACKET {
  /* 0000 */ char packet[1024];
  /* 0400 */ DWORD dwSessionID;
  /* 0404 */ CAsyncProcess* pProcessPtr;
  /* 0408 */ WORD wPacketType;
  /* 040C */ int nPacketSize;
};

class CCritSec {
public:
  /* 0000 */ CRITICAL_SECTION m_cs;

  // INLINED
  CCritSec() {
    InitializeCriticalSectionAndSpinCount(&m_cs, 2000);
  }

  // INLINED
  ~CCritSec() {
    DeleteCriticalSection(&m_cs);
  }

  // INLINED
  void Enter() {
    EnterCriticalSection(&m_cs);
  }

  // INLINED
  void Leave() {
    LeaveCriticalSection(&m_cs);
  }
};

template <typename T>
class CMemPool {
public:
  struct NODE {
    /* 0000 */ T* pData;
    /* 0004 */ NODE* pNext;
    /* 0008 */ bool bUsed;
  };

  /* 0000 */ CCritSec m_cs;
  /* 0018 */ int m_nTotalCount;
  /* 001C */ int m_nUsedCount;
  /* 0020 */ NODE* m_pFreeList;
  /* 0024 */ NODE* m_pNodePool;
  /* 0028 */ T* m_pDataPool;
  /* 002C */ T* m_pMinAddr;
  /* 0030 */ T* m_pMaxAddr;

  CMemPool();
  ~CMemPool();
  bool Create(int nCount);
  void Reset();
  T* Allocate();
  bool Free(T* p);
};

// OFFSET: 0x00458957
// FUNCTION: fn_02553
template <typename T>
CMemPool<T>::CMemPool() {
  m_nUsedCount = 0;
  m_nTotalCount = 0;
  m_pFreeList = NULL;
  m_pMinAddr = NULL;
  m_pMaxAddr = NULL;
  m_pNodePool = NULL;
  m_pDataPool = NULL;
}

// OFFSET: 0x00458A05
// FUNCTION: fn_02556
template <typename T>
CMemPool<T>::~CMemPool() {
  Reset();
}

// OFFSET: 0x00458AEB
// FUNCTION: fn_02560
template <typename T>
bool CMemPool<T>::Create(int nCount) {
  if (nCount < 1 || nCount > 2100000000) {
    return false;
  }

  Reset();
  m_cs.Enter();
  m_pFreeList = NULL;
  m_nTotalCount = nCount;
  m_pNodePool = new NODE[nCount];
  if (m_pNodePool == NULL) {
    m_cs.Leave();
    return false;
  }

  m_pDataPool = new T[nCount];
  if (m_pDataPool == NULL) {
    m_cs.Leave();
    return false;
  }

  m_pMinAddr = m_pDataPool;
  m_pMaxAddr = &m_pDataPool[nCount - 1];
  memset(m_pNodePool, 0, sizeof(NODE) * nCount);
  int i = nCount;
  do {
    --i;
    m_pNodePool[i].bUsed = false;
    m_pNodePool[i].pData = &m_pDataPool[i];
    m_pNodePool[i].pNext = m_pFreeList;
    m_pFreeList = &m_pNodePool[i];
  } while (i != 0);
  m_cs.Leave();
  return true;
}

// OFFSET: 0x00458D06
// FUNCTION: fn_02562
template <typename T>
void CMemPool<T>::Reset() {
  m_cs.Enter();
  if (m_pNodePool != NULL) {
    delete[] m_pNodePool;
    m_pNodePool = NULL;
  }
  if (m_pDataPool != NULL) {
    delete[] m_pDataPool;
    m_pDataPool = NULL;
  }
  m_nUsedCount = 0;
  m_nTotalCount = 0;
  m_pFreeList = NULL;
  m_pMinAddr = NULL;
  m_pMaxAddr = NULL;
  m_cs.Leave();
}

// OFFSET: 0x0041275C
// FUNCTION: fn_00593
template <typename T>
T* CMemPool<T>::Allocate() {
  m_cs.Enter();
  NODE* pNode = m_pFreeList;
  T* pData = NULL;
  if (pNode != NULL) {
    if (pNode->bUsed) {
      CCriticalErrorLog::m_cpSelf->WriteFmt(
        "f:\\taiwan\\20200205(episode171_indoor)\\ragnaroklobbyserver\\network3\\../common/mempool.h", 175, "already allocated - %s", __FUNCTION__);
    }
    NODE* pNext = pNode->pNext;
    pData = pNode->pData;
    pNode->bUsed = true;
    ++m_nUsedCount;
    m_pFreeList = pNext;
  }
  m_cs.Leave();
  return pData;
}

// OFFSET: 0x00458DD6
// FUNCTION: fn_02564
template <typename T>
bool CMemPool<T>::Free(T* p) {
  m_cs.Enter();
  if (p < m_pMinAddr || p > m_pMaxAddr) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "f:\\taiwan\\20200205(episode171_indoor)\\ragnaroklobbyserver\\network3\\../common/mempool.h", 195, "out of range - %s", __FUNCTION__);
    m_cs.Leave();
    return false;
  }

  DWORD dwOffset = reinterpret_cast<DWORD>(p) - reinterpret_cast<DWORD>(m_pDataPool);
  DWORD dwPos = dwOffset / sizeof(T);
  if (dwPos * sizeof(T) != dwOffset) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "f:\\taiwan\\20200205(episode171_indoor)\\ragnaroklobbyserver\\network3\\../common/mempool.h", 209, "invalid pos - %s", __FUNCTION__);
    m_cs.Leave();
    return false;
  }

  if (!m_pNodePool[dwPos].bUsed) {
    CCriticalErrorLog::m_cpSelf->WriteFmt(
      "f:\\taiwan\\20200205(episode171_indoor)\\ragnaroklobbyserver\\network3\\../common/mempool.h", 219, "already free - %s", __FUNCTION__);
    m_cs.Leave();
    return false;
  }

  m_pNodePool[dwPos].bUsed = false;
  m_pNodePool[dwPos].pNext = m_pFreeList;
  m_pFreeList = &m_pNodePool[dwPos];
  --m_nUsedCount;
  m_cs.Leave();
  return true;
}

class CAsyncProcessMgr {
public:
  class CPacketList : public std::list<ASYNCPACKET*> {};

  struct PACKET_QUEUE {
    /* 0000 */ CCritSec m_cs;
    /* 0018 */ CPacketList m_list;
  };

  /* 0000 */ PACKET_QUEUE* m_pPacketQueue;
  /* 0004 */ CMemPool<ASYNCPACKET> m_async_packet_pool;
  /* 0038 */ int m_nThreadNum;
  /* 003C */ bool m_bProcessPermit;

  CAsyncProcessMgr();
  ~CAsyncProcessMgr();
  bool Create(int nThreadNum, int nPacketPoolCount);
  void Destroy();
  void ProcessThread(void* lpParam);
  bool PushPacket(ASYNCPACKET* pPacket, DWORD dwIndex);
};
