#pragma once

#include "RagnarokLobbyServer/common/NIPAddr.h"
#include "RagnarokLobbyServer/common/NSF_nexus_server_framework/NAsyncWork.h"

#include <string>

class CAsyncDBLog_CharacterCreate : public NAsyncWork {
public:
  static const char* m_pName;

  /* 0028 */ unsigned long m_AID;
  /* 002C */ unsigned long m_GID;
  /* 0030 */ std::string m_CharName;
  /* 0048 */ NIPAddr m_IPAddr;

  virtual void Reset();
  virtual ~CAsyncDBLog_CharacterCreate();
  virtual bool Process();

  CAsyncDBLog_CharacterCreate();
  void Init(const unsigned long in_AID, const unsigned long in_GID, const std::string in_CharName, const NIPAddr in_IPAddr);
};
