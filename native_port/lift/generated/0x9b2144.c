#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jpeg_idct_12x6 @ 0x8b2144
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
struct lift_x01 { uint64_t a, b; };  // x0:x1 (16-byte aggregates come back in both)
extern "C" uint64_t lift_x8_pass;  // x8 (indirect result pointer) from an asm2c caller
extern "C" uint64_t lift_sp_pass;  // the caller's emulated sp: its outgoing stack arguments
static uint64_t lift_tls[8];
static inline float lift_f32(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline float lift_lane(u128 v, int i) { uint32_t b = (uint32_t)(v >> (32 * i)); float f; memcpy(&f, &b, 4); return f; }
static inline u128 lift_setlane(u128 r, int i, float f) { uint32_t b; memcpy(&b, &f, 4); return (r & ~((u128)0xffffffffULL << (32 * i))) | ((u128)b << (32 * i)); }
static inline u128 lift_vf(int op, u128 a, u128 b, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { float x = lift_lane(a, i), y = lift_lane(b, i); float z = op == 0 ? x / y : op == 1 ? x * y : op == 2 ? x + y : op == 3 ? x - y : op == 4 ? __builtin_fminf(x, y) : __builtin_fmaxf(x, y); r = lift_setlane(r, i, z); } return r; }
static inline u128 lift_vf1(int op, u128 a, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) { uint32_t bits = (uint32_t)(a >> (32 * i)); float x = lift_lane(a, i); uint32_t o; float z; if (op == 0) { z = (float)(int32_t)bits; memcpy(&o, &z, 4); } else if (op == 1) { z = (float)bits; memcpy(&o, &z, 4); } else if (op == 2) o = (uint32_t)(int32_t)x; else if (op == 3) o = (uint32_t)x; else { z = op == 4 ? -x : __builtin_fabsf(x); memcpy(&o, &z, 4); } r |= (u128)o << (32 * i); } return r; }
static inline u128 lift_vsplat(uint64_t e, int lanes) { u128 r = 0; for (int i = 0; i < lanes; ++i) r |= (u128)(uint32_t)e << (32 * i); return r; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline u128 lift_vshift(u128 a, int op, int ew, int cnt, int sh) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (u128)0xffffffffULL; for (int i = 0; i < cnt; ++i) { uint64_t e = (uint64_t)((a >> (ew * i)) & m); uint64_t o; if (op == 0) o = e << sh; else if (op == 1) o = e >> sh; else o = ew == 64 ? (uint64_t)((int64_t)e >> sh) : (uint64_t)(uint32_t)((int32_t)(uint32_t)e >> sh); r |= ((u128)o & m) << (ew * i); } return r; }
static inline u128 lift_vi(int op, u128 a, u128 b, int ew, int n) { u128 r = 0; u128 m = ew == 64 ? (u128)~0ULL : (((u128)1 << ew) - 1); for (int i = 0; i < n; ++i) { uint64_t x = (uint64_t)((a >> (ew * i)) & m), y = (uint64_t)((b >> (ew * i)) & m); int64_t sx = ew == 64 ? (int64_t)x : (int64_t)(x << (64 - ew)) >> (64 - ew), sy = ew == 64 ? (int64_t)y : (int64_t)(y << (64 - ew)) >> (64 - ew); uint64_t z; switch (op) { case 0: z = x + y; break; case 1: z = x - y; break; case 2: z = x * y; break; case 3: z = x == y ? ~0ULL : 0; break; case 4: z = x > y ? ~0ULL : 0; break; case 5: z = sx > sy ? ~0ULL : 0; break; case 6: z = x >= y ? ~0ULL : 0; break; case 7: z = sx >= sy ? ~0ULL : 0; break; default: { int8_t sh = (int8_t)(y & 0xff); if (sh >= 0) z = sh >= 64 ? 0 : x << sh; else if (op == 8) z = -sh >= 64 ? 0 : x >> -sh; else z = (uint64_t)(sx >> (-sh >= 64 ? 63 : -sh)); } } r |= ((u128)z & m) << (ew * i); } return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static lift_x01 asm_8b2144(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-288);
  x[13] = x[2] + (16);
  x[11] = (uint32_t)(0x16a1ULL);
  x[10] = (uint32_t)(0x2731ULL);
  x[9] = 0xbb6ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[24] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (440))), 8); x[23] = (uint64_t)t; }
  x[7] = x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (88))), 8); x[8] = (uint64_t)t; }
  x[23] = x[23] + (-384);
