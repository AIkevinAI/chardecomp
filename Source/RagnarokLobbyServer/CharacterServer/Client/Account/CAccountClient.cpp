#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObject.h"

#include "CAccountClient.h"

#include "CAccountClientPacketLengthMgr.h"
#include "RagnarokLobbyServer/CharacterServer/Client/CClientMgr.h"
#include "RagnarokLobbyServer/common/CCriticalErrorLog.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NDataTransferMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NMessageMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NOutputTextMgr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NRecvPacketHistory.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/Network_IOCP/NStreamObjectMgr.h"

#include <new>
#include <typeinfo>

// GLOBAL: gl_00039
CAccountClient* CAccountClient::m_cpSelf = NULL;

// GLOBAL: gl_00040
NRecvPacketHistory g_RecvPacketHistory(5);

namespace {
#pragma pack(push, 1)
struct PACKET_HA_LIVE_PING {
  /* 0000 */ short PacketType;
};
#pragma pack(pop)

class NClientStreamOperationPacketLength : public NStreamOperationPacketLength {
public:
  virtual int GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength);
};

class lcCAccountClientLivePing : public NSchedulerTask<CAccountClient> {
public:
  virtual bool operator()(CAccountClient* in_cpOwner);

  lcCAccountClientLivePing();
};

// GLOBAL: gl_00041
NClientStreamOperationPacketLength g_PacketLength;

// OFFSET: 0x0041EF58
// FUNCTION: fn_00866
int NClientStreamOperationPacketLength::GetPacketLength(const char* in_pBuf, const unsigned int in_DataLength) {
  if (in_DataLength < 2) {
    return 0;
  }

  const unsigned short packetID = *(const unsigned short*)in_pBuf;
  const CAccountClientPacketLengthMgr::lcPacketLength length = CAccountClientPacketLengthMgr::m_cpSelf->GetPacketLength(packetID);
  unsigned short packetSize;
  if (length.m_Type == CAccountClientPacketLengthMgr::lcPacketLength::TYPE_FIXED) {
    packetSize = length.m_MinSize;
  } else if (length.m_Type == CAccountClientPacketLengthMgr::lcPacketLength::TYPE_VARIABLE) {
    if (in_DataLength < 4) {
      return 0;
    }

    packetSize = *(const unsigned short*)&in_pBuf[2];
    if (packetSize < length.m_MinSize || packetSize > length.m_MaxSize) {
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("Client\\Account\\CAccountClient.cpp", 85, "[ASVR] unknown packet received header(%d)", packetID);
      CCriticalErrorLog::m_cpSelf->WriteFmtAlways("Client\\Account\\CAccountClient.cpp", 86, "[ASVR] history:%s", g_RecvPacketHistory.Get().c_str());
      return -1;
    }
  } else {
    CCriticalErrorLog::m_cpSelf->WriteFmtAlways("Client\\Account\\CAccountClient.cpp", 92, "[ASVR] unknown packet received header(%d)", packetID);
    CCriticalErrorLog::m_cpSelf->WriteFmtAlways("Client\\Account\\CAccountClient.cpp", 93, "[ASVR] history:%s", g_RecvPacketHistory.Get().c_str());
    return -1;
  }

  if (packetSize > in_DataLength) {
    return 0;
  }

  g_RecvPacketHistory.Add(packetID, packetSize);
  return packetSize;
}

// OFFSET: 0x0041EDD1
// FUNCTION: fn_00857
lcCAccountClientLivePing::lcCAccountClientLivePing() : NSchedulerTask<CAccountClient>(1, timeGetTime() + 3000) {}

// OFFSET: 0x0041F077
// FUNCTION: fn_00868
bool lcCAccountClientLivePing::operator()(CAccountClient* in_cpOwner) {
  const unsigned long curTime = timeGetTime();
  if (curTime - in_cpOwner->m_PacketHandler.m_LastRecvTime > 18000) {
    in_cpOwner->AddDisconnectReqCnt("Client\\Account\\CAccountClient.cpp", 182);
    return true;
  }

  if (curTime - in_cpOwner->m_LastSendTime > 3000) {
    PACKET_HA_LIVE_PING packet;
    packet.PacketType = 0x2ADC;
    in_cpOwner->Send(reinterpret_cast<const char*>(&packet), sizeof(packet));
  }

  m_Time += 3000;
  return false;
}
}

