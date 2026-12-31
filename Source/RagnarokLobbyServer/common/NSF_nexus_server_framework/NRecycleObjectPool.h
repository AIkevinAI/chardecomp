#pragma once

#include <windows.h>

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObjectPoolMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <algorithm>
#include <deque>
#include <list>
#include <new>

template <typename T>
class NRecycleObjectPool : public NRecycleObjectPoolInter {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ std::deque<NRecycleObject*> m_FreeQueue;
  /* 001C */ std::list<NRecycleObject*> m_ObjectList;
  /* 0024 */ const unsigned int m_MinSize;
  /* 0028 */ CRITICAL_SECTION m_CS;

  virtual NRecycleObject* Alloc();
  virtual void Free(NRecycleObject* in_pObject);
  virtual ~NRecycleObjectPool();

  NRecycleObjectPool(const unsigned int in_MinSize);
};

// OFFSET: 0x0041DC27
// FUNCTION: fn_00800
// OFFSET: 0x0042502C
// FUNCTION: fn_01154
template <typename T>
NRecycleObjectPool<T>::NRecycleObjectPool(const unsigned int in_MinSize) : m_MinSize(in_MinSize) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0041DCF2
// FUNCTION: fn_00803
// OFFSET: 0x004250C0
// FUNCTION: fn_01156
template <typename T>
NRecycleObjectPool<T>::~NRecycleObjectPool() {
  for (std::list<NRecycleObject*>::iterator iter = m_ObjectList.begin(); iter != m_ObjectList.end(); ++iter) {
    if (*iter != NULL) {
      delete *iter;
    }
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0041DE59
// FUNCTION: fn_00810
// OFFSET: 0x00425190
// FUNCTION: fn_01160
template <typename T>
NRecycleObject* NRecycleObjectPool<T>::Alloc() {
  NSyncObject sync(m_CS);

  T* pObj = NULL;
  if (m_FreeQueue.size() < m_MinSize) {
    pObj = new (std::nothrow) T();
    if (pObj == NULL) {
      return NULL;
    }
    m_ObjectList.push_back(pObj);
  } else {
    pObj = static_cast<T*>(m_FreeQueue.front());
    m_FreeQueue.pop_front();
  }

  pObj->Reset();
  return pObj;
}

// OFFSET: 0x00425262
// FUNCTION: fn_01163
template <typename T>
void NRecycleObjectPool<T>::Free(NRecycleObject* in_pObject) {
  NSyncObject sync(m_CS);

  if (in_pObject == NULL) {
    return;
  }

  if (std::find(m_ObjectList.begin(), m_ObjectList.end(), in_pObject) == m_ObjectList.end()) {
    return;
  }

  m_FreeQueue.push_back(in_pObject);
}
