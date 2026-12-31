#include "CUserServerPacketLengthMgr.h"

#include "RagnarokLobbyServer/common/CPacketLengthMap.h"

#include <new>

// GLOBAL: gl_00053
CUserServerPacketLengthMgr* CUserServerPacketLengthMgr::m_cpSelf = NULL;

// OFFSET: 0x00422BB0
// FUNCTION: fn_01039
CUserServerPacketLengthMgr::CUserServerPacketLengthMgr() {
  m_bOK = true;
}

// OFFSET: 0x00422BE3
// FUNCTION: fn_01040
CUserServerPacketLengthMgr::~CUserServerPacketLengthMgr() {}

// OFFSET: 0x00422C30
// FUNCTION: fn_01042
bool CUserServerPacketLengthMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CUserServerPacketLengthMgr();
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

// OFFSET: 0x00422C9A
// FUNCTION: fn_03468
void CUserServerPacketLengthMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00422CB2
// FUNCTION: fn_01043
CUserServerPacketLengthMgr::lcPacketLength CUserServerPacketLengthMgr::GetPacketLength(const int in_PacketID) {
  CPacketLengthMap::lcFindResult result;
  result = g_PacketLengthMap.Find(in_PacketID);
  if (result.m_Type == CPacketLengthMap::lcFindResult::TYPE_FIXED) {
    return lcPacketLength(result.m_Length, result.m_Length, lcPacketLength::TYPE_FIXED);
  } else if (result.m_Type == CPacketLengthMap::lcFindResult::TYPE_VARIABLE) {
    return lcPacketLength(5120, result.m_Length, lcPacketLength::TYPE_VARIABLE);
  }
  return lcPacketLength(0, 0, lcPacketLength::TYPE_INVALID);
}
