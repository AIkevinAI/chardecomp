#include "NDataTransferMgr.h"

#include "NSyncObject.h"

#include <time.h>

#include <new>

namespace {
  class lcDataTransferKeyGenerator {
  public:
    /* 0004 */ unsigned int m_Cnt;

    // INLINED
    lcDataTransferKeyGenerator() : m_Cnt(0) {}

    // INLINED
    virtual ~lcDataTransferKeyGenerator() {}

    // INLINED
    unsigned int operator()() {
      return m_Cnt++;
    }
  };

  // GLOBAL: gl_00030
  lcDataTransferKeyGenerator InstancelcDataTransferKeyGenerator;
}

// GLOBAL: gl_00029
NDataTransferMgr* NDataTransferMgr::m_cpSelf = NULL;

// OFFSET: 0x00434CD9
// FUNCTION: fn_01755
NDataTransferMgr::NDataTransferMgr() {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  m_bOK = true;
}

// OFFSET: 0x00434E16
// FUNCTION: fn_01761
NDataTransferMgr::~NDataTransferMgr() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00435085
// FUNCTION: fn_01769
bool NDataTransferMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) NDataTransferMgr();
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

// OFFSET: 0x004350EF
// FUNCTION: fn_03458
void NDataTransferMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00435107
// FUNCTION: fn_01770
std::string NDataTransferMgr::GetStr(const unsigned int in_Key) {
  if (this == NULL) {
    return std::string();
  }

  NSyncObject sync(m_CS);
  std::map<unsigned int, lcData>::const_iterator iter = m_DataMap.find(in_Key);
  if (iter != m_DataMap.end()) {
    return std::string(iter->second.m_data.begin(), iter->second.m_data.end());
  }
  return std::string();
}

// OFFSET: 0x004351AB
// FUNCTION: fn_01771
unsigned int NDataTransferMgr::Put(const std::vector<unsigned char>& in_data) {
  NSyncObject sync(m_CS);
  const unsigned long now = _time32(NULL);
  const unsigned int key = InstancelcDataTransferKeyGenerator();
  m_DataMap[key] = lcData(in_data, now);

  std::map<unsigned int, lcData>::iterator iter = m_DataMap.begin();
  if (iter != m_DataMap.end() && iter->second.m_Time + 30 < now) {
    m_DataMap.erase(iter);
  }
  return key;
}

// OFFSET: 0x00435256
// FUNCTION: fn_01772
unsigned int NDataTransferMgr::Put(std::string in_str) {
  if (this == NULL) {
    return 0;
  }
  return this->Put(std::vector<unsigned char>(in_str.begin(), in_str.end()));
}
