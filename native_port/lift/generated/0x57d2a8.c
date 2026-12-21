#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x47d2a8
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

static lift_x01 asm_47d2a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_47d3a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_47d3a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc49198UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc49000UL);
  if (x[8] == 0) goto L_47d404;
L_47d31c:;
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (116))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (117))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (118))), 1); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (12))), &t, 4); }
  if ((uint32_t)x[11] != 0) goto L_47d3e8;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47d3e8;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47d448;
  x[8] = (uint32_t)((uint32_t)x[24] | (uint32_t)x[12]);
  if ((uint32_t)x[8] == 0) goto L_47d7d0;
  x[9] = (uint32_t)((uint32_t)x[24] + (-15));
  x[8] = (uint32_t)((uint32_t)x[24] + (-45));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x8080ULL);
  if (fc) {
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x40c0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x800000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x400000ULL);
  x[21] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  if ((uint32_t)x[24] != 0) goto L_47d480;
  x[0] = (uint32_t)(0xeULL);
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  goto L_47d47c;
L_47d3a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 1); }
L_47d3b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47d7f8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_47d3e8:;
  x[21] = (uint32_t)(0x8080ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffff0000ULL) | 0x800000ULL);
  if (!fz) goto L_47d480;
  x[8] = (uint32_t)((uint32_t)x[24] | (uint32_t)x[11]);
  if ((uint32_t)x[8] == 0) goto L_47d470;
  goto L_47d480;
L_47d404:;
  x[2] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc49198UL);
  x[3] = (uint32_t)(0ULL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc49198UL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x904408UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8fa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture22recreateFromTgaSlzFileERPS_PKcbb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_47d3b8;
  x[1] = (uint32_t)(0x140ULL);
  x[2] = (uint32_t)(0x100ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8134UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10setTPageXYEjjj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (408))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_47d31c;
  goto L_47d3b8;
L_47d448:;
  x[8] = (uint32_t)((uint32_t)x[24] + (-45));
  x[9] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)(0x40c0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x800000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x400000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47d480;
  if ((uint32_t)x[24] != 0) goto L_47d480;
L_47d470:;
  x[0] = (uint32_t)(0xdULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
L_47d47c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_47d480:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[21] = (uint32_t)((uint32_t)x[21] | 0x2000000ULL);
  x[8] = x[10] + x[8] * x[9];
  x[22] = x[8] + (2184);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47d51c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (408))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-100));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)(0x44540000ULL);
  x[9] = (uint32_t)(0x42400000ULL);
  x[10] = (uint32_t)(0x42a00000ULL);
  v[1] = (u128)(uint64_t)(0x41900000ULL);
  v[2] = (u128)(uint64_t)(0x41400000ULL);
  v[3] = (u128)(uint64_t)(0x41a00000ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[5] = (uint32_t)(0xffULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[6] = (u128)(uint64_t)((uint32_t)x[9]);
  v[7] = (u128)(uint64_t)((uint32_t)x[10]);
  x[1] = x[22];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
L_47d51c:;
  x[8] = (uint32_t)(0x64ULL);
  x[9] = (uint32_t)(0x8889ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[3] = x[8] >> 37;
  x[0] = sp + (24);
  x[20] = sp + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x47d8b4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_47d8b4
  x[0] = sp + (24);
  x[1] = (uint32_t)(0x40ULL);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47d600;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[28] = x[20] + (-1);
  x[19] = (uint32_t)((uint32_t)x[19] + (-41));
  x[20] = (uint32_t)(0xaULL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x90441eUL);
L_47d578:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (x[23] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (408))), 8); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)(0xffULL);
  x[1] = x[22];
  x[8] = x[27] + x[9] * x[20];
  x[8] = x[8] + (-480);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (24));
  v[2] = lift_fbits((float)((uint32_t)x[11]));
  v[3] = lift_fbits((float)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  x[12] = (uint32_t)((uint32_t)x[12] << 2);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[2] = x[24];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[23] = x[23] + (-1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-13));
  if ((!fz && fn == fv)) goto L_47d578;
L_47d600:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[3] = (uint64_t)t; }
  x[0] = sp + (24);
  x[20] = sp + (24);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x47d8b4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_47d8b4
  x[0] = sp + (24);
  x[1] = (uint32_t)(0x40ULL);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x904482UL);
  if ((fn != fv)) goto L_47d6dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[23] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[28] = x[20] + (-1);
  x[19] = (uint32_t)((uint32_t)x[19] + (-74));
  x[20] = (uint32_t)(0xaULL);
L_47d650:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[27] = x[8] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (408))), 8); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)(0xffULL);
  x[8] = x[24] + x[9] * x[20];
  x[8] = x[8] + (-480);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (18));
  v[2] = lift_fbits((float)((uint32_t)x[11]));
  v[3] = lift_fbits((float)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  x[12] = (uint32_t)((uint32_t)x[12] << 2);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-18));
  x[8] = x[27];
  if ((!fz && fn == fv)) goto L_47d650;
L_47d6dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[3] = (uint64_t)t; }
  x[0] = sp + (24);
  x[20] = sp + (24);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x47d8b4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_47d8b4
  x[0] = sp + (24);
  x[1] = (uint32_t)(0x40ULL);
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47d7b0;
  x[23] = x[20] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[19] = (uint32_t)((uint32_t)x[19] + (-118));
  x[27] = (uint32_t)(0xaULL);
L_47d724:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[28] = x[8] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (408))), 8); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)(0xffULL);
  x[8] = x[24] + x[9] * x[27];
  x[8] = x[8] + (-480);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (18));
  v[2] = lift_fbits((float)((uint32_t)x[11]));
  v[3] = lift_fbits((float)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[13] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[11] = (uint32_t)((uint32_t)x[11] << 2);
  x[12] = (uint32_t)((uint32_t)x[12] << 2);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-18));
  x[8] = x[28];
  if ((!fz && fn == fv)) goto L_47d724;
L_47d7b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  goto L_47d3b8;
L_47d7d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x800000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x40c0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x400000ULL);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  goto L_47d480;
L_47d7f8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_47d2a8(0x47d2a8UL, (void *)&asm_47d2a8);
