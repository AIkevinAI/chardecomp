#pragma once

#include "AsyncProcessMgr.h"

#include <windows.h>

class CStream;

class CProcess {
public:
  /* 0004 */ CCritSec m_CS;
  /* 001C */ char unknown_001C[13];
  /* 002C */ unsigned int unknown_002C;
  /* 0030 */ unsigned int unknown_0030;
  /* 0034 */ CStream* m_pStream;

  CProcess();
  virtual ~CProcess();

  virtual bool CloseOuter(DWORD dwSessionID, DWORD dwTime);
  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual void Slot0C() = 0;
  virtual void OnOpen() = 0;
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum) = 0;
  virtual void Slot18();

  void Open(unsigned int in_0030, unsigned int in_002C);
  void Close(const char* in_pSourceFileName, int in_SourceLineNum);
};
