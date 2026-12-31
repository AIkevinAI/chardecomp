#include "CAccountClientPacketLengthMgr.h"

#include <new>

// GLOBAL: gl_00052
CAccountClientPacketLengthMgr* CAccountClientPacketLengthMgr::m_cpSelf = NULL;

// OFFSET: 0x0041FD0B
// FUNCTION: fn_00912
CAccountClientPacketLengthMgr::CAccountClientPacketLengthMgr() {
  m_bOK = true;
}

// OFFSET: 0x0041FD47
// FUNCTION: fn_00913
CAccountClientPacketLengthMgr::~CAccountClientPacketLengthMgr() {}

// OFFSET: 0x0041FD94
// FUNCTION: fn_00915
bool CAccountClientPacketLengthMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAccountClientPacketLengthMgr();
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

// OFFSET: 0x0041FDFE
// FUNCTION: fn_03467
void CAccountClientPacketLengthMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

namespace {
struct TreeNodeBase {
  /* 0000 */ TreeNodeBase* m_Left;
  /* 0004 */ TreeNodeBase* m_Parent;
  /* 0008 */ TreeNodeBase* m_Right;
  /* 000C */ unsigned char m_Color;
  /* 000D */ unsigned char m_Isnil;
};

struct TreeBase {
  /* 0000 */ TreeNodeBase* m_Myhead;
  /* 0004 */ unsigned int m_Mysize;

  void Lrotate(TreeNodeBase* where);
};

// OFFSET: 0x0041FE16
// FUNCTION: fn_00916
void TreeBase::Lrotate(TreeNodeBase* where) {
  TreeNodeBase* pnode = where->m_Right;
  where->m_Right = pnode->m_Left;
  if (!pnode->m_Left->m_Isnil) {
    pnode->m_Left->m_Parent = where;
  }
  pnode->m_Parent = where->m_Parent;
  if (where == m_Myhead->m_Parent) {
    m_Myhead->m_Parent = pnode;
  } else if (where == where->m_Parent->m_Left) {
    where->m_Parent->m_Left = pnode;
  } else {
    where->m_Parent->m_Right = pnode;
  }
  pnode->m_Left = where;
  where->m_Parent = pnode;
}
}
