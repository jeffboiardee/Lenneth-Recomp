#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jpeg_idct_16x16 @ 0x8b1050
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

static lift_x01 asm_8b1050(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-576);
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[25] = x[2];
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (440))), 8); x[0] = (uint64_t)t; }
  x[2] = sp + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (88))), 8); x[22] = (uint64_t)t; }
  x[28] = sp + (148);
  x[23] = x[0] + (-384);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((sp + (128))), &t, 8); }
  x[0] = x[25] + (16);
  x[26] = x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((sp + (124))), &t, 4); }
  x[22] = x[25];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (136))), &t, 8); }
L_8b10a4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[26] = x[26] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[22] = x[22] + (2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (156))), 4); x[1] = (uint64_t)t; }
  x[24] = 0x8d4ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (92))), 4); x[4] = (uint64_t)t; }
  x[28] = x[28] + (4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (110))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (28))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (220))), 4); x[7] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[4]);
  x[2] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[1]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[7]);
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[6];
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (62))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[3];
  x[17] = x[1] + x[8];
  x[5] = x[1] + x[0];
  x[19] = x[1] - x[10];
  x[20] = x[1] + x[10];
  x[9] = x[1] - x[0];
  x[1] = 0x2b4eULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (124))), 4); x[14] = (uint64_t)t; }
  x[15] = x[0] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (30))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[5] = x[5] * x[1];
  x[1] = 0x27e9ULL;
  x[7] = x[15] << 6;
  x[14] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[14]);
  x[25] = x[17] * x[1];
  x[1] = 0x1cb6ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (60))), 4); x[13] = (uint64_t)t; }
  x[7] = x[7] + (x[15] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[18] = (uint32_t)(int32_t)t; }
  x[19] = x[19] * x[1];
  x[1] = 0x1555ULL;
  x[15] = x[7] - x[15];
  x[7] = x[8] - x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (-4))), 4); x[4] = (uint64_t)t; }
  x[17] = x[17] * x[1];
  x[1] = 0x22fcULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (94))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[13]);
  x[20] = x[20] * x[1];
  x[1] = 0xd23ULL;
  x[16] = x[0] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (188))), 4); x[12] = (uint64_t)t; }
  x[0] = x[15] << 4;
  x[9] = x[9] * x[1];
  x[1] = 0x2d09ULL;
  x[15] = x[5] + x[25];
  x[4] = (uint32_t)((uint32_t)x[18] * (uint32_t)x[4]);
  x[1] = x[7] * x[1];
  x[7] = 0xffffffffffffeaabULL;
  x[18] = x[8] + x[10];
  x[12] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[12]);
  x[7] = x[16] * x[7];
  x[15] = x[15] + x[20];
  x[21] = x[19] + x[17];
  x[23] = x[7];
  x[7] = 0xffffffffffffd817ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (80))), &t, 8); }
  x[21] = x[21] + x[9];
  x[16] = x[16] * x[7];
  x[7] = x[10] - x[8];
  x[10] = (uint32_t)(0x1151ULL);
  x[8] = (uint32_t)(0x29cfULL);
  x[4] = (uint64_t)(((int64_t)((uint64_t)x[4] << 32)) >> 32) << 13;
  x[4] = x[4] + (1024);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  x[10] = x[10] - ((uint64_t)(int64_t)(int32_t)(uint32_t)x[12] << 0);
  x[27] = x[10] * x[24];
  x[24] = 0x2c63ULL;
  x[10] = x[10] * x[24];
  x[24] = (uint32_t)(0x24dULL);
  x[24] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[6] * (int64_t)(int32_t)(uint32_t)x[24]);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (88))), &t, 8); }
  x[24] = (uint32_t)(0xffffffffffffdbfaULL);
  x[0] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[24]);
  x[24] = (uint32_t)(0xffffffffffffe77aULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (96))), &t, 8); }
  x[0] = (uint32_t)(0xffffffffffffecc2ULL);
  x[2] = x[1] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[24]);
  x[24] = (uint32_t)(0x3f1aULL);
  x[2] = x[2] + x[17];
  x[1] = x[1] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[6] * (int64_t)(int32_t)(uint32_t)x[24]);
  x[24] = (uint32_t)(0x2218ULL);
  x[1] = x[1] + x[9];
  x[6] = x[23] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[24]);
  x[23] = (uint32_t)(0x6485ULL);
  x[1] = x[1] + x[16];
  x[6] = x[6] + x[20];
  x[3] = x[16] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[23]);
  x[23] = (uint32_t)(0x5203ULL);
  x[3] = x[3] + x[19];
  x[24] = x[10] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[23]);
  x[23] = (uint32_t)(0x1ccdULL);
  x[23] = x[27] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[23]);
  x[13] = x[10] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[0] = (uint32_t)(0xffffffffffffefb0ULL);
  x[10] = x[4] + x[8];
  x[8] = x[4] - x[8];
  x[9] = x[10] + x[24];
  x[12] = x[27] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[0] = 0xd23ULL;
  x[27] = 0xffffffffffffd4b2ULL;
  x[19] = x[8] + x[12];
  x[10] = x[10] - x[24];
  x[7] = x[7] * x[0];
  x[0] = (uint32_t)(0xffffffffffffb6d6ULL);
  x[12] = x[8] - x[12];
  x[18] = x[18] * x[27];
  x[15] = x[15] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[0] = (uint32_t)(0xffffffffffffc542ULL);
  x[27] = x[4] + x[14];
  x[14] = x[4] - x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[4] = (uint64_t)t; }
  x[11] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[21] = (uint64_t)t; }
  x[17] = x[14] + x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  x[16] = x[2] + x[7];
  x[5] = x[21] + x[5];
  x[24] = x[27] + x[23];
  x[0] = x[0] + x[25];
  x[13] = x[14] - x[13];
  x[6] = x[6] + x[18];
  x[14] = x[3] + x[7];
  x[2] = x[9] + x[15];
  x[5] = x[5] + x[4];
  x[0] = x[0] + x[18];
  x[23] = x[27] - x[23];
  x[4] = x[9] - x[15];
  x[8] = x[24] + x[5];
  x[18] = x[17] + x[0];
  x[5] = x[24] - x[5];
  x[0] = x[17] - x[0];
  x[20] = x[19] + x[6];
  x[17] = x[12] - x[14];
  x[24] = x[13] + x[16];
  x[3] = (uint64_t)((int64_t)x[2] >> 11);
  x[21] = x[19] - x[6];
  x[19] = x[12] + x[14];
  x[7] = x[23] + x[1];
  x[12] = x[13] - x[16];
  x[25] = x[10] - x[11];
  x[16] = x[23] - x[1];
  x[15] = (uint64_t)((int64_t)x[4] >> 11);
  x[1] = x[10] + x[11];
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[28] + (-8))), &t, 4); }
  x[9] = (uint64_t)((int64_t)x[5] >> 11);
  x[4] = (uint64_t)((int64_t)x[0] >> 11);
  x[10] = (uint64_t)((int64_t)x[24] >> 11);
  x[0] = (uint64_t)((int64_t)x[20] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (152))), &t, 4); }
  x[2] = (uint64_t)((int64_t)x[8] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (88))), &t, 4); }
  x[5] = (uint64_t)((int64_t)x[18] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[28] + (472))), &t, 4); }
  x[6] = (uint64_t)((int64_t)x[21] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[28] + (24))), &t, 4); }
  x[13] = (uint64_t)((int64_t)x[19] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (440))), &t, 4); }
  x[3] = (uint64_t)((int64_t)x[17] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[28] + (56))), &t, 4); }
  x[14] = (uint64_t)((int64_t)x[12] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[28] + (408))), &t, 4); }
  x[10] = (uint64_t)((int64_t)x[7] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[28] + (376))), &t, 4); }
  x[23] = (uint64_t)((int64_t)x[16] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[28] + (120))), &t, 4); }
  x[11] = (uint64_t)((int64_t)x[25] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[28] + (344))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[28] + (312))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (184))), &t, 4); }
  x[10] = (uint64_t)((int64_t)x[1] >> 11);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[28] + (280))), &t, 4); }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (216))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (248))), &t, 4); }
  if (!fz) goto L_8b10a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[28] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (80))), &t, 8); }
