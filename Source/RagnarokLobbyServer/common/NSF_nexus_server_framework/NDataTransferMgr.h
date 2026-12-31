#pragma once

#include <windows.h>

#include <map>
#include <string>
#include <vector>

class NDataTransferMgr {
public:
  class lcData {
  public:
    /* 0004 */ std::vector<unsigned char> m_data;
    /* 0010 */ unsigned long m_Time;

    // INLINED
    lcData() : m_Time(0) {}

    // OFFSET: 0x00434D58
    // FUNCTION: fn_01757
    lcData(const std::vector<unsigned char>& in_data, const unsigned long in_Time) : m_data(in_data), m_Time(in_Time) {}

    // OFFSET: 0x00434E54
    // FUNCTION: fn_01762
    virtual ~lcData() {}
  };

  static NDataTransferMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0004 */ bool m_bOK;
  /* 0008 */ CRITICAL_SECTION m_CS;
  /* 0020 */ std::map<unsigned int, lcData> m_DataMap;

  NDataTransferMgr();
  virtual ~NDataTransferMgr();

  std::string GetStr(const unsigned int in_Key);
  unsigned int Put(const std::vector<unsigned char>& in_data);
  unsigned int Put(std::string in_str);
};

// INLINED
inline NDataTransferMgr* InstanceNDataTransferMgr() {
  return NDataTransferMgr::m_cpSelf;
}
