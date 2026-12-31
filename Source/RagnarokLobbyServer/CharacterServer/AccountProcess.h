#pragma once

#include <winsock2.h>
#include <windows.h>

class CAccountClient {
public:
  /* 0000 */ char unknown_0000[0x2C];
  /* 002C */ DWORD m_dwIP;
};

extern bool g_bAccountConnected;

int GetAge(const char* in_pBirthday);
void OnAccountConnected(CAccountClient* in_pClient);
bool __stdcall OnAccountCheckNeverRecv(CAccountClient* in_pClient, char* in_pPacket);
