#include "NODBCSessionMgr.h"

#include "NODBCSessionObject.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NSyncObject.h"

#include <algorithm>
#include <new>
#include <tuple>
#include <utility>

// GLOBAL: gl_00073
NODBCSessionMgr* NODBCSessionMgr::m_cpSelf = NULL;

// OFFSET: 0x004330B9
// FUNCTION: fn_01683
NODBCSessionMgr::NODBCSessionMgr(ERRORCALLBACK in_pErrorCallBack) : m_cpThread(NULL), m_pErrorCallBack(in_pErrorCallBack) {
  m_bOK = false;
  InitializeCriticalSection(&m_CS);
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Create(10)) {
    m_bOK = true;
  }
}

// OFFSET: 0x004331CA
// FUNCTION: fn_01685
NODBCSessionMgr::lcSession::lcSession(const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_MaxSessionCnt)
    : m_Name(in_Name), m_ConnectionStr(in_ConnectionStr), m_MaxSessionCnt(in_MaxSessionCnt) {}

// OFFSET: 0x00433328
// FUNCTION: fn_01691
NODBCSessionMgr::~NODBCSessionMgr() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
  DeleteCriticalSection(&m_CS);
}

// OFFSET: 0x004333A7
// FUNCTION: fn_01692
NODBCSessionMgr::lcSession::~lcSession() {}

// OFFSET: 0x004334D1
// FUNCTION: fn_01698
bool NODBCSessionMgr::Create(const int in_ThreadCnt) {
  m_cpThread = new (std::nothrow) NODBCSessionThread(m_pErrorCallBack);
  if (m_cpThread == NULL) {
    return false;
  }
  if (!m_cpThread->isOK()) {
    delete m_cpThread;
    m_cpThread = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0043353C
// FUNCTION: fn_01699
bool NODBCSessionMgr::CreateInstance(ERRORCALLBACK in_pErrorCallBack) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) NODBCSessionMgr(in_pErrorCallBack);
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->isOK()) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x004335AC
// FUNCTION: fn_01700
void NODBCSessionMgr::Destroy() {
  if (m_cpThread != NULL) {
    m_cpThread->Stop();
  }

  for (SESSIONMAP::iterator iter = m_SessionMap.begin(); iter != m_SessionMap.end(); ++iter) {
    for (std::vector<NODBCSessionObject*>::iterator objIter = iter->second.m_SessionList.begin(); objIter != iter->second.m_SessionList.end(); ++objIter) {
      (*objIter)->Disconnect();
    }
  }

  for (SESSIONMAP::iterator iter = m_SessionMap.begin(); iter != m_SessionMap.end(); ++iter) {
    for (std::vector<NODBCSessionObject*>::iterator objIter = iter->second.m_SessionList.begin(); objIter != iter->second.m_SessionList.end(); ++objIter) {
      delete *objIter;
    }
  }

  if (m_cpThread != NULL) {
    delete m_cpThread;
    m_cpThread = NULL;
  }
}

// OFFSET: 0x00433628
// FUNCTION: fn_01701
void NODBCSessionMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x00433717
// FUNCTION: fn_01703
NODBCSessionObject* NODBCSessionMgr::GetSession(const std::string in_Name) {
  NSyncObject sync(m_CS);

  SESSIONMAP::iterator iter = m_SessionMap.find(in_Name);
  if (iter != m_SessionMap.end()) {
    lcSession& session = iter->second;
    if (session.m_FreeList.size() != 0) {
      NODBCSessionObject* cpSessionObject = session.m_FreeList.front();
      session.m_FreeList.pop_front();
      return cpSessionObject;
    }

    this->MessageProcess();
    if (session.m_DisConnectList.empty()) {
      NODBCSessionObject* cpSessionObject = new (std::nothrow) NODBCSessionObject(session.m_Name, session.m_ConnectionStr);
      if (cpSessionObject != NULL) {
        if (!cpSessionObject->isOK()) {
          delete cpSessionObject;
        } else {
          session.m_SessionList.push_back(cpSessionObject);
          session.m_DisConnectList.push_back(cpSessionObject);
          NMessageMgr::m_cpSelf->Post(
            m_cpThread->GetMyID(), NODBCSessionThread::MSG_CONNECT, reinterpret_cast<unsigned int>(cpSessionObject), 0
          );
        }
      }
    }
  }
  return NULL;
}

