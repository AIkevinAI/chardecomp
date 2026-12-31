#pragma once

#include <deque>
#include <string>
#include <utility>

class NRecvPacketHistory {
public:
  /* 0004 */ unsigned int m_MaxCount;
  /* 0008 */ std::deque<std::pair<int, int> > m_History;

  NRecvPacketHistory(const unsigned int in_MaxCount);
  virtual ~NRecvPacketHistory();

  void Add(const int in_Header, const int in_Length);
  std::string Get() const;
};
