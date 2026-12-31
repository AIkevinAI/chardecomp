#pragma once

#include <windows.h>

class NLinearPacketQueue {
public:
  /* 0004 */ const unsigned int m_Capacity;
  /* 0008 */ char* m_pBuffer;
  /* 000C */ CRITICAL_SECTION m_CS;
  /* 0024 */ unsigned int m_Front;
  /* 0028 */ unsigned int m_Rear;
  /* 002C */ unsigned int m_End;

  NLinearPacketQueue(const unsigned int in_Capacity);
  virtual ~NLinearPacketQueue();

  char* Peek(const unsigned int in_Size);
  int GetSize();
  unsigned int GetLinearSize() const;
  void Reset();
  bool Put(const char* in_pData, const int in_Size);
  bool Remove(const unsigned int in_Size);
};
