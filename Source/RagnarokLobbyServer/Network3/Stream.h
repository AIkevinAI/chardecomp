#pragma once

#include <winsock2.h>

#include "AsyncProcessMgr.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/Network.h"

#include <string.h>

class CStream;

class CProcess {
public:
  /* 0004 */ CCritSec m_cs;
  /* 001C */ char m_szIP[16];
  /* 002C */ DWORD m_dwIP;
  /* 0030 */ DWORD m_dwSessionID;
  /* 0034 */ CStream* m_pStream;

  virtual ~CProcess();

  void Close(const char* szFile, int nLine);
};

class CQueue {
public:
  /* 0000 */ int m_nCapacity;
  /* 0004 */ char* m_pBuf;
  /* 0008 */ int m_nHead;
  /* 000C */ int m_nTail;
  /* 0010 */ int m_nSize;
  /* 0014 */ CCritSec m_cs;

  int GetSize();
  BOOL Insert(char* pData, int nLen);
  BOOL Peek(char* pData, int nLen);
};

#pragma pack(push, 1)
struct OVERLAPPEDEX : public OVERLAPPED {
  /* 0014 */ BYTE m_byOperationCode;
  /* 0015 */ char m_pBuf[4096];
  /* 1015 */ DWORD m_dwTryBytes;
  /* 1019 */ DWORD m_dwTransferredBytes;
};
#pragma pack(pop)

class CStream {
public:
  /* 0004 */ bool m_bDetailedCloseInfo;
  /* 0008 */ SOCKET m_socket;
  /* 000C */ LONG m_nRef;
  /* 0010 */ DWORD m_dwIP;
  /* 0014 */ bool m_bRecv;
  /* 0018 */ DWORD m_dwCloseTime;
  /* 001C */ DWORD m_dwCloseStartTime;
  /* 0020 */ char unknown_0020[0x1030];
  /* 1050 */ CQueue m_SendQueue;
  /* 107C */ bool m_bSendable;
  /* 107D */ OVERLAPPEDEX m_ovSend;
  /* 209C */ CProcess* m_pProcess;
  /* 20A0 */ DWORD m_dwSessionID;
  /* 20A4 */ CCritSec m_cs;

  virtual ~CStream();

  // INLINED
  LONG AddRef() {
    return InterlockedIncrement(&m_nRef);
  }

  // INLINED
  LONG SubRef() {
    return InterlockedDecrement(&m_nRef);
  }

  // INLINED
  __forceinline void DetailedCloseInfo(const char* szFile, int nLine, DWORD dwIP, const char* szFunc, const char* szReason) {
    if (m_bDetailedCloseInfo) {
      char szIP[100];
      memset(szIP, 0, sizeof(szIP));
      CNetwork::m_cpSelf->GetTextIP(dwIP, szIP);
      CCriticalErrorLog::m_cpSelf->WriteFmt(szFile, nLine, "closed %s) func %s, reason %s", szIP, szFunc, szReason);
    }
  }

  void Close(const char* szFile, int nLine, DWORD dwTime);
  void InternalClose(const char* szFile, int nLine);
  bool Send(char* buf, DWORD dwLen, DWORD dwSessionID, bool bBroadCast);
};
