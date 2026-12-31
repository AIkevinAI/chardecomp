#include "NRecvPacketHistory.h"

// OFFSET: 0x004468E4
// FUNCTION: fn_01938
NRecvPacketHistory::NRecvPacketHistory(const unsigned int in_MaxCount) : m_MaxCount(in_MaxCount) {}

// OFFSET: 0x00446927
// FUNCTION: fn_01939
NRecvPacketHistory::~NRecvPacketHistory() {}

// OFFSET: 0x00446C70
// FUNCTION: fn_01945
void NRecvPacketHistory::Add(const int in_Header, const int in_Length) {
  m_History.push_back(std::make_pair(in_Header, in_Length));
  if (m_History.size() > m_MaxCount) {
    m_History.pop_front();
  }
}
