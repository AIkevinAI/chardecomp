#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include "CUserSessionObject.h"

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NDataTransferMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

// GLOBAL: gl_00182
static CSessionIdentityKeyGenerator g_SessionIdentityKeyGenerator;

#pragma pack(push, 1)
struct PACKET_HC_REFUSE_ENTER {
  /* 0000 */ short PacketType;
  /* 0002 */ unsigned char ErrorCode;
};
#pragma pack(pop)

// OFFSET: 0x00422DE7
// FUNCTION: fn_01047
CUserSessionObject::CUserSessionObject()
    : NInter(), NRecycleObject("UserSessionObject"), NObject(), m_ProcessStep(), unknown_0034(0), m_PacketHandler(), m_Scheduler(), m_MessageQueue(),
      m_IPAddr(), m_DisconnectReqCnt(0), m_DisconnectTime(0), m_DisconnectType(0), m_SessionIdentityKey(0), unknown_0138(false) {
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
}

// OFFSET: 0x00422ECC
// FUNCTION: fn_01048
CUserSessionObject::lcProcessStep::lcProcessStep() : m_Step(STEP_NONE), m_Time(timeGetTime()) {}

// OFFSET: 0x00422F21
// FUNCTION: fn_01050
CUserSessionObject::~CUserSessionObject() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00422FDE
// FUNCTION: fn_01052
unsigned int CSessionIdentityKeyGenerator::operator()() {
  if (m_Key >= 0x7FFFFFFF) {
    m_Key = 1;
  }
  return ++m_Key;
}

// OFFSET: 0x00423084
// FUNCTION: fn_01059
void CUserSessionObject::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  NNetworkLog::m_cpSelf->WriteFmt(in_pFileName, in_Line, "CUserSessionObject::AddDisconnectReqCnt");
  unknown_0034 = 0;
}

// OFFSET: 0x004230B2
// FUNCTION: fn_01060
int CUserSessionObject::GetDisconnectReqCnt() {
  return m_DisconnectReqCnt;
}

// OFFSET: 0x004230B9
// FUNCTION: fn_01061
void CUserSessionObject::Open(NStreamObject* in_pStreamObject, const unsigned long in_IPAddr) {
  m_pStreamObject = in_pStreamObject;
  unknown_0138 = false;
  m_IPAddr.m_IPAddr = in_IPAddr;

  m_PacketHandler.Close();
  m_PacketHandler.Init(this);
  m_Scheduler.m_Tasks.clear();
  m_MessageQueue.Clear();

  m_ProcessStep.m_Step = lcProcessStep::STEP_CONNECT;
  m_ProcessStep.m_Time = timeGetTime();
  m_DisconnectReqCnt = 0;
  m_DisconnectTime = 0;
  m_DisconnectType = 0;
  m_PacketHandler.OnOpen();

  m_SessionIdentityKey = g_SessionIdentityKeyGenerator();
  unknown_0034 = 0;
}

// OFFSET: 0x00423146
// FUNCTION: fn_01062
void CUserSessionObject::Reset() {
  unknown_0138 = false;
  m_pStreamObject = NULL;
  unknown_0034 = 0;
}

// OFFSET: 0x00423176
// FUNCTION: fn_01064
void CUserSessionObject::RefuseEnter(const unsigned long in_AID, const unsigned char in_ErrorCode) {
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    m_pStreamObject->Send(reinterpret_cast<const char*>(&in_AID), sizeof(in_AID));
  }

  PACKET_HC_REFUSE_ENTER packet = {0x6C};
  packet.ErrorCode = in_ErrorCode;
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    m_pStreamObject->Send(reinterpret_cast<const char*>(&packet), sizeof(packet));
  }

  m_DisconnectTime = timeGetTime() + 5000;
  m_DisconnectType = 0;
}

