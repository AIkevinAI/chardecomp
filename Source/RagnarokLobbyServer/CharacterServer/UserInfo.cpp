#include "UserProcess.h"

// OFFSET: 0x0040C0E7
// FUNCTION: fn_00362
void SetUserInfoServerID(USERINFO* in_pUserInfo, int in_ServerID) {
  in_pUserInfo->ServerID = in_ServerID;
}
