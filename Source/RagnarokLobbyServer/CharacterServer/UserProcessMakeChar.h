#pragma once

#include "CharInfo.h"

#include <utility>

class CUserProcess;
struct USERINFO;

std::pair<bool, bool> CheckMakeCharSlot(
  DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, std::vector<CHARINFO> in_CharInfoList, int in_nCharCount, int in_nCharNum
);
std::pair<bool, bool> CheckMakeCharEnable(DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess);
void LogMakeChar(DWORD in_dwIP, const USERINFO& in_UserInfo, const CHARINFO* in_pCharInfo);
std::pair<bool, bool> CheckMakeCharName(DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, char* in_pCharName);
std::pair<bool, bool> CheckMakeCharRateType(
  DWORD in_dwSessionID, const USERINFO& in_UserInfo, CUserProcess* in_pProcess, int in_nCharNum, const char* in_pCharName
);
void SendAcceptMakeChar(DWORD in_dwSessionID, CUserProcess* in_pProcess, const CHARINFO* in_pCharInfo);
void SendRefuseEnter(DWORD in_dwSessionID, CUserProcess* in_pProcess, unsigned char in_ErrorCode);
void SendRefuseMakeChar(DWORD in_dwSessionID, CUserProcess* in_pProcess, unsigned char in_ErrorCode);
