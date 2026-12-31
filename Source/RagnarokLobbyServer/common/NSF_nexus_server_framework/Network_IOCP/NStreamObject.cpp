#include "NStreamObject.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NDataTransferMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <string.h>

namespace {
  class lcCompletionKeyGenerator {
  public:
    /* 0004 */ ULONG_PTR m_Cnt;

    // INLINED
    virtual ~lcCompletionKeyGenerator() {}

    // INLINED
    lcCompletionKeyGenerator() : m_Cnt(0) {}

    // INLINED
    ULONG_PTR operator()() {
      return ++m_Cnt;
    }
  };

  // GLOBAL: gl_00042
  lcCompletionKeyGenerator InstancelcCompletionKeyGenerator;

  // GLOBAL: gl_00123
  NStreamOperationPacketLength InstanceNStreamOperationPacketLength;
}

// OFFSET: 0x00445E52
// FUNCTION: fn_01913
NStreamObject::NStreamObject(const unsigned int in_RecvQueueSize, const unsigned int in_SendQueueSize)
    : NRecycleObject("StreamObject"), m_SendQueue(in_SendQueueSize), m_RecvQueue(in_RecvQueueSize) {
  InitializeCriticalSection(&m_CS);
  m_Socket = INVALID_SOCKET;
  m_LastError = 0;
  m_RecvRefCnt = 0;
  m_SendRefCnt = 0;
  m_RecvQueue.Reset();
  m_SendQueue.Reset();

  SecureZeroMemory(&m_RecvOperation, sizeof(m_RecvOperation));
  m_RecvOperation.m_DataLength = 0;
  m_RecvOperation.m_WSABuf.len = sizeof(m_RecvOperation.m_Buffer);
  m_RecvOperation.m_WSABuf.buf = m_RecvOperation.m_Buffer;
  m_RecvOperation.m_Operation = NStreamOperation::OPERATION_RECV;
  m_RecvOperation.m_pStreamObject = this;
  m_RecvOperation.m_pPacketLength = &InstanceNStreamOperationPacketLength;

  SecureZeroMemory(&m_SendOperation, sizeof(m_SendOperation));
  m_SendOperation.m_DataLength = 0;
  m_SendOperation.m_WSABuf.len = 0;
  m_SendOperation.m_WSABuf.buf = m_SendOperation.m_Buffer;
  m_SendOperation.m_Operation = NStreamOperation::OPERATION_SEND;
  m_SendOperation.m_pStreamObject = this;
  m_SendOperation.m_pPacketLength = &InstanceNStreamOperationPacketLength;
}

