#pragma once

#include <vector>

class NAsyncWorkPtr;
class NAsyncWorkRequestQueue;
class NAsyncWorkResponseQueue;
class NAsyncWorkThread;

class NAsyncWorkMgr {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ NAsyncWorkRequestQueue* m_pRequestQueue;
  /* 000C */ NAsyncWorkResponseQueue* m_pResponseQueue;
  /* 0010 */ std::vector<NAsyncWorkThread*> m_ThreadList;
  /* 001C */ const unsigned int m_ThreadCnt;

  virtual void Process(const unsigned int in_MaxCnt);
  virtual ~NAsyncWorkMgr();

  NAsyncWorkMgr(const unsigned int in_ThreadCnt);
  bool Create(const unsigned int in_ThreadCnt);
  void Destroy();
  void Request(NAsyncWorkPtr&& in_Work);
  bool Start();
  void Stop();
};
