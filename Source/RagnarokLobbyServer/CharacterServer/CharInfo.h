#pragma once

#include <windows.h>

#include <stddef.h>

#include <vector>

struct CHARINFO {
  /* 0000 */ DWORD GID;
  /* 0008 */ __int64 exp;
  /* 0010 */ DWORD AID;
  /* 0014 */ int GuildID;
  /* 0018 */ int money;
  /* 0020 */ __int64 jobexp;
  /* 0028 */ int joblevel;
  /* 002C */ int bodystate;
  /* 0030 */ int healthstate;
  /* 0034 */ int effectstate;
  /* 0038 */ char virtueAndHonor[8];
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
  /* 00F4 */ char haircolor[8];
  /* 00FC */ int DeleteReservedDate;
  /* 0100 */ int robe;
  /* 0104 */ int chrSlotChangeCnt;
  /* 0108 */ int charNameChangeCnt;
  /* 010C */ char sex;
  /* 0110 */ int ZSID;
};

C_ASSERT(sizeof(CHARINFO) == 0x118);
C_ASSERT(offsetof(CHARINFO, charname) == 0x8C);
C_ASSERT(offsetof(CHARINFO, job) == 0xCC);
C_ASSERT(offsetof(CHARINFO, CharNum) == 0xF0);
C_ASSERT(offsetof(CHARINFO, ZSID) == 0x110);

#pragma pack(push, 1)
struct CHARACTER_INFO {
  /* 0000 */ DWORD GID;
  /* 0004 */ __int64 exp;
  /* 000C */ int money;
  /* 0010 */ __int64 jobexp;
  /* 0018 */ int joblevel;
  /* 001C */ int bodystate;
  /* 0020 */ int healthstate;
  /* 0024 */ int effectstate;
  /* 0028 */ int virtue;
  /* 002C */ int honor;
  /* 0030 */ short jobpoint;
  /* 0032 */ int hp;
  /* 0036 */ int maxhp;
  /* 003A */ short sp;
  /* 003C */ short maxsp;
  /* 003E */ short speed;
  /* 0040 */ short job;
  /* 0042 */ short head;
  /* 0044 */ short body;
  /* 0046 */ short weapon;
  /* 0048 */ short clevel;
  /* 004A */ short sppoint;
  /* 004C */ short accessory;
  /* 004E */ short shield;
  /* 0050 */ short accessory2;
  /* 0052 */ short accessory3;
  /* 0054 */ short headpalette;
  /* 0056 */ short bodypalette;
  /* 0058 */ char charname[24];
  /* 0070 */ unsigned char Str;
  /* 0071 */ unsigned char Agi;
  /* 0072 */ unsigned char Vit;
  /* 0073 */ unsigned char Int;
  /* 0074 */ unsigned char Dex;
  /* 0075 */ unsigned char Luk;
  /* 0076 */ unsigned char CharNum;
  /* 0077 */ unsigned char haircolor;
  /* 0078 */ short bIsChangedCharName;
  /* 007A */ char mapname[16];
  /* 008A */ int DeleteReservedDate;
  /* 008E */ int robe;
  /* 0092 */ int chrSlotChangeCnt;
  /* 0096 */ int charNameChangeCnt;
  /* 009A */ char sex;
};
#pragma pack(pop)

C_ASSERT(sizeof(CHARACTER_INFO) == 0x9B);

class CCharInfoList : public std::vector<CHARINFO> {
public:
  CHARINFO& operator[](size_t in_Index);
};
