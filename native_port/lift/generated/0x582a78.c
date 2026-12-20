#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13RezardTopRainEP10ACTIONDATA @ 0x482a78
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

static lift_x01 asm_482a78(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] != 0) goto L_482b14;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (34))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (42))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (58))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (66))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (74))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (90))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (98))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (106))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (114))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (122))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (130))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (138))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (146))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (154))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (162))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (170))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (178))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (186))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (194))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (202))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (210))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (218))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (22))), &t, 2); }
L_482b14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_483044;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[22] = x[19] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_482b54;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_482b54;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (6))), &t, 2); }
L_482b54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[12] = (uint32_t)(0xaULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 35;
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[8] + (-30));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (25))), 1); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x5bULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 1; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1eULL);
  x[13] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[20] = x[14] + (28);
  x[12] = (uint32_t)((uint32_t)x[12] + (7));
L_482bb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_482bd4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[20] = x[20] + (72);
  if (!fz) goto L_482bb8;
  goto L_483044;
L_482bd4:;
  if ((uint32_t)x[12] == 0) goto L_483044;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[21] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12] * (uint32_t)x[10]);
  if ((uint32_t)x[10] != 0) goto L_482e50;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (18)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (18);
  if ((uint32_t)x[10] == 0) goto L_482d1c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (26)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (26);
  if ((uint32_t)x[10] == 0) goto L_482d24;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (34)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (34);
  if ((uint32_t)x[10] == 0) goto L_482d2c;
  x[23] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (58)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (58);
  if ((uint32_t)x[10] == 0) goto L_482d34;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (50)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (50);
  if ((uint32_t)x[10] == 0) goto L_482d3c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (58)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (58);
  if ((uint32_t)x[10] == 0) goto L_482d44;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (66)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (66);
  if ((uint32_t)x[10] == 0) goto L_482d4c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (74)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (74);
  if ((uint32_t)x[10] == 0) goto L_482d54;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (82)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (82);
  if ((uint32_t)x[10] == 0) goto L_482d5c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (90)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (90);
  if ((uint32_t)x[10] == 0) goto L_482d64;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (98)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (98);
  if ((uint32_t)x[10] == 0) goto L_482d6c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (106)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (106);
  if ((uint32_t)x[10] == 0) goto L_482d74;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (114)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (114);
  if ((uint32_t)x[10] == 0) goto L_482d7c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (122)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (122);
  if ((uint32_t)x[10] == 0) goto L_482d84;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (130)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (130);
  if ((uint32_t)x[10] == 0) goto L_482d8c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (138)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (138);
  if ((uint32_t)x[10] == 0) goto L_482d94;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (146)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (146);
  if ((uint32_t)x[10] == 0) goto L_482d9c;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (154)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (154);
  if ((uint32_t)x[10] == 0) goto L_482da4;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (162)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (162);
  if ((uint32_t)x[10] == 0) goto L_482dac;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (170)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (170);
  if ((uint32_t)x[10] == 0) goto L_482db4;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (178)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (178);
  if ((uint32_t)x[10] == 0) goto L_482dbc;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (186)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (186);
  if ((uint32_t)x[10] == 0) goto L_482dc4;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (194)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (194);
  if ((uint32_t)x[10] == 0) goto L_482dcc;
  x[23] = x[22];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23] + (202)), 2); x[10] = (uint64_t)t; }
  x[23] = x[23] + (202);
  if ((uint32_t)x[10] != 0) goto L_482e50;
  x[24] = (uint32_t)(0x17ULL);
  goto L_482dd0;
L_482d1c:;
  x[24] = 0ULL;
  goto L_482dd0;
L_482d24:;
  x[24] = (uint32_t)(0x1ULL);
  goto L_482dd0;
L_482d2c:;
  x[24] = (uint32_t)(0x2ULL);
  goto L_482dd0;
L_482d34:;
  x[24] = (uint32_t)(0x3ULL);
  goto L_482dd0;
L_482d3c:;
  x[24] = (uint32_t)(0x4ULL);
  goto L_482dd0;
L_482d44:;
  x[24] = (uint32_t)(0x5ULL);
  goto L_482dd0;
