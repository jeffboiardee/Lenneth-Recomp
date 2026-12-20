#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZNSt6__ndk113__tree_removeIPNS_16__tree_node_baseIPvEEEEvT_S5_ @ 0x30e2cc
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

static lift_x01 asm_30e2cc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[9] = (uint64_t)t; }
  x[10] = x[1];
  if (x[9] == 0) goto L_30e2ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_30e2fc;
L_30e2e0:;
  x[10] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_30e2e0;
L_30e2ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_30e300;
  x[11] = (uint32_t)(0ULL);
  goto L_30e30c;
L_30e2fc:;
  x[10] = x[1];
L_30e300:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (16))), &t, 8); }
L_30e30c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30e328;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  goto L_30e33c;
L_30e328:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  if (fz) goto L_30e510;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (8);
L_30e33c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_30e340:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30e394;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[13] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[13] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (8))), &t, 8); }
  if (x[13] == 0) goto L_30e384;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[13] + (16))), &t, 8); }
L_30e384:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (24))), 1); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (24))), &t, 1); }
L_30e394:;
  if ((uint32_t)x[12] == 0) goto L_30e3a8;
  if (x[0] == 0) goto L_30e3a8;
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_30e3ac;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (24))), &t, 1); }
L_30e3a8:;
  return lift_x01{x[0], x[1]};
L_30e3ac:;
  x[9] = (uint32_t)(0x1ULL);
L_30e3b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30e3fc;
  if ((uint32_t)x[11] == 0) goto L_30e450;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_30e3d8;
L_30e3d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_30e52c;
L_30e3d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_30e3e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_30e534;
L_30e3e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_30e430;
  goto L_30e51c;
L_30e3fc:;
  if ((uint32_t)x[11] == 0) goto L_30e4b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_30e410;
L_30e408:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_30e5dc;
L_30e410:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_30e420;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_30e584;
L_30e420:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30e520;
L_30e430:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_30e520;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3))), 8); x[8] = (uint64_t)t; }
  goto L_30e3b0;
L_30e450:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (8))), &t, 8); }
  if (x[12] == 0) goto L_30e470;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[12] + (16))), &t, 8); }
L_30e470:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] != 0) goto L_30e3d0;
  goto L_30e3d8;
L_30e4b0:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[10]), &t, 8); }
  if (x[12] == 0) goto L_30e4d0;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[12] + (16))), &t, 8); }
L_30e4d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[11] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  if (x[10] != 0) goto L_30e408;
  goto L_30e410;
L_30e510:;
  x[8] = 0ULL;
  x[0] = x[9];
  goto L_30e340;
L_30e51c:;
  x[10] = x[0];
L_30e520:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (24))), &t, 1); }
  return lift_x01{x[0], x[1]};
L_30e52c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_30e53c;
L_30e534:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_30e63c;
L_30e53c:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  if (x[10] == 0) goto L_30e55c;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30e55c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  goto L_30e640;
L_30e584:;
  if (x[10] == 0) goto L_30e594;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_30e5dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[11] = (uint64_t)t; }
L_30e594:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (8))), &t, 8); }
  if (x[10] == 0) goto L_30e5b4;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30e5b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  goto L_30e5e0;
L_30e5dc:;
  x[9] = x[8];
L_30e5e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  if (x[10] == 0) goto L_30e614;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30e614:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  return lift_x01{x[0], x[1]};
L_30e63c:;
  x[9] = x[8];
L_30e640:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (24))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (8))), &t, 8); }
  if (x[10] == 0) goto L_30e674;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (16))), &t, 8); }
L_30e674:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 3))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_30e2cc(0x30e2ccUL, (void *)&asm_30e2cc);
