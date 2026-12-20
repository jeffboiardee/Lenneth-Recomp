#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp17CampItemUseScrollEP10ACTIONDATA @ 0x415888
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

static lift_x01 asm_415888(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[28] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4158f4;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xf0f1ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xf0f00000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[8] = x[8] >> 40;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_4158f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5800UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415984;
  x[22] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22] + (48)), 1); x[8] = (uint64_t)t; }
  x[22] = x[22] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[26] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[25] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  x[8] = (uint32_t)((uint32_t)x[11] + (-106));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[9] + (x[12] << 1);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fc && !fz)) goto L_415ae8;
  x[9] = (uint32_t)(0x1ULL);
  x[10] = 0x1ULL;
  x[9] = x[9] << (x[8] & 63);
  x[10] = (x[10] & ~0xffff00000000ULL) | 0x306000000000ULL;
  { uint64_t r = (uint64_t)(x[9]) & (uint64_t)(x[10]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4159a4;
L_415984:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_4159a4:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415a78;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x21ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_415ae8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)(int64_t)t; }
  x[9] = x[8] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[11] + (x[9] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-32))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_415d38;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[12] >> 31) & 1) == 0) goto L_4159f4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_415d38;
L_4159f4:;
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  if ((((uint32_t)x[11] >> 13) & 1) != 0) goto L_415bcc;
  if ((((uint32_t)x[12] >> 13) & 1) == 0) goto L_415a08;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_415bcc;
L_415a08:;
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_415df4;
  if ((((uint32_t)x[12] >> 2) & 1) == 0) goto L_415a18;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_415df4;
L_415a18:;
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_415a28;
  if ((((uint32_t)x[12] >> 3) & 1) == 0) goto L_415984;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_415984;
L_415a28:;
  x[10] = x[8] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2746))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn == fv)) goto L_415984;
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (3036))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0xc9ffULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x3b9a0000ULL);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_415e44;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (3036))), &t, 2); }
  goto L_415e44;
L_415a78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[11] = 0xffffffffffffffffULL;
  x[10] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1522))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[10] = (uint64_t)t; }
  x[13] = x[10];
L_415a98:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[14] = (uint32_t)(int32_t)t; }
  x[13] = x[13] + (8);
  x[11] = x[11] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415ab0;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_415a98;
L_415ab0:;
  x[12] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  x[13] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415bc4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3052))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415c08;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415c14;
  if ((uint32_t)x[12] != 0) goto L_415bc4;
  x[10] = x[10] + (x[11] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[11] = (uint64_t)t; }
  goto L_415c1c;
L_415ae8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_415984;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415f14;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp24GetItemExplanationHeightEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_415eac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_415eac;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (4))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_415e50;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (4))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (4))) + 4), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2152))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0xd8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[11] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (30))), &t, 2); }
  goto L_415e90;
L_415bc4:;
  x[11] = (uint32_t)(0ULL);
  goto L_415c1c;
L_415bcc:;
  x[12] = x[8] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2746))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn == fv)) goto L_415984;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)(0xc9ffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x3b9a0000ULL);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_415de4;
  goto L_415984;
L_415c08:;
  x[10] = x[10] + (x[11] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[11] = (uint64_t)t; }
  goto L_415c1c;
L_415c14:;
  x[10] = x[10] + (x[11] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[11] = (uint64_t)t; }
L_415c1c:;
  x[10] = 0ULL;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[12] = x[8] + (2746);
L_415c28:;
  x[13] = x[12] + (x[10] << 1);
  x[13] = x[13] + (-1224);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415c58;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_415c28;
  x[10] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[12] >> 31) & 1) == 0) goto L_415c70;
  goto L_415d38;
L_415c58:;
  x[12] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2746))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x264ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[12]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_415d38;
L_415c70:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[13] >> 31) & 1) == 0) goto L_415c80;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[14] = (uint64_t)t; }
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_415d38;
L_415c80:;
  if ((((uint32_t)x[12] >> 13) & 1) != 0) goto L_415d7c;
  if ((((uint32_t)x[13] >> 13) & 1) == 0) goto L_415c90;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[14] = (uint64_t)t; }
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_415d7c;
L_415c90:;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_415e18;
  if ((((uint32_t)x[13] >> 2) & 1) == 0) goto L_415ca0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[14] = (uint64_t)t; }
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_415e18;
L_415ca0:;
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_415cb0;
  if ((((uint32_t)x[13] >> 3) & 1) == 0) goto L_415984;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 0) & 1) == 0) goto L_415984;
