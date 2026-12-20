#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field19SpecialLightProcessEP10ACTIONDATA @ 0x494188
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

static lift_x01 asm_494188(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[20] = x[0];
  if ((uint32_t)x[8] == 0) goto L_4941f0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 2); x[8] = (uint64_t)t; }
  x[23] = x[20] + (40);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (32))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_494270;
L_4941c4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_49455c;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (17)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (17);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494338;
  x[19] = 0ULL;
  goto L_49452c;
L_4941f0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[23] = x[20] + (40);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (57))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (63))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] >> 16);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (75))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (81))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (87))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (93))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (99))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (105))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (111))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (117))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (123))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (129))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (135))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (141))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (147))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (153))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (159))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (165))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (171))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (177))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (183))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (189))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (195))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 2); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (32))), &t, 8); }
  if ((uint32_t)x[8] != 0) goto L_4941c4;
L_494270:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (17))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (23))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (29))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (35))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (41))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (47))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (53))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (59))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (65))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (71))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (77))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (83))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (89))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (95))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (101))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (107))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (113))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (119))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (125))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (131))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (137))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (143))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (149))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (155))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49455c;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  goto L_4949dc;
L_494338:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (23)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (23);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_49434c;
  x[19] = (uint32_t)(0x1ULL);
  goto L_49452c;
L_49434c:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (29)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (29);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494360;
  x[19] = (uint32_t)(0x2ULL);
  goto L_49452c;
L_494360:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (35)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (35);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494374;
  x[19] = (uint32_t)(0x3ULL);
  goto L_49452c;
L_494374:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (41)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (41);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494388;
  x[19] = (uint32_t)(0x4ULL);
  goto L_49452c;
L_494388:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (47)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (47);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_49439c;
  x[19] = (uint32_t)(0x5ULL);
  goto L_49452c;
L_49439c:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (53)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (53);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4943b0;
  x[19] = (uint32_t)(0x6ULL);
  goto L_49452c;
L_4943b0:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (59)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (59);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4943c4;
  x[19] = (uint32_t)(0x7ULL);
  goto L_49452c;
L_4943c4:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (65)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (65);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4943d8;
  x[19] = (uint32_t)(0x8ULL);
  goto L_49452c;
L_4943d8:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (71)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (71);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4943ec;
  x[19] = (uint32_t)(0x9ULL);
  goto L_49452c;
L_4943ec:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (77)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (77);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494400;
  x[19] = (uint32_t)(0xaULL);
  goto L_49452c;
L_494400:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (83)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (83);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494414;
  x[19] = (uint32_t)(0xbULL);
  goto L_49452c;
L_494414:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (89)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (89);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494428;
  x[19] = (uint32_t)(0xcULL);
  goto L_49452c;
L_494428:;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (95)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (95);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494440;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0xdULL);
  goto L_49452c;
L_494440:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (101)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (101);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494458;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0xeULL);
  goto L_49452c;
L_494458:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (107)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (107);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494470;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0xfULL);
  goto L_49452c;
L_494470:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (113)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (113);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494488;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x10ULL);
  goto L_49452c;
L_494488:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (119)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (119);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4944a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x11ULL);
  goto L_49452c;
L_4944a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (125)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (125);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4944b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x12ULL);
  goto L_49452c;
L_4944b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (131)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (131);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4944d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x13ULL);
  goto L_49452c;
L_4944d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (137)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (137);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4944e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x14ULL);
  goto L_49452c;
L_4944e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (143)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (143);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494500;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x15ULL);
  goto L_49452c;
L_494500:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (149)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (149);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_494518;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)(0x16ULL);
  goto L_49452c;
L_494518:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (155)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (155);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_49455c;
  x[19] = (uint32_t)(0x17ULL);
L_49452c:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[9] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  x[19] = x[23] + x[19] * x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (224));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 1); }
L_49455c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 1); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)(0xcccdULL);
  x[19] = (uint32_t)(((uint32_t)x[19] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = x[8] * x[19];
  x[0] = x[8] >> 35;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (24))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (28))) + 0), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (28))) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(sp), &t, 8); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (52))), &t, 4); }
  x[11] = (uint32_t)(((uint32_t)x[9] >> 8) & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 16) & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (44))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[21] >> 8);
  x[11] = x[8] * x[19];
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff00ULL);
  x[10] = (uint32_t)(0xaULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 4); }
  x[9] = x[11] >> 35;
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  x[11] = x[9] + (x[9] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  x[19] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[24] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[22] = x[11] + ((uint64_t)(uint8_t)(uint32_t)x[8] << 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3a000000ULL);
  x[10] = (uint32_t)(((uint32_t)x[21] & 0xffffULL) << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  x[20] = x[0];
  x[26] = 0ULL;
  goto L_494630;
L_494620:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (17))), &t, 1); }
L_494624:;
  x[26] = x[26] + (6);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x90ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_494940;
L_494630:;
  x[8] = x[23] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (17))), 1); x[9] = (uint64_t)t; }
  x[27] = x[22] << 3;
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_494624;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1));
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (16))), &t, 1); }
  if (fc) goto L_494620;
  x[8] = (uint32_t)(((uint32_t)x[10] & 0xffULL) << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x200ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[11] = (uint64_t)t; }
  x[21] = x[23] + x[26];
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[10] = (uint32_t)((uint32_t)x[10] >> 8);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (26))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[28] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[28] == 0) goto L_494624;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)(((uint32_t)x[28]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[28]) : 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (56))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)(((uint32_t)x[28]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[28]) : 0);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[11] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[12] = x[22];
  x[22] = (uint32_t)(0xa00ULL);
  x[8] = x[12] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[25]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[27] << 0))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (-16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (-16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[23] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (-16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[19] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (-16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9];
  x[12] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[25]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[27] << 0))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[22] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (56))), &t, 16); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (72))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (80);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[25]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (x[27] << 0))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (80))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (80))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (120);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[25]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[27] << 0))), &t, 8); }
  goto L_494624;
L_494940:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[13] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 3);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x60ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[14] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[11] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[27] << 0))), 8); x[9] = (uint64_t)t; }
  x[12] = x[11];
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[11] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[13]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[27] << 0))), &t, 8); }
L_4949dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_494188(0x494188UL, (void *)&asm_494188);