L_8b13b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 4); x[14] = (uint64_t)t; }
  x[28] = x[28] + (32);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-20))), 4); x[13] = (uint64_t)t; }
  x[2] = 0x2b4eULL;
  x[11] = (uint32_t)(0x5203ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[14];
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (-4))), 4); x[4] = (uint64_t)(int64_t)t; }
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (-32))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[7] = x[8] + x[16];
  x[5] = x[8] + x[4];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-16))), 4); x[3] = (uint64_t)t; }
  x[6] = x[1] + (16384);
  x[1] = 0x22fcULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-24))), 4); x[15] = (uint64_t)t; }
  x[6] = x[6] + (16);
  x[5] = x[5] * x[1];
  x[1] = (uint32_t)(0x29cfULL);
  { int32_t t = 0; memcpy(&t, (const void *)((x[28] + (-12))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[7] = x[7] * x[2];
  x[21] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-8))), 4); x[1] = (uint64_t)t; }
  x[12] = x[8] + x[9];
  x[2] = 0x27e9ULL;
  x[17] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[15];
  x[17] = x[17] - ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0);
  x[1] = 0x2c63ULL;
  x[22] = x[12] * x[2];
  x[24] = x[17] * x[1];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-8))), 4); x[1] = (uint64_t)t; }
  x[2] = x[7] + x[22];
  x[2] = x[2] + x[5];
  x[0] = x[16] + x[9];
  x[6] = x[6] << 13;
  x[10] = x[0] << 6;
  x[18] = x[24] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[1] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = (uint32_t)(0xffffffffffffb6d6ULL);
  x[1] = x[6] + x[21];
  x[10] = x[10] + (x[0] << 3);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (88))), &t, 8); }
  x[2] = x[2] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[1] = x[1] + x[18];
  x[0] = x[10] - x[0];
  x[10] = x[1] + x[2];
  x[1] = x[1] - x[2];
  x[2] = (uint32_t)(0x1151ULL);
  x[0] = x[0] << 4;
  x[11] = x[16] + x[4];
  x[10] = (x[10] >> 18) & 0x3ffULL;
  x[3] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[3] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[2] = 0x8d4ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[25] = (uint64_t)t; }
  x[19] = x[19] + (8);
  x[26] = (x[1] >> 18) & 0x3ffULL;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (80))), &t, 8); }
  x[2] = x[17] * x[2];
  x[17] = (uint32_t)(0x24dULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[10] << 0))), 1); x[19] = (uint64_t)t; }
  x[10] = x[6] + x[3];
  x[3] = x[6] - x[3];
  x[27] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[17]);
  x[17] = (uint32_t)(0x1ccdULL);
  x[6] = x[6] - x[21];
  x[7] = x[27] + x[7];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[27] = (uint64_t)t; }
  x[20] = x[2] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[17]);
  x[17] = 0xffffffffffffeaabULL;
  x[1] = x[25] + x[27];
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[25] + (x[27] << 0))), &t, 1); }
  x[25] = x[10] + x[20];
  x[17] = x[11] * x[17];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[26] << 0))), 1); x[27] = (uint64_t)t; }
  x[26] = x[9] + x[4];
  x[7] = x[7] + x[17];
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[1] + (15))), &t, 1); }
  x[19] = x[25] + x[7];
  x[7] = x[25] - x[7];
  x[19] = (x[19] >> 18) & 0x3ffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-12))), 4); x[25] = (uint64_t)t; }
  x[27] = (uint32_t)(0xffffffffffffdbfaULL);
  x[7] = (x[7] >> 18) & 0x3ffULL;
  x[21] = (uint32_t)(0x2218ULL);
  x[10] = x[10] - x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[19] << 0))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[1] + (1))), &t, 1); }
  x[0] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[25] * (int64_t)(int32_t)(uint32_t)x[27]);
  x[25] = (uint32_t)(0xffffffffffffecc2ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[7] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (14))), &t, 1); }
  x[0] = x[0] + x[22];
  x[15] = x[24] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[25]);
  x[24] = 0xffffffffffffd4b2ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-4))), 4); x[7] = (uint64_t)t; }
  x[19] = x[3] + x[15];
  x[24] = x[26] * x[24];
  x[17] = x[17] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[7] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[0] = x[0] + x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-8))), 4); x[7] = (uint64_t)t; }
  x[22] = x[19] + x[0];
  x[21] = (uint32_t)(0xffffffffffffefb0ULL);
  x[22] = (x[22] >> 18) & 0x3ffULL;
  x[17] = x[17] + x[5];
  x[7] = x[2] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[7] * (int64_t)(int32_t)(uint32_t)x[21]);
  x[19] = x[19] - x[0];
  x[0] = x[17] + x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[22] << 0))), 1); x[2] = (uint64_t)t; }
  x[19] = (x[19] >> 18) & 0x3ffULL;
  x[22] = x[6] + x[7];
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (2))), &t, 1); }
  x[5] = x[22] + x[0];
  x[2] = x[8] - x[4];
  x[22] = x[22] - x[0];
  x[0] = 0x1cb6ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[19] << 0))), 1); x[17] = (uint64_t)t; }
  x[19] = 0xffffffffffffd817ULL;
  x[24] = x[2] * x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-4))), 4); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x6485ULL);
  x[19] = x[11] * x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[1] + (13))), &t, 1); }
  x[4] = x[4] - x[9];
  x[17] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[5] = (x[5] >> 18) & 0x3ffULL;
  x[0] = 0xd23ULL;
  x[2] = x[17] + x[24];
  x[22] = (x[22] >> 18) & 0x3ffULL;
  x[4] = x[4] * x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[5] << 0))), 1); x[0] = (uint64_t)t; }
  x[6] = x[6] - x[7];
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (3))), &t, 1); }
  x[0] = x[2] + x[4];
  x[5] = x[6] + x[0];
  x[11] = x[6] - x[0];
  x[0] = 0x1555ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[22] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (12))), &t, 1); }
  x[17] = x[9] - x[16];
  x[12] = x[12] * x[0];
  x[5] = (x[5] >> 18) & 0x3ffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (-12))), 4); x[0] = (uint64_t)t; }
  x[7] = 0x2d09ULL;
  x[2] = (uint32_t)(0xffffffffffffe77aULL);
  x[11] = (x[11] >> 18) & 0x3ffULL;
  x[9] = x[3] - x[15];
  x[7] = x[17] * x[7];
  x[2] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[5] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (4))), &t, 1); }
  x[2] = x[2] + x[12];
  x[2] = x[2] + x[4];
  x[0] = x[8] - x[16];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[11] << 0))), 1); x[4] = (uint64_t)t; }
  x[3] = x[9] + x[2];
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[1] + (11))), &t, 1); }
  x[4] = 0xd23ULL;
  x[3] = (x[3] >> 18) & 0x3ffULL;
  x[2] = x[9] - x[2];
  x[0] = x[0] * x[4];
  x[4] = (uint32_t)(0x3f1aULL);
  x[6] = (x[2] >> 18) & 0x3ffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[3] << 0))), 1); x[3] = (uint64_t)t; }
  x[12] = x[24] + x[12];
  x[11] = x[7] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[4]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (5))), &t, 1); }
  x[11] = x[11] + x[0];
  x[0] = x[12] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[6] << 0))), 1); x[3] = (uint64_t)t; }
  x[11] = x[11] + x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (10))), &t, 1); }
  x[2] = x[10] + x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[3] = (uint64_t)t; }
  x[2] = (x[2] >> 18) & 0x3ffULL;
  x[10] = x[10] - x[11];
  x[24] = x[3] - x[18];
  x[3] = (uint32_t)(0xffffffffffffc542ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[10] = (x[10] >> 18) & 0x3ffULL;
  x[0] = x[0] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (6))), &t, 1); }
  x[2] = sp + (656);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[24] + x[0];
  x[2] = (x[2] >> 18) & 0x3ffULL;
  x[24] = x[24] - x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[10] << 0))), 1); x[0] = (uint64_t)t; }
  x[24] = (x[24] >> 18) & 0x3ffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[24] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (8))), &t, 1); }
  if (!fz) goto L_8b13b4;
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
  sp = sp + (80);
  sp = sp + (576);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void jpeg_idct_16x16(long param_1,long param_2,short *param_3,long *param_4,uint param_5)
{
  asm_8b1050((uint64_t)param_1, (uint64_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8b1050(0x8b1050UL, (void *)&asm_8b1050);
