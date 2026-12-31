#include "NMessageMgr.h"

#include "NInter.h"
#include "NSyncObject.h"

#include <new>

// GLOBAL: gl_00002
NMessageMgr* NMessageMgr::m_cpSelf = NULL;

// OFFSET: 0x00434423
// FUNCTION: fn_01729
NMessageMgr::NMessageMgr() {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00434464
// FUNCTION: fn_01730
NMessageMgr::~NMessageMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004344C1
// FUNCTION: fn_01732
bool NMessageMgr::CreateInstance() {
  m_cpSelf = new (std::nothrow) NMessageMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x00434522
// FUNCTION: fn_01733
void NMessageMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0043453A
// FUNCTION: fn_01734
bool NMessageMgr::Insert(const unsigned int in_hID, NInter* in_cpInter) {
  NSyncObject sync(m_CS);
  return m_ObjContainer.insert(std::make_pair(in_hID, in_cpInter)).second;
}

// OFFSET: 0x0043458D
// FUNCTION: fn_01735
bool NMessageMgr::Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  NSyncObject sync(m_CS);
  bool result = false;
  OBJCONTAINER::const_iterator iter = m_ObjContainer.find(in_ToInter);
  if (iter != m_ObjContainer.end()) {
    iter->second->Receive(in_Msg, in_wParam, in_lParam);
    result = true;
  }
  return result;
}

// OFFSET: 0x004345EB
// FUNCTION: fn_01736
void NMessageMgr::Remove(const unsigned int in_hID, NInter* in_cpInter) {
  NSyncObject sync(m_CS);
  OBJCONTAINER::const_iterator iter = m_ObjContainer.find(in_hID);
  if (iter != m_ObjContainer.end() && iter->second == in_cpInter) {
    m_ObjContainer.erase(iter);
  }
}
