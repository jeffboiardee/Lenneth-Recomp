#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field18ArtyfactMoveEffectEP10ACTIONDATA @ 0x4886a8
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

static lift_x01 asm_4886a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_488714;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[8] = (uint32_t)(0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (96))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (108))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (120))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (132))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (168))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (180))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (192))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (216))), &t, 4); }
L_488714:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[23] = (uint64_t)t; }
  x[21] = x[19] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[22] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_488910;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_488910;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (20)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (20);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488764;
  x[9] = 0ULL;
  goto L_4888c8;
L_488764:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (48)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48877c;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4888c8;
L_48877c:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (44)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (44);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488794;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4888c8;
L_488794:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (72)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (72);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4887ac;
  x[9] = (uint32_t)(0x3ULL);
  goto L_4888c8;
L_4887ac:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (68)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (68);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4887c4;
  x[9] = (uint32_t)(0x4ULL);
  goto L_4888c8;
L_4887c4:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (96)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (96);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4887dc;
  x[9] = (uint32_t)(0x5ULL);
  goto L_4888c8;
L_4887dc:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (92)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (92);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4887f4;
  x[9] = (uint32_t)(0x6ULL);
  goto L_4888c8;
L_4887f4:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (120)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (120);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48880c;
  x[9] = (uint32_t)(0x7ULL);
  goto L_4888c8;
L_48880c:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (116)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (116);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488824;
  x[9] = (uint32_t)(0x8ULL);
  goto L_4888c8;
L_488824:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (144)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (144);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48883c;
  x[9] = (uint32_t)(0x9ULL);
  goto L_4888c8;
L_48883c:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (140)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (140);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488854;
  x[9] = (uint32_t)(0xaULL);
  goto L_4888c8;
L_488854:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (168)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (168);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48886c;
  x[9] = (uint32_t)(0xbULL);
  goto L_4888c8;
L_48886c:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (164)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (164);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488884;
  x[9] = (uint32_t)(0xcULL);
  goto L_4888c8;
L_488884:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (192)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (192);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48889c;
  x[9] = (uint32_t)(0xdULL);
  goto L_4888c8;
L_48889c:;
  x[8] = x[21];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (188)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (188);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4888b4;
  x[9] = (uint32_t)(0xeULL);
  goto L_4888c8;
L_4888b4:;
  x[8] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (216)), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (216);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_488910;
  x[9] = (uint32_t)(0xfULL);
L_4888c8:;
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[22] + x[23] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (152))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (156))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc5800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[10] = (uint32_t)(0xcULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[20] = x[21] + x[9] * x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-512));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (30))), &t, 2); }
L_488910:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = (uint32_t)(0x4040ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66400000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = (uint32_t)(0x9f34ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[8] = (uint32_t)(0xfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[8] = (uint32_t)(0x7f83ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x100000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (18))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[22] + x[23] * x[8];
  x[20] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (198))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (197))), 1); x[8] = (uint64_t)t; }
  x[9] = x[0] + (x[0] << 4);
  x[8] = x[8] + x[9];
  x[22] = x[8] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[13] = 0ULL;
  x[8] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0xfffffffffffffff8ULL);
  v[0] = (u128)(uint64_t)(0xc1000000ULL);
  v[1] = (u128)(uint64_t)(0xc0e00000ULL);
  x[15] = (uint32_t)(0x10000ULL);
  x[16] = (uint32_t)(0xa00ULL);
  goto L_488a0c;
L_4889a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[1] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[2] = (u128)t; }
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[17] + (16))), &t, 8); }
  { u128 t = (u128)(v[2]); memcpy((void *)(x[17]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[17] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[1] = (uint64_t)t; }
  x[17] = x[10] + x[17] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[17] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[1]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[17] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[1] = (uint64_t)t; }
  x[17] = x[10] + x[17] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 8); x[2] = (uint64_t)t; }
  x[3] = x[1] + (24);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[9]), &t, 8); }
  x[1] = (x[1] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[17] + (x[12] << 0))), &t, 8); }
L_488a00:;
  x[13] = x[13] + (12);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_488aa4;
L_488a0c:;
  x[17] = x[19] + x[13];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (36))), 4); x[1] = (uint64_t)t; }
  x[12] = x[22] << 3;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_488a00;
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (44))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (46))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[2]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[17] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[17] + (36))) + 4), &t, 4); }
  x[4] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[14]) : (uint64_t)(uint32_t)x[14]);
  x[3] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x3ffULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[17] + (44))), &t, 2); }
  if ((fn != fv)) goto L_488a58;
  x[2] = (uint32_t)((uint32_t)x[2] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[17] + (46))), &t, 2); }
L_488a58:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 4); v[2] = (u128)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[2] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 4); v[2] = (u128)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[2] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x11ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (14))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4889a4;
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[17] + (36))), &t, 4); }
  goto L_488a00;
L_488aa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[15] = (uint64_t)t; }
  x[14] = x[14] & 0xfffffffffffffffcULL;
  x[14] = x[14] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] >> 4);
  x[14] = (uint32_t)((uint32_t)x[14] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xfULL) | (((uint32_t)x[15] >> 6) & 0xfULL));
  x[15] = (uint32_t)(0x220ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (8))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[14] = (uint64_t)(int64_t)t; }
  x[15] = (uint32_t)(0xa00ULL);
  x[14] = x[10] + x[14] * x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[12] << 0))), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] & 0xfffffffffffffffcULL;
  x[14] = x[14] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[10] = x[10] + x[11] * x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[11] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[9]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_488b40;
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_488b40;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_488b40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4886a8(0x4886a8UL, (void *)&asm_4886a8);
