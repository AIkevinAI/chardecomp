#include "CUserSessionObject.h"

#include <winsock2.h>

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

extern "C" __declspec(dllimport) DWORD WINAPI timeGetTime();

#pragma pack(push, 1)
struct PACKET_HC_REFUSE_ENTER {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};
#pragma pack(pop)

// OFFSET: 0x00423084
// FUNCTION: fn_01059
void CUserSessionObject::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  NNetworkLog::m_cpSelf->WriteFmt(in_pFileName, in_Line, __FUNCTION__);
  unknown_0034 = 0;
}

// INLINED
__forceinline bool CUserSessionObject::Send(const char* in_pBuf, const unsigned int in_Size) {
  if (m_State != STATE_CONNECTED) {
    return false;
  }
  return m_pStreamObject->Send(in_pBuf, in_Size);
}

// OFFSET: 0x00423176
// FUNCTION: fn_01064
void CUserSessionObject::RefuseEnter(const unsigned long in_AID, const unsigned char in_ErrorCode) {
  this->Send((const char*)&in_AID, sizeof(in_AID));

  PACKET_HC_REFUSE_ENTER packet = {0x6C};
  packet.ErrorCode = in_ErrorCode;
  this->Send((const char*)&packet, sizeof(packet));

  unknown_012C = timeGetTime() + 5000;
  unknown_0130 = 0;
}
