#include <winsock2.h>

#include "CProcessMgr.h"

#include "CFPS.h"
#include "CUserVerify.h"
#include "RagnarokLobbyServer/CharacterServer/AsyncDBLog/CAsyncDBLogMgr.h"
#include "RagnarokLobbyServer/CharacterServer/AsyncWork/CAsyncWorkMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Client/CClientMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Server/CServerMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkMgr.h"
#include "RagnarokLobbyServer/common/ThreadSafeBuffer.h"

#include <new>

// GLOBAL: gl_00067
CProcessMgr* CProcessMgr::m_cpSelf = NULL;

// OFFSET: 0x0040BB91
// FUNCTION: fn_00343
CProcessMgr::CProcessMgr() : NThread("ProcessMgr") {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  m_bOK = true;
}

// OFFSET: 0x0040BC25
// FUNCTION: fn_00344
CProcessMgr::~CProcessMgr() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0040BD0B
// FUNCTION: fn_00351
void CProcessMgr::Shutdown() {
  CAsyncDBLogMgr::m_cpSelf->Stop();
  CAsyncDBLogMgr::DestroyInstance();
}

// OFFSET: 0x0040BD1B
// FUNCTION: fn_00352
bool CProcessMgr::CreateInstance() {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CProcessMgr();
  if (m_cpSelf == NULL) {
    return false;
  }
  if (!m_cpSelf->m_bOK) {
    delete m_cpSelf;
    m_cpSelf = NULL;
    return false;
  }
  return true;
}

// OFFSET: 0x0040BD85
// FUNCTION: fn_00353
void CProcessMgr::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0040BD9D
// FUNCTION: fn_00354
void CProcessMgr::PostThreadQuitMessage() {
  m_MessageQueue.Put(MSG_THREAD_QUIT, 0, 0);
}

// FOLDED: fn_02369
void CProcessMgr::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0040BDAF
// FUNCTION: fn_00355
bool CProcessMgr::Start() {
  if (!NNetworkMgr::m_cpSelf->Start()) {
    return false;
  }
  if (!CClientMgr::m_cpSelf->Start()) {
    return false;
  }
  if (!CServerMgr::m_cpSelf->Start()) {
    return false;
  }
  if (!CAsyncWorkMgr::m_cpSelf->Start()) {
    return false;
  }
  if (!this->Begin()) {
    return false;
  }
  return true;
}

// OFFSET: 0x0040BE00
// FUNCTION: fn_00356
std::tuple<bool, std::string, std::string, int> CProcessMgr::Startup() {
  if (!CAsyncDBLogMgr::CreateInstance(10)) {
    return std::tuple<bool, std::string, std::string, int>(false, "CAsyncDBLogMgr::CreateInstance()", "CProcessMgr.cpp", 86);
  }
  if (!CAsyncDBLogMgr::m_cpSelf->Start()) {
    return std::tuple<bool, std::string, std::string, int>(false, "InstanceCAsyncDBLogMgr()->Start()", "CProcessMgr.cpp", 87);
  }

  return std::tuple<bool, std::string, std::string, int>(true, "good", "CProcessMgr.cpp", 90);
}

// OFFSET: 0x0040BEBB
// FUNCTION: fn_00357
void CProcessMgr::Stop() {
  this->End();
  CAsyncWorkMgr::m_cpSelf->Stop();
  CServerMgr::m_cpSelf->Stop();
  CClientMgr::m_cpSelf->Stop();
  NNetworkMgr::m_cpSelf->Stop();
}

// OFFSET: 0x0040BEEC
// FUNCTION: fn_00358
unsigned int CProcessMgr::ThreadFunction() {
  CFPS fps;

  std::tuple<bool, std::string, std::string, int> result = this->Startup();
  if (!std::get<0>(result)) {
    MessageBoxA(NULL, FormatResult(result), "CProcessMgr::Startup()", MB_OK);
    this->Shutdown();
    ExitProcess(0);
    return 0;
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("ProcessMgr Start...");

  bool bQuit = false;
  while (!bQuit) {
    fps.Check(60000);

    if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
      std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> message = m_MessageQueue.Get();
      if (std::get<0>(message) == true) {
        switch (std::get<1>(message)) {
        case MSG_THREAD_QUIT:
          bQuit = true;
          break;
        }
      }
    } else {
      DWORD startTime = timeGetTime();

      CServerMgr::m_cpSelf->Process();
      CAsyncWorkMgr::m_cpSelf->Process(50);
      CClientMgr::m_cpSelf->Process();
      CUserVerify::m_cpSelf->Process();
      CAsyncDBLogMgr::m_cpSelf->Process(1000);
      timeGetTime();

      DWORD elapsed = timeGetTime() - startTime;
      if (elapsed < 10) {
        Sleep(10 - elapsed);
      }
    }
  }

  NOutputTextMgr::m_cpSelf->InsertFmt("ProcessMgr End...");
  this->Shutdown();
  return 0;
}
