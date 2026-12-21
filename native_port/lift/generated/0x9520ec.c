#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_icc_check_header @ 0x8520ec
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

static lift_x01 asm_8520ec(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[19] = x[4];
  x[21] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[4]), 1); x[8] = (uint64_t)t; }
  x[22] = x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (1))), 1); x[4] = (uint64_t)t; }
  x[20] = x[2];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (3))), 1); x[7] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 1); x[6] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[8] << 24));
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[7]);
  x[4] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[6] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_85230c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_852148;
  x[3] = (uint32_t)((uint32_t)x[4] & 0x3ULL);
  if ((uint32_t)x[3] != 0) goto L_852344;
L_852148:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 1); x[2] = (uint64_t)t; }
  x[6] = (uint32_t)(0x554aULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (129))), 1); x[3] = (uint64_t)t; }
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x15550000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (131))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (130))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[2] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[0] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8522e4;
  x[0] = (uint32_t)((uint32_t)x[3] << 4);
  x[0] = (uint32_t)((uint32_t)x[0] - ((uint32_t)x[3] << 2));
  x[0] = (uint32_t)((uint32_t)x[0] + (132));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_8522e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (67))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[2] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[0] << 8));
  x[0] = (uint32_t)(0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_85237c;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_852354;
L_8521c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x7370ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (37))), 1); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x61630000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (39))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[2] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[0] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_852328;
  x[0] = x[19] + (68);
  x[2] = 0xcULL;
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (56))), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x965440UL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (56))), 8); x[5] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_852480;
L_852210:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x4159ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (17))), 1); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x47520000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (19))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[2] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[0] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8523b4;
  x[0] = (uint32_t)(0x4220ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x52470000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_852398;
  if ((((uint32_t)x[5] >> 1) & 1) == 0) goto L_8524fc;
L_852254:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x636cULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (13))), 1); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x6e6d0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (15))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[2] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[0] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8524d8;
  x[0] = (uint32_t)(0x636cULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x6e6d0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8523d8;
  x[0] = (uint32_t)(0x6e6bULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x6c690000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8524b8;
  x[0] = (uint32_t)(0x7472ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x6d6e0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_852424;
  x[0] = (uint32_t)(0x7374ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x61620000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_852408;
  x[3] = 0x7374ULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x61620000ULL;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965960UL);
  goto L_8522fc;
L_8522e4:;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965850UL);
L_8522fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
  return lift_x01{x[0], x[1]};
L_85230c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[4]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965820UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
  return lift_x01{x[0], x[1]};
L_852328:;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9658a8UL);
  goto L_8522fc;
L_852344:;
  x[3] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965840UL);
  goto L_8522fc;
L_852354:;
  x[0] = x[21];
  x[1] = 0x0ULL;
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (56))), &t, 8); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965888UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (56))), 8); x[5] = (uint64_t)t; }
  goto L_8521c0;
L_85237c:;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965868UL);
  goto L_8522fc;
L_852398:;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965940UL);
  goto L_8522fc;
L_8523b4:;
  if ((((uint32_t)x[5] >> 1) & 1) == 0) goto L_852254;
  x[3] = 0x4159ULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x47520000ULL;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965910UL);
  goto L_8522fc;
L_8523d8:;
  x[0] = (uint32_t)(0x6e72ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x73630000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_852424;
  x[0] = (uint32_t)(0x6163ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x73700000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_852424;
  x[0] = (uint32_t)(0x7472ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x70720000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_852424;
L_852408:;
  x[0] = x[21];
  x[1] = 0x0ULL;
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9659d8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
L_852424:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 1); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x6220ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (21))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x4c610000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (23))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] << 16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[19] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[1] << 24));
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[19] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8524a4;
  x[0] = (uint32_t)(0x5a20ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x58590000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8524a4;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[3]);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9659f8UL);
  goto L_8522fc;
L_852480:;
  x[0] = x[21];
  x[1] = 0x0ULL;
  x[2] = x[20];
  x[3] = 0x0ULL;
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9658c0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (56))), 8); x[5] = (uint64_t)t; }
  goto L_852210;
L_8524a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_8524b8:;
  x[3] = 0x6e6bULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x6c690000ULL;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x965988UL);
  goto L_8522fc;
L_8524d8:;
  x[3] = 0x636cULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x6e6d0000ULL;
  x[0] = x[21];
  x[1] = 0x0ULL;
  x[2] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9659b0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x8508a8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_8508a8
  goto L_852424;
L_8524fc:;
  x[3] = 0x4220ULL;
  x[3] = (x[3] & ~0xffff0000ULL) | 0x52470000ULL;
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[20];
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9658e0UL);
  goto L_8522fc;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 lift_c_png_icc_check_header (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,byte *param_5, uint param_6) LIFT_C_LABEL("png_icc_check_header");
undefined8 lift_c_png_icc_check_header (undefined8 param_1,undefined8 param_2,undefined8 param_3,uint param_4,byte *param_5, uint param_6)
{
  return (undefined8)asm_8520ec((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)param_4, (uint64_t)(uintptr_t)param_5, (uint64_t)param_6, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8520ec(0x8520ecUL, (void *)&asm_8520ec);
