#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jpeg_idct_8x4 @ 0x8b279c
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

static lift_x01 asm_8b279c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-240);
  x[15] = (uint32_t)(0x187eULL);
  x[14] = (uint32_t)(0xffffffffffffc4dfULL);
  x[4] = (uint32_t)((uint32_t)x[4]);
  x[6] = 0x0ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (88))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (48))), 2); x[18] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (50))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (96))), 4); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (100))), 4); x[27] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (16))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (32))), 4); x[19] = (uint64_t)t; }
  x[18] = (uint32_t)((uint32_t)x[18] * (uint32_t)x[7]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (18))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (36))), 4); x[16] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[27]);
  x[10] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[19]);
  x[7] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[16]);
  x[25] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  x[13] = x[25] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  x[9] = x[13] << 7;
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  x[9] = x[9] + (x[13] << 4);
  x[16] = x[16] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0);
  x[19] = x[16] << 7;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[5]), 4); x[27] = (uint64_t)t; }
  x[9] = x[9] - x[13];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (64))), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (4))), 4); x[28] = (uint64_t)t; }
  x[19] = x[19] + (x[16] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (68))), 4); x[12] = (uint64_t)t; }
  x[19] = x[19] - x[16];
  { int16_t t = 0; memcpy(&t, (const void *)(x[2]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[16] = x[9] << 5;
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[11] = x[19] << 5;
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[16] = x[16] - x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (34))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[19] = x[11] - x[19];
  x[20] = (uint32_t)((uint32_t)x[20] * (uint32_t)x[25]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[28]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[11] = x[19] + (1024);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (440))), 8); x[1] = (uint64_t)t; }
  x[16] = x[16] + (1024);
  x[19] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[17];
  x[9] = x[11] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[7] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[28] = x[16] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[7] = x[11] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[25] = x[16] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[18] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[0] = x[1] + (-384);
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[20];
  x[27] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  x[20] = x[8] + x[12];
  x[17] = x[8] - x[12];
  x[13] = x[19] - x[27];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
  x[0] = sp + (144);
  x[12] = (uint64_t)((int64_t)x[28] >> 11);
  x[16] = (uint64_t)((int64_t)x[25] >> 11);
  x[8] = x[17] << 2;
  x[13] = x[13] << 2;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (96))), &t, 8); }
  x[20] = x[20] << 2;
  x[0] = (uint64_t)((int64_t)x[7] >> 11);
  x[25] = (uint64_t)((int64_t)x[9] >> 11);
  x[21] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[12]);
  x[18] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[16]);
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[0]);
  x[7] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[0]);
  x[10] = x[19] + x[27];
  x[20] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 2); x[19] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (36))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (20))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[10] = x[10] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (40))), 4); x[17] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[18]); memcpy((void *)((sp + (144))), &t, 4); }
  x[28] = (uint32_t)(0x41b3ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (6))), 2); x[18] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)(0x6254ULL);
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (72))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (116))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (212))), &t, 4); }
  x[19] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (44))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (12))), 4); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (54))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (176))), &t, 4); }
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (108))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (112))), 4); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (52))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (56))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((sp + (180))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (104))), 4); x[7] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[18] = (uint32_t)((uint32_t)x[18] * (uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (38))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (76))), 4); x[0] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[13]);
  x[25] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[7]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[24];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (148))), &t, 4); }
  x[26] = x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); x[9] = (uint64_t)t; }
  x[7] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[25];
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[17]);
  x[7] = x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[16] << 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[22] = x[7] << 7;
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[0] = (uint64_t)t; }
  x[22] = x[22] + (x[7] << 4);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (112))), &t, 4); }
  x[21] = x[26] << 7;
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (208))), &t, 4); }
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  x[21] = x[21] + (x[26] << 4);
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 0);
  x[20] = x[9] << 7;
  x[21] = x[21] - x[26];
  x[20] = x[20] + (x[9] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (80))), 4); x[0] = (uint64_t)t; }
  x[22] = x[22] - x[7];
  x[20] = x[20] - x[9];
  x[7] = x[22] << 5;
  x[13] = x[21] << 5;
  x[9] = x[20] << 5;
  x[13] = x[13] - x[21];
  x[20] = x[9] - x[20];
  x[21] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[0]);
  x[7] = x[7] - x[22];
  x[9] = x[13] + (1024);
  x[26] = x[20] + (1024);
  x[7] = x[7] + (1024);
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  x[16] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[10] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[7] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[25] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[24] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[24] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[17] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[17];
  x[18] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  x[9] = x[26] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[25] = x[18] + x[11];
  x[18] = x[18] - x[11];
  x[26] = x[26] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[23] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[11] = x[17] + x[13];
  x[23] = x[19] + x[12];
  x[19] = x[19] - x[12];
  x[22] = (uint64_t)((int64_t)x[9] >> 11);
  x[12] = x[19] << 2;
  x[8] = x[17] - x[13];
  x[20] = (uint64_t)((int64_t)x[10] >> 11);
  x[17] = (uint64_t)((int64_t)x[7] >> 11);
  x[11] = x[11] << 2;
  x[7] = x[25] << 2;
  x[1] = (uint64_t)((int64_t)x[16] >> 11);
  x[10] = (uint32_t)((uint32_t)x[7] - (uint32_t)x[20]);
  x[16] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[17]);
  x[8] = x[8] << 2;
  x[19] = (uint64_t)((int64_t)x[26] >> 11);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (84))), 4); x[9] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[17]);
  x[12] = (uint32_t)((uint32_t)x[7] + (uint32_t)x[20]);
  x[7] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[22]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (10))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (20))), 4); x[26] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[22]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (42))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[23] = x[23] << 2;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (104))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (58))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((sp + (128))), &t, 4); }
  x[18] = x[18] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (116))), 4); x[7] = (uint64_t)t; }
  x[21] = (uint64_t)((int64_t)x[24] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (220))), &t, 4); }
  x[23] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (120))), 4); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[18] - (uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (160))), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (60))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[7]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (224))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (26))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (52))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (216))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (124))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (152))), &t, 4); }
  x[16] = (uint32_t)((uint32_t)x[18] + (uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (184))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (62))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (56))), 4); x[17] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (188))), &t, 4); }
  x[24] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[22];
  x[24] = x[24] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 0);
  x[20] = x[24] << 7;
  x[21] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[17]);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (156))), &t, 4); }
  x[20] = x[20] + (x[24] << 4);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (192))), &t, 4); }
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  x[16] = x[16] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  x[19] = x[16] << 7;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (60))), 4); x[18] = (uint64_t)t; }
  x[20] = x[20] - x[24];
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (30))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[19] + (x[16] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (88))), 4); x[24] = (uint64_t)t; }
  x[19] = x[19] - x[16];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); x[23] = (uint64_t)t; }
  x[7] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (120))), &t, 4); }
  x[1] = x[19] << 5;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (24))), 4); x[25] = (uint64_t)t; }
  x[19] = x[1] - x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (92))), 4); x[5] = (uint64_t)t; }
  x[19] = x[19] + (1024);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (12))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (44))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (14))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (108))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (46))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[26] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[26]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[18]);
  x[18] = x[7] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 0);
  x[7] = x[18] << 7;
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[26];
  x[7] = x[7] + (x[18] << 4);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[0] = (uint64_t)t; }
  x[18] = x[7] - x[18];
  x[7] = x[20] << 5;
  x[5] = x[18] << 5;
  x[7] = x[7] - x[20];
  x[18] = x[5] - x[18];
  x[2] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[0]);
  x[7] = x[7] + (1024);
  x[5] = x[18] + (1024);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[25]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[24]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[23]);
  x[11] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  x[7] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[22] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[10] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[9] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[8] = x[5] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[2] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[17] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[17];
  x[5] = x[5] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[16];
  x[14] = x[26] + x[13];
  x[26] = x[26] - x[13];
  x[0] = (uint64_t)((int64_t)x[11] >> 11);
  x[1] = (uint64_t)((int64_t)x[7] >> 11);
  x[15] = x[17] + x[12];
  x[14] = x[14] << 2;
  x[17] = x[17] - x[12];
  x[26] = x[26] << 2;
  x[12] = x[16] + x[2];
  x[16] = x[16] - x[2];
  x[15] = x[15] << 2;
  x[13] = (uint64_t)((int64_t)x[10] >> 11);
  x[17] = x[17] << 2;
  x[2] = x[16] << 2;
  x[11] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[26]);
  x[16] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[14]);
  x[18] = (uint64_t)((int64_t)x[9] >> 11);
  x[12] = x[12] << 2;
  x[19] = (uint64_t)((int64_t)x[8] >> 11);
  x[20] = (uint64_t)((int64_t)x[5] >> 11);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[0]);
  x[26] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[1] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[10] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[18]);
  x[13] = (uint32_t)((uint32_t)x[18] + (uint32_t)x[17]);
  x[15] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[19]);
  x[17] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[2]);
  x[5] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (132))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (228))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (164))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (196))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((sp + (136))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (232))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (168))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (200))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (140))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (236))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (172))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (204))), &t, 4); }
