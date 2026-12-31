#pragma once

#include "AsyncProcessMgr.h"

#include <windows.h>

class CStream;

class CProcess {
public:
  /* 0004 */ CCritSec m_CS;
  /* 001C */ char m_szIP[13];
  /* 002C */ DWORD m_dwIP;
  /* 0030 */ DWORD m_dwSessionID;
  /* 0034 */ CStream* m_pStream;

  CProcess();
  virtual ~CProcess();

  void* ScalarDeletingDestructor(unsigned int in_uFlags);

  virtual bool CloseOuter(DWORD dwSessionID, DWORD dwTime);
  virtual void Send(char* in_pBuf, DWORD in_dwLen, DWORD in_dwSessionID, bool in_bBroadCast);
  virtual bool OnRecv(char* buffer, int* len) = 0;
  virtual bool OnConnect() = 0;
  virtual void OnClose(const char* in_pSourceFileName, int in_SourceLineNum) = 0;
  virtual void Slot18();

  void Open(unsigned int in_dwSessionID, unsigned int in_dwIP);
  void Close(const char* in_pSourceFileName, int in_SourceLineNum);
};
