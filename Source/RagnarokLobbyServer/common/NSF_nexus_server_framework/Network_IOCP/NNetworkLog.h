#pragma once

#include "RagnarokLobbyServer/common/NFileLog.h"

class NNetworkLog : public NFileLog {
public:
  static NNetworkLog* m_cpSelf;
};
