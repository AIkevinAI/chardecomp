#pragma once

#include <winsock2.h>
#include <windows.h>

#include <vector>

class NNetworkWorkThread;

class NNetworkMgr {
public:
  typedef std::vector<NNetworkWorkThread*> WORKTHREAD_CONTAINER;

  static NNetworkMgr* m_cpSelf;

  // INLINED
  static NNetworkMgr* GetObj() {
    return m_cpSelf;
  }

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ HANDLE m_hIOCP;
  /* 000C */ const int m_WorkThreadNum;
  /* 0010 */ WORKTHREAD_CONTAINER m_WorkThreadContainer;

  virtual ~NNetworkMgr();

  NNetworkMgr();

  // INLINED
  HANDLE GetIOCPHandle() const {
    return m_hIOCP;
  }

  bool Create();
  void Destroy();
  bool Start();
  void Stop();
};
