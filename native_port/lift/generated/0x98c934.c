#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x88c934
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

static lift_x01 asm_88c934(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x100ULL);
  x[29] = sp;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (112))), 4); x[4] = (uint64_t)t; }
  x[2] = (uint32_t)(0x2feULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (656))), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[2] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[3]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (144))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[5] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[20] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((x[19] + (56))), &t, 4); }
  x[21] = (uint32_t)(0x1feULL);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[21] : (uint64_t)(0ULL));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (48))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[12] = (uint64_t)t; }
  if ((fz || fn != fv)) goto L_88ce9c;
  x[11] = x[19] + (60);
  x[9] = 0x0ULL;
  x[10] = (uint32_t)(0x0ULL);
  x[14] = 0xfffffffffffffff0ULL;
  x[13] = (uint32_t)(0xffULL);
L_88c9bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[8]) : 0);
  if ((uint32_t)x[21] == 0) goto L_88c9d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[9] << 0))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] + (255);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
L_88c9d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[9] << 0))), 8); x[6] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[8] << 1);
  x[7] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[12]);
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[5] = 0x0ULL;
  x[4] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[4];
  x[0] = x[8] + (255);
  x[2] = (uint32_t)(0x0ULL);
  x[0] = (x[4]) ? (uint64_t)((int64_t)x[0] / (int64_t)x[4]) : 0;
L_88ca00:;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[5]);
  if ((fz || fn != fv)) goto L_88ca38;
  x[0] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[0] = x[0] + (1);
  x[1] = x[0] << 9;
  x[1] = x[1] - (x[0] << 1);
  x[1] = x[1] + (255);
  x[1] = x[8] + x[1];
L_88ca24:;
  x[0] = (x[4]) ? (uint64_t)((int64_t)x[1] / (int64_t)x[4]) : 0;
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  x[1] = x[1] + (510);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88ca24;
L_88ca38:;
  x[1] = (uint32_t)((uint32_t)x[7] * (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (x[5] << 0))), &t, 1); }
  x[5] = x[5] + (1);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(0x100ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88ca00;
  if ((uint32_t)x[21] == 0) goto L_88ce7c;
  { uint32_t r = (uint32_t)((uint32_t)x[6]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[4] = (uint64_t)r; }
  if (fz) goto L_88ceb4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (256))), &t, 1); }
  if (fz) goto L_88cec8;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-2))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (257))), &t, 1); }
  if (fz) goto L_88cf64;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-3))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (258))), &t, 1); }
  if (fz) goto L_88cf58;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-4))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (259))), &t, 1); }
  if (fz) goto L_88cf4c;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-5))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (260))), &t, 1); }
  if (fz) goto L_88cf40;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-6))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (261))), &t, 1); }
  if (fz) goto L_88cf34;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-7))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (262))), &t, 1); }
  if (fz) goto L_88cf28;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-8))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (263))), &t, 1); }
  if (fz) goto L_88cf1c;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-9))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (264))), &t, 1); }
  if (fz) goto L_88cf10;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-10))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (265))), &t, 1); }
  if (fz) goto L_88cf04;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-11))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (266))), &t, 1); }
  if (fz) goto L_88cef8;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-12))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (267))), &t, 1); }
  if (fz) goto L_88ceec;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-13))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (268))), &t, 1); }
  if (fz) goto L_88cee0;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-14))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (269))), &t, 1); }
  if (!fz) goto L_88ced4;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + (-15))), &t, 1); }
  x[1] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + (270))), &t, 1); }
  x[0] = (uint32_t)(0x10ULL);
L_88cb50:;
  x[2] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[4]);
