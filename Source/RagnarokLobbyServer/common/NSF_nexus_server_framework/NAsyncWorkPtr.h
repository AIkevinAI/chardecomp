#pragma once

#include <string>

class NAsyncWork;
class NRecycleObjectPoolMgr;

class NAsyncWorkPtr {
public:
  /* 0004 */ NRecycleObjectPoolMgr* m_pPoolMgr;
  /* 0008 */ NAsyncWork* m_pWork;

  NAsyncWorkPtr(NAsyncWorkPtr&& in_Other);
  NAsyncWorkPtr(NRecycleObjectPoolMgr* in_pPoolMgr, const std::string in_Name);
  virtual ~NAsyncWorkPtr();
};
