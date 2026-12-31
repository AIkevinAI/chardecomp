#include "CLoginRequestMgr.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <string.h>

// GLOBAL: gl_00124
CLoginRequestMgr* CLoginRequestMgr::m_cpSelf = NULL;

// OFFSET: 0x004106B1
// FUNCTION: fn_00515
bool CLoginRequestMgr::Pop(const unsigned long in_AID, lcRequest* out_pRequest) {
  NSyncObject sync(m_CS);
  bool result = false;
  REQUESTCONTAINER::const_iterator iter = m_RequestContainer.find(in_AID);
  if (m_RequestContainer.end() != iter) {
    memcpy_s(out_pRequest, sizeof(lcRequest), &iter->second, sizeof(lcRequest));
    m_RequestContainer.erase(iter);
    result = true;
  }
  return result;
}
