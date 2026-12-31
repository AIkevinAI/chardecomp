#include "CAccountClient.h"

// GLOBAL: gl_00039
CAccountClient* CAccountClient::m_cpSelf = NULL;

// OFFSET: 0x0041F54A
// FUNCTION: fn_00886
int CClient::GetField30() {
  return this->m_DisconnectReqCnt;
}