L_415cb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06d0UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  x[12] = x[11] + (-1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_415984;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[14] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2746))), 1); x[15] = (uint64_t)t; }
  x[9] = x[14] + (x[12] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn == fv)) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_415984;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_415984;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (3036))), &t, 2); }
  goto L_415d58;
L_415d38:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn != fv)) goto L_415984;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_415d4c:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (3036))), &t, 2); }
L_415d58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  sp = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  return lift_x01{x[0], x[1]};
L_415d7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06d0UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  x[12] = x[11] + (-1);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_415984;
  x[13] = x[8] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2746))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn == fv)) goto L_415984;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[12] = x[13] + (x[12] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (22))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_415984;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[10] = (uint32_t)((uint32_t)x[10] + (5));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_415984;
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
L_415de4:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (3036))), &t, 2); }
  goto L_415d58;
L_415df4:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn != fv)) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xbULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-10));
  goto L_415d4c;
L_415e18:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn != fv)) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xbULL);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[10] + (-10));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (3036))), &t, 2); }
  if (fz) goto L_415984;
L_415e44:;
  x[0] = (uint32_t)(0x1ULL);
L_415e48:;
  x[2] = (uint32_t)(0x7f40ULL);
  goto L_415d58;
L_415e50:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (4))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (4))) + 4), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (2152))), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0x30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0xd8ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[10] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[12]), &t, 4); }
L_415e90:;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[0] = (uint64_t)t; }
L_415eac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_415ed0;
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_415f14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c08UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xf0ULL);
  x[2] = (uint32_t)(0x25ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  goto L_415f0c;
L_415ed0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0xd80000ULL);
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (x[10] << 1);
  x[11] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[0] << 16));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[0] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 16));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43092cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18ItemExplanationOutEsii
L_415f0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[13] = (uint64_t)t; }
L_415f14:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_415984;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_415f34;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_415984;
L_415f34:;
  x[9] = x[22] + (-32);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_415f98;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415f68;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (22))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_415984;
  goto L_415f84;
L_415f68:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (22))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415984;
L_415f84:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[13]), &t, 4); }
L_415f98:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_415ff8;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415fc8;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (18))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_415984;
  goto L_415fe4;
L_415fc8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (18))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415984;
L_415fe4:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[13]), &t, 4); }
L_415ff8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_416058;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_416028;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (14))), &t, 2); }
  if ((fn == fv)) goto L_415984;
  goto L_416044;
L_416028:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (14))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415984;
L_416044:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[13]), &t, 4); }
L_416058:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_416118;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_4160b8;
  x[10] = (uint32_t)((uint32_t)x[10] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (20))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (16))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  x[12] = (uint32_t)((uint32_t)x[12] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (8))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_415984;
  goto L_416104;
L_4160b8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (20))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (16))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-16));
  x[12] = (uint32_t)((uint32_t)x[12] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (8))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_415984;
L_416104:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[13]), &t, 4); }
L_416118:;
  if ((((uint32_t)x[8] >> 28) & 1) != 0) goto L_415984;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 14) & 1) != 0) goto L_4161b0;
  if ((((uint32_t)x[10] >> 12) & 1) != 0) goto L_4161f8;
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_41626c;
L_41612c:;
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_416330;
L_416130:;
  if ((((uint32_t)x[10] >> 13) & 1) != 0) goto L_4163a4;
  if ((((uint32_t)x[10] >> 15) & 1) != 0) goto L_416498;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_415984;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41658c;
  x[8] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x415740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp12CheckItemUseEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_41658c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1400UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416594;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4165d8;
  if ((uint32_t)x[8] != 0) goto L_415984;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[1] = (uint64_t)t; }
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x418ee4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp20CampItemUseMenuSetupEPsi
  return lift_x01{x[0], x[1]};
L_4161b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[19] = (uint64_t)t; }
  x[10] = x[24] + (x[19] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4162dc;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[19] << 1))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_4163e4;
