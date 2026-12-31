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