L_482d4c:;
  x[24] = (uint32_t)(0x6ULL);
  goto L_482dd0;
L_482d54:;
  x[24] = (uint32_t)(0x7ULL);
  goto L_482dd0;
L_482d5c:;
  x[24] = (uint32_t)(0x8ULL);
  goto L_482dd0;
L_482d64:;
  x[24] = (uint32_t)(0x9ULL);
  goto L_482dd0;
L_482d6c:;
  x[24] = (uint32_t)(0xaULL);
  goto L_482dd0;
L_482d74:;
  x[24] = (uint32_t)(0xbULL);
  goto L_482dd0;
L_482d7c:;
  x[24] = (uint32_t)(0xcULL);
  goto L_482dd0;
L_482d84:;
  x[24] = (uint32_t)(0xdULL);
  goto L_482dd0;
L_482d8c:;
  x[24] = (uint32_t)(0xeULL);
  goto L_482dd0;
L_482d94:;
  x[24] = (uint32_t)(0xfULL);
  goto L_482dd0;
L_482d9c:;
  x[24] = (uint32_t)(0x10ULL);
  goto L_482dd0;
L_482da4:;
  x[24] = (uint32_t)(0x11ULL);
  goto L_482dd0;
L_482dac:;
  x[24] = (uint32_t)(0x12ULL);
  goto L_482dd0;
L_482db4:;
  x[24] = (uint32_t)(0x13ULL);
  goto L_482dd0;
L_482dbc:;
  x[24] = (uint32_t)(0x14ULL);
  goto L_482dd0;
L_482dc4:;
  x[24] = (uint32_t)(0x15ULL);
  goto L_482dd0;
L_482dcc:;
  x[24] = (uint32_t)(0x16ULL);
L_482dd0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 4); v[0] = (u128)t; }
  x[23] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfff0ULL);
  x[22] = x[22] + (x[24] << 3);
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  x[10] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[23] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint32_t)(0xaULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 35;
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
L_482e50:;
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[8] = x[8] >> 35;
  x[8] = x[8] + (x[8] << 4);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[22] = x[8] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x52ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[10] = (uint32_t)(0xffULL);
  x[12] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[14] << 1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[8] = x[8] | 0x3ULL;
  x[11] = (uint32_t)((uint32_t)x[10] | (uint64_t)(uint32_t)((uint32_t)x[10] << 8));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[11] | (uint64_t)(uint32_t)((uint32_t)x[10] << 16));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[9] = 0ULL;
  x[14] = (uint32_t)(0xa00ULL);
  x[10] = x[22] << 3;
  goto L_482ef4;
L_482ee4:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[15] + (34))), &t, 2); }
L_482ee8:;
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_482fe0;
L_482ef4:;
  x[15] = x[19] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (34))), 2); x[16] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[16] == 0) goto L_482ee8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (28))), 4); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (32))), 2); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (28))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[1] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (22))), &t, 2); }
  if ((fn != fv)) goto L_482ee4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_482ee4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_482ee4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (28))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_482ee4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[16] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[15] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[15]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[15] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[16] = (uint64_t)t; }
  x[15] = x[11] + x[15] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[10] << 0))), 8); x[15] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[15] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[16] = (uint64_t)t; }
  x[15] = x[11] + x[15] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[10] << 0))), 8); x[17] = (uint64_t)t; }
  x[1] = x[16] + (24);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[8]), &t, 8); }
  x[16] = (x[16] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[15] + (x[10] << 0))), &t, 8); }
  goto L_482ee8;
L_482fe0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)(0x260ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (8))), &t, 4); }
  x[14] = (uint32_t)(0xa00ULL);
  x[13] = x[13] & 0xfffffffffffffffcULL;
  x[13] = x[13] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[13] = (uint64_t)(int64_t)t; }
  x[13] = x[11] + x[13] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[10] << 0))), 8); x[13] = (uint64_t)t; }
  x[13] = x[13] & 0xfffffffffffffffcULL;
  x[13] = x[13] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + x[12] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  x[13] = x[13] + (16);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[8]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (x[10] << 0))), &t, 8); }
L_483044:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_482a78(0x482a78UL, (void *)&asm_482a78);
