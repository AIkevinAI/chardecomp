#include "NPacketHandler.h"

#include <stddef.h>

// OFFSET: 0x00446CA7
// FUNCTION: fn_01946
NPacketHandler::NPacketHandler() : m_pRecvQueue(NULL) {}

// OFFSET: 0x00446CB4
// FUNCTION: fn_01947
NPacketHandler::~NPacketHandler() {}

// FOLDED: fn_00721
int NPacketHandler::Process() {
  return 0;
}

// FOLDED: fn_00910
int NPacketHandler::Slot08(int, int) {
  return 0;
}

// FOLDED: fn_00909
void NPacketHandler::Slot0C(int) {}

// FOLDED: fn_00909
void NPacketHandler::Slot10(int) {}

// FOLDED: fn_00907
void NPacketHandler::OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum) {}

// FOLDED: fn_00909
void NPacketHandler::Slot18(int) {}

// FOLDED: fn_00909
void NPacketHandler::Slot1C(int) {}
