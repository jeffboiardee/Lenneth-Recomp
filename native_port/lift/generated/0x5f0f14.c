#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15selectEquipUseriiPP11CHAR_ACTIONS1_ @ 0x4f0f14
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

static lift_x01 asm_4f0f14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x204bULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[25] = (uint64_t)t; }
  x[19] = x[3];
  x[21] = x[2];
  x[8] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[1]);
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4f0f80;
  x[10] = x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3);
  x[10] = x[10] + (1728);
  goto L_4f0f90;
L_4f0f80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  x[10] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  x[10] = x[10] + (1760);
L_4f0f90:;
  x[11] = (uint32_t)(0x78ULL);
  x[9] = x[9] + x[23] * x[11];
  x[11] = (uint32_t)(0x2020ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4f100c;
  x[9] = (uint32_t)(0x2048ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4f100c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356df4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z27NeoWeaponUseInterFaceUpdatev
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f1030;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f100c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (66))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4f10a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_4f10e8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  x[9] = x[9] + (1760);
  goto L_4f10f0;
L_4f100c:;
  x[0] = (uint32_t)(0ULL);
L_4f1010:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4f1030:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2048ULL);
  x[8] = x[8] + x[23] * x[9];
  x[9] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4f1080;
  x[9] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2050ULL);
  x[0] = (uint32_t)(0xfffffffffffffffeULL);
  x[8] = x[8] + x[23] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x204fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  goto L_4f1010;
L_4f1080:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[0] = 0ULL;
  x[8] = x[8] + x[23] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8240))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_4f1010;
L_4f10a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4f10cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f10cc;
  x[9] = (uint32_t)(0ULL);
  goto L_4f1134;
L_4f10cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1736))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4f1100;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f1100;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4f1134;
L_4f10e8:;
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  x[9] = x[9] + (1728);
L_4f10f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2516))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4f1184;
  goto L_4f1520;
L_4f1100:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1744))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4f111c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f111c;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4f1134;
L_4f111c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1752))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4f117c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f117c;
  x[9] = (uint32_t)(0x3ULL);
L_4f1134:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4f1150;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  x[8] = x[8] + (1728);
  goto L_4f1164;
L_4f1150:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  x[8] = x[8] + (1760);
L_4f1164:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0x78ULL);
  x[8] = x[10] + x[23] * x[8];
  x[10] = (uint32_t)(0x204bULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_4f117c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2516))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4f1520;
L_4f1184:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x204bULL);
  x[10] = x[9] + x[23] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (32))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fdcUL)), &t, 2); }
  x[11] = (uint32_t)(0x204eULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2048ULL);
  x[10] = x[10] + x[12];
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f1228;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f1270;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f1520;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (423))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4f11e4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_4f11e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (9))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4f13d8;
L_4f11e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2058))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4f1384;
L_4f11f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520acUL)), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f13ec;
L_4f1204:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (8200))), &t, 8); }
  x[8] = (uint32_t)(0x78ULL);
  x[8] = x[9] + x[23] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8240))), 8); x[8] = (uint64_t)t; }
  x[0] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (32))), &t, 4); }
  goto L_4f1010;
L_4f1228:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc51ff4UL) + (x[10] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc51ff4UL);
  if (fz) goto L_4f13a8;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f13b4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f14e4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f13c4;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f141c;
  x[12] = 0ULL;
  x[13] = (uint32_t)(0ULL);
  goto L_4f14a4;
L_4f1270:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x204aULL);
  x[9] = x[8] + x[23] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_4f12ac;
  x[8] = (uint32_t)(0x2048ULL);
  x[8] = x[9] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f801cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Check_ItemUseAbleP11CHAR_ACTIONi
  if ((uint32_t)x[0] != 0) goto L_4f131c;
  goto L_4f13c4;
L_4f12ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f13c4;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[23] * x[9];
  x[9] = (uint32_t)(0x2048ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f801cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Check_ItemUseAbleP11CHAR_ACTIONi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f1318;
  x[8] = (uint32_t)((uint32_t)x[22]);
  x[21] = x[21] + (8);
  x[22] = (uint32_t)(0x78ULL);
  x[27] = x[8] + (-1);
  x[28] = (uint32_t)(0x2048ULL);
L_4f12f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  x[21] = x[21] + (8);
  x[8] = x[8] + x[23] * x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f801cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Check_ItemUseAbleP11CHAR_ACTIONi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[26] + 1) : (uint64_t)(uint32_t)x[26]);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[27] = (uint64_t)r; }
  if (!fz) goto L_4f12f0;
L_4f1318:;
  if ((uint32_t)x[26] == 0) goto L_4f13c4;
L_4f131c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[21] = x[23] * x[10];
  x[11] = (uint32_t)(0x204aULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (8208))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8200))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x2048ULL);
  x[3] = (uint32_t)(0ULL);
  x[9] = x[9] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[4] = 0ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (fz) ? (uint64_t)x[20] : (uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x511ea0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_ItemUseP11CHAR_ACTIONS0_iiPs
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x204eULL);
  x[12] = (uint32_t)(0xbULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f7cUL)), &t, 4); }
  x[8] = x[10] + x[21];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f80UL)), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4f1520;
L_4f1384:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4f11f4;
  if ((uint32_t)x[11] != 0) goto L_4f11f4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2094))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4f1408;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2054))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_4f11f4;
  goto L_4f1204;
L_4f13a8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4f13c4;
  goto L_4f14e4;
L_4f13b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4f13c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2058))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4f14e4;
L_4f13c4:;
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_4f1520;
L_4f13d8:;
  x[10] = (uint32_t)(0x78ULL);
  x[10] = x[9] + x[23] * x[10];
  x[11] = (uint32_t)(0x2020ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_4f1204;
L_4f13ec:;
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (32))), &t, 4); }
  goto L_4f1520;
L_4f1408:;
  if (fz) goto L_4f1204;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f11f4;
  goto L_4f1204;
L_4f141c:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[15] = x[9] + (1736);
  x[16] = x[12];
  goto L_4f1470;
L_4f1434:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[0] = (uint32_t)((uint32_t)x[4] & (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[17]);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[0]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  x[15] = x[15] + (16);
  if (fz) goto L_4f1498;
L_4f1470:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 8), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (2016))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2016))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f1488;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (2020))), 4); x[1] = (uint64_t)t; }
L_4f1488:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f1434;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2020))), 4); x[3] = (uint64_t)t; }
  goto L_4f1434;
L_4f1498:;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  if (fz) goto L_4f14e0;
L_4f14a4:;
  x[9] = x[9] + (x[12] << 3);
  x[11] = x[11] - x[12];
  x[9] = x[9] + (1728);
  goto L_4f14c0;
L_4f14b4:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[9] = x[9] + (8);
  if (fz) goto L_4f14e0;
L_4f14c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f14b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2020))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  goto L_4f14b4;
L_4f14e0:;
  if ((uint32_t)x[13] == 0) goto L_4f13c4;
L_4f14e4:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (8208))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8200))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0bf8UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[10] + (-1));
  x[1] = x[20];
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 1); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50bf44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_NoneSetupMagicP11CHAR_ACTIONS0_ii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x204eULL);
  x[11] = (uint32_t)(0xbULL);
  x[8] = x[8] + x[23] * x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
L_4f1520:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_4f1010;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4f0f14(0x4f0f14UL, (void *)&asm_4f0f14);
