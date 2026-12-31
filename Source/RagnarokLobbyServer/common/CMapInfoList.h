#pragma once

#include "InfoScript.h"

#include <windows.h>

#include <vector>

struct SMAPINFO {
  /* 0000 */ int ZSID;
  /* 0004 */ char MapName[16];
  /* 0014 */ int unknown_0014;
  /* 0018 */ int Type;
};

template <typename T>
class CSingleton {
public:
  // INLINED
  CSingleton() {
    int offset = (int)(T*)1 - (int)(CSingleton<T>*)(T*)1;
    T::m_cpSelf = (T*)((int)this + offset);
  }

  // INLINED
  ~CSingleton() {
    T::m_cpSelf = NULL;
  }
};

class CMapInfoList : public CSingleton<CMapInfoList> {
public:
  static CMapInfoList* m_cpSelf;

  static bool IsInstantMap(const char* lpszMapName);

  /* 0000 */ std::vector<SMAPINFO> m_List;
  /* 000C */ CCriticalSection m_cs;

  CMapInfoList();
  ~CMapInfoList();

  void Insert(const SMAPINFO& in_MapInfo);
  int GetMapType(const char* lpszMapName);
  int GetServerID(const char* lpszMapName, int nZSID = -1);
};
