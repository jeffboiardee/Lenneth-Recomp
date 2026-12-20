#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x2db4d4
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

static lift_x01 asm_2db4d4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-192)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-192)) + 8), &t, 8); }
  sp = sp + (-192);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[27] = x[0];
  x[0] = x[29] + (168);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (136))), &t, 8); }
  x[0] = x[29] + (164);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (128))), &t, 8); }
  x[0] = x[29] + (166);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (120))), &t, 8); }
  x[19] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  x[0] = x[29] + (184);
  x[21] = x[29] + (176);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (152))), &t, 8); }
L_2db51c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1936))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_2dba9c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 4); x[2] = (uint64_t)t; }
  x[0] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (1874))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[23] = 0x0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 8); x[1] = (uint64_t)t; }
  x[24] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[3] = (uint64_t)t; }
  x[22] = 0x2ULL;
  x[4] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[4]);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[27] + (128))), &t, 8); }
  x[3] = x[3] + (-64);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (1872))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[27] + (56))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (64))), &t, 4); }
  x[2] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[27] + (120))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[27] + (152))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (139))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (138))), &t, 1); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[27] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (68))), &t, 4); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[27] + (144))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[1] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[27] + (136))), &t, 2); }
L_2db584:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (216))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2db910;
  x[0] = x[23] << 1;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (144))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (240))), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[24]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[1] = (uint64_t)t; }
  x[8] = (x[4] & 0xffffULL) << 4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (224))), 8); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[4]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (x[1] << 0))), 2); x[5] = (uint64_t)t; }
  x[0] = x[3] + x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[8] << 0))), 8); x[9] = (uint64_t)t; }
  x[1] = (x[5] & 0xffffULL) << 4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[2] = (uint64_t)(int64_t)t; }
  x[26] = x[3] + x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (168))), &t, 4); }
  x[9] = x[9] << (x[24] & 63);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (x[1] << 0))), 8); x[1] = (uint64_t)t; }
  x[11] = x[11] << (x[24] & 63);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[8] = (uint64_t)t; }
  x[25] = x[9] - x[2];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[27] + (160))), &t, 8); }
  x[1] = x[1] << (x[24] & 63);
  x[24] = x[8] << (x[24] & 63);
  x[28] = x[11] - x[2];
  x[1] = x[1] - x[2];
  x[5] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[5]);
  x[2] = x[24] - x[2];
  if ((uint32_t)x[19] == 0) goto L_2db620;
  x[6] = x[25];
  x[3] = x[1];
  x[25] = x[28];
  x[1] = x[2];
  x[28] = x[6];
  x[2] = x[3];
L_2db620:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (232))), 8); x[24] = (uint64_t)t; }
  x[11] = x[24] + x[4];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[4] << 0))), 1); x[3] = (uint64_t)t; }
  if ((((uint32_t)x[3] >> 2) & 1) == 0) goto L_2db638;
  x[3] = (uint32_t)((uint32_t)x[3] >> 5);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[27] + (312))), &t, 1); }
L_2db638:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[4] << 0))), 1); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2db904;
  if ((uint32_t)x[3] != 0) goto L_2db684;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[5] << 0))), 1); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2db664;
  x[26] = x[26] + (-16);
  goto L_2db674;
L_2db664:;
  x[1] = x[25] + x[1];
  x[2] = x[28] + x[2];
  x[1] = (x[22]) ? (uint64_t)((int64_t)x[1] / (int64_t)x[22]) : 0;
  x[2] = (x[22]) ? (uint64_t)((int64_t)x[2] / (int64_t)x[22]) : 0;
L_2db674:;
  x[0] = x[0] + (-16);
  x[11] = x[11] + (-1);
  x[28] = x[2];
  x[25] = x[1];
L_2db684:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[27] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[27] + (112))), &t, 8); }
L_2db68c:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2db8e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[1] = (uint64_t)t; }
  x[20] = x[0] + (16);
  x[24] = x[11] + (1);
  { uint32_t r = (uint32_t)((uint32_t)x[1]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[1] = (uint64_t)r; }
  if (fz) goto L_2db6f4;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2db7fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[2] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[0] = (uint64_t)(int64_t)t; }
  x[1] = x[1] << (x[3] & 63);
  x[2] = x[2] << (x[3] & 63);
  x[1] = x[1] - x[0];
  x[2] = x[2] - x[0];
  if ((uint32_t)x[19] == 0) goto L_2db6e0;
  x[0] = x[1];
  x[1] = x[2];
  x[2] = x[0];
L_2db6e0:;
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2db28cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2db28c
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] == 0) goto L_2db8dc;
  goto L_2dba30;
