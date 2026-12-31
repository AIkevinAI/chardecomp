#pragma once

#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NRecycleObject.h"

class NAsyncWork : public NRecycleObject {
public:
  /* 0020 */ __int64 m_Time;

  NAsyncWork(const std::string in_Name);
  virtual ~NAsyncWork();

  virtual bool Process();
  virtual void Complete();
};
