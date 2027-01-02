#pragma once

class NLinearPacketQueue;

class NPacketHandler {
public:
  /* 0004 */ NLinearPacketQueue* m_pRecvQueue;

  NPacketHandler();

  virtual unsigned int GetOwnerID() = 0;
  virtual int Process();
  virtual int Slot08(int, int);
  virtual void Slot0C(int);
  virtual void Slot10(int);
  virtual void OnDisconnect(const char* in_pSourceFileName, int in_SourceLineNum);
  virtual void Slot18(int);
  virtual void Slot1C(int);
  // INLINED
  virtual void SetRecvQueue(NLinearPacketQueue* in_pRecvQueue) {
    m_pRecvQueue = in_pRecvQueue;
  }
  virtual ~NPacketHandler();
};
