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

    NMessageMgr::m_cpSelf->Post(
      m_pPacketHandler->GetOwnerID(),
      0x20000,
      NDataTransferMgr::m_cpSelf->Put(in_pFileName),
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

  m_RecvOperation.m_WSABuf.buf = m_RecvOperation.m_Buffer;
  m_RecvOperation.m_pPacketLength = in_pPacketLength;
  m_RecvOperation.m_DataLength = 0;
  m_RecvOperation.m_WSABuf.len = sizeof(m_RecvOperation.m_Buffer);

  m_SendOperation.m_WSABuf.buf = m_SendOperation.m_Buffer;
  m_SendOperation.m_pPacketLength = in_pPacketLength;
  m_SendOperation.m_DataLength = 0;
  m_SendOperation.m_WSABuf.len = 0;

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


