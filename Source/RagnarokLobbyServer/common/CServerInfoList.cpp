#include "CServerInfoList.h"

// GLOBAL: gl_00038
CServerInfoList* CServerInfoList::m_cpSelf = NULL;


// OFFSET: 0x004316F0
// FUNCTION: fn_01621
CServerInfoList::~CServerInfoList() {}

// OFFSET: 0x0043180D
// FUNCTION: fn_01624
void CServerInfoList::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00431825
// FUNCTION: fn_01625
int CServerInfoList::GetSID(unsigned long in_IP, int in_Type) {
  int sid = 0;
  int count = m_ServerInfoList.size();
  for (int i = 0; i < count; ++i) {
    if ((m_ServerInfoList[i].IP == in_IP || (m_ServerInfoList[i].PrivateIP != 0 && m_ServerInfoList[i].PrivateIP == in_IP)) &&
        (m_ServerInfoList[i].Type == 0 || m_ServerInfoList[i].Type == in_Type)) {
      sid = m_ServerInfoList[i].SID;
    }
  }
  return sid;
}


// OFFSET: 0x004318D0
// FUNCTION: fn_01627
BOOL CServerInfoList::GetServerInfo(SSERVERINFO* out_pServerInfo, int in_SID) {
  int count = m_ServerInfoList.size();
  for (int i = 0; i < count; ++i) {
    if (m_ServerInfoList[i].SID == in_SID) {
      *out_pServerInfo = m_ServerInfoList[i];
      return TRUE;
    }
  }
  return FALSE;
}
