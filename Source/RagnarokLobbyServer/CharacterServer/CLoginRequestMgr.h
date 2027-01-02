#pragma once

#include <windows.h>

#include <map>

class CUserProcess;

class CLoginRequestMgr {
public:
  struct lcRequest {
    /* 0000 */ CUserProcess* m_pProcess;
    /* 0004 */ int m_SessionID;
    /* 0008 */ int m_AuthCode;
    /* 000C */ int m_IP;
  };

  typedef std::map<unsigned long, lcRequest> REQUESTCONTAINER;

  static CLoginRequestMgr* m_cpSelf;

  static bool CreateInstance();
  static void DestroyInstance();

  /* 0000 */ bool m_bOK;
  /* 0004 */ REQUESTCONTAINER m_RequestContainer;
  /* 000C */ CRITICAL_SECTION m_CS;

  CLoginRequestMgr();
  ~CLoginRequestMgr();

  bool Pop(const unsigned long in_AID, lcRequest* out_pRequest);
  void Push(const unsigned long in_AID, const lcRequest& in_Request);
  bool IsExist(const unsigned long in_AID);
};