// OFFSET: 0x004231D9
// FUNCTION: fn_01065
void CUserSessionObject::ProcessMessage() {
  if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) != WAIT_OBJECT_0) {
    return;
  }

  std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> ret = m_MessageQueue.Get();
  if (std::get<0>(ret) == true) {
    switch (std::get<1>(ret)) {
    case MSG_CLOSE:
      if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
        this->AddDisconnectReqCnt(NDataTransferMgr::m_cpSelf->GetStr(std::get<2>(ret)).c_str(), std::get<3>(ret));
      }
      break;
    }
  }
}

// OFFSET: 0x004232F4
// FUNCTION: fn_01067
bool CUserSessionObject::Process() {
  this->ProcessMessage();
  m_Scheduler.Process(this);

  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    if (this->GetDisconnectReqCnt() == 0) {
      static_cast<NPacketHandler&>(m_PacketHandler).Slot04();
      if (m_DisconnectTime != 0 && m_DisconnectTime < timeGetTime()) {
        this->AddDisconnectReqCnt("Server\\UserServer\\CUserSessionObject.cpp", 145);
      }
    } else {
      m_ProcessStep.m_Step = lcProcessStep::STEP_CLOSE_REQ;
      m_ProcessStep.m_Time = timeGetTime();
    }
  } else if (m_ProcessStep.m_Step != lcProcessStep::STEP_NONE) {
    this->ProcessClose();
  }

  return m_ProcessStep.m_Step != lcProcessStep::STEP_NONE;
}

// OFFSET: 0x00423374
// FUNCTION: fn_01068
void CUserSessionObject::ProcessClose() {
  switch (m_ProcessStep.m_Step) {
  case lcProcessStep::STEP_CLOSE_REQ:
    m_pStreamObject->Close("Server\\UserServer\\CUserSessionObject.cpp", 292);
    m_ProcessStep.m_Step = lcProcessStep::STEP_WAIT_IOCP;
    m_ProcessStep.m_Time = timeGetTime();
    break;
  case lcProcessStep::STEP_WAIT_IOCP:
    if (m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt <= 0) {
      m_ProcessStep.m_Step = lcProcessStep::STEP_WAIT_CLOSE;
      m_ProcessStep.m_Time = timeGetTime();
    } else if (m_ProcessStep.m_Time + 10000 < timeGetTime()) {
      NNetworkLog::m_cpSelf->WriteFmt(
        "Server\\UserServer\\CUserSessionObject.cpp",
        306,
        "IOCP\xbf\xa1 \xc0\xa7\xc0\xd3\xb5\xc8 \xc0\xdb\xbe\xf7\xc0\xcc \xb8\xb6\xb9\xab\xb8\xae \xb5\xc7\xc1\xf6 \xbe\xca\xbe\xd2\xb4\xd9(%d)",
        m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt
      );
      m_ProcessStep.m_Step = lcProcessStep::STEP_WAIT_CLOSE;
      m_ProcessStep.m_Time = timeGetTime();
    }
    break;
  case lcProcessStep::STEP_WAIT_CLOSE:
    if (timeGetTime() - m_ProcessStep.m_Time >= 3000) {
      static_cast<NPacketHandler&>(m_PacketHandler).Slot14(reinterpret_cast<int>("Server\\UserServer\\CUserSessionObject.cpp"), 316);
      m_ProcessStep.m_Step = lcProcessStep::STEP_NONE;
      m_ProcessStep.m_Time = timeGetTime();
    }
    break;
  }
}

// OFFSET: 0x00423455
// FUNCTION: fn_01069
void CUserSessionObject::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00423464
// FUNCTION: fn_01070
bool CUserSessionObject::Send(const char* in_pBuf, const unsigned int in_Size) {
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    return m_pStreamObject->Send(in_pBuf, in_Size);
  }
  return false;
}

// OFFSET: 0x0042347F
// FUNCTION: fn_01071
void CUserSessionObject::SetDisconnectTime(const unsigned long in_Time, const int in_Type) {
  m_DisconnectTime = in_Time;
  m_DisconnectType = in_Type;
}
