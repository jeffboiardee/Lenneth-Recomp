#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14subGuDrawArrayiiiPKvS0_ @ 0x3da07c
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

static lift_x01 asm_3da07c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), 4); x[24] = (uint64_t)t; }
  x[19] = x[4];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[21] = (uint32_t)((uint32_t)x[1]);
  { uint32_t r = (uint32_t)((uint32_t)x[1]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  if (fz) goto L_3da1f4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[0] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 8); x[9] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3da404;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3da2d0;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3da4e4;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3da4e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[24] >> 16);
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(0x5ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); v[0] = (u128)t; }
  x[9] = x[19] + (64);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  x[8] = x[19] + (60);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (68))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (71))), &t, 1); }
  goto L_3da3f8;
L_3da1f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[0] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)((uint32_t)x[22] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3da874;
  x[10] = 0x3da240ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e9098UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e9098UL);
  switch (x[10]) { case 0x3da240ULL: goto L_3da240; case 0x3da7d0ULL: goto L_3da7d0; case 0x3da874ULL: goto L_3da874; case 0x3da888ULL: goto L_3da888; case 0x3da944ULL: goto L_3da944; case 0x3daaa0ULL: goto L_3daaa0; default: abort(); }  // jump table
L_3da240:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dab74;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dab74;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)(0x1ULL);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  goto L_3db04c;
L_3da2d0:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); v[1] = (u128)t; }
  v[0] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  x[11] = (uint32_t)((uint32_t)x[24] >> 16);
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0x4ULL);
  x[21] = (uint32_t)(0x5ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  x[9] = x[19] + (12);
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (20)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (20);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (32))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); v[1] = (u128)t; }
  x[14] = x[19] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  x[9] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 4); x[15] = (uint64_t)t; }
  x[9] = x[9] + (24);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (68))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (69))), &t, 1); }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (71))), &t, 1); }
  v[0] = lift_vf(2, v[1], v[0], 2);
L_3da3f8:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  x[10] = (uint32_t)(0x3ULL);
  goto L_3da790;
L_3da404:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3da664;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3da664;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)((uint32_t)x[24] >> 16);
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); v[0] = (u128)t; }
  x[9] = x[19] + (44);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); v[2] = (u128)t; }
  x[8] = x[19] + (40);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  goto L_3da78c;
L_3da4e4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (30));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[1] = (u128)t; }
  v[0] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  x[11] = (uint32_t)(0x8081ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[2] = (u128)t; }
  x[21] = (uint32_t)(0x5ULL);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  x[8] = x[19] + (84);
  x[9] = x[19] + (88);
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[0] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] >> 24);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[12] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (68))), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] >> 16);
  x[10] = x[10] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (71))), &t, 1); }
  x[10] = (uint32_t)(0x3ULL);
  goto L_3da790;
L_3da664:;
  x[8] = (uint32_t)((uint32_t)x[8] + (30));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)(0x8081ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[1] = (u128)t; }
  x[21] = (uint32_t)(0x4ULL);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  x[8] = x[19] + (56);
  x[9] = x[19] + (60);
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] >> 24);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[12] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (48))), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] >> 16);
  x[10] = x[10] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (51))), &t, 1); }
L_3da78c:;
  x[10] = (uint32_t)(0x2ULL);
L_3da790:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x14ULL);
  x[10] = x[0] + x[10] * x[11];
  x[1] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[10] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[10] + (12))) + 4), &t, 4); }
  x[8] = (uint32_t)(0x43800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = v[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3db09cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3db09c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[8] = (uint64_t)t; }
  goto L_3db070;
L_3da7d0:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); v[0] = (u128)t; }
  goto L_3da924;
L_3da874:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_3da888:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dac38;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dac38;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); v[0] = (u128)t; }
L_3da924:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  x[11] = (uint32_t)(0x2ULL);
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  goto L_3db04c;
L_3da944:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] | 0x1cULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dad14;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dad14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 8); v[0] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)(0x8081ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[1] = (u128)t; }
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x5ULL);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = x[10] >> 39;
  x[11] = (uint32_t)(0x3ULL);
  goto L_3db04c;
L_3daaa0:;
  x[8] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  x[12] = x[19] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); v[0] = (u128)t; }
  x[12] = x[19] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[0] = (v[0] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  goto L_3dadcc;
L_3dab74:;
  x[8] = (uint32_t)((uint32_t)x[8] + (28));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 8); v[0] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[11] = (uint32_t)(0x8081ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[1] = (u128)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x3ULL);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[12] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = x[10] >> 39;
  x[11] = (uint32_t)(0x1ULL);
  goto L_3db04c;
L_3dac38:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dadf4;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3dadf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  x[2] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  x[11] = (uint32_t)(0x3ULL);
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  goto L_3db048;
L_3dad14:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 8); v[0] = (u128)t; }
L_3dadcc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x5ULL);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  x[11] = (uint32_t)(0x3ULL);
  goto L_3db04c;
L_3dadf4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (28));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3daf00;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3daf00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 8); v[0] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[12] = (uint32_t)(0x8081ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[1] = (u128)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x3ULL);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[11] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[11] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  x[11] = (uint32_t)(0x2ULL);
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[24] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[24] >> 24);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = x[10] >> 39;
  goto L_3db04c;
L_3daf00:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3db074;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 8); v[0] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[10] = (uint32_t)((uint32_t)x[24] >> 24);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[12] = (uint32_t)(0x8081ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x80800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); v[1] = (u128)t; }
  x[2] = (uint32_t)(0x4ULL);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[11] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[11] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[9] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] >> 24);
  x[11] = (uint32_t)((uint32_t)x[9] >> 8);
  x[13] = (uint32_t)((uint32_t)x[9] >> 16);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[1] = (u128)t; }
  x[11] = (uint32_t)(0x3ULL);
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[1] = lift_vf1(1, v[1], 2);
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[0] = lift_vf(2, v[0], v[2], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[24] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[24] >> 24);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[24] >> 8);
  x[9] = (uint32_t)((uint32_t)x[24] >> 16);
  x[10] = x[10] >> 39;
L_3db048:;
  x[1] = (uint32_t)(0x3ULL);
L_3db04c:;
  x[12] = (uint32_t)(0x14ULL);
  x[11] = x[0] + x[11] * x[12];
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[11] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[8] = (uint64_t)t; }
L_3db070:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3db074:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void subGuDrawArray(int param_1,int param_2,int param_3,void *param_4,void *param_5)
{
  asm_3da07c((uint64_t)param_1, (uint64_t)param_2, (uint64_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)(uintptr_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3da07c(0x3da07cUL, (void *)&asm_3da07c);
