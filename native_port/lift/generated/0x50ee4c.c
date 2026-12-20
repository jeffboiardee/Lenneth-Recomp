#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp18UpdateCampSaveDataEbbhh @ 0x40ee4c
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

static lift_x01 asm_40ee4c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_40ef54;
  x[22] = (uint32_t)((uint32_t)x[1]);
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x8000ULL);
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[24] = (uint32_t)((uint32_t)x[2]);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[19] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x2364ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1800))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dffb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29Lib_SceneManasger_GetGameTimev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[25] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (1796))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4912))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1802))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1806))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[26] = (uint64_t)t; }
  x[9] = (uint32_t)(0x121eULL);
  x[28] = x[25] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (104))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1807))), &t, 1); }
  if ((((uint32_t)x[23] >> 0) & 1) != 0) goto L_40ef00;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (105))), 1); x[24] = (uint64_t)t; }
L_40ef00:;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (1808))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (11))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1809))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1515))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1810))), &t, 1); }
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_40ef74;
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (1811))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (368))), 4); x[8] = (uint64_t)t; }
  x[9] = x[19] + (1814);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  x[8] = x[25] + (1284);
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_40ef98;
  x[9] = (uint32_t)(0x3e9ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1804))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1476))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x19ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1476))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (155))), &t, 1); }
  goto L_40efb0;
L_40ef54:;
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
L_40ef74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (107))), 1); x[8] = (uint64_t)t; }
  x[9] = x[19] + (1814);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1811))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (368))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1284))), 2); x[9] = (uint64_t)t; }
  x[8] = x[25] + (1284);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1804))), &t, 2); }
  goto L_40efb0;
L_40ef98:;
  x[9] = (uint32_t)(0x171ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1804))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1476))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (1476))), &t, 2); }
L_40efb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (15))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1813))), &t, 1); }
  x[10] = x[19] + (1818);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1812))), &t, 1); }
  x[9] = (uint32_t)(0x122eULL);
  x[9] = x[25] + x[9];
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (96))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (96))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (128))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (128))) + 16), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1284))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x171ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_40f018;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3e9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_40f0d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (155))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_40f0dc;
L_40f018:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1813))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1476))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 8) & 1) == 0) goto L_40f034;
L_40f028:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1813))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1476))), 2); x[10] = (uint64_t)t; }
L_40f034:;
  if ((((uint32_t)x[10] >> 13) & 1) == 0) goto L_40f040;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1813))), &t, 1); }
L_40f040:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  x[24] = x[20] + (2214);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1007));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (29))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (203))), 1); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (196))), 1); x[11] = (uint64_t)t; }
  if ((fc && !fz)) goto L_40f088;
  if ((((uint32_t)x[12] >> 6) & 1) == 0) goto L_40f088;
  x[8] = (uint32_t)((uint32_t)x[12] & 0xffffffbfULL);
  x[9] = (uint32_t)((uint32_t)x[27] & 0x3fULL);
  x[10] = (uint32_t)((uint32_t)x[11] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (203))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (196))), &t, 1); }
L_40f088:;
  x[9] = x[19] + (1792);
  x[8] = x[25] + (388);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(sp), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (12))), &t, 4); }
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_40f0b4;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_40f0ec;
  x[9] = (uint32_t)(0x15dULL);
  x[22] = (uint32_t)((uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 4); }
  x[9] = (uint32_t)(0x336ULL);
  goto L_40f0fc;
L_40f0b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (344))), 4); v[0] = (u128)t; }
  x[22] = (uint32_t)((uint32_t)x[12]);
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (348))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  goto L_40f0fc;
L_40f0d0:;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1007));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_40f018;
L_40f0dc:;
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1476))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 8) & 1) != 0) goto L_40f028;
  goto L_40f034;
L_40f0ec:;
  x[9] = (uint32_t)(0x1c3ULL);
  x[22] = (uint32_t)((uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 4); }
  x[9] = (uint32_t)(0x1a8ULL);
