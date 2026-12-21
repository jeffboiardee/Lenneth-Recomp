#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19Draw_SplinePartyclePv @ 0x5e3e1c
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

static lift_x01 asm_5e3e1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (54))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5e3e60;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (54))), &t, 2); }
  goto L_5e45b4;
L_5e3e60:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e4590;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 8), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0x18ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (14))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (7))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] >> 15));
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 49));
  x[28] = (uint32_t)(0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (12))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (64))), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] >> 15));
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 49));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (112))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_5e3f00;
  goto L_5e3ee4;
L_5e3ee0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[11] = (uint64_t)t; }
L_5e3ee4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[21] = x[21] + (120);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5e4588;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (112))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5e3ee4;
L_5e3f00:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (104))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_5e3f1c;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (104))), &t, 2); }
L_5e3f14:;
  x[8] = (uint32_t)((uint32_t)x[12]);
  goto L_5e3ee4;
L_5e3f1c:;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (44))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (36))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (36))) + 4), 4); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_5e3f90;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (115))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5e3f54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (114))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_5e3f54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (113))), 1); x[12] = (uint64_t)t; }
  goto L_5e3f68;
L_5e3f54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (113))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (113))), &t, 1); }
  if (fz) goto L_5e457c;
L_5e3f68:;
  x[8] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (36))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (36))) + 4), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[14]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[14] = (uint64_t)t; }
  x[19] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[12] / (uint32_t)x[14]) : 0);
  x[24] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[13] / (uint32_t)x[14]) : 0);
  x[25] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[8] / (uint32_t)x[14]) : 0);
L_5e3f90:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (106))), 2); x[14] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[14] == 0) goto L_5e3ee0;
  x[8] = x[10] + (x[11] << 3);
  x[10] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[14]);
  x[11] = (uint32_t)(0x1000000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10]) ? ((uint32_t)x[11] / (uint32_t)x[10]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (60))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_5e3fc4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (44))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (46))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 2); x[10] = (uint64_t)t; }
  goto L_5e40fc;
L_5e3fc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (115))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5e3fdc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (114))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5e3fdc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (108))), 2); x[9] = (uint64_t)t; }
  goto L_5e3fe8;
L_5e3fdc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (108))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (108))), &t, 2); }
L_5e3fe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (3))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e4034;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)(0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 16));
L_5e4034:;
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[10] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[14]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10] * (uint32_t)x[14]);
  x[11] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[10] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[14]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[9] = x[14] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (18))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (20))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (22))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[17] * (uint32_t)x[15]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (30))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12] * (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[16]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[17] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (255));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[10] + (255));
  x[27] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
L_5e40fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (50))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (52))), 2); x[13] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[0] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[27]);
  x[1] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[2] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  x[22] = x[8] + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (115))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5e44f0;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_5e4134:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (115))), &t, 1); }
L_5e4138:;
  x[8] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (72))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (80))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[25] & 0xffULL);
  x[0] = x[21] + (72);
  x[1] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (76))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[10] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[9] + (8));
  if ((uint32_t)x[10] == 0) goto L_5e41d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)(0ULL);
  x[25] = x[8] + (20);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
L_5e418c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint64_t)t; }
  x[0] = x[22];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[25];
  x[7] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (fz) ? (uint64_t)x[28] : (uint64_t)(x[26]);
  x[25] = x[25] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5e418c;
L_5e41d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (108))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (110))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (84))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_5e4214;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-92))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-96))), &t, 2); }
L_5e4214:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[10] = (uint64_t)t; }
  x[27] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (56))), &t, 4); }
L_5e4224:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[13]);
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_5e4274;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (76))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (76))) + 4), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[13] - ((uint32_t)x[9] >> 3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] >> 3));
  x[10] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[10] >> 3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  goto L_5e42c4;
L_5e4274:;
  x[12] = (uint32_t)(0x4925ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (76))) + 0), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (76))) + 4), 4); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x24920000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[8] = x[8] >> 32;
  x[10] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 32;
  x[11] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[16]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 1));
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[11] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[10] = x[10] >> 32;
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[24] = (uint32_t)((uint32_t)x[13] - ((uint32_t)x[8] >> 2));
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] >> 1));
  x[25] = (uint32_t)((uint32_t)x[15] - ((uint32_t)x[9] >> 2));
  x[19] = (uint32_t)((uint32_t)x[16] - ((uint32_t)x[8] >> 2));
L_5e42c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  if (!fz) goto L_5e432c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (106))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
L_5e432c:;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[9] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[14]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[14]);
  x[10] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[14]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[3] = sp + (104);
  x[8] = x[14] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[4] = sp + (100);
  x[5] = x[29] + (-100);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16] * (uint32_t)x[17]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (26))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12] * (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (30))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[15] * (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (48))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (50))), 2); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14] * (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (52))), 2); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[13] + (255));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] + (255));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[9] >> 8));
  x[1] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[11] >> 8));
  x[2] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[8] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5e4480;
  x[24] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[19]);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff00ULL) | (((uint32_t)x[25] << 8) & 0xff00ULL));
  x[19] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[25] = x[8] + (20);
L_5e4438:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint64_t)t; }
  x[0] = x[22];
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[25];
  x[7] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (fz) ? (uint64_t)x[28] : (uint64_t)(x[26]);
  x[25] = x[25] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5e4438;
L_5e4480:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-92))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-96))), &t, 2); }
  if (fz) goto L_5e44a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  goto L_5e4224;
L_5e44a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_5e44c4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  goto L_5e3ee4;
L_5e44c4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (108))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (106))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e454c;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 1); }
  goto L_5e3f14;
L_5e44f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (114))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5e4138;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (429))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e4138;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[23] + (40))), &t, 8); }
  x[0] = x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (50))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[1] = x[23];
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91a962UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5e4138;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (114))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (114))), &t, 1); }
  x[8] = (uint32_t)(0x8ULL);
  goto L_5e4134;
L_5e454c:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_5e3f14;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5e3f14;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (112))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (113))), &t, 1); }
  goto L_5e3f14;
L_5e457c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (112))), &t, 1); }
  goto L_5e3ee4;
L_5e4588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5e45b4;
L_5e4590:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2154))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5e45b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e45e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_5e45e4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5e3e1c(0x5e3e1cUL, (void *)&asm_5e3e1c);