L_88cb58:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); u128 r_ = 0; for (int i = 0; i < 16; ++i) r_ |= (u128)t << (8 * i); v[1] = r_; }
  x[5] = x[14] - x[2];
  x[2] = x[2] + (256);
  x[5] = x[6] + x[5];
  x[2] = x[6] + x[2];
  { uint64_t q = (uint64_t)((uint32_t)x[3] & 0xffULL) * 0x101010101010101ULL; v[0] = ((u128)q << 64) | q; }
  x[3] = x[2];
  { u128 t = (u128)(v[1]); memcpy((void *)(x[5]), &t, 16); }
  x[15] = x[5] + (-16);
  x[8] = x[5] + (-32);
  x[7] = x[2] + (32);
  x[25] = x[5] + (-48);
  x[24] = x[2] + (48);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[3]), &t, 16); }
  x[3] = x[3] + (16);
  x[23] = x[5] + (-64);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[15]), &t, 16); }
  x[26] = x[2] + (64);
  x[22] = x[5] + (-80);
  x[18] = x[2] + (80);
  x[17] = x[5] + (-96);
  x[16] = x[2] + (96);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[3]), &t, 16); }
  x[15] = x[5] + (-112);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[2] + (112);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[7]), &t, 16); }
  x[7] = x[5] + (-128);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[25]), &t, 16); }
  x[25] = x[2] + (128);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[24]), &t, 16); }
  x[24] = x[5] + (-144);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[23]), &t, 16); }
  x[23] = x[2] + (144);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  x[3] = x[5] + (-160);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[22]), &t, 16); }
  x[22] = x[2] + (160);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[18]), &t, 16); }
  x[18] = x[5] + (-176);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[17]), &t, 16); }
  x[17] = x[2] + (176);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[16]), &t, 16); }
  x[16] = x[5] + (-192);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[15]), &t, 16); }
  x[15] = x[2] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[5] + (-208);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[7]), &t, 16); }
  x[7] = x[2] + (208);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[25]), &t, 16); }
  x[5] = x[5] + (-224);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[24]), &t, 16); }
  x[2] = x[2] + (224);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[23]), &t, 16); }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xf0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[3]), &t, 16); }
  x[4] = (uint32_t)((uint32_t)x[1] + (-240));
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  x[3] = (uint32_t)((uint32_t)x[0] + (240));
  { u128 t = (u128)(v[1]); memcpy((void *)(x[18]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[17]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[15]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[7]), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[5]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[2]), &t, 16); }
  if (fz) goto L_88ce7c;
  x[5] = (uint32_t)(-(uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (495));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[0] + (241));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[7] = (uint32_t)(-(uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (496));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[0] + (242));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[5] = (uint32_t)(-(uint32_t)x[5]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (497));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[0] + (243));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[7] = (uint32_t)(-(uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (498));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[0] + (244));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[5] = (uint32_t)(-(uint32_t)x[5]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (499));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[0] + (245));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[7] = (uint32_t)(-(uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (500));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[0] + (246));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[5] = (uint32_t)(-(uint32_t)x[5]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + (501));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[0] + (247));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[7] = (uint32_t)(-(uint32_t)x[7]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[0] + (502));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[0] + (248));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[2] = (uint32_t)(-(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[7] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[0] + (503));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xf9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] + (249));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[0] = (uint32_t)(-(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[3] + (264));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[3] + (10));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[2] = (uint32_t)(-(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] + (265));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[3] + (11));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[1] = (uint32_t)(-(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] + (266));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[3] + (12));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[2] = (uint32_t)(-(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] + (267));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[3] + (13));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[1] = (uint32_t)(-(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] + (268));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[3] + (14));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), &t, 1); }
  if (fz) goto L_88ce7c;
  x[2] = (uint32_t)(-(uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (269));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (255))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 0))), &t, 1); }
L_88ce7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[11] = x[11] + (4);
  x[9] = x[9] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88ce9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  goto L_88c9bc;
L_88ce9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_88ceb4:;
  x[1] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0x1ULL);
  x[2] = 0x0ULL;
  x[4] = (uint32_t)((uint32_t)x[1]);
  goto L_88cb58;
L_88cec8:;
  x[1] = (uint32_t)(0xfeULL);
  x[0] = (uint32_t)(0x2ULL);
  goto L_88cb50;
L_88ced4:;
  x[1] = (uint32_t)(0xf1ULL);
  x[0] = (uint32_t)(0xfULL);
  goto L_88cb50;
L_88cee0:;
  x[1] = (uint32_t)(0xf2ULL);
  x[0] = (uint32_t)(0xeULL);
  goto L_88cb50;
L_88ceec:;
  x[1] = (uint32_t)(0xf3ULL);
  x[0] = (uint32_t)(0xdULL);
  goto L_88cb50;
L_88cef8:;
  x[1] = (uint32_t)(0xf4ULL);
  x[0] = (uint32_t)(0xcULL);
  goto L_88cb50;
L_88cf04:;
  x[1] = (uint32_t)(0xf5ULL);
  x[0] = (uint32_t)(0xbULL);
  goto L_88cb50;
L_88cf10:;
  x[1] = (uint32_t)(0xf6ULL);
  x[0] = (uint32_t)(0xaULL);
  goto L_88cb50;
L_88cf1c:;
  x[1] = (uint32_t)(0xf7ULL);
  x[0] = (uint32_t)(0x9ULL);
  goto L_88cb50;
L_88cf28:;
  x[1] = (uint32_t)(0xf8ULL);
  x[0] = (uint32_t)(0x8ULL);
  goto L_88cb50;
L_88cf34:;
  x[1] = (uint32_t)(0xf9ULL);
  x[0] = (uint32_t)(0x7ULL);
  goto L_88cb50;
L_88cf40:;
  x[1] = (uint32_t)(0xfaULL);
  x[0] = (uint32_t)(0x6ULL);
  goto L_88cb50;
L_88cf4c:;
  x[1] = (uint32_t)(0xfbULL);
  x[0] = (uint32_t)(0x5ULL);
  goto L_88cb50;
L_88cf58:;
  x[1] = (uint32_t)(0xfcULL);
  x[0] = (uint32_t)(0x4ULL);
  goto L_88cb50;
L_88cf64:;
  x[1] = (uint32_t)(0xfdULL);
  x[0] = (uint32_t)(0x3ULL);
  goto L_88cb50;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_0098c934(long param_1) LIFT_C_LABEL("FUN_0098c934");
void FUN_0098c934(long param_1)
{
  asm_88c934((uint64_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_88c934(0x88c934UL, (void *)&asm_88c934);
