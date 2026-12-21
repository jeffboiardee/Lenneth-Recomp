#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x88916c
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

static lift_x01 asm_88916c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[23] = (uint64_t)t; }
  x[25] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13f8UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xac1000UL);
  if (x[19] == 0) goto L_889448;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  x[21] = (x[2] & 0xffULL) << 8;
  if (fz) goto L_88946c;
L_8891b8:;
  x[1] = x[20] + (1);
L_8891bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[3] = (uint64_t)t; }
  x[19] = x[0] + (-1);
  x[20] = x[1] + (1);
  x[21] = x[3] + x[21];
  x[21] = x[21] + (-2);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0xdULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_889410;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_889644;
  x[24] = (uint32_t)((uint32_t)x[21]);
  if (x[19] == 0) goto L_88949c;
L_8891e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (88))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_88942c;
L_889204:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (89))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if ((!fc || fz)) goto L_889364;
  if (x[19] == 0) goto L_8895ec;
L_889220:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (90))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_8895d0;
L_88923c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (91))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_8895b4;
L_889258:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (92))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_889598;
L_889274:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (93))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_88957c;
L_889290:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (94))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_889560;
L_8892ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (95))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_889544;
L_8892c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (96))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_889528;
L_8892e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (97))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_88950c;
L_889300:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (98))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_8894f0;
L_88931c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (99))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (fz) goto L_889364;
  if (x[19] == 0) goto L_8894d4;
L_889338:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (100))), &t, 1); }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  if (!fz) goto L_889690;
  if (x[19] == 0) goto L_8894b8;
L_889354:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  x[19] = x[19] + (-1);
  x[20] = x[20] + (1);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (101))), &t, 1); }
L_889364:;
  x[0] = (uint32_t)((uint32_t)x[24]);
L_889368:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (572))), 4); x[1] = (uint64_t)t; }
  x[21] = x[21] - x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88962c;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xeeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889608;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_889394;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (88))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x41ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_889650;
L_889394:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[3] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[21]);
  x[2] = (uint32_t)(0x50ULL);
  x[0] = x[25];
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[3] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[3] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_8893bc:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[23] + (8))), &t, 8); }
  if ((fz || fn != fv)) goto L_889490;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[2] = (uint64_t)t; }
  x[0] = x[25];
  x[1] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
L_8893e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1016))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[1] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889698;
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
L_889410:;
  if (x[19] == 0) goto L_889498;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[2] = (uint64_t)t; }
  x[19] = x[0] + (-2);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (88))), &t, 1); }
  x[20] = x[1] + (2);
  x[24] = (uint32_t)(0xeULL);
  if (x[19] != 0) goto L_889204;
L_88942c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889204;
L_889448:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  x[21] = (x[2] & 0xffULL) << 8;
  if (!fz) goto L_8891b8;
L_88946c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[0] = (uint64_t)t; }
  goto L_8891bc;
L_889488:;
  x[0] = (uint32_t)(0x0ULL);
  goto L_8893e4;
L_889490:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_8893e4;
L_889498:;
  x[24] = (uint32_t)(0xeULL);
L_88949c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_8891e8;
L_8894b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889354;
L_8894d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889338;
L_8894f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_88931c;
L_88950c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889300;
L_889528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_8892e4;
L_889544:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_8892c8;
L_889560:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_8892ac;
L_88957c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889290;
L_889598:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889274;
L_8895b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889258;
L_8895d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_88923c;
L_8895ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_889488;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 8); x[19] = (uint64_t)t; }
  goto L_889220;
L_889608:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[2] = (uint64_t)t; }
  x[0] = x[25];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (44))), &t, 4); }
  x[1] = (uint32_t)(0x46ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_8893bc;
L_88962c:;
  x[0] = x[25];
  x[1] = x[29] + (88);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[3] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8867a0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8867a0
  goto L_8893bc;
L_889644:;
  x[0] = 0x0ULL;
  x[24] = (uint32_t)(0x0ULL);
  goto L_889368;
L_889650:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (89))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x64ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889394;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (90))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889394;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (91))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x62ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889394;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (92))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x65ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_889394;
  x[0] = x[25];
  x[1] = x[29] + (88);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x2dbf74UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_2dbf74
  goto L_8893bc;
L_889690:;
  x[24] = (uint32_t)(0xdULL);
  goto L_889364;
L_889698:;
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
unsigned long FUN_0098916c(long *param_1) LIFT_C_LABEL("FUN_0098916c");
unsigned long FUN_0098916c(long *param_1)
{
  return (unsigned long)asm_88916c((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_88916c(0x88916cUL, (void *)&asm_88916c);
