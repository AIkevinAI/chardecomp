#pragma once

class NLinearPacketQueue;

class NPacketHandler {
public:
  /* 0004 */ NLinearPacketQueue* m_pRecvQueue;

  NPacketHandler();

  virtual unsigned int GetOwnerID() = 0;
  virtual int Slot04();
  virtual int Slot08(int, int);
  virtual void Slot0C(int);
  virtual void Slot10(int);
  virtual void Slot14(int, int);
  virtual void Slot18(int);
  virtual void Slot1C(int);
  virtual void SetRecvQueue(NLinearPacketQueue* in_pRecvQueue) = 0;
  virtual ~NPacketHandler();
};
