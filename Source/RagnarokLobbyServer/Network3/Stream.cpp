#include "Stream.h"

#include "RagnarokLobbyServer/common/NIPAddr.h"

const char* NIPAddrc(const NIPAddr in_IPAddr);

class CSubRef {
public:
  /* 0000 */ CStream* m_pStream;

  // INLINED
  CSubRef(CStream* pStream) : m_pStream(pStream) {}

  ~CSubRef();
};

// OFFSET: 0x00459187
// FUNCTION: fn_03484
inline CSubRef::~CSubRef() {
  m_pStream->SubRef();
}

// OFFSET: 0x00459194
// FUNCTION: fn_02575
void CStream::Close(const char* szFile, int nLine, DWORD dwTime) {
  if (dwTime == 0) {
    m_cs.Enter();
    InternalClose(szFile, nLine);
    m_cs.Leave();
  } else {
    m_cs.Enter();
    m_dwCloseStartTime = timeGetTime();
    m_dwCloseTime = dwTime;
    m_bRecv = false;
    m_bSendable = false;
    m_cs.Leave();
  }
}

// OFFSET: 0x004591E4
// FUNCTION: fn_02576
void CStream::InternalClose(const char* szFile, int nLine) {
  if (m_socket == INVALID_SOCKET) {
    return;
  }

  m_bSendable = false;
  m_pProcess->Close(szFile, nLine);

  SOCKET s = m_socket;
  m_socket = INVALID_SOCKET;
  m_dwSessionID = 0;

  if (closesocket(s) != 0) {
    const char* szIP = NIPAddrc(m_dwIP);
    CCriticalErrorLog* pLog = CCriticalErrorLog::m_cpSelf;
    pLog->WriteFmt(szFile, nLine, "%s - closesocket error, wsagle - %d, %s", "CStream::InternalClose", WSAGetLastError(), szIP);
  }

  m_dwCloseStartTime = 0;
  m_dwCloseTime = 0;
  m_bRecv = false;
  m_dwIP = 0;
  SubRef();
}

// OFFSET: 0x0045928F
// FUNCTION: fn_02577
bool CStream::Send(char* buf, DWORD dwLen, DWORD dwSessionID, bool bBroadCast) {
  m_cs.Enter();
  if (m_dwSessionID == 0) {
    m_cs.Leave();
    return false;
  }

  if (!bBroadCast && dwSessionID != m_dwSessionID) {
    m_cs.Leave();
    return false;
  }

  AddRef();
  m_cs.Leave();

  CSubRef subref(this);

  if (dwLen == 0) {
    return false;
  }

  if (!m_SendQueue.Insert(buf, dwLen)) {
    char szIP[100];
    memset(szIP, 0, sizeof(szIP));
    CNetwork::m_cpSelf->GetTextIP(m_dwIP, szIP);
    DetailedCloseInfo("Stream.cpp", 363, m_dwIP, "CStream::Send", "!m_SendQueue.Insert(buf,dwLen)");
    Close("Stream.cpp", 364, 0);
    CCriticalErrorLog::m_cpSelf->WriteFmt("Stream.cpp", 367, "%s - SendQueue FULL %s", "CStream::Send", szIP);
    return false;
  }

  m_cs.Enter();
  if (m_dwSessionID == 0 || !m_bSendable) {
    m_cs.Leave();
    return true;
  }

  m_bSendable = false;
  m_cs.Leave();

  int nSize = m_SendQueue.GetSize();
  int nCopy = (nSize <= 4096) ? nSize : 4096;

  if (nCopy < 0) {
    DetailedCloseInfo("Stream.cpp", 394, m_dwIP, "CStream::Send", "nCopy < 0");
    Close("Stream.cpp", 395, 0);
    return false;
  }

  if (nCopy == 0) {
    m_cs.Enter();
    m_bSendable = true;
    m_cs.Leave();
    return true;
  }

  if (!m_SendQueue.Peek(m_ovSend.m_pBuf, nCopy)) {
    DetailedCloseInfo("Stream.cpp", 405, m_dwIP, "CStream::Send", "if(!m_SendQueue.Peek(m_ovSend.m_pBuf, nCopy))");
    Close("Stream.cpp", 406, 0);
    return false;
  }

  memset(&m_ovSend, 0, sizeof(OVERLAPPED));
  m_ovSend.m_dwTryBytes = nCopy;
  m_ovSend.m_byOperationCode = 2;
  m_ovSend.m_dwTransferredBytes = 0;

  WSABUF wsabuf;
  wsabuf.buf = m_ovSend.m_pBuf;
  wsabuf.len = nCopy;

  DWORD dwSendBytes = 0;
  if (WSASend(m_socket, &wsabuf, 1, &dwSendBytes, 0, &m_ovSend, NULL) == SOCKET_ERROR) {
    if (WSAGetLastError() != WSA_IO_PENDING) {
      DetailedCloseInfo("Stream.cpp", 424, m_dwIP, "CStream::Send", "if(WSAGetLastError()!=WSA_IO_PENDING)");
      Close("Stream.cpp", 425, 0);
      return false;
    }
  }

  AddRef();
  return true;
}