L_8b2180:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (16))), 2); x[18] = (uint32_t)(int32_t)t; }
  x[8] = x[8] + (4);
  x[2] = x[2] + (2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); x[12] = (uint64_t)t; }
  x[7] = x[7] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (78))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (62))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (46))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (124))), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (92))), 4); x[19] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (30))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-4))), 4); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[18] * (uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (-2))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 4); x[15] = (uint64_t)t; }
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[19]);
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  x[6] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[17]);
  x[15] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[15]);
  x[18] = x[0] + x[12];
  x[14] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  x[5] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[6] = (uint64_t)(((int64_t)((uint64_t)x[6] << 32)) >> 32) << 13;
  x[17] = x[0] + x[14];
  x[6] = x[6] + (1024);
  x[16] = x[12] - x[14];
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[18] = x[18] * x[9];
  x[1] = x[6] + x[5];
  x[0] = x[0] - x[14];
  x[17] = x[18] + (x[17] << 13);
  x[14] = x[1] + x[15];
  x[5] = x[6] - (x[5] << 1);
  x[0] = x[0] - x[12];
  x[6] = x[14] + x[17];
  x[1] = x[1] - x[15];
  x[5] = (uint64_t)((int64_t)x[5] >> 11);
  x[15] = x[18] + (x[16] << 13);
  x[0] = x[0] << 2;
  x[6] = (uint64_t)((int64_t)x[6] >> 11);
  x[14] = x[14] - x[17];
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[7] + (-4))), &t, 4); }
  x[17] = x[1] + x[15];
  x[6] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[5]);
  x[1] = x[1] - x[15];
  x[14] = (uint64_t)((int64_t)x[14] >> 11);
  x[5] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[0]);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[7] + (28))), &t, 4); }
  x[1] = (uint64_t)((int64_t)x[1] >> 11);
  x[6] = (uint64_t)((int64_t)x[17] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[7] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[7] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[7] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[7] + (92))), &t, 4); }
  if (!fz) goto L_8b2180;
  x[25] = x[3] + (48);
  x[4] = (uint32_t)((uint32_t)x[4]);
  x[24] = x[24] + (32);
  x[22] = 0xffffffffffffc4dfULL;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (88))), &t, 8); }
