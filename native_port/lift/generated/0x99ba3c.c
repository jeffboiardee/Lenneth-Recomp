#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x89ba3c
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

static lift_x01 asm_89ba3c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[22] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (448))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (592))), 8); x[21] = (uint64_t)t; }
  if ((fz || fn != fv)) goto L_89bac0;
  x[19] = 0x0ULL;
  x[20] = x[29] + (80);
L_89ba70:;
  x[2] = x[22] + (x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (176))), 4); x[6] = (uint64_t)t; }
  x[0] = x[22];
  x[4] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (456))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (64))), 8); x[5] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 4); x[1] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (12))), 4); x[2] = (uint64_t)t; }
  x[1] = x[21] + (x[1] << 3);
  x[3] = (uint32_t)((uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[6]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (136))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[5]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (x[19] << 3))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (448))), 4); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[19] + (1));
  x[19] = x[19] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89ba70;
L_89bac0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (44))), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_89bc64;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 4); x[23] = (uint64_t)t; }
  x[24] = (uint64_t)(((int64_t)((uint64_t)x[25] << 32)) >> 32) << 3;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (488))), 4); x[0] = (uint64_t)t; }
  x[19] = x[21] + (56);
  x[20] = (uint32_t)(0x7fffffffULL);
L_89bae4:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_89bc4c;
L_89baec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (448))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89bc20;
  x[11] = 0x0ULL;
  x[5] = (uint32_t)(0x0ULL);
L_89bb00:;
  x[0] = x[22] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (456))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 4); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[6]);
  if ((fz || fn != fv)) goto L_89bc14;
  x[0] = x[29] + (80);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (x[8] & 0xffffffffULL) << 7;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[11] << 3))), 8); x[0] = (uint64_t)t; }
  if ((fz || fn != fv)) goto L_89bc14;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89bcc8;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89be9c;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = 0x0ULL;
  x[10] = x[0] + x[24];
  if (!fz) goto L_89bbcc;
  goto L_89bdec;
L_89bb54:;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (88))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (5));
  x[1] = x[0] + (640);
  if (fz) goto L_89bcb8;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (96))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (6));
  x[1] = x[0] + (768);
  if (fz) goto L_89bcb8;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (104))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (7));
  x[1] = x[0] + (896);
  if (fz) goto L_89bcb8;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (112))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (8));
  x[1] = x[0] + (1024);
  if (fz) goto L_89bcb8;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (120))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (9));
  x[0] = x[0] + (1152);
  if (fz) goto L_89bcc0;
  x[5] = (uint32_t)((uint32_t)x[5] + (10));
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[4] + (128))), &t, 8); }
L_89bbc0:;
  x[7] = x[7] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89bc14;
L_89bbcc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[7] << 3))), 8); x[0] = (uint64_t)t; }
  x[4] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[5] + (4));
  x[0] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[4] + (56))), &t, 8); }
  x[1] = x[0] + (256);
  x[3] = x[0] + (128);
  x[2] = x[0] + (384);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[4] + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[4] + (64))), &t, 8); }
  x[1] = x[0] + (512);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[4] + (80))), &t, 8); }
  if (!fz) goto L_89bb54;
  x[7] = x[7] + (1);
  x[5] = (uint32_t)((uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89bbcc;
L_89bc14:;
  x[11] = x[11] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89bb00;
L_89bc20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (624))), 8); x[2] = (uint64_t)t; }
  x[0] = x[22];
  x[1] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_89bf64;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (488))), 4); x[0] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_89baec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 4); x[1] = (uint64_t)t; }
L_89bc4c:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (40))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (8);
  x[23] = (uint32_t)(0x0ULL);
  if ((fn != fv)) goto L_89bae4;
L_89bc64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (176))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (432))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (176))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_89bf84;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (448))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (592))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89bfb0;
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (48))), &t, 4); }
L_89bc94:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (40))), &t, 4); }
  x[0] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_89bcb8:;
  x[5] = (uint32_t)((uint32_t)x[2]);
  goto L_89bbc0;
L_89bcc0:;
  x[5] = (uint32_t)((uint32_t)x[1]);
  goto L_89bbc0;