// OFFSET: 0x0041ECD8
// FUNCTION: fn_00856
CAccountClient::CAccountClient(const std::string in_Name, const NIPAddr in_IPAddr, const int in_Port)
    : CClient(in_Name, in_IPAddr, in_Port), m_pStreamObject(NULL), m_bConnected(false), m_LastSendTime(timeGetTime()) {
  m_bOK = false;
  NMessageMgr::m_cpSelf->Insert(this->GetMyID(), this);
  if (this->Init()) {
    m_bOK = true;
  }
}

// OFFSET: 0x0041EE13
// FUNCTION: fn_00858
CAccountClient::lcProcessStep::lcProcessStep() : m_Step(STEP_NONE), m_Time(timeGetTime()) {}

// OFFSET: 0x0041EEC2
// FUNCTION: fn_00862
CAccountClient::~CAccountClient() {
  this->Destroy();
  NMessageMgr::m_cpSelf->Remove(this->GetMyID(), this);
}

// OFFSET: 0x0041F240
// FUNCTION: fn_00879
void CAccountClient::AddDisconnectReqCnt(const char* in_pFileName, const int in_Line) {
  ++m_DisconnectReqCnt;
  CCriticalErrorLog::m_cpSelf->WriteFmtAlways(in_pFileName, in_Line, "CAccountClient::AddDisconnectReqCnt");
}

// OFFSET: 0x0041F263
// FUNCTION: fn_00880
bool CAccountClient::AsyncSend(const char* in_pBuf, const unsigned int in_Size) {
  return this->Send(in_pBuf, in_Size);
}

// OFFSET: 0x0041F26C
// FUNCTION: fn_00881
void CAccountClient::OnConnect(SOCKET in_hSocket) {
  if (m_pStreamObject == NULL) {
    closesocket(in_hSocket);
    return;
  }
  if (!m_pStreamObject->Open(in_hSocket)) {
    closesocket(in_hSocket);
    return;
  }

  m_ProcessStep.Set(lcProcessStep::STEP_CONNECT);
  m_DisconnectReqCnt = 0;
  m_bConnected = true;
  m_LastSendTime = timeGetTime();
  m_Scheduler.Insert(std::tr1::shared_ptr<NSchedulerTask<CAccountClient> >(new (std::nothrow) lcCAccountClientLivePing()));

  NOutputTextMgr::m_cpSelf->InsertFmt("[%s] connect complete %s(%d)", this->GetName().c_str(), this->GetIPAddr().c_str(), m_Port);
  CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\Account\\CAccountClient.cpp", 244, "[acc connection] [%s] connect complete %s(%d)", this->GetName().c_str(), this->GetIPAddr().c_str(), m_Port);

  m_PacketHandler.OnConnect();
  g_RecvPacketHistory.m_History.clear();
}

// OFFSET: 0x0041F40B
// FUNCTION: fn_00882
bool CAccountClient::Init() {
  if (!CAccountClientPacketLengthMgr::CreateInstance()) {
    return false;
  }

  m_pStreamObject = NStreamObjectMgr::m_cpSelf->Alloc(512000, 512000);
  m_PacketHandler.Init(this);
  if (m_pStreamObject == NULL) {
    return false;
  }

  this->Reset();
  return true;
}

// OFFSET: 0x0041F453
// FUNCTION: fn_00883
bool CAccountClient::CreateInstance(const NIPAddr in_IPAddr, const int in_Port) {
  if (m_cpSelf != NULL) {
    return false;
  }

  m_cpSelf = new (std::nothrow) CAccountClient("AccountClient", in_IPAddr, in_Port);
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

// OFFSET: 0x0041F50B
// FUNCTION: fn_00884
void CAccountClient::Destroy() {
  if (m_pStreamObject != NULL) {
    NStreamObjectMgr::m_cpSelf->Free(m_pStreamObject);
    m_pStreamObject = NULL;
  }
  CAccountClientPacketLengthMgr::DestroyInstance();
}

// OFFSET: 0x0041F531
// FUNCTION: fn_00885
void CAccountClient::DestroyInstance() {
  if (m_cpSelf != NULL) {
    delete m_cpSelf;
    m_cpSelf = NULL;
  }
}

// OFFSET: 0x0041F54A
// FUNCTION: fn_00886
int CClient::GetDisconnectReqCnt() {
  return this->m_DisconnectReqCnt;
}

// OFFSET: 0x0041F54E
// FUNCTION: fn_00887
std::string CClient::GetName() {
  return m_Name;
}

// OFFSET: 0x0041F580
// FUNCTION: fn_00888
std::string CClient::GetIPAddr() {
  return NIPAddrc(m_IPAddr);
}

// OFFSET: 0x0041F5CF
// FUNCTION: fn_00889
void CAccountClient::Reset() {
  m_pStreamObject->Init(&m_PacketHandler, &g_PacketLength);
}

// OFFSET: 0x0041F605
// FUNCTION: fn_00891
void CAccountClient::ProcessMessage() {
  if (WaitForSingleObject(m_MessageQueue.m_hSemaphore, 0) == WAIT_OBJECT_0) {
    std::tuple<bool, const unsigned int, const unsigned int, const unsigned int> ret = m_MessageQueue.Get();
    if (std::get<0>(ret) == true) {
      const unsigned int message = std::get<1>(ret);
      const unsigned int wParam = std::get<2>(ret);
      const unsigned int lParam = std::get<3>(ret);
      if (message == 0x20000) {
        if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
          this->AddDisconnectReqCnt(NDataTransferMgr::m_cpSelf->GetStr(wParam).c_str(), lParam);
        }
      }
    }
  }
}

