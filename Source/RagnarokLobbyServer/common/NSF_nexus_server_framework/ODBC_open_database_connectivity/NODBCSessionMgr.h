#pragma once

#include <windows.h>

#include <deque>
#include <hash_map>
#include <string>
#include <tuple>
#include <vector>

#include "NODBCSessionThread.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NInter.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageQueue.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NObject.h"

class NODBCSessionObject;

class NODBCSessionMgr : public NObject, public NInter {
public:
  typedef NODBCSessionThread::ERRORCALLBACK ERRORCALLBACK;

  enum enumMessage {
    MSG_CONNECT_RESULT = 0x30000,
  };

  class lcSession {
  public:
    /* 0004 */ const std::string m_Name;
    /* 001C */ const std::string m_ConnectionStr;
    /* 0034 */ const unsigned int m_MaxSessionCnt;
    /* 0038 */ std::vector<NODBCSessionObject*> m_SessionList;
    /* 0044 */ std::vector<NODBCSessionObject*> m_DisConnectList;
    /* 0050 */ std::deque<NODBCSessionObject*> m_FreeList;

    virtual ~lcSession();

    lcSession(const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_MaxSessionCnt);
  };

  typedef stdext::hash_map<std::string, lcSession> SESSIONMAP;

  static NODBCSessionMgr* m_cpSelf;

  static bool CreateInstance(ERRORCALLBACK in_pErrorCallBack);
  static void DestroyInstance();

  /* 000C */ SESSIONMAP m_SessionMap;
  /* 002C */ bool m_bOK;
  /* 0030 */ CRITICAL_SECTION m_CS;
  /* 0048 */ NMessageQueue m_MessageQueue;
  /* 0080 */ NODBCSessionThread* m_cpThread;
  /* 0084 */ ERRORCALLBACK m_pErrorCallBack;

  virtual ~NODBCSessionMgr();
  virtual void Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam);

  NODBCSessionMgr(ERRORCALLBACK in_pErrorCallBack);

  bool Create(const int in_ThreadCnt);
  void Destroy();
  void MessageProcess();
  std::tuple<bool, std::string, std::string, int> InsertSession(
    const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_MaxSessionCnt
  );
  NODBCSessionObject* GetSession(const std::string in_Name);
  void ReleaseSession(NODBCSessionObject* in_cpSessionObject);
  bool Start();
  void Stop();

  // INLINED
  bool isOK() const {
    return m_bOK;
  }
};

// INLINED
inline NODBCSessionMgr* InstanceNODBCSessionMgr() {
  return NODBCSessionMgr::m_cpSelf;
}
