#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x8a3258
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

static lift_x01 asm_8a3258(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-112)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-112)) + 8), &t, 8); }
  sp = sp + (-112);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[28] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (584))), 8); x[17] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_8a32e0;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8a32b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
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
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_8a32b8:;
  { uint64_t t = (uint64_t)(0x8a3224ULL); memcpy((void *)((x[17] + (8))), &t, 8); }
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
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  x[0] = 0x8a3224ULL;
L_8a32e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (640))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a331c;
  { uint64_t t = (uint64_t)(0x8a2db4ULL); memcpy((void *)((x[17] + (8))), &t, 8); }
  x[0] = 0x8a2db4ULL;
L_8a32f8:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (96))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (100))), &t, 4); }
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
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_8a331c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (56))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x8a2e60ULL); memcpy((void *)((x[17] + (8))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (428))), 4); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (304))), 8); x[20] = (uint64_t)t; }
  x[1] = 0x8a2e60ULL;
  if ((fz || fn != fv)) goto L_8a36a8;
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[28] = (uint32_t)((uint32_t)x[27] + (2));
  x[0] = x[0] + (1);
  x[21] = 0x0ULL;
  x[1] = x[0] << 7;
  x[0] = x[1] - (x[0] << 5);
  x[0] = x[20] + x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (104))), &t, 8); }
L_8a335c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[1] = (uint64_t)t; }
  x[0] = x[17] + x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (104))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (112))), 8); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[3]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (x[21] << 0))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[21] << 0))), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[27]) ? (uint64_t)((int32_t)(uint32_t)x[3] / (int32_t)(uint32_t)x[27]) : 0);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[28]);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a3468;
  x[7] = x[2] + (16);
  x[6] = x[0] + (16);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[1] + (16);
  x[11] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[4]);
  x[6] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[6]);
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)((uint32_t)x[6]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8a36d0;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[4]);
  if ((uint32_t)x[4] == 0) goto L_8a36d0;
  x[4] = (x[0] >> 3) & 0x1ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[4]));
  if ((uint32_t)x[4] == 0) goto L_8a36c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[6] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[1]), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[2]), &t, 8); }
L_8a3410:;
  x[12] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[4]);
  x[4] = (x[4] & 0xffffffffULL) << 3;
  x[7] = (uint32_t)((uint32_t)x[12] + (-2));
  x[10] = x[0] + x[4];
  x[7] = (uint32_t)((uint32_t)x[7] >> 1);
  x[9] = x[1] + x[4];
  x[7] = (uint32_t)((uint32_t)x[7] + (1));
  x[4] = x[2] + x[4];
  x[8] = (uint32_t)((uint32_t)x[7] << 1);
  x[6] = (uint32_t)(0x0ULL);
L_8a3438:;
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[0] = (u128)t; }
  x[10] = x[10] + (16);
  x[6] = (uint32_t)((uint32_t)x[6] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[9] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[4]), &t, 16); }
  x[4] = x[4] + (16);
  if (!fc) goto L_8a3438;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  if (fz) goto L_8a3468;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 3))), 8); x[6] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 3))), &t, 8); }
L_8a3468:;
  x[6] = (uint32_t)((uint32_t)x[3] << 1);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a35e8;
  x[5] = (uint32_t)((uint32_t)x[5] - ((uint32_t)x[3] << 2));
  x[8] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[5]);
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[5];
  x[12] = x[10] + (2);
  x[7] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[10] = x[10] << 3;
  x[12] = x[12] << 3;
  x[11] = x[1] + x[12];
  x[15] = x[0] + x[10];
  x[13] = x[7] + (2);
  x[4] = x[0] + x[12];
  x[13] = x[13] << 3;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[15]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[1] + x[10];
  x[7] = x[7] << 3;
  x[26] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  x[22] = x[1] + x[13];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = x[1] + x[7];
  x[18] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  x[19] = x[0] + x[13];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[0] + x[7];
  x[24] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  x[18] = (uint32_t)((uint32_t)x[26] | (uint32_t)x[18]);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[25] | (uint32_t)x[9]);
  x[26] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  x[18] = (uint32_t)((uint32_t)x[18] & (uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[24] & (uint32_t)x[18]);
  x[9] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  x[11] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[11]);
  x[24] = (uint32_t)((uint32_t)x[24] & (uint32_t)x[11]);
  x[26] = (uint32_t)((uint32_t)x[26] | (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)((uint32_t)x[26]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_8a370c;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fc || fz)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[9]);
  if ((uint32_t)x[9] == 0) goto L_8a370c;
  x[9] = (x[4] >> 3) & 0x1ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[9] == 0) goto L_8a36c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[4] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), &t, 8); }
