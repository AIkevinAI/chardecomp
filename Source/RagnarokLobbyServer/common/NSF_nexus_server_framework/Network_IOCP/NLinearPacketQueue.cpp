#include "NLinearPacketQueue.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <string.h>

#include <new>

// OFFSET: 0x00446CE8
// FUNCTION: fn_01950
NLinearPacketQueue::NLinearPacketQueue(const unsigned int in_Capacity)
    : m_Capacity(in_Capacity), m_pBuffer(NULL), m_Front(1), m_Rear(1), m_End(in_Capacity) {
  InitializeCriticalSection(&m_CS);
  m_pBuffer = new char[m_Capacity];
}

// OFFSET: 0x00446D27
// FUNCTION: fn_01951
NLinearPacketQueue::~NLinearPacketQueue() {
  DeleteCriticalSection(&m_CS);
  if (m_pBuffer != NULL) {
    delete[] m_pBuffer;
    m_pBuffer = NULL;
  }
}

// OFFSET: 0x00446D6E
// FUNCTION: fn_01953
char* NLinearPacketQueue::Peek(const unsigned int in_Size) {
  NSyncObject sync(m_CS);
  char* result = NULL;
  if (this->GetLinearSize() >= in_Size) {
    result = &m_pBuffer[m_Front - 1];
  }
  return result;
}

// OFFSET: 0x00446DB6
// FUNCTION: fn_01954
int NLinearPacketQueue::GetSize() {
  NSyncObject sync(m_CS);
  return this->GetLinearSize();
}

// OFFSET: 0x00446DF1
// FUNCTION: fn_01955
unsigned int NLinearPacketQueue::GetLinearSize() const {
  if (m_Front < m_Rear) {
    return m_Rear - m_Front;
  }
  if (m_Front > m_Rear) {
    return m_End - m_Front + 1;
  }
  return 0;
}

// OFFSET: 0x00446E0A
// FUNCTION: fn_01956
void NLinearPacketQueue::Reset() {
  NSyncObject sync(m_CS);
  m_Front = 1;
  m_Rear = 1;
  m_End = m_Capacity;
}

// OFFSET: 0x00446E49
// FUNCTION: fn_01957
bool NLinearPacketQueue::Put(const char* in_pData, const int in_Size) {
  NSyncObject sync(m_CS);
  bool result = false;
  if (m_Front == m_Rear) {
    const unsigned int space = m_Capacity - 1;
    if (space >= in_Size) {
      memcpy_s(m_pBuffer, space, in_pData, in_Size);
      m_End = m_Capacity;
      m_Front = 1;
      m_Rear = in_Size + 1;
      result = true;
    }
  } else {
    unsigned int next = m_Rear + 1;
    if (m_Rear >= m_End) {
      next = 1;
    }
    if (next != m_Front) {
      if (m_Front < m_Rear) {
        const unsigned int space = m_End - m_Rear;
        if (space >= in_Size) {
          memcpy_s(&m_pBuffer[m_Rear - 1], space, in_pData, in_Size);
          m_Rear += in_Size;
          result = true;
        } else {
          const int frontSpace = m_Front - 2;
          if (frontSpace >= in_Size) {
            memcpy_s(m_pBuffer, frontSpace, in_pData, in_Size);
            m_End = m_Rear - 1;
            m_Rear = in_Size + 1;
            result = true;
          }
        }
      } else if (m_Front > m_Rear) {
        const int space = m_Front - m_Rear - 1;
        if (space >= in_Size) {
          memcpy_s(&m_pBuffer[m_Rear - 1], space, in_pData, in_Size);
          m_Rear += in_Size;
          result = true;
        }
      }
    }
  }
  return result;
}

// OFFSET: 0x00446F2F
// FUNCTION: fn_01958
bool NLinearPacketQueue::Remove(const unsigned int in_Size) {
  NSyncObject sync(m_CS);
  bool result = false;
  if (this->GetLinearSize() >= in_Size) {
    m_Front += in_Size;
    if (m_Front > m_End) {
      m_Front = 1;
    }
    result = true;
  }
  return result;
}
