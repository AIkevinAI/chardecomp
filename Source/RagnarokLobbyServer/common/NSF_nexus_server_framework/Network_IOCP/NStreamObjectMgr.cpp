#include "NStreamObjectMgr.h"

#include "NStreamObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <new>

// GLOBAL: gl_00116
NStreamObjectMgr* NStreamObjectMgr::m_cpSelf = NULL;

// OFFSET: 0x0044664C
// FUNCTION: fn_01929
NStreamObjectMgr::NStreamObjectMgr() {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x0044668D
// FUNCTION: fn_01930
NStreamObjectMgr::~NStreamObjectMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004466E3
// FUNCTION: fn_01932
NStreamObject* NStreamObjectMgr::Alloc(const unsigned int in_RecvQueueSize, const unsigned int in_SendQueueSize) {
  NSyncObject sync(m_CS);
  NStreamObject* pStreamObject = NULL;
  if (m_FreeContainer.empty()) {
    pStreamObject = new (std::nothrow) NStreamObject(in_RecvQueueSize, in_SendQueueSize);
    if (pStreamObject == NULL) {
      return NULL;
    }
  } else {
    pStreamObject = m_FreeContainer.front();
    m_FreeContainer.pop_front();
  }
  pStreamObject->Reset();
  return pStreamObject;
}

// OFFSET: 0x00446771
// FUNCTION: fn_01933
bool NStreamObjectMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) NStreamObjectMgr();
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

// OFFSET: 0x004467DB
// FUNCTION: fn_01934
void NStreamObjectMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x004467F3
// FUNCTION: fn_01935
void NStreamObjectMgr::Free(NStreamObject* in_pStreamObject) {
  NSyncObject sync(m_CS);
  if (in_pStreamObject != NULL) {
    m_FreeContainer.push_back(in_pStreamObject);
  }
}