L_2db6f4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[5] = (uint64_t)(int64_t)t; }
  x[13] = x[13] << (x[1] & 63);
  x[11] = x[11] << (x[1] & 63);
  x[13] = x[13] - x[5];
  x[5] = x[11] - x[5];
  if ((uint32_t)x[19] == 0) goto L_2db724;
  x[0] = x[13];
  x[13] = x[5];
  x[5] = x[0];
L_2db724:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[13];
  x[2] = x[5];
  x[0] = x[27];
  if (fc) goto L_2db7d8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20] + (16)), 8); x[14] = (uint64_t)t; }
  x[20] = x[20] + (16);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[4] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[3] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[6] = (uint64_t)t; }
  x[14] = x[14] << (x[4] & 63);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24] + (1)), 1); x[11] = (uint64_t)t; }
  x[24] = x[24] + (1);
  x[14] = x[14] - x[3];
  x[6] = x[6] << (x[4] & 63);
  x[15] = x[14];
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ULL);
  x[6] = x[6] - x[3];
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((uint32_t)x[19] == 0) goto L_2db774;
  x[14] = x[6];
  x[6] = x[15];
L_2db774:;
  x[3] = x[14] + x[13];
  x[4] = x[6] + x[5];
  if (!fz) goto L_2db7a4;
  x[0] = x[27];
  x[1] = x[13];
  x[2] = x[5];
  x[3] = x[14];
  x[4] = x[6];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dac2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dac2c
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] == 0) goto L_2db8dc;
  goto L_2dba30;
L_2db7a4:;
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[29] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[29] + (112))), &t, 8); }
  if ((uint32_t)x[11] != 0) goto L_2db904;
  x[3] = (x[22]) ? (uint64_t)((int64_t)x[3] / (int64_t)x[22]) : 0;
  x[4] = (x[22]) ? (uint64_t)((int64_t)x[4] / (int64_t)x[22]) : 0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dac2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dac2c
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[14] = (uint64_t)t; }
  x[5] = x[6];
  x[13] = x[14];
  if ((uint32_t)x[0] == 0) goto L_2db724;
  goto L_2dba30;
L_2db7d8:;
  x[0] = x[27];
  x[1] = x[13];
  x[2] = x[5];
  x[3] = x[25];
  x[4] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dac2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dac2c
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2dba30;
  goto L_2db9c4;
L_2db7fc:;
  x[1] = x[0] + (32);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2db904;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2db904;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[14] = (uint64_t)t; }
  x[20] = x[0] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[3] = (uint64_t)t; }
  x[1] = x[1] << (x[14] & 63);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[6] = (uint64_t)t; }
  x[2] = x[2] << (x[14] & 63);
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[13] = (uint64_t)(int64_t)t; }
  x[3] = x[3] << (x[14] & 63);
  x[5] = x[6] << (x[14] & 63);
  x[1] = x[1] - x[13];
  x[2] = x[2] - x[13];
  x[3] = x[3] - x[13];
  x[4] = x[5] - x[13];
  if ((uint32_t)x[19] == 0) goto L_2db870;
  x[6] = x[3];
  x[5] = x[1];
  x[3] = x[4];
  x[1] = x[2];
  x[4] = x[6];
  x[2] = x[5];
L_2db870:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2db8c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 8); x[6] = (uint64_t)t; }
  x[5] = x[5] << (x[14] & 63);
  x[6] = x[6] << (x[14] & 63);
  x[5] = x[5] - x[13];
  x[6] = x[6] - x[13];
  if ((uint32_t)x[19] == 0) goto L_2db8a0;
  x[0] = x[5];
  x[5] = x[6];
  x[6] = x[0];
L_2db8a0:;
  x[0] = x[27];
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[29] + (112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dadf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dadf8
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2dba30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[11] = (uint64_t)t; }
  x[24] = x[11] + (3);
  goto L_2db8dc;
L_2db8c0:;
  x[0] = x[27];
  x[5] = x[25];
  x[6] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dadf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dadf8
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2dba30;
  goto L_2db9c4;
L_2db8dc:;
  x[11] = x[24];
  x[0] = x[20];
  goto L_2db68c;
L_2db8e8:;
  x[0] = x[27];
  x[1] = x[25];
  x[2] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2db28cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2db28c
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] != 0) goto L_2dba30;
  goto L_2db9c4;
L_2db904:;
  x[0] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (64))), &t, 4); }
  goto L_2dba30;
L_2db910:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (152))), 8); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (136))), 2); x[23] = (uint64_t)t; }
  if (x[22] == 0) goto L_2db9bc;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_2db9bc;
L_2db924:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = 0x0ULL;
  x[2] = x[24] << 3;
  if (fz) goto L_2db940;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  x[0] = x[0] + (x[24] << 3);
L_2db940:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 4); x[1] = (uint64_t)t; }
  x[2] = x[2] + (-8);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 3) & 1) == 0) goto L_2db964;
  x[24] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[24] = (uint32_t)((uint32_t)x[24] + (-1));
  goto L_2db984;