// OFFSET: 0x00445F73
// FUNCTION: fn_01914
NStreamObject::~NStreamObject() {
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x00446011
// FUNCTION: fn_01917
void NStreamObject::Close(const char* in_pFileName, const int in_Line) {
  NSyncObject sync(m_CS);
  this->CloseImpl(in_pFileName, in_Line);
}

// OFFSET: 0x00446053
// FUNCTION: fn_01918
void NStreamObject::CloseImpl(const char* in_pFileName, const int in_Line) {
  if (m_Socket != INVALID_SOCKET) {
    LINGER lingerOpt;
    lingerOpt.l_onoff = 1;
    lingerOpt.l_linger = 0;
    setsockopt(m_Socket, SOL_SOCKET, SO_LINGER, reinterpret_cast<const char*>(&lingerOpt), sizeof(lingerOpt));
    closesocket(m_Socket);
    m_Socket = INVALID_SOCKET;

    InstanceNMessageMgr()->Post(
      m_pPacketHandler->GetOwnerID(),
      0x20000,
      InstanceNDataTransferMgr()->Put(in_pFileName),
      in_Line
    );
  }
}

// OFFSET: 0x004460E6
// FUNCTION: fn_01919
void NStreamObject::Init(NPacketHandler* in_pPacketHandler, NStreamOperationPacketLength* in_pPacketLength) {
  NSyncObject sync(m_CS);

  m_Socket = INVALID_SOCKET;
  m_LastError = 0;
  m_RecvQueue.Reset();
  m_SendQueue.Reset();
  m_pPacketHandler = in_pPacketHandler;
  m_pPacketHandler->SetRecvQueue(&m_RecvQueue);

  m_RecvOperation.m_pPacketLength = in_pPacketLength;
  m_RecvOperation.m_DataLength = 0;
  m_RecvOperation.m_WSABuf.len = sizeof(m_RecvOperation.m_Buffer);
  m_RecvOperation.m_WSABuf.buf = m_RecvOperation.m_Buffer;

  m_SendOperation.m_pPacketLength = in_pPacketLength;
  m_SendOperation.m_DataLength = 0;
  m_SendOperation.m_WSABuf.len = 0;
  m_SendOperation.m_WSABuf.buf = m_SendOperation.m_Buffer;

  m_RecvRefCnt = 0;
  m_SendRefCnt = 0;
}

// OFFSET: 0x00446196
// FUNCTION: fn_01920
void NStreamObject::Reset() {
  NSyncObject sync(m_CS);
}

// OFFSET: 0x004461B4
// FUNCTION: fn_01921
void NStreamObject::OnComplete(const bool in_bSuccess, const unsigned long in_TransferBytes, NStreamOperation* in_pOperation) {
  NSyncObject sync(m_CS);

  if (in_pOperation->m_Operation == NStreamOperation::OPERATION_SEND) {
    --m_SendRefCnt;
    if (in_bSuccess == true && in_TransferBytes > 0) {
      if (!this->OnSend(in_TransferBytes)) {
        this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 321);
      }
    } else {
      this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 327);
    }
  } else if (in_pOperation->m_Operation == NStreamOperation::OPERATION_RECV) {
    --m_RecvRefCnt;
    if (in_bSuccess == true && in_TransferBytes > 0) {
      if (!this->OnRecv(in_TransferBytes)) {
        this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 338);
      }
    } else {
      this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 344);
    }
  } else {
    this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 350);
  }
}

// OFFSET: 0x00446266
// FUNCTION: fn_01922
bool NStreamObject::OnRecv(const unsigned long in_TransferBytes) {
  NStreamOperation* const pOp = &m_RecvOperation;
  pOp->m_DataLength += in_TransferBytes;

  DWORD dwRecvBytes;
  DWORD dwFlags;
  for (int packetLength = pOp->m_pPacketLength->GetPacketLength(pOp->m_Buffer, pOp->m_DataLength);
       packetLength >= 0;
       packetLength = pOp->m_pPacketLength->GetPacketLength(pOp->m_Buffer, pOp->m_DataLength)) {
    if (packetLength <= 0) {
      dwRecvBytes = 0;
      dwFlags = 0;
      if (WSARecv(m_Socket, &pOp->m_WSABuf, 1, &dwRecvBytes, &dwFlags, pOp, NULL) == SOCKET_ERROR) {
        if (WSAGetLastError() != WSA_IO_PENDING) {
          m_LastError = WSAGetLastError();
          return false;
        }
      }

      ++m_RecvRefCnt;
      return true;
    }

    if (!m_RecvQueue.Put(pOp->m_Buffer, packetLength)) {
      m_LastError = 1;
      return false;
    }

    if (pOp->m_DataLength <= static_cast<unsigned int>(packetLength)) {
      m_RecvOperation.m_DataLength = 0;
      m_RecvOperation.m_WSABuf.len = sizeof(m_RecvOperation.m_Buffer);
      m_RecvOperation.m_WSABuf.buf = m_RecvOperation.m_Buffer;
    } else {
      memmove_s(
        m_RecvOperation.m_Buffer,
        sizeof(m_RecvOperation.m_Buffer),
        m_RecvOperation.m_Buffer + packetLength,
        m_RecvOperation.m_DataLength - packetLength
      );
      m_RecvOperation.m_DataLength -= packetLength;
      const unsigned int remainLength = m_RecvOperation.m_DataLength;
      m_RecvOperation.m_WSABuf.len = sizeof(m_RecvOperation.m_Buffer) - remainLength;
      m_RecvOperation.m_WSABuf.buf = m_RecvOperation.m_Buffer + remainLength;
    }
  }

  m_LastError = 3;
  return false;
}

