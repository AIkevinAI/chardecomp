#include "CClient.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

// OFFSET: 0x0041FF5E
// FUNCTION: fn_00920
void CClient::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  NNetworkLog::m_cpSelf->WriteFmt(in_pFileName, in_Line, __FUNCTION__);
}
