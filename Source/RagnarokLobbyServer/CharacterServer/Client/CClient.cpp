#include "CClient.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

// OFFSET: 0x0041FE5A
// FUNCTION: fn_00917
CClient::CClient(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port)
    : m_Name(in_Name), m_IPAddr(in_IPAddr), m_Port(in_Port), m_DisconnectReqCnt(0) {}

// OFFSET: 0x0041FEE2
// FUNCTION: fn_00918
CClient::~CClient() {}

// OFFSET: 0x0041FF5E
// FUNCTION: fn_00920
void CClient::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  NNetworkLog::m_cpSelf->WriteFmt(in_pFileName, in_Line, __FUNCTION__);
}
