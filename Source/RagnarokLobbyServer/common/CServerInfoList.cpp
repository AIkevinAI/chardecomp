#include "CServerInfoList.h"

#include "RagnarokLobbyServer/CharacterServer/Character.h"
#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/ODBC_open_database_connectivity/NODBCSessionHandler.h"
#include "ThreadSafeBuffer.h"

#include <stdio.h>

#include <new>

// GLOBAL: gl_00038
CServerInfoList* CServerInfoList::m_cpSelf = NULL;

// OFFSET: 0x0043168C
// FUNCTION: fn_01620
CServerInfoList::CServerInfoList() : m_LastError(true, "good", "CServerInfoList.cpp", 15) {
  m_bOK = true;
}

// OFFSET: 0x004316F0
// FUNCTION: fn_01621
CServerInfoList::~CServerInfoList() {}

// OFFSET: 0x0043174B
// FUNCTION: fn_01623
bool CServerInfoList::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CServerInfoList();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }

  std::tuple<bool, std::string, std::string, int> result = m_cpSelf->Init();
  if (!std::get<0>(result)) {
    MessageBoxA(NULL, FormatResult(result), "serverinfo init fail", MB_OK);
    if (m_cpSelf != NULL) {
      delete m_cpSelf;
      m_cpSelf = NULL;
    }
    return false;
  }
  return true;
}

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

// OFFSET: 0x00431870
// FUNCTION: fn_01626
std::vector<SSERVERINFO> CServerInfoList::GetServerInfoList(const int in_Type, const int in_DestinationOneSID) {
  std::vector<SSERVERINFO> result;
  for (std::vector<SSERVERINFO>::iterator it = m_ServerInfoList.begin(); it != m_ServerInfoList.end(); ++it) {
    if (it->Type == in_Type && it->DestinationOneSID == in_DestinationOneSID) {
      result.push_back(*it);
    }
  }
  return result;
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

// OFFSET: 0x00431915
// FUNCTION: fn_01628
std::tuple<bool, std::string, std::string, int> CServerInfoList::Init() {
  NODBCSessionHandler handler(g_szGlobalDBName);

  SQLRETURN ret = handler.ExecDirect("{call GetServerInfo2}");
  if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
    std::string error = handler.GetErrorString();
    if (SQL_NO_DATA != ret) {
      handler.Disconnect();
    }
    return std::tuple<bool, std::string, std::string, int>(false, error, "CServerInfoList.cpp", 159);
  }

  struct SROW {
    /* 0000 */ int SID;
    /* 0004 */ int Type;
    /* 0008 */ int DestinationOneSID;
    /* 000C */ int DestinationTwoSID;
    /* 0010 */ int Port;
    /* 0014 */ int PrivatePort;
    /* 0018 */ char IP[50];
    /* 004A */ char Name[20];
    /* 005E */ char PrivateIP[50];
  } row;
  SQLINTEGER cbNumber = 0;
  SQLINTEGER cbString = SQL_NTS;
  SQLINTEGER cbDestinationOneSID = SQL_NULL_DATA;
  SQLINTEGER cbDestinationTwoSID = SQL_NULL_DATA;
  handler.BindCol(1, SQL_C_SLONG, &row.SID, 0, &cbNumber);
  handler.BindCol(2, SQL_C_SLONG, &row.Type, 0, &cbNumber);
  handler.BindCol(3, SQL_C_CHAR, row.IP, sizeof(row.IP), &cbString);
  handler.BindCol(4, SQL_C_SLONG, &row.Port, 0, &cbNumber);
  handler.BindCol(5, SQL_C_SLONG, &row.DestinationOneSID, 0, &cbDestinationOneSID);
  handler.BindCol(6, SQL_C_SLONG, &row.DestinationTwoSID, 0, &cbDestinationTwoSID);
  handler.BindCol(7, SQL_C_CHAR, row.Name, sizeof(row.Name), &cbString);
  handler.BindCol(8, SQL_C_CHAR, row.PrivateIP, sizeof(row.PrivateIP), &cbString);
  handler.BindCol(9, SQL_C_SLONG, &row.PrivatePort, 0, &cbNumber);

  while (true) {
    SecureZeroMemory(&row, sizeof(row));

    ret = handler.Fetch();
    if (SQL_NO_DATA == ret) {
      break;
    }
    if (SQL_SUCCESS != ret && SQL_SUCCESS_WITH_INFO != ret) {
      std::string error = handler.GetErrorString();
      handler.Disconnect();
      return std::tuple<bool, std::string, std::string, int>(false, error, "CServerInfoList.cpp", 200);
    }

    SSERVERINFO serverInfo = {0};
    serverInfo.SID = row.SID;
    serverInfo.Type = row.Type;
    serverInfo.IP = NIPAddr(row.IP).m_IPAddr;
    _snprintf_s(serverInfo.ipstr, sizeof(serverInfo.ipstr), _TRUNCATE, "%s", row.IP);
    serverInfo.Port = row.Port;
    serverInfo.DestinationOneSID = row.DestinationOneSID;
    serverInfo.DestinationTwoSID = row.DestinationTwoSID;
    _snprintf_s(serverInfo.Name, sizeof(serverInfo.Name), _TRUNCATE, "%s", row.Name);
    serverInfo.PrivateIP = NIPAddr(row.PrivateIP).m_IPAddr;
    _snprintf_s(serverInfo.PrivateIPStr, sizeof(serverInfo.PrivateIPStr), _TRUNCATE, "%s", row.PrivateIP);
    serverInfo.PrivatePort = row.PrivatePort;
    m_ServerInfoList.push_back(serverInfo);
  }
  return std::tuple<bool, std::string, std::string, int>(true, "good", "CServerInfoList.cpp", 218);
}