L_2db964:;
  x[1] = (uint32_t)((uint32_t)x[0] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[24]);
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[3] + x[2];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (16))), &t, 8); }
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[1];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (40))), &t, 8); }
L_2db984:;
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2da8f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2da8f0
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[24] + (1));
  x[0] = x[27];
  if ((uint32_t)x[2] != 0) goto L_2dba30;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2da8f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2da8f0
  x[23] = (uint32_t)((uint32_t)x[23] + (-1));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[23] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[23]);
  if ((uint32_t)x[0] != 0) goto L_2dba30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 8); x[22] = (uint64_t)t; }
  if ((uint32_t)x[23] != 0) goto L_2db924;
  goto L_2dbb18;
L_2db9bc:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[27] + (152))), &t, 8); }
  goto L_2dbb18;
L_2db9c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (240))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (112))), 8); x[2] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (144))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (x[3] << 0))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(x[2]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  if (!fz) goto L_2db9fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (120))), 8); x[1] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_2dbaac;
L_2db9fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 4); x[3] = (uint64_t)t; }
  x[26] = (uint32_t)(-(uint32_t)x[0]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[1] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[3] >> 3) & 1) == 0) goto L_2dbae0;
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[26];
  x[26] = x[2] & ~x[26];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
L_2dba1c:;
  x[0] = x[27];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2da844UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2da844
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  if ((uint32_t)x[0] == 0) goto L_2dbb00;
L_2dba30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (64))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x62ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2dbaa4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (64))), &t, 4); }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1936))), 4); x[1] = (uint64_t)t; }
  x[2] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (1872))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (1874))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[3]);
  x[0] = (uint32_t)(((uint32_t)x[4]) ? (uint64_t)((int32_t)(uint32_t)x[0] / (int32_t)(uint32_t)x[4]) : 0);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2dba70;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2dba80;
L_2dba70:;
  x[0] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (1936))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (64))), &t, 4); }
  goto L_2dbf58;
L_2dba80:;
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (1876))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (1878))), &t, 2); }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (1874))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[27] + (1936))), &t, 4); }
  goto L_2db51c;
L_2dba9c:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_2dbf58;
L_2dbaa4:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_2dbf58;
L_2dbaac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (128))), 8); x[1] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_2db9fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (160))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_2db9fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[3] ^ (uint32_t)x[1]);
  if ((((uint32_t)x[1] >> 3) & 1) != 0) goto L_2db9fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] + (-8);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[27] + (56))), &t, 8); }
  goto L_2db9fc;
L_2dbae0:;
  x[0] = x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0);
  x[26] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[26];
  x[0] = x[0] + (-1);
  x[26] = x[0] & x[26];
  x[26] = x[26] - x[2];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  goto L_2dba1c;
L_2dbb00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (160))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2dbb10;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[9] + (56))), &t, 8); }
L_2dbb10:;
  x[23] = x[23] + (1);
  goto L_2db584;
L_2dbb18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (48))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_2dba30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (152))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2dbf48;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (120))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (128))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)((int64_t)x[2] >> (x[4] & 63));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (168))), &t, 8); }
  x[1] = (uint64_t)((int64_t)x[1] >> (x[4] & 63));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (176))), &t, 8); }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[2]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (184))), &t, 8); }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (166))), &t, 2); }
L_2dbb5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[4]);
  x[2] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[1]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[2] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[3]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (168))), 8); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
L_2dbb98:;
  if (x[2] == 0) goto L_2dbbb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[4] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_2dbbb4;
  x[5] = x[2] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  goto L_2dbb98;
L_2dbbb4:;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[5]), &t, 8); }
  x[0] = x[6];
  if (x[6] != 0) goto L_2dbb5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 4); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[29] + (166))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[29] + (164))), &t, 2); }
  if ((uint32_t)x[0] != 0) goto L_2dbbe0;
  x[0] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (64))), &t, 4); }
  goto L_2dbf58;
L_2dbbe0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[2] = (uint64_t)t; }
  x[0] = x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (280))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (168))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (164))), 2); x[2] = (uint64_t)t; }
L_2dbbfc:;
  if (x[0] == 0) goto L_2dbc18;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[2]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint16_t)(uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[0] = (uint64_t)t; }
  goto L_2dbbfc;
L_2dbc18:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 4); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (164))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2dbc44;
  x[1] = (uint32_t)(-(uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3))), 8); x[1] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[24] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2dbc44;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (68))), &t, 4); }
L_2dbc44:;
  x[23] = (uint32_t)(0x0ULL);
  x[20] = (uint32_t)(0x1ULL);
L_2dbc4c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2dbed8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (168))), 8); x[0] = (uint64_t)t; }
L_2dbc5c:;
  if (x[0] == 0) goto L_2dbd04;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (48))), &t, 4); }
  if ((uint32_t)x[1] != 0) goto L_2dbcfc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (168))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[2] = (uint64_t)t; }
