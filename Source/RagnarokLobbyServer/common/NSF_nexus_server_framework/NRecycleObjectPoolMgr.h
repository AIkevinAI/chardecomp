#pragma once

#include <hash_map>
#include <string>

class NRecycleObject;

class NRecycleObjectPoolInter {
public:
  virtual NRecycleObject* Alloc() = 0;
  virtual void Free(NRecycleObject* in_pObject) = 0;

  // INLINED
  virtual ~NRecycleObjectPoolInter() {}
};

class NRecycleObjectPoolMgr {
public:
  /* 0004 */ bool m_bOK;
  /* 0008 */ stdext::hash_map<std::string, NRecycleObjectPoolInter*> m_PoolMap;

  NRecycleObjectPoolMgr();
  virtual ~NRecycleObjectPoolMgr();

  NRecycleObject* Alloc(const std::string in_Name);
  void Free(const std::string in_Name, NRecycleObject* in_pObject);
};