// OFFSET: 0x00433640
// FUNCTION: fn_01702
void NODBCSessionMgr::MessageProcess() {
  std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> ret = m_MessageQueue.Get();
  if (std::get<0>(ret) != true) {
    return;
  }
  if (std::get<1>(ret) != MSG_CONNECT_RESULT) {
    return;
  }

  NODBCSessionObject* cpSessionObject = reinterpret_cast<NODBCSessionObject*>(std::get<2>(ret));
  if (cpSessionObject == NULL) {
    return;
  }

  SESSIONMAP::iterator iter = m_SessionMap.find(cpSessionObject->GetName());
  if (iter == m_SessionMap.end()) {
    return;
  }

  std::vector<NODBCSessionObject*>::iterator objIter =
    std::find(iter->second.m_DisConnectList.begin(), iter->second.m_DisConnectList.end(), cpSessionObject);
  if (objIter == iter->second.m_DisConnectList.end()) {
    return;
  }

  if (cpSessionObject->isConnect()) {
    iter->second.m_FreeList.push_back(cpSessionObject);
    iter->second.m_DisConnectList.erase(objIter);
  } else {
    NMessageMgr::m_cpSelf->Post(
      m_cpThread->GetMyID(), NODBCSessionThread::MSG_CONNECT, reinterpret_cast<unsigned int>(cpSessionObject), 0
    );
  }
}

// OFFSET: 0x00433869
// FUNCTION: fn_01704
void NODBCSessionMgr::ReleaseSession(NODBCSessionObject* in_cpSessionObject) {
  NSyncObject sync(m_CS);

  if (in_cpSessionObject == NULL) {
    return;
  }

  SESSIONMAP::iterator iter = m_SessionMap.find(in_cpSessionObject->GetName());
  if (iter == m_SessionMap.end()) {
    return;
  }

  std::vector<NODBCSessionObject*>::iterator objIter =
    std::find(iter->second.m_SessionList.begin(), iter->second.m_SessionList.end(), in_cpSessionObject);
  if (objIter == iter->second.m_SessionList.end()) {
    return;
  }

  if (in_cpSessionObject->isConnect()) {
    iter->second.m_FreeList.push_back(in_cpSessionObject);
  } else {
    iter->second.m_DisConnectList.push_back(in_cpSessionObject);
    NMessageMgr::m_cpSelf->Post(
      m_cpThread->GetMyID(), NODBCSessionThread::MSG_CONNECT, reinterpret_cast<unsigned int>(in_cpSessionObject), 0
    );
  }
}

// OFFSET: 0x00433936
// FUNCTION: fn_01705
void NODBCSessionMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00433942
// FUNCTION: fn_01706
std::tuple<bool, std::string, std::string, int> NODBCSessionMgr::InsertSession(
  const std::string in_Name, const std::string in_ConnectionStr, const unsigned int in_MaxSessionCnt
) {
  NSyncObject sync(m_CS);

  std::pair<SESSIONMAP::iterator, bool> insertResult = m_SessionMap.insert(std::make_pair(in_Name, lcSession(in_Name, in_ConnectionStr, in_MaxSessionCnt)));
  if (!insertResult.second) {
    return std::tuple<bool, std::string, std::string, int>(false, "m_SessionMap.insert()", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionMgr.cpp", 238);
  }

  for (unsigned int i = 1; i <= insertResult.first->second.m_MaxSessionCnt; ++i) {
    NODBCSessionObject* cpSessionObject = new (std::nothrow) NODBCSessionObject(insertResult.first->second.m_Name, insertResult.first->second.m_ConnectionStr);
    if (cpSessionObject == NULL) {
      return std::tuple<bool, std::string, std::string, int>(false, "new( nothrow ) NODBCSessionObject()", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionMgr.cpp", 245);
    }
    if (!cpSessionObject->isOK()) {
      delete cpSessionObject;
      return std::tuple<bool, std::string, std::string, int>(false, "cpSessionObject->isOK()", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionMgr.cpp", 246);
    }
    insertResult.first->second.m_SessionList.push_back(cpSessionObject);
  }

  for (std::vector<NODBCSessionObject*>::iterator objIter = insertResult.first->second.m_SessionList.begin(); objIter != insertResult.first->second.m_SessionList.end(); ++objIter) {
    NODBCSessionObject* cpSessionObject = *objIter;
    std::tuple<bool, std::string, std::string, int> connectResult = cpSessionObject->Connect();
    if (!std::get<0>(connectResult)) {
      return connectResult;
    }
    insertResult.first->second.m_FreeList.push_back(cpSessionObject);
  }

  return std::tuple<bool, std::string, std::string, int>(true, "good", "NSF(nexus server framework)\\ODBC(open database connectivity)\\NODBCSessionMgr.cpp", 260);
}

// OFFSET: 0x00433C77
// FUNCTION: fn_01707
bool NODBCSessionMgr::Start() {
  NSyncObject sync(m_CS);
  if (!m_cpThread->Start()) {
    return false;
  }
  return true;
}

// OFFSET: 0x00433CB9
// FUNCTION: fn_01708
void NODBCSessionMgr::Stop() {
  if (this == NULL) {
    return;
  }
  NSyncObject sync(m_CS);
  m_cpThread->Stop();
}
