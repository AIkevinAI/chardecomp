#pragma once

typedef unsigned char u1byte;
typedef unsigned long u4byte;

u4byte* set_key(const u4byte in_key[], const u4byte key_len);
void decrypt(const u4byte in_blk[4], u4byte out_blk[4]);
