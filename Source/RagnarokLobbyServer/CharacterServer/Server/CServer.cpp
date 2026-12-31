#include "CServer.h"

// OFFSET: 0x00421A13
// FUNCTION: fn_00989
CServer::CServer(const std::string in_Name) : m_Name(in_Name) {}

// OFFSET: 0x00421A6D
// FUNCTION: fn_00990
CServer::~CServer() {}

// FOLDED: fn_00887
std::string CServer::GetName() const {
  return m_Name;
}
