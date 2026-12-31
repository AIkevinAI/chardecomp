#pragma once

#include <winsock2.h>
#include <windows.h>

class CAccountClient;

extern bool g_bAccountConnected;

int GetAge(const char* in_pBirthday);
bool __stdcall OnAccountCheckNeverRecv(CAccountClient* in_pClient, char* in_pPacket);
