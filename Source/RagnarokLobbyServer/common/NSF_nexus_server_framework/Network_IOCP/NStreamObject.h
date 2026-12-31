#pragma once

#include <winsock2.h>
#include <windows.h>

#include "NLinearPacketQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class NStreamOperationPacketLength {
public:
  virtual int GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength) = 0;

  // INLINED
  virtual ~NStreamOperationPacketLength() {}
};

class NPacketHandler {
public:
  virtual unsigned int GetOwnerID() = 0;
  virtual void Slot04() = 0;
  virtual void Slot08() = 0;
  virtual void Slot0C() = 0;
  virtual void Slot10() = 0;
  virtual void Slot14() = 0;
  virtual void Slot18() = 0;
  virtual void Slot1C() = 0;
  virtual void SetRecvQueue(NLinearPacketQueue* in_pRecvQueue) = 0;

  // INLINED
  virtual ~NPacketHandler() {}
};

class NNetworkMgr {
public:
  static NNetworkMgr* m_cpSelf;

  // INLINED
  static NNetworkMgr* GetObj() {
    return m_cpSelf;
  }

  /* 0004 */ bool m_bOK;
  /* 0008 */ HANDLE m_hIOCP;

  // INLINED
  virtual ~NNetworkMgr() {}

  // INLINED
  HANDLE GetIOCPHandle() const {
    return m_hIOCP;
  }
};

class NStreamObject : public NRecycleObject {
public:
  struct NStreamOperation : public OVERLAPPED {
    enum enumOperation {
      OPERATION_RECV = 0,
      OPERATION_SEND = 1,
    };

    /* 0014 */ WSABUF m_WSABuf;
    /* 001C */ char m_Buffer[40960];
    /* A01C */ enumOperation m_Operation;
    /* A020 */ NStreamObject* m_pStreamObject;
    /* A024 */ unsigned int m_DataLength;
    /* A028 */ NStreamOperationPacketLength* m_pPacketLength;
  };

  /* 001C */ SOCKET m_Socket;
  /* 0020 */ NLinearPacketQueue m_SendQueue;
  /* 0050 */ NLinearPacketQueue m_RecvQueue;
  /* 0080 */ CRITICAL_SECTION m_CS;
  /* 0098 */ NStreamOperation m_RecvOperation;
  /* A0C4 */ NStreamOperation m_SendOperation;
  /* 140F0 */ NPacketHandler* m_pPacketHandler;
  /* 140F4 */ int m_LastError;
  /* 140F8 */ ULONG_PTR m_CompletionKey;
  /* 140FC */ int m_RecvRefCnt;
  /* 14100 */ int m_SendRefCnt;

  virtual void Reset();
  virtual ~NStreamObject();

  void Close(const char* in_pFileName, const int in_Line);
  void CloseImpl(const char* in_pFileName, const int in_Line);
  void Init(NPacketHandler* in_pPacketHandler, NStreamOperationPacketLength* in_pPacketLength);
  void OnComplete(const bool in_bSuccess, const unsigned long in_TransferBytes, NStreamOperation* in_pOperation);
  bool OnRecv(const unsigned long in_TransferBytes);
  bool OnSend(const unsigned long in_TransferBytes);
  bool Open(const SOCKET in_hSocket);
  bool Send(const char* in_pBuf, const unsigned int in_Size);
  bool SendPost();
};
