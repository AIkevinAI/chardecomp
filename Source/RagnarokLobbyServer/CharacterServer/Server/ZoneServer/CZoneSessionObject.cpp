#include "CZoneSessionObject.h"

#include "CZoneServer.h"
#include "RagnarokLobbyServer/CharacterServer/CZoneServerInfoList.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NDataTransferMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NNetworkLog.h"

#pragma pack(push, 1)
struct PACKET_2A24 {
  /* 0000 */ short PacketType;
  /* 0002 */ int ServerID;
  /* 0006 */ bool bConnected;
  /* 0007 */ bool bFull;
};
#pragma pack(pop)

// OFFSET: 0x00424A7C
// FUNCTION: fn_01130
CZoneSessionObject::lcProcessStep::lcProcessStep() : m_Step(STEP_NONE), m_Time(timeGetTime()) {}

// OFFSET: 0x004249AD
// FUNCTION: fn_01129
CZoneSessionObject::CZoneSessionObject()
    : NRecycleObject("ZoneSessionObject"), m_DisconnectReqCnt(0), m_DisconnectTime(0) {
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
}

// OFFSET: 0x00424ADD
// FUNCTION: fn_01132
CZoneSessionObject::~CZoneSessionObject() {
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x00424C2E
// FUNCTION: fn_01140
void CZoneSessionObject::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  NNetworkLog::m_cpSelf->WriteFmt(in_pFileName, in_Line, "CZoneSessionObject::AddDisconnectReqCnt");
}

// OFFSET: 0x00424C5B
// FUNCTION: fn_01142
void CZoneSessionObject::Init(NStreamObject* in_pStreamObject, const unsigned long in_IP) {
  m_pStreamObject = in_pStreamObject;
  m_IPAddr.m_IPAddr = in_IP;
  m_PacketHandler.Init(this);
  m_Scheduler.Init();
  m_MessageQueue.Clear();
  m_ProcessStep.Set(lcProcessStep::STEP_CONNECT);
  m_DisconnectReqCnt = 0;
  m_DisconnectTime = 0;
}

// OFFSET: 0x00424CB5
// FUNCTION: fn_01143
void CZoneSessionObject::Reset() {
  m_pStreamObject = NULL;
}

// OFFSET: 0x00424CBD
// FUNCTION: fn_01144
template <>
void NScheduler<CZoneSessionObject>::Insert(std::shared_ptr<NSchedulerTask<CZoneSessionObject> >& in_Task) {
  if (in_Task.get() != NULL) {
    m_TaskContainer.insert(in_Task);
  }
}

// OFFSET: 0x00424D67
// FUNCTION: fn_01146
template <>
bool NScheduler<CZoneSessionObject>::Process(CZoneSessionObject* in_pOwner) {
  TASK_CONTAINER_ITER iter = m_TaskContainer.begin();
  if (iter == m_TaskContainer.end()) {
    return false;
  }

  std::shared_ptr<NSchedulerTask<CZoneSessionObject> > task = *iter;
  if (task->GetTime() > timeGetTime()) {
    return false;
  }

  m_TaskContainer.erase(iter);
  if (!(*task)(in_pOwner)) {
    this->Insert(task);
  }
  return true;
}

// OFFSET: 0x00424DF6
// FUNCTION: fn_01147
bool CZoneSessionObject::Process() {
  this->ProcessMessage();
  m_Scheduler.Process(this);

  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    if (this->GetDisconnectReqCnt() == 0) {
      static_cast<NPacketHandler&>(m_PacketHandler).Slot04();
    } else {
      m_ProcessStep.Set(lcProcessStep::STEP_DISCONNECT_1);
    }
  } else if (m_ProcessStep.m_Step != lcProcessStep::STEP_NONE) {
    this->ProcessClose();
  }

  return m_ProcessStep.m_Step != lcProcessStep::STEP_NONE;
}

// OFFSET: 0x00424E4E
// FUNCTION: fn_01148
void CZoneSessionObject::ProcessClose() {
  switch (m_ProcessStep.m_Step) {
  case lcProcessStep::STEP_DISCONNECT_1: {
    m_pStreamObject->Close("Server\\ZoneServer\\CZoneSessionObject.cpp", 199);
    m_ProcessStep.Set(lcProcessStep::STEP_DISCONNECT_2);

    int nServerID = CZoneServerInfoList::m_cpSelf->GetSID(m_IPAddr.m_IPAddr, m_PacketHandler.m_Process.m_nPort);
    CZoneServerInfoList::m_cpSelf->SetConnect(nServerID, 0);

    PACKET_2A24 packet;
    packet.PacketType = 0x2A24;
    packet.ServerID = nServerID;
    packet.bConnected = false;
    packet.bFull = false;
    CZoneServer::m_cpSelf->SendAll(reinterpret_cast<char*>(&packet), sizeof(packet));
    break;
  }
  case lcProcessStep::STEP_DISCONNECT_2:
    if (m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt <= 0) {
      m_ProcessStep.Set(lcProcessStep::STEP_DISCONNECT_3);
    } else if (m_ProcessStep.m_Time + 10000 < timeGetTime()) {
      NNetworkLog::m_cpSelf->WriteFmt("Server\\ZoneServer\\CZoneSessionObject.cpp", 234, "IOCP\xbf\xa1 \xc0\xa7\xc0\xd3\xb5\xc8 \xc0\xdb\xbe\xf7\xc0\xcc \xb8\xb6\xb9\xab\xb8\xae \xb5\xc7\xc1\xf6 \xbe\xca\xbe\xd2\xb4\xd9(%d)",
                                      m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt);
      m_ProcessStep.Set(lcProcessStep::STEP_DISCONNECT_3);
    }
    break;
  case lcProcessStep::STEP_DISCONNECT_3:
    if (timeGetTime() - m_ProcessStep.m_Time >= 10000) {
      m_ProcessStep.Set(lcProcessStep::STEP_NONE);
    }
    break;
  }
}
// OFFSET: 0x00424CDB
// FUNCTION: fn_01145
void CZoneSessionObject::ProcessMessage() {
  if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
    std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> ret = m_MessageQueue.Get();
    if (std::get<0>(ret) == true) {
      if (std::get<1>(ret) == 0x20000) {
        if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
          this->AddDisconnectReqCnt(NDataTransferMgr::m_cpSelf->GetStr(std::get<2>(ret)).c_str(), std::get<3>(ret));
        }
      }
    }
  }
}

// OFFSET: 0x00424F74
// FUNCTION: fn_01149
void CZoneSessionObject::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x00424F83
// FUNCTION: fn_01150
bool CZoneSessionObject::Send(const char* in_pBuf, const unsigned int in_Size) {
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    return m_pStreamObject->Send(in_pBuf, in_Size);
  }
  return false;
}