// OFFSET: 0x004463AB
// FUNCTION: fn_01923
bool NStreamObject::OnSend(const unsigned long in_TransferBytes) {
  if (!m_SendQueue.Remove(in_TransferBytes)) {
    return false;
  }
  if (!this->SendPost()) {
    return false;
  }
  return true;
}

// OFFSET: 0x004463D1
// FUNCTION: fn_01924
bool NStreamObject::Open(const SOCKET in_hSocket) {
  NSyncObject sync(m_CS);

  m_CompletionKey = InstancelcCompletionKeyGenerator();
  m_Socket = in_hSocket;

  if (CreateIoCompletionPort(reinterpret_cast<HANDLE>(m_Socket), NNetworkMgr::GetObj()->GetIOCPHandle(), m_CompletionKey, 0) == NULL) {
    m_Socket = INVALID_SOCKET;
    return false;
  }

  if (m_RecvRefCnt != 0) {
    m_Socket = INVALID_SOCKET;
    return false;
  }

  DWORD dwRecvBytes = 0;
  DWORD dwFlags = 0;
  NStreamOperation* const pOp = &m_RecvOperation;
  if (WSARecv(m_Socket, &pOp->m_WSABuf, 1, &dwRecvBytes, &dwFlags, pOp, NULL) == SOCKET_ERROR) {
    const int err = WSAGetLastError();
    if (err != WSA_IO_PENDING) {
      m_LastError = err;
      m_Socket = INVALID_SOCKET;
      return false;
    }
  }

  ++m_RecvRefCnt;
  return true;
}

// OFFSET: 0x0044648A
// FUNCTION: fn_01925
bool NStreamObject::Send(const char* in_pBuf, const unsigned int in_Size) {
  NSyncObject sync(m_CS);

  if (in_Size <= 0) {
    return false;
  }

  if (!m_SendQueue.Put(in_pBuf, in_Size)) {
    m_LastError = 2;
    this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 167);
    return false;
  }

  if (!this->SendPost()) {
    this->CloseImpl("NSF(nexus server framework)\\Network(IOCP)\\NStreamObject.cpp", 173);
    return false;
  }

  return true;
}

// OFFSET: 0x0044650A
// FUNCTION: fn_01926
bool NStreamObject::SendPost() {
  NStreamOperation* const pOp = &m_SendOperation;
  if (m_SendRefCnt > 0) {
    return true;
  }

  const int size = m_SendQueue.GetSize();
  if (size <= 0) {
    return true;
  }

  unsigned int sendSize = sizeof(m_SendOperation.m_Buffer);
  if (static_cast<unsigned int>(size) < sizeof(m_SendOperation.m_Buffer)) {
    sendSize = size;
  }

  char* pData = m_SendQueue.Peek(sendSize);
  if (pData != NULL) {
    memcpy_s(m_SendOperation.m_Buffer, sizeof(m_SendOperation.m_Buffer), pData, sendSize);

    pOp->m_DataLength = sendSize;
    pOp->m_WSABuf.buf = m_SendOperation.m_Buffer;
    pOp->m_WSABuf.len = sendSize;

    DWORD dwSendBytes = 0;
    if (WSASend(m_Socket, &pOp->m_WSABuf, 1, &dwSendBytes, 0, pOp, NULL) == SOCKET_ERROR) {
      if (WSAGetLastError() != WSA_IO_PENDING) {
        m_LastError = WSAGetLastError();
        return false;
      }
    }

    ++m_SendRefCnt;
  }

  return true;
}