L_8b2cbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-4))), 4); x[12] = (uint64_t)t; }
  x[0] = x[0] + (32);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-52))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-60))), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-44))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-40))), 4); x[18] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (-56))), 4); x[15] = (uint64_t)t; }
  x[17] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[16];
  x[21] = x[14] + x[8];
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[18];
  x[5] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[15] << 0);
  x[7] = x[5] << 7;
  x[10] = x[17] + x[11];
  x[2] = x[7] + (x[5] << 4);
  x[19] = x[21] + x[10];
  x[5] = x[2] - x[5];
  x[2] = 0x25a1ULL;
  x[14] = x[14] + x[11];
  x[23] = x[5] << 5;
  x[19] = x[19] * x[2];
  x[2] = 0xfffffffffffff384ULL;
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (-64))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[5] = x[23] - x[5];
  x[7] = (uint32_t)(0x187eULL);
  x[10] = x[19] + x[10] * x[2];
  x[2] = 0xffffffffffffe333ULL;
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (-48))), 4); x[22] = (uint64_t)(int64_t)t; }
  x[15] = x[5] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[7]);
  x[14] = x[14] * x[2];
  x[2] = x[11] + (16384);
  x[17] = x[17] + x[8];
  x[2] = x[2] + (16);
  x[9] = x[14] + x[10];
  x[7] = (uint32_t)(0x300bULL);
  x[8] = 0xffffffffffffc13bULL;
  x[11] = x[2] + x[22];
  x[2] = x[2] - x[22];
  x[9] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[7]);
  x[8] = x[19] + x[21] * x[8];
  x[11] = x[11] << 13;
  x[19] = 0xffffffffffffadfdULL;
  x[7] = x[11] + x[15];
  x[22] = (uint32_t)(0xffffffffffffc4dfULL);
  x[17] = x[17] * x[19];
  x[19] = x[7] + x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[6] << 0))), 8); x[20] = (uint64_t)t; }
  x[19] = (x[19] >> 18) & 0x3ffULL;
  x[21] = x[17] + x[8];
  x[18] = x[5] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[18] * (int64_t)(int32_t)(uint32_t)x[22]);
  x[5] = x[7] - x[9];
  x[2] = x[2] << 13;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[19] << 0))), 1); x[19] = (uint64_t)t; }
  x[7] = (x[5] >> 18) & 0x3ffULL;
  x[9] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (x[4] << 0))), &t, 1); }
  x[13] = x[20] + x[4];
  x[5] = x[2] + x[18];
  x[10] = x[17] + x[10];
  x[17] = x[5] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[7] << 0))), 1); x[7] = (uint64_t)t; }
  x[17] = (x[17] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[13] + (7))), &t, 1); }
  x[5] = x[5] - x[9];
  x[2] = x[2] - x[18];
  x[7] = x[10] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[28]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[17] << 0))), 1); x[9] = (uint64_t)t; }
  x[5] = (x[5] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (1))), &t, 1); }
  x[9] = x[2] + x[7];
  x[9] = (x[9] >> 18) & 0x3ffULL;
  x[8] = x[14] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[5] << 0))), 1); x[10] = (uint64_t)t; }
  x[5] = x[2] - x[7];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (6))), &t, 1); }
  x[2] = (uint32_t)(0x98eULL);
  x[5] = (x[5] >> 18) & 0x3ffULL;
  x[6] = x[6] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[9] << 0))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[13] + (2))), &t, 1); }
  x[2] = x[11] - x[15];
  x[7] = x[2] + x[8];
  x[2] = x[2] - x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[5] << 0))), 1); x[5] = (uint64_t)t; }
  x[7] = (x[7] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[13] + (5))), &t, 1); }
  x[2] = (x[2] >> 18) & 0x3ffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[7] << 0))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[13] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[13] + (4))), &t, 1); }
  if (!fz) goto L_8b2cbc;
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
  sp = sp + (240);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void jpeg_idct_8x4(long param_1,undefined8 param_2,undefined8 param_3,long param_4,ulong param_5)
{
  asm_8b279c((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8b279c(0x8b279cUL, (void *)&asm_8b279c);