L_8b2284:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-28))), 4); x[17] = (uint64_t)t; }
  x[24] = x[24] + (32);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-44))), 4); x[20] = (uint64_t)t; }
  x[5] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[17];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-36))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-52))), 4); x[14] = (uint64_t)t; }
  x[28] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[20];
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (-64))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[2] = x[5] + x[28];
  x[7] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[16];
  x[1] = x[2] << 6;
  x[11] = x[2] + x[7];
  x[0] = x[1] + (x[2] << 2);
  x[1] = 0x1b8dULL;
  x[0] = x[0] + x[2];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-48))), 4); x[2] = (uint64_t)t; }
  x[11] = x[11] * x[1];
  x[1] = (uint32_t)(0x29cfULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (-56))), 4); x[9] = (uint64_t)t; }
  x[13] = x[11] + (x[0] << 5);
  x[10] = x[8] + (16384);
  x[13] = x[13] - x[0];
  x[0] = (uint32_t)(0x2731ULL);
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[1]);
  x[1] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[0] = (uint32_t)(0x2bb6ULL);
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (-40))), 4); x[6] = (uint64_t)(int64_t)t; }
  x[2] = x[10] + (16);
  x[26] = x[13] + x[15];
  x[21] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[8] = x[2] << 13;
  x[2] = (uint32_t)(0x8f7ULL);
  x[18] = x[6] << 13;
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[14];
  x[26] = x[26] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[17] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[5] = x[5] - x[7];
  x[12] = x[12] - x[28];
  x[19] = x[8] + x[1];
  x[10] = x[21] + x[18];
  x[0] = x[5] + x[12];
  x[6] = x[19] + x[10];
  x[27] = x[6] + x[26];
  x[2] = x[0] << 7;
  x[2] = x[2] + (x[0] << 4);
  x[27] = (x[27] >> 18) & 0x3ffULL;
  x[2] = x[2] - x[0];
  x[26] = x[6] - x[26];
  x[25] = x[2] << 5;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[0] = (uint64_t)t; }
  x[3] = x[3] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[27] << 0))), 1); x[6] = (uint64_t)t; }
  x[25] = x[25] - x[2];
  x[27] = 0x187eULL;
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 13;
  x[2] = x[9] - x[18];
  x[7] = x[28] + x[7];
  x[5] = x[25] + x[5] * x[27];
  x[27] = (uint32_t)(0xffffffffffffeeafULL);
  x[26] = (x[26] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (x[4] << 0))), &t, 1); }
  x[0] = x[0] + x[4];
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[27]);
  x[27] = 0xffffffffffffde8bULL;
  x[6] = x[8] + x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[26] << 0))), 1); x[28] = (uint64_t)t; }
  x[9] = x[21] - x[9];
  x[7] = x[7] * x[27];
  x[27] = x[6] + x[5];
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[27] = (x[27] >> 18) & 0x3ffULL;
  x[26] = x[7] + x[14];
  x[21] = (uint32_t)(0xffffffffffffd0b0ULL);
  x[6] = x[6] - x[5];
  x[6] = (x[6] >> 18) & 0x3ffULL;
  x[1] = x[8] - x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[27] << 0))), 1); x[5] = (uint64_t)t; }
  x[9] = x[9] - x[18];
  x[20] = x[26] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[21]);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (1))), &t, 1); }
  x[5] = x[1] + x[9];
  x[20] = x[20] + x[13];
  x[15] = x[11] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[6] << 0))), 1); x[6] = (uint64_t)t; }
  x[13] = x[5] + x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (10))), &t, 1); }
  x[13] = (x[13] >> 18) & 0x3ffULL;
  x[6] = (uint32_t)(0x32c6ULL);
  x[5] = x[5] - x[20];
  x[5] = (x[5] >> 18) & 0x3ffULL;
  x[1] = x[1] - x[9];
  x[15] = x[15] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[6]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 0))), 1); x[6] = (uint64_t)t; }
  x[2] = x[8] - x[2];
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (2))), &t, 1); }
  x[15] = x[15] + x[7];
  x[6] = x[1] + x[15];
  x[1] = x[1] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[5] << 0))), 1); x[5] = (uint64_t)t; }
  x[6] = (x[6] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (9))), &t, 1); }
  x[1] = (x[1] >> 18) & 0x3ffULL;
  x[25] = x[25] + x[12] * x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[6] << 0))), 1); x[5] = (uint64_t)t; }
  x[6] = (uint32_t)(0xffffffffffffea5cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (3))), &t, 1); }
  x[5] = x[2] + x[25];
  x[14] = x[14] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[17] * (int64_t)(int32_t)(uint32_t)x[6]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
  x[5] = (x[5] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[1] = (uint32_t)(0xffffffffffffc08cULL);
  x[2] = x[2] - x[25];
  x[10] = x[19] - x[10];
  x[17] = x[14] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[1]);
  x[2] = (x[2] >> 18) & 0x3ffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[5] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4))), &t, 1); }
  x[11] = x[17] + x[11];
  x[1] = x[10] + x[11];
  x[10] = x[10] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[1] = (x[1] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (7))), &t, 1); }
  x[10] = (x[10] >> 18) & 0x3ffULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[1] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (5))), &t, 1); }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[10] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (6))), &t, 1); }
  if (!fz) goto L_8b2284;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[28] = (uint64_t)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void jpeg_idct_12x6(long param_1,long param_2,short *param_3,long *param_4,ulong param_5)
{
  asm_8b2144((uint64_t)param_1, (uint64_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8b2144(0x8b2144UL, (void *)&asm_8b2144);
