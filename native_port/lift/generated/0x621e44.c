#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14AnimeCounterUpP11CHAR_ACTIONPb @ 0x521e44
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

static lift_x01 asm_521e44(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (234))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_521e68;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (234))), &t, 1); }
  x[8] = (uint32_t)(0ULL);
  if (x[1] == 0) goto L_521e8c;
  x[0] = (uint32_t)((uint32_t)x[8]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[1]), &t, 1); }
  return lift_x01{x[0], x[1]};
L_521e68:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (231))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_521e94;
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (236))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_522168;
L_521e80:;
  x[8] = (uint32_t)(0ULL);
  if (x[1] == 0) goto L_521e8c;
L_521e88:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[1]), &t, 1); }
L_521e8c:;
  x[0] = (uint32_t)((uint32_t)x[8]);
  return lift_x01{x[0], x[1]};
L_521e94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (232))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_521ecc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (229))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (228))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (229))), &t, 1); }
  if ((fc && !fz)) goto L_522064;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (229))), &t, 1); }
  x[8] = (uint32_t)(0x1ULL);
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_521f64;
  goto L_522070;
L_521ecc:;
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_521efc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (229))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (228))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  x[13] = (uint32_t)((uint32_t)x[11] + (1));
  x[13] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[11] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (229))), &t, 1); }
  if (fc) goto L_521f34;
  goto L_521f60;
L_521efc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (228))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if (!fc) goto L_522064;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (233))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (229))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_522054;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (229))), &t, 1); }
  if (!fc) goto L_522064;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (233))), &t, 1); }
L_521f34:;
  if ((((uint32_t)x[10] >> 2) & 1) == 0) goto L_521f58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (235))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (216))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_521f58;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (235))), &t, 1); }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_521f5c;
L_521f58:;
  x[8] = (uint32_t)(0x1ULL);
L_521f5c:;
  x[9] = (uint32_t)(0x1ULL);
L_521f60:;
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_522070;
L_521f64:;
  if ((((uint32_t)x[10] >> 4) & 1) == 0) goto L_522150;
  if ((uint32_t)x[8] == 0) goto L_522150;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (226))), 1); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[14] = x[13] + (1);
  x[11] = x[10] + (8);
  x[12] = x[14] << 3;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (226))), &t, 1); }
  x[15] = x[11] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[14] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (232))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (235))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (231))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (312))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (228))), &t, 1); }
  if (fz) goto L_522150;
  x[8] = x[11] + (x[13] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[10] + x[8];
  if (!fc) goto L_521fe8;
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
L_521fd8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  x[8] = x[8] + x[14];
  if (!fz) goto L_521fd8;
L_521fe8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_522004;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[14] = (uint64_t)t; }
  x[8] = x[8] + x[13];
  x[13] = x[14] << 2;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 2); x[13] = (uint64_t)t; }
L_522004:;
  x[8] = x[12] & 0x7f8ULL;
  x[8] = x[11] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (7))), 1); x[12] = (uint64_t)t; }
  x[8] = x[10] + x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (224))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_52203c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + x[10];
  x[10] = x[11] << 2;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[10] = (uint64_t)t; }
L_52203c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (316))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10] * (uint32_t)x[11]);
  goto L_52214c;
L_522054:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (229))), &t, 1); }
  if ((!fc || fz)) goto L_522170;
L_522064:;
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_521f64;
L_522070:;
  if ((uint32_t)x[8] == 0) goto L_522150;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (235))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (226))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[13] = x[10] + (8);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (226))), &t, 1); }
  x[11] = x[13] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (232))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (235))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (231))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (312))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (228))), &t, 1); }
  if (fz) goto L_522150;
  x[8] = x[13] + (x[12] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[10] + x[8];
  if (!fc) goto L_5220ec;
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
L_5220dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[8] = x[8] + x[13];
  if (!fz) goto L_5220dc;
L_5220ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_522108;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[13] = (uint64_t)t; }
  x[8] = x[8] + x[12];
  x[12] = x[13] << 2;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 2); x[12] = (uint64_t)t; }
L_522108:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (7))), 1); x[11] = (uint64_t)t; }
  x[8] = x[10] + x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (224))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (200))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_522138;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + x[10];
  x[10] = x[11] << 2;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[10] = (uint64_t)t; }
L_522138:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (316))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10] * (uint32_t)x[11]);
L_52214c:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (254))), &t, 2); }
L_522150:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xc8ULL);
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (231))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (236))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_521e80;
L_522168:;
  if (x[1] != 0) goto L_521e88;
  goto L_521e8c;
L_522170:;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (229))), &t, 1); }
  x[11] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (233))), &t, 1); }
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_521f64;
  goto L_522070;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_521e44(0x521e44UL, (void *)&asm_521e44);
