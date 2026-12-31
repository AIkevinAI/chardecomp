#include "Crypton.h"

#include <stdlib.h>

#pragma intrinsic(_lrotl)

#define rotl(x, n) _lrotl(x, n)
#define byte(x, n) (static_cast<u1byte>((x) >> (8 * (n))))

#define ma_0 0x3fcff3fc
#define ma_1 0xfc3fcff3
#define ma_2 0xf3fc3fcf
#define ma_3 0xcff3fc3f

#define mb_0 0xcffccffc
#define mb_1 0xf33ff33f
#define mb_2 0xfccffccf
#define mb_3 0x3ff33ff3

#define gamma_tau(x, b, m, p, q)                  \
  (x) = (static_cast<u4byte>(p[byte(b[0], m)])) | \
        (static_cast<u4byte>(q[byte(b[1], m)]) << 8) | \
        (static_cast<u4byte>(p[byte(b[2], m)]) << 16) | \
        (static_cast<u4byte>(q[byte(b[3], m)]) << 24)

#define pi(x, n0, n1, n2, n3) (((x)[0] & ma_##n0) ^ ((x)[1] & ma_##n1) ^ ((x)[2] & ma_##n2) ^ ((x)[3] & ma_##n3))

#define phi_n(x, n0, n1, n2, n3) \
  (((x) & mb_##n0) ^ (rotl((x), 8) & mb_##n1) ^ (rotl((x), 16) & mb_##n2) ^ (rotl((x), 24) & mb_##n3))

#define phi0(y, x)                      \
  (y)[0] = phi_n((x)[0], 3, 0, 1, 2);   \
  (y)[1] = phi_n((x)[1], 2, 3, 0, 1);   \
  (y)[2] = phi_n((x)[2], 1, 2, 3, 0);   \
  (y)[3] = phi_n((x)[3], 0, 1, 2, 3)

#define phi1(y, x)                      \
  (y)[0] = phi_n((x)[0], 0, 1, 2, 3);   \
  (y)[1] = phi_n((x)[1], 3, 0, 1, 2);   \
  (y)[2] = phi_n((x)[2], 2, 3, 0, 1);   \
  (y)[3] = phi_n((x)[3], 1, 2, 3, 0)

#define fr0(i, k) \
  b1[i] = s_tab[(i) & 3][byte(b0[0], i)] ^ s_tab[((i) + 1) & 3][byte(b0[1], i)] ^ \
          s_tab[((i) + 2) & 3][byte(b0[2], i)] ^ s_tab[((i) + 3) & 3][byte(b0[3], i)] ^ (k)

#define fr1(i, k) \
  b0[i] = s_tab[((i) + 1) & 3][byte(b1[0], i)] ^ s_tab[((i) + 2) & 3][byte(b1[1], i)] ^ \
          s_tab[((i) + 3) & 3][byte(b1[2], i)] ^ s_tab[(i) & 3][byte(b1[3], i)] ^ (k)

#define f0_rnd(k) \
  fr0(0, (k)[0]); \
  fr0(1, (k)[1]); \
  fr0(2, (k)[2]); \
  fr0(3, (k)[3])

#define f1_rnd(k) \
  fr1(0, (k)[0]); \
  fr1(1, (k)[1]); \
  fr1(2, (k)[2]); \
  fr1(3, (k)[3])

// GLOBAL: gl_00154
u1byte p_box[3][16] = {
    {15, 9, 6, 8, 9, 9, 4, 12, 6, 2, 6, 10, 1, 3, 5, 15},
    {10, 15, 4, 7, 5, 2, 14, 6, 9, 3, 12, 8, 13, 1, 11, 0},
    {0, 4, 8, 4, 2, 15, 8, 13, 1, 1, 15, 7, 2, 11, 14, 15},
};

// GLOBAL: gl_00159
u4byte tab_gen = 0;

// GLOBAL: gl_00160
u1byte s_box[2][256];

// GLOBAL: gl_00161
u4byte s_tab[4][256];

// GLOBAL: gl_00162
u4byte l_key[104];

// GLOBAL: gl_00155
u4byte* e_key = l_key + 52;

// GLOBAL: gl_00156
u4byte* d_key = l_key;

// GLOBAL: gl_00157
u4byte kp[4] = {0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f};

// GLOBAL: gl_00158
u4byte kq[4] = {0x9b05688c, 0x1f83d9ab, 0x5be0cd19, 0xcbbb9d5d};

// OFFSET: 0x0041B9B6
// FUNCTION: fn_00728
static void gen_tab() {
  u4byte i, xl, xr, yl, yr;

  for (i = 0; i < 256; ++i) {
    xl = (i >> 4) & 15;
    xr = i & 15;

    yr = xr ^ p_box[1][xl ^ p_box[0][xr]];
    yl = xl ^ p_box[0][xr] ^ p_box[2][yr];

    yr |= yl << 4;
    s_box[0][i] = static_cast<u1byte>(yr);
    s_box[1][yr] = static_cast<u1byte>(i);

    xr = yr * 0x01010101;
    xl = i * 0x01010101;

    s_tab[0][i] = xr & ma_0;
    s_tab[1][yr] = xl & ma_1;
    s_tab[2][i] = xr & ma_2;
    s_tab[3][yr] = xl & ma_3;
  }
}

// OFFSET: 0x0041AE07
// FUNCTION: fn_00727
u4byte* set_key(const u4byte in_key[], const u4byte key_len) {
  u4byte i, t0, t1, b0[4];

  if (!tab_gen) {
    gen_tab();
    tab_gen = 1;
  }

  e_key[2] = e_key[3] = e_key[6] = e_key[7] = 0;

  switch ((key_len + 63) / 64) {
    case 4:
      e_key[3] = in_key[6];
      e_key[7] = in_key[7];
    case 3:
      e_key[2] = in_key[4];
      e_key[6] = in_key[5];
    case 2:
      e_key[0] = in_key[0];
      e_key[4] = in_key[1];
      e_key[1] = in_key[2];
      e_key[5] = in_key[3];
  }

  b0[0] = pi(e_key, 0, 1, 2, 3) ^ kp[0];
  b0[1] = pi(e_key, 1, 2, 3, 0) ^ kp[1];
  b0[2] = pi(e_key, 2, 3, 0, 1) ^ kp[2];
  b0[3] = pi(e_key, 3, 0, 1, 2) ^ kp[3];

  gamma_tau(e_key[0], b0, 0, s_box[0], s_box[1]);
  gamma_tau(e_key[1], b0, 1, s_box[1], s_box[0]);
  gamma_tau(e_key[2], b0, 2, s_box[0], s_box[1]);
  gamma_tau(e_key[3], b0, 3, s_box[1], s_box[0]);

  b0[0] = pi(e_key + 4, 1, 2, 3, 0) ^ kq[0];
  b0[1] = pi(e_key + 4, 2, 3, 0, 1) ^ kq[1];
  b0[2] = pi(e_key + 4, 3, 0, 1, 2) ^ kq[2];
  b0[3] = pi(e_key + 4, 0, 1, 2, 3) ^ kq[3];

  gamma_tau(e_key[4], b0, 0, s_box[1], s_box[0]);
  gamma_tau(e_key[5], b0, 1, s_box[0], s_box[1]);
  gamma_tau(e_key[6], b0, 2, s_box[1], s_box[0]);
  gamma_tau(e_key[7], b0, 3, s_box[0], s_box[1]);

  t0 = e_key[4] ^ e_key[5] ^ e_key[6] ^ e_key[7];
  t1 = e_key[0] ^ e_key[1] ^ e_key[2] ^ e_key[3];

  e_key[0] ^= t0;
  e_key[1] ^= t0;
  e_key[2] ^= t0;
  e_key[3] ^= t0;
  e_key[4] ^= t1;
  e_key[5] ^= t1;
  e_key[6] ^= t1;
  e_key[7] ^= t1;

  e_key[8] = rotl(e_key[0], 8);
  e_key[9] = e_key[1] ^ 0x01010101;
  e_key[10] = rotl(e_key[2], 16);
  e_key[11] = e_key[3] ^ 0x01010101;
  e_key[12] = e_key[4] ^ 0x01010101;
  e_key[13] = rotl(e_key[5], 16);
  e_key[14] = e_key[6] ^ 0x01010101;
  e_key[15] = rotl(e_key[7], 24);

  e_key[16] = e_key[8] ^ 0x02020202;
  e_key[17] = rotl(e_key[9], 24);
  e_key[18] = e_key[10] ^ 0x02020202;
  e_key[19] = rotl(e_key[11], 8);
  e_key[20] = rotl(e_key[12], 8);
  e_key[21] = e_key[13] ^ 0x02020202;
  e_key[22] = rotl(e_key[14], 16);
  e_key[23] = e_key[15] ^ 0x02020202;

  e_key[24] = rotl(e_key[16], 16);
  e_key[25] = e_key[17] ^ 0x04040404;
  e_key[26] = rotl(e_key[18], 24);
  e_key[27] = e_key[19] ^ 0x04040404;
  e_key[28] = e_key[20] ^ 0x04040404;
  e_key[29] = rotl(e_key[21], 24);
  e_key[30] = e_key[22] ^ 0x04040404;
  e_key[31] = rotl(e_key[23], 8);

  e_key[32] = e_key[24] ^ 0x08080808;
  e_key[33] = rotl(e_key[25], 8);
  e_key[34] = e_key[26] ^ 0x08080808;
  e_key[35] = rotl(e_key[27], 16);
  e_key[36] = rotl(e_key[28], 16);
  e_key[37] = e_key[29] ^ 0x08080808;
  e_key[38] = rotl(e_key[30], 24);
  e_key[39] = e_key[31] ^ 0x08080808;

  e_key[40] = rotl(e_key[32], 24);
  e_key[41] = e_key[33] ^ 0x10101010;
  e_key[42] = rotl(e_key[34], 8);
  e_key[43] = e_key[35] ^ 0x10101010;
  e_key[44] = e_key[36] ^ 0x10101010;
  e_key[45] = rotl(e_key[37], 8);
  e_key[46] = e_key[38] ^ 0x10101010;
  e_key[47] = rotl(e_key[39], 16);

  e_key[48] = e_key[40] ^ 0x20202020;
  e_key[49] = rotl(e_key[41], 16);
  e_key[50] = e_key[42] ^ 0x20202020;
  e_key[51] = rotl(e_key[43], 24);

  for (i = 0; i < 13; ++i) {
    if (i & 1) {
      phi1(d_key + 48 - 4 * i, e_key + 4 * i);
    } else {
      phi0(d_key + 48 - 4 * i, e_key + 4 * i);
    }
  }

  phi0(d_key + 48, d_key + 48);
  phi0(e_key + 48, e_key + 48);

  return l_key;
}

// OFFSET: 0x0041A1E0
// FUNCTION: fn_00726
void decrypt(const u4byte in_blk[4], u4byte out_blk[4]) {
  u4byte b0[4], b1[4];

  b0[0] = in_blk[0] ^ d_key[0];
  b0[1] = in_blk[1] ^ d_key[1];
  b0[2] = in_blk[2] ^ d_key[2];
  b0[3] = in_blk[3] ^ d_key[3];

  f0_rnd(d_key + 4);
  f1_rnd(d_key + 8);
  f0_rnd(d_key + 12);
  f1_rnd(d_key + 16);
  f0_rnd(d_key + 20);
  f1_rnd(d_key + 24);
  f0_rnd(d_key + 28);
  f1_rnd(d_key + 32);
  f0_rnd(d_key + 36);
  f1_rnd(d_key + 40);
  f0_rnd(d_key + 44);

  gamma_tau(b0[0], b1, 0, s_box[1], s_box[0]);
  gamma_tau(b0[1], b1, 1, s_box[0], s_box[1]);
  gamma_tau(b0[2], b1, 2, s_box[1], s_box[0]);
  gamma_tau(b0[3], b1, 3, s_box[0], s_box[1]);

  out_blk[0] = b0[0] ^ d_key[48];
  out_blk[1] = b0[1] ^ d_key[49];
  out_blk[2] = b0[2] ^ d_key[50];
  out_blk[3] = b0[3] ^ d_key[51];
}
