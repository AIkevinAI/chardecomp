#pragma once

#include <windows.h>

#include <stddef.h>

#include <vector>

struct CHARINFO {
  /* 0000 */ DWORD GID;
  /* 0008 */ __int64 exp;
  /* 0010 */ DWORD AID;
  /* 0014 */ int unknown_0014;
  /* 0018 */ int money;
  /* 0020 */ __int64 jobexp;
  /* 0028 */ int joblevel;
  /* 002C */ int bodystate;
  /* 0030 */ int healthstate;
  /* 0034 */ int effectstate;
  /* 0038 */ char unknown_0038[8];
  /* 0040 */ int hp;
  /* 0044 */ int maxhp;
  /* 0048 */ int sp;
  /* 004C */ int maxsp;
  /* 0050 */ int xPos;
  /* 0054 */ int yPos;
  /* 0058 */ int speed;
  /* 005C */ int jobpoint;
  /* 0060 */ int restartXPos;
  /* 0064 */ int restartYPos;
  /* 0068 */ int head;
  /* 006C */ int body;
  /* 0070 */ int weapon;
  /* 0074 */ int accessory;
  /* 0078 */ int accessory2;
  /* 007C */ int accessory3;
  /* 0080 */ int headpalette;
  /* 0084 */ int bodypalette;
  /* 0088 */ int shield;
  /* 008C */ char charname[26];
  /* 00A6 */ char mapname[18];
  /* 00B8 */ char restartMapname[18];
  /* 00CC */ int job;
  /* 00D0 */ int clevel;
  /* 00D4 */ int sppoint;
  /* 00D8 */ int Str;
  /* 00DC */ int Agi;
  /* 00E0 */ int Vit;
  /* 00E4 */ int Int;
  /* 00E8 */ int Dex;
  /* 00EC */ int Luk;
  /* 00F0 */ int CharNum;
  /* 00F4 */ char unknown_00F4[8];
  /* 00FC */ int DeleteReservedDate;
  /* 0100 */ int unknown_0100;
  /* 0104 */ int unknown_0104;
  /* 0108 */ int unknown_0108;
  /* 010C */ char sex;
  /* 0110 */ int unknown_0110;
};

C_ASSERT(sizeof(CHARINFO) == 0x118);
C_ASSERT(offsetof(CHARINFO, charname) == 0x8C);
C_ASSERT(offsetof(CHARINFO, job) == 0xCC);
C_ASSERT(offsetof(CHARINFO, CharNum) == 0xF0);
C_ASSERT(offsetof(CHARINFO, unknown_0110) == 0x110);

class CCharInfoList : public std::vector<CHARINFO> {
public:
  CHARINFO& operator[](size_t in_Index);
};