L_4161f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[19] = (uint64_t)t; }
  x[8] = x[24] + (x[19] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_415984;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4163cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  goto L_416328;
L_41626c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_41627c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_41612c;
L_41627c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  x[13] = x[24] + (x[9] << 4);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  x[12] = x[13];
  { int16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_41641c;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(x[12]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[10] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_416560;
  x[8] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-10));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[10] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[10] = (uint64_t)t; }
  goto L_416564;
L_4162dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
L_416328:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_415984;
L_416330:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_416340;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_416130;
L_416340:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[19] = (uint64_t)t; }
  x[9] = x[24] + (x[19] << 4);
  x[10] = x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 2); x[8] = (uint64_t)t; }
  x[10] = x[10] + (8);
  if ((uint32_t)x[8] == 0) goto L_416518;
  x[9] = (uint32_t)((uint32_t)x[8] + (-10));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  x[11] = x[24] + (x[9] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[11] + (8)), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = x[11] + (8);
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_41637c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[11]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  x[10] = x[24] + (x[9] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[10] = (uint64_t)t; }
L_41637c:;
  x[11] = (uint32_t)(0x5ULL);
  x[9] = x[11] - x[9];
  x[9] = x[28] + (x[9] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_415d58;
L_4163a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(0x220ULL);
  x[11] = (uint32_t)(0xfffffffffffffef0ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  x[9] = (uint32_t)((fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  goto L_4164c4;
L_4163cc:;
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[19] << 1))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_4163e4:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000000ULL);
  x[10] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  goto L_415984;
L_41641c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_41612c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_41612c;
  x[9] = (uint32_t)(~(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_41612c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2))), &t, 2); }
  goto L_416328;
L_416498:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)(0x100ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x10000000ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(0x110ULL);
  x[12] = (uint32_t)(0xfffffffffffffde0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
L_4164c4:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[10] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (62));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_415984;
L_416518:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_415984;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[11] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_415984;
L_416560:;
  x[10] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
L_416564:;
  x[11] = (uint32_t)(0x5ULL);
  x[8] = x[11] - x[8];
  x[8] = x[28] + (x[8] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 2); }
  goto L_415d58;
L_41658c:;
  x[0] = (uint32_t)(0x4ULL);
  goto L_415e48;
L_416594:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f80UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48bd8UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[0];
  x[11] = (uint32_t)(0x8bULL);
  goto L_41678c;
L_4165d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48bf0UL)), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((!fz && fn == fv)) goto L_41662c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ec0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[10] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a20UL)), 8); x[9] = (uint64_t)t; }
  goto L_41673c;
L_41662c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = 0xffffffffffffffffULL;
  x[9] = x[8] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[12] = x[9];
L_416648:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (8);
  x[10] = x[10] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416660;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416648;
L_416660:;
  x[11] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  x[12] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416698;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3052))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4166a0;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4166ac;
  if ((uint32_t)x[11] != 0) goto L_416698;
  x[9] = x[9] + (x[10] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[11] = (uint64_t)t; }
  goto L_4166b4;
L_416698:;
  x[11] = (uint32_t)(0ULL);
  goto L_4166b4;
L_4166a0:;
  x[9] = x[9] + (x[10] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[11] = (uint64_t)t; }
  goto L_4166b4;
L_4166ac:;
  x[9] = x[9] + (x[10] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[11] = (uint64_t)t; }
L_4166b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[11] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[11];
  x[9] = 0ULL;
  x[11] = x[12] + (x[11] << 5);
  x[11] = x[11] + (-10);
  x[8] = x[8] + (1522);
  goto L_4166e4;
L_4166d8:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41674c;
L_4166e4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 1))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4166d8;
  x[12] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (1224))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4166d8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ec0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[10] = x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac19b8UL)), 8); x[9] = (uint64_t)t; }
L_41673c:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (16))), &t, 8); }
  goto L_415984;
L_41674c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f80UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48bd8UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[0];
  x[11] = (uint32_t)(0x8aULL);
L_41678c:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (16))), &t, 2); }
  goto L_415d58;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_415888(0x415888UL, (void *)&asm_415888);