L_89bcc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[24] << 0))), 8); x[2] = (uint64_t)t; }
  x[3] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (1));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[3] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  x[10] = x[0] + x[24];
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[5] + (2));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[2] = (uint64_t)t; }
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[1] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[2] = (uint64_t)t; }
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (3));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 8); x[2] = (uint64_t)t; }
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[5] + (4));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[1] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[2] = (uint64_t)t; }
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (5));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[2] = (uint64_t)t; }
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[5] + (6));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[1] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (48))), 8); x[2] = (uint64_t)t; }
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (7));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[0] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (56))), 8); x[2] = (uint64_t)t; }
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[5] + (8));
  x[2] = x[2] + x[8];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[1] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (64))), 8); x[1] = (uint64_t)t; }
  x[0] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[5] + (9));
  x[1] = x[1] + x[8];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (56))), &t, 8); }
  if (fz) goto L_89bdd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 8); x[0] = (uint64_t)t; }
  x[6] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[6] << 3);
  x[8] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[6] + (56))), &t, 8); }
L_89bdd8:;
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[9]);
L_89bddc:;
  x[11] = x[11] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89bb00;
  goto L_89bc20;
L_89bdec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[24] << 0))), 8); x[0] = (uint64_t)t; }
  x[2] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (3));
  x[0] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (56))), &t, 8); }
  x[3] = x[0] + (128);
  x[0] = x[0] + (256);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[2] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (72))), &t, 8); }
  if (fz) goto L_89be90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (6));
  x[0] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[1] + (56))), &t, 8); }
  x[3] = x[0] + (128);
  x[0] = x[0] + (256);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[1] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[1] + (72))), &t, 8); }
  if (fz) goto L_89be90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[0] = (uint64_t)t; }
  x[2] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[5] + (9));
  x[0] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (56))), &t, 8); }
  x[3] = x[0] + (128);
  x[0] = x[0] + (256);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[2] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (72))), &t, 8); }
  if (fz) goto L_89be90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 3);
  x[8] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (56))), &t, 8); }
  x[0] = x[8] + (128);
  x[8] = x[8] + (256);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[1] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[1] + (72))), &t, 8); }
L_89be90:;
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[9]);
  goto L_89bddc;
L_89be9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[24] << 0))), 8); x[1] = (uint64_t)t; }
  x[2] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[5] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[5] + (2));
  x[1] = x[1] + x[8];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (56))), &t, 8); }
  x[1] = x[1] + (128);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (64))), &t, 8); }
  if (fz) goto L_89bf48;
  x[0] = x[0] + x[24];
  x[3] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (4));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] + x[8];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[3] + (56))), &t, 8); }
  x[1] = x[1] + (128);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[3] + (64))), &t, 8); }
  if (fz) goto L_89bf48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[1] = (uint64_t)t; }
  x[2] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[5] + (6));
  x[1] = x[1] + x[8];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (56))), &t, 8); }
  x[1] = x[1] + (128);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (64))), &t, 8); }
  if (fz) goto L_89bf48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[1] = (uint64_t)t; }
  x[3] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[5] + (8));
  x[1] = x[1] + x[8];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[3] + (56))), &t, 8); }
  x[1] = x[1] + (128);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[3] + (64))), &t, 8); }
  if (fz) goto L_89bf48;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[0] = (uint64_t)t; }
  x[2] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3);
  x[0] = x[0] + x[8];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (56))), &t, 8); }
  x[0] = x[0] + (128);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2] + (64))), &t, 8); }
L_89bf48:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[20]);
  x[11] = x[11] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[5] + ((uint32_t)x[9] << 1));
  x[5] = (uint32_t)((uint32_t)x[5] + (2));
  if ((!fz && fn == fv)) goto L_89bb00;
  goto L_89bc20;
L_89bf64:;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[21] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_89bf84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_89bfb0:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (456))), 8); x[0] = (uint64_t)t; }
  if (!fc) goto L_89bfcc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (76))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (48))), &t, 4); }
  goto L_89bc94;
L_89bfcc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (48))), &t, 4); }
  goto L_89bc94;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 FUN_0099ba3c(long param_1) LIFT_C_LABEL("FUN_0099ba3c");
undefined8 FUN_0099ba3c(long param_1)
{
  return (undefined8)asm_89ba3c((uint64_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_89ba3c(0x89ba3cUL, (void *)&asm_89ba3c);
