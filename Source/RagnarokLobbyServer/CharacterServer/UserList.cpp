#include "UserList.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

// GLOBAL: gl_00126
CUserList* CUserList::m_cpSelf = NULL;

// OFFSET: 0x00411123
// FUNCTION: fn_00538
void CUserList::Delete(unsigned long in_AID) {
  NSyncObject sync(m_cs);
  std::map<unsigned long, SUSER_DATA>::iterator iter;
  iter = m_UserMap.find(in_AID);
  if (m_UserMap.end() != iter) {
    m_UserMap.erase(iter);
  }
}
