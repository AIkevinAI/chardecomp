#include "Process.h"

class CStream {
public:
  bool Send(char* buf, DWORD dwLen, DWORD dwSessionID, bool bBroadCast);
};

// OFFSET: 0x00459071
// FUNCTION: fn_02569
CProcess::CProcess() {
  unknown_002C = 0;
  unknown_0030 = 0;
  m_pStream = NULL;
}

// OFFSET: 0x004590B1
// FUNCTION: fn_02570
CProcess::~CProcess() {}

// OFFSET: 0x004590F9
// FUNCTION: fn_02572
void CProcess::Open(unsigned int in_0030, unsigned int in_002C) {
  m_CS.Enter();
  unknown_0030 = in_0030;
  unknown_002C = in_002C;
  memset(unknown_001C, 0, sizeof(unknown_001C));
  m_CS.Leave();
  this->OnOpen();
}

// OFFSET: 0x0045913A
// FUNCTION: fn_02573
void CProcess::Close(const char* in_pSourceFileName, int in_SourceLineNum) {
  m_CS.Enter();
  if (unknown_0030 != 0) {
    unknown_0030 = 0;
    m_CS.Leave();
    this->OnClose(in_pSourceFileName, in_SourceLineNum);
  } else {
    m_CS.Leave();
  }
  unknown_002C = 0;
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
