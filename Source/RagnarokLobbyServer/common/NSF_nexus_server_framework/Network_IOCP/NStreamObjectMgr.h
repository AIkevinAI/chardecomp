#pragma once

#include <winsock2.h>
#include <windows.h>

#include <list>

class NStreamObject;

class NStreamObjectMgr {
public:
  static NStreamObjectMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ std::list<NStreamObject*> m_FreeContainer;
  /* 0010 */ CRITICAL_SECTION m_CS;

  NStreamObjectMgr();
  virtual ~NStreamObjectMgr();

  NStreamObject* Alloc(const unsigned int in_RecvQueueSize, const unsigned int in_SendQueueSize);
  void Free(NStreamObject* in_pStreamObject);
};