L_8a3564:;
  x[15] = (uint32_t)((uint32_t)x[6] - (uint32_t)x[9]);
  x[9] = (x[9] & 0xffffffffULL) << 3;
  x[13] = (uint32_t)((uint32_t)x[15] + (-2));
  x[7] = x[7] + x[9];
  x[13] = (uint32_t)((uint32_t)x[13] >> 1);
  x[10] = x[10] + x[9];
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[9] = 0x0ULL;
  x[12] = (uint32_t)((uint32_t)x[13] << 1);
  x[11] = (uint32_t)(0x0ULL);
L_8a358c:;
  x[4] = x[9] + x[7];
  x[6] = x[9] + x[10];
  x[18] = x[0] + x[4];
  x[16] = x[1] + x[6];
  x[6] = x[0] + x[6];
  x[4] = x[1] + x[4];
  { u128 t = 0; memcpy(&t, (const void *)(x[18]), 16); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(x[6]), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[4]), &t, 16); }
  if (!fc) goto L_8a358c;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  if (fz) goto L_8a35e8;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[4]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), &t, 8); }
L_8a35e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a3694;
  x[5] = (uint32_t)(-(uint32_t)x[3]);
  x[4] = x[2] + (8);
  x[1] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[5];
  x[0] = x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 0);
  x[1] = x[1] << 3;
  x[0] = x[0] << 3;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[2] + x[1];
  x[6] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[4]);
  if ((uint32_t)x[4] == 0) goto L_8a36f0;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8a36f0;
  x[0] = (x[0] >> 3) & 0x1ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[0]));
  if ((uint32_t)x[0] == 0) goto L_8a36b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[4] = (uint64_t)t; }
  x[6] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3))), &t, 8); }
L_8a3648:;
  x[7] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); u128 r_ = 0; for (int i = 0; i < 2; ++i) r_ |= (u128)t << (64 * i); v[0] = r_; }
  x[4] = (uint32_t)((uint32_t)x[7] + (-2));
  x[0] = x[1] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 3);
  x[4] = (uint32_t)((uint32_t)x[4] >> 1);
  x[0] = x[2] + x[0];
  x[4] = (uint32_t)((uint32_t)x[4] + (1));
  x[1] = (uint32_t)(0x0ULL);
  x[5] = (uint32_t)((uint32_t)x[4] << 1);
L_8a366c:;
  { u128 t = (u128)(v[0]); memcpy((void *)(x[0]), &t, 16); }
  x[0] = x[0] + (16);
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8a366c;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[5]);
  if (fz) goto L_8a3694;
  x[3] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[3]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3))), &t, 8); }
L_8a3694:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[0] = (uint64_t)t; }
  x[20] = x[20] + (96);
  x[21] = x[21] + (8);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a335c;
L_8a36a8:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (120))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[17] + (132))), &t, 4); }
  goto L_8a32f8;
L_8a36b8:;
  x[6] = (uint32_t)(0x0ULL);
  goto L_8a3648;
L_8a36c0:;
  x[14] = (uint32_t)(0x0ULL);
  goto L_8a3564;
L_8a36c8:;
  x[11] = (uint32_t)(0x0ULL);
  goto L_8a3410;
L_8a36d0:;
  x[4] = 0x0ULL;
L_8a36d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[4] << 3))), 8); x[6] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[1] + (x[4] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[2] + (x[4] << 3))), &t, 8); }
  x[4] = x[4] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a36d4;
  goto L_8a3468;
L_8a36f0:;
  x[1] = 0x0ULL;
L_8a36f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[0] + (x[1] << 3))), &t, 8); }
  x[1] = x[1] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a36f4;
  goto L_8a3694;
L_8a370c:;
  x[0] = 0x0ULL;
L_8a3710:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[0] << 3))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[14] + (x[0] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[0] << 3))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[16] + (x[0] << 3))), &t, 8); }
  x[0] = x[0] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a3710;
  goto L_8a35e8;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_009a3258(long *param_1,int param_2) LIFT_C_LABEL("FUN_009a3258");
void FUN_009a3258(long *param_1,int param_2)
{
  asm_8a3258((uint64_t)(uintptr_t)param_1, (uint64_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8a3258(0x8a3258UL, (void *)&asm_8a3258);