L_40f0fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (360))), 4); x[9] = (uint64_t)t; }
  x[10] = x[25] + (372);
  x[0] = x[20] + (378);
  x[1] = x[25] + (1522);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (32))), 4); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4c8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (32))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (328))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1290))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (330))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1292))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (334))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1294))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (336))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1296))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (338))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1298))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (340))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1300))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (342))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1514))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2895))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1479))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (2896))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (1462))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (376))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[0] = (u128)t; }
  x[10] = x[25] + (1488);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[25] + (412);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (64))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  x[9] = x[20] + (2222);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (48))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (1480))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (1484))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[25] + (1488))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1516))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0x7fULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0xffffff80ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1516))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2897))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1513))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2898))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1517))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2899))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1518))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2900))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1519))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2901))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1520))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2902))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2903))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (13))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2904))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2905))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[20] + (1602);
  x[1] = x[25] + (2746);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[25] + (1302);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[20] + (344);
  x[0] = x[20] + (2247);
  x[1] = x[26] + (108);
  x[2] = (uint32_t)(0x180ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[20] + (2631);
  x[1] = x[21] + (1);
  x[2] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[20] + (2911);
  x[1] = x[25] + (3358);
  x[2] = (uint32_t)(0x500ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[12] = (uint64_t)t; }
  x[11] = x[24] + (1977);
  x[13] = (uint32_t)(0x12eeULL);
  x[15] = x[25] + x[13];
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[15] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[15]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[15]) + 16), 16); v[3] = (u128)t; }
  x[14] = (uint32_t)(0x1063ULL);
  x[14] = x[20] + x[14];
  x[16] = x[25] + (1020);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[14] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[14]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[16]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[16]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (32))) + 16), 16); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[17] = x[20] + (72);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (72))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (88))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[20] + (104))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[20] + (120))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (96))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (96))) + 16), 16); v[2] = (u128)t; }
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x10e7ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (136))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[20] + (184))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (168))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[20] + (152))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (160))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (160))) + 16), 16); v[2] = (u128)t; }
  x[11] = (uint32_t)(0x1116ULL);
  x[12] = (uint32_t)(0x1145ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (200))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[20] + (248))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (232))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[20] + (216))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[16] + (192))) + 16), 16); v[3] = (u128)t; }
  x[13] = (uint32_t)(0x1149ULL);
  x[14] = (uint32_t)(0x1160ULL);
  x[15] = (uint32_t)(0x114fULL);
  x[16] = (uint32_t)(0x10a4ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[17] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[17] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[17] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[17] + (192))) + 16), &t, 16); }
  x[17] = (uint32_t)(0x19ULL);
L_40f344:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[0] = (uint64_t)t; }
  x[1] = x[20] + x[16];
  x[10] = x[10] + (192);
  x[12] = x[12] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (172))), 4); x[0] = (uint64_t)t; }
  x[13] = x[13] + (192);
  x[15] = x[15] + (192);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 4); x[0] = (uint64_t)t; }
  x[16] = x[16] + (192);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (204))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[2] = (uint64_t)t; }
  x[0] = x[20] + x[8];
  x[8] = x[8] + (192);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4276))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4278))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4280))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4282))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4284))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4286))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4288))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (26))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4290))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4292))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (30))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4294))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4296))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (34))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4298))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4300))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (38))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4302))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (208))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4304))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (210))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4306))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (212))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4310))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[3] = (uint64_t)t; }
  x[2] = x[20] + x[14];
  x[14] = x[14] + (192);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-136))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (160))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-135))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (161))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-134))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (162))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-133))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (163))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-132))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (164))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-131))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (165))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-130))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (166))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-129))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (167))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-128))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (168))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-127))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (169))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-126))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (49))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-125))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (50))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (51))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-124))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (52))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (53))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-123))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (54))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (55))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xfffffff0ULL) | (((uint32_t)x[4] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (-122))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (87))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (72))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (56))), 16); v[2] = (u128)t; }
  x[3] = x[20] + x[11];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (-16))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[3] + (-31))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[3] + (-47))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (134))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (119))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (103))), 16); v[2] = (u128)t; }
  x[11] = x[11] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (31))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[3]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[3]) + 16), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (150))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[1] + (161))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (159))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (157))), 2); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[3] + (53))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[3] + (51))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (155))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (-20))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (214))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4308))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (216))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (-19))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (217))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (-18))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (218))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[2]), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (219))), 16); v[0] = (u128)t; }
  x[9] = x[9] + (236);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (57))), &t, 16); }
  if (!fz) goto L_40f344;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (29))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (203))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffffbfULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[5] + (29))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffffffbfULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x80ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (196))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[5] + (203))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfeULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[5] + (196))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_40f5c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  goto L_40f5e0;
L_40f5c0:;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[5] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[21]), &t, 8); }
L_40f5e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[4] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1476))), 2); x[6] = (uint64_t)t; }
  x[0] = x[22];
  x[1] = x[10];
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3219e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase11setSaveDataEP14SAVEHEDDERDATAP8SAVEDATAP9PARTYDATAPhS6_t
  x[0] = x[19];
  free((void *)x[0]);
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
  free((void *)x[0]);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_40ee4c(0x40ee4cUL, (void *)&asm_40ee4c);