// OFFSET: 0x0041F710
// FUNCTION: fn_00893
void CAccountClient::Process() {
  this->ProcessMessage();
  m_Scheduler.Process(this);

  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    if (this->GetDisconnectReqCnt() == 0) {
      static_cast<NPacketHandler&>(m_PacketHandler).Process();
    } else {
      m_ProcessStep.Set(lcProcessStep::STEP_CLOSE_REQ);
    }
  } else if (m_ProcessStep.m_Step != lcProcessStep::STEP_NONE) {
    this->ProcessClose();
  }
}

// OFFSET: 0x0041F75E
// FUNCTION: fn_03482
void CAccountClient::ProcessClose() {
  switch (m_ProcessStep.m_Step) {
  case lcProcessStep::STEP_CLOSE_REQ:
    m_Scheduler.Init();
    m_pStreamObject->Close("Client\\Account\\CAccountClient.cpp", 317);
    m_ProcessStep.Set(lcProcessStep::STEP_WAIT_IOCP);
    break;
  case lcProcessStep::STEP_WAIT_IOCP:
    if (m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt <= 0) {
      m_ProcessStep.Set(lcProcessStep::STEP_WAIT_CLOSE);
    } else if (m_ProcessStep.m_Time + 10000 < timeGetTime()) {
      CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\Account\\CAccountClient.cpp", 331,
                                            "IOCP\xbf\xa1 \xc0\xa7\xc0\xd3\xb5\xc8 \xc0\xdb\xbe\xf7\xc0\xcc \xb8\xb6\xb9\xab\xb8\xae \xb5\xc7\xc1\xf6 \xbe\xca\xbe\xd2\xb4\xd9(%d)",
                                            m_pStreamObject->m_SendRefCnt + m_pStreamObject->m_RecvRefCnt);
      m_ProcessStep.Set(lcProcessStep::STEP_WAIT_CLOSE);
    }
    break;
  case lcProcessStep::STEP_WAIT_CLOSE:
    if (m_ProcessStep.m_Time + 10000 > timeGetTime()) {
      m_ProcessStep.Set(lcProcessStep::STEP_NONE);
      m_PacketHandler.OnClose("Client\\Account\\CAccountClient.cpp", 342);
      m_bConnected = false;
      NOutputTextMgr::m_cpSelf->InsertFmt("[%s] disconnected %s(%d)", this->GetName().c_str(), this->GetIPAddr().c_str(), this->GetPort());
      CCriticalErrorLog::m_cpSelf->WriteFmt("Client\\Account\\CAccountClient.cpp", 345, "[acc connection] [%s] disconnected %s(%d)", this->GetName().c_str(), this->GetIPAddr().c_str(), this->GetPort());
      NMessageMgr::m_cpSelf->Post(CClientMgr::m_cpSelf->GetMyID(), 0x690003, this->GetMyID(), 0);
    }
    break;
  }
}

// OFFSET: 0x0041F954
// FUNCTION: fn_00894
void CAccountClient::Receive(const unsigned int in_Msg, const unsigned int in_wParam, const unsigned int in_lParam) {
  m_MessageQueue.Put(in_Msg, in_wParam, in_lParam);
}

// OFFSET: 0x0041F960
// FUNCTION: fn_00895
bool CAccountClient::Send(const char* in_pBuf, const unsigned int in_Size) {
  if (m_ProcessStep.m_Step == lcProcessStep::STEP_CONNECT) {
    m_LastSendTime = timeGetTime();
    return m_pStreamObject->Send(in_pBuf, in_Size);
  }
  return false;
}

namespace {
class lcRefCountBase {
public:
  void* GetDeleter(const std::type_info& type) const;
};

// OFFSET: 0x0041F9BE
// FUNCTION: fn_00897
void* lcRefCountBase::GetDeleter(const std::type_info& type) const {
  return 0;
}
}