L_2dbc7c:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (x[1] == 0) goto L_2dbca0;
  if (!fz) goto L_2dbc94;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  goto L_2dbca0;
L_2dbc94:;
  x[2] = x[1] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  goto L_2dbc7c;
L_2dbca0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[3] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 3) & 1) == 0) goto L_2dbcd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (176))), 8); x[1] = (uint64_t)t; }
  x[2] = x[21];
L_2dbcb4:;
  if (x[1] == 0) goto L_2dbcf4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[5] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2dbcf4;
  x[2] = x[1] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  goto L_2dbcb4;
L_2dbcd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[2] = (uint64_t)t; }
L_2dbcd8:;
  if (x[1] == 0) goto L_2dbcf4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[5] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2dbcf4;
  x[2] = x[1] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  goto L_2dbcd8;
L_2dbcf4:;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[2]), &t, 8); }
L_2dbcfc:;
  x[0] = x[4];
  goto L_2dbc5c;
L_2dbd04:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dafe4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dafe4
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dafe4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dafe4
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (68))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(-(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (68))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[22] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[24]);
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
L_2dbd38:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (176))), 8); x[26] = (uint64_t)t; }
  if ((fn == fv)) goto L_2dbe7c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x0ULL);
L_2dbd4c:;
  if (x[26] == 0) goto L_2dbe18;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2dbd6c;
  x[0] = x[2];
  x[2] = x[3];
  x[3] = x[0];
L_2dbd6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 4); x[0] = (uint64_t)t; }
  x[1] = x[3] - x[2];
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2dbde4;
  x[0] = (uint32_t)(-(uint32_t)x[0]);
  x[1] = x[4] + x[3];
  x[1] = x[1] + (-1);
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[1] = x[1] & x[0];
  x[0] = x[2] & x[0];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2dbde4;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2dbde4;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_2dbdbc;
  x[0] = x[0] + x[4];
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2dbde4;
L_2dbdbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2dbe0c;
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[26]), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[26] + (48))), &t, 4); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  goto L_2dbe0c;
L_2dbde4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (288))), 8); x[10] = (uint64_t)t; }
  x[5] = x[9];
  x[0] = x[27];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[4] = x[26];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[10]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[9] = (uint64_t)t; }
L_2dbe0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[9] = (uint64_t)t; }
  goto L_2dbd4c;
L_2dbe18:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_2dbefc;
L_2dbe20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (304))), 8); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[6] = (uint32_t)((uint32_t)x[24] + (1));
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[6]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_2dbd38;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dafe4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dafe4
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dafe4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dafe4
  goto L_2dbd38;
L_2dbe50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (32))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[2] = (uint64_t)t; }
  if (x[0] != 0) goto L_2dbe78;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (176))), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
L_2dbe64:;
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (x[0] == 0) goto L_2dbe78;
  if (!fz) goto L_2dbe84;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[1]), &t, 8); }
L_2dbe78:;
  x[26] = x[2];
L_2dbe7c:;
  if (x[26] != 0) goto L_2dbe50;
  goto L_2dbe90;
L_2dbe84:;
  x[1] = x[0] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[0] = (uint64_t)t; }
  goto L_2dbe64;
L_2dbe90:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[0] = (uint64_t)t; }
L_2dbe94:;
  if (x[0] == 0) goto L_2dbc4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  if (x[1] != 0) goto L_2dbed0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[2] = (uint64_t)t; }
L_2dbeac:;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (x[1] == 0) goto L_2dbed0;
  if (!fz) goto L_2dbec4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[2]), &t, 8); }
  goto L_2dbed0;
L_2dbec4:;
  x[2] = x[1] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[1] = (uint64_t)t; }
  goto L_2dbeac;
L_2dbed0:;
  x[0] = x[3];
  goto L_2dbe94;
L_2dbed8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (166))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = x[27];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2dbf48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (304))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[6] = (uint32_t)((uint32_t)x[24] + (1));
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[6]);
  goto L_2dbed8;
L_2dbefc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (176))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[8] = (uint64_t)t; }
L_2dbf04:;
  if (x[26] == 0) goto L_2dbe20;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (48))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2dbf3c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[3] = (uint64_t)t; }
  x[5] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (296))), 8); x[9] = (uint64_t)t; }
  x[4] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[0] = x[27];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (48))), &t, 4); }
  x[1] = (uint32_t)((uint32_t)x[24]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[8] = (uint64_t)t; }
L_2dbf3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  goto L_2dbf04;
L_2dbf48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1936))), 4); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (1936))), &t, 4); }
  goto L_2db51c;
L_2dbf58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2db4d4(0x2db4d4UL, (void *)&asm_2db4d4);
