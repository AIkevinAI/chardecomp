#include "Process.h"

class CStream {
public:
  bool Send(char* buf, DWORD dwLen, DWORD dwSessionID, bool bBroadCast);
};

// OFFSET: 0x00459071
// FUNCTION: fn_02569
CProcess::CProcess() {
  m_dwIP = 0;
  m_dwSessionID = 0;
  m_pStream = NULL;
}

// OFFSET: 0x004590B1
// FUNCTION: fn_02570
CProcess::~CProcess() {}

// OFFSET: 0x004590DA
// FUNCTION: fn_02571
void* CProcess::ScalarDeletingDestructor(unsigned int in_uFlags) {
  this->CProcess::~CProcess();
  if (in_uFlags & 1) {
    ::operator delete(this);
  }
  return this;
}

// OFFSET: 0x004590F9
// FUNCTION: fn_02572
void CProcess::Open(unsigned int in_dwSessionID, unsigned int in_dwIP) {
  m_CS.Enter();
  m_dwSessionID = in_dwSessionID;
  m_dwIP = in_dwIP;
  memset(m_szIP, 0, sizeof(m_szIP));
  m_CS.Leave();
  this->OnConnect();
}

// OFFSET: 0x0045913A
// FUNCTION: fn_02573
void CProcess::Close(const char* in_pSourceFileName, int in_SourceLineNum) {
  m_CS.Enter();
  if (m_dwSessionID != 0) {
    m_dwSessionID = 0;
    m_CS.Leave();
    this->OnClose(in_pSourceFileName, in_SourceLineNum);
  } else {
    m_CS.Leave();
  }
  m_dwIP = 0;
}

// OFFSET: 0x0045917B
// FUNCTION: fn_02574
void CProcess::Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast) {
  m_pStream->Send(in_pBuf, in_dwLen, in_dwSessionID, in_bBroadCast);
}

// FOLDED: fn_00723
bool CProcess::CloseOuter(DWORD dwSessionID, DWORD dwTime) {
  return true;
}

// FOLDED: fn_00838
void CProcess::Slot18() {}
