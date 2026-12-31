#include "NAsyncWorkPtr.h"

#include "NAsyncWork.h"
#include "NRecycleObjectPoolMgr.h"

// OFFSET: 0x00445BF7
// FUNCTION: fn_01902
NAsyncWorkPtr::NAsyncWorkPtr(NAsyncWorkPtr&& in_Other) : m_pPoolMgr(in_Other.m_pPoolMgr), m_pWork(in_Other.m_pWork) {
  in_Other.m_pPoolMgr = NULL;
  in_Other.m_pWork = NULL;
}

// OFFSET: 0x00445C1D
// FUNCTION: fn_01903
NAsyncWorkPtr::NAsyncWorkPtr(NRecycleObjectPoolMgr* in_pPoolMgr, const std::string in_Name) : m_pPoolMgr(in_pPoolMgr), m_pWork(NULL) {
  if (m_pPoolMgr != NULL) {
    m_pWork = static_cast<NAsyncWork*>(m_pPoolMgr->Alloc(in_Name));
  }
}

// OFFSET: 0x00445C7D
// FUNCTION: fn_01904
NAsyncWorkPtr::~NAsyncWorkPtr() {
  if (m_pWork != NULL) {
    m_pPoolMgr->Free(m_pWork->GetName(), m_pWork);
    m_pWork = NULL;
  }
}
