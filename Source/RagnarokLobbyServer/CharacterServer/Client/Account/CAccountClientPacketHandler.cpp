#include "CAccountClientPacketHandler.h"

#include "CAccountClient.h"

#include <stddef.h>

// OFFSET: 0x0041FB11
// FUNCTION: fn_00905
unsigned int CAccountClientPacketHandler::GetOwnerID() {
  if (m_pClient != NULL) {
    return m_pClient->GetMyID();
  }
  return 0;
}

// OFFSET: 0x0041FBD3
// FUNCTION: fn_00907
void CAccountClientPacketHandler::Slot14(int, int) {}
