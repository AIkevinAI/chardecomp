#pragma once

#include <windows.h>

#include <map>

class NInter;

class NMessageMgr {
public:
  typedef std::map<unsigned int, NInter*> OBJCONTAINER;

  static NMessageMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ CRITICAL_SECTION m_CS;
  /* 001C */ bool m_bOK;
  /* 0020 */ OBJCONTAINER m_ObjContainer;

  NMessageMgr();
  virtual ~NMessageMgr();

  bool Insert(const unsigned int in_hID, NInter* in_cpInter);
  bool Post(const unsigned int in_ToInter, const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);
  void Remove(const unsigned int in_hID, NInter* in_cpInter);
};

// INLINED
inline NMessageMgr* InstanceNMessageMgr() {
  return NMessageMgr::m_cpSelf;
}
