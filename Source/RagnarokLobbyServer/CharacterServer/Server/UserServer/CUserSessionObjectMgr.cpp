#include "CUserSessionObjectMgr.h"

// OFFSET: 0x004237BA
// FUNCTION: fn_01077
template <>
NRecycleObjectPool<CUserSessionObject>::NRecycleObjectPool(const unsigned int in_MinSize) : m_MinSize(in_MinSize) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0042384E
// FUNCTION: fn_01079
template <>
NRecycleObjectPool<CUserSessionObject>::~NRecycleObjectPool() {
  for (std::list<NRecycleObject*>::iterator iter = m_ObjectList.begin(); iter != m_ObjectList.end(); ++iter) {
    if (*iter != NULL) {
      delete *iter;
    }
  }
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x0042391E
// FUNCTION: fn_01083
template <>
NRecycleObject* NRecycleObjectPool<CUserSessionObject>::Alloc() {
  NSyncObject sync(m_CS);

  CUserSessionObject* pObj = NULL;
  if (m_FreeQueue.size() < m_MinSize) {
    pObj = new (std::nothrow) CUserSessionObject();
    if (pObj == NULL) {
      return NULL;
    }
    m_ObjectList.push_back(pObj);
  } else {
    pObj = static_cast<CUserSessionObject*>(m_FreeQueue.front());
    m_FreeQueue.pop_front();
  }

  pObj->Reset();
  return pObj;
}

// OFFSET: 0x00423819
// FUNCTION: fn_01078
CUserSessionObjectMgr::CUserSessionObjectMgr(const unsigned int in_MinSize)
    : NRecycleObjectPool<CUserSessionObject>(in_MinSize), m_bOK(true) {}

// OFFSET: 0x004238BC
// FUNCTION: fn_01080
CUserSessionObjectMgr::~CUserSessionObjectMgr() {}

// OFFSET: 0x004239E0
// FUNCTION: fn_01085
CUserSessionObject* CUserSessionObjectMgr::Alloc() {
  return static_cast<CUserSessionObject*>(NRecycleObjectPool<CUserSessionObject>::Alloc());
}
