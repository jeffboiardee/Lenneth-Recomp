#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_do_invert @ 0x86f024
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

static lift_x01 asm_86f024(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 1); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_86f38c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[5] = (uint64_t)t; }
  if (x[5] == 0) goto L_86f388;
  x[2] = -x[1];
  x[2] = x[2] & 0xfULL;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = ((!fc || fz)) ? (uint64_t)x[2] : (uint64_t)(x[5]);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86f40c;
  x[2] = x[5];
L_86f050:;
  x[0] = x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (2);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (1))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (3);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (3))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (4);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (3))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (5);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (4))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (6);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (5))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (7);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (6))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (7))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (8);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (7))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (9);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (8))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (9))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (10);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (9))), &t, 1); }
  if (fz) goto L_86f424;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (10))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xbULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (11);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (10))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (11))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (12);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (11))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (12))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xdULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (13);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (12))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (13))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (14);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (13))), &t, 1); }
  if (fz) goto L_86f3dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (14))), 1); x[3] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (15);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (14))), &t, 1); }
  if (!fz) goto L_86f41c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (15))), 1); x[4] = (uint64_t)t; }
  x[0] = x[1] + (16);
  x[3] = x[2];
  x[4] = (uint32_t)(~(uint32_t)x[4]);
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[1] + (15))), &t, 1); }
L_86f1cc:;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86f388;
L_86f1d4:;
  x[7] = x[5] - x[2];
  x[6] = x[5] + (-1);
  x[6] = x[6] - x[2];
  x[4] = x[7] + (-16);
  x[4] = x[4] >> 4;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[4] + (1);
  x[6] = x[4] << 4;
  if ((!fc || fz)) goto L_86f22c;
  x[2] = x[1] + x[2];
  x[1] = 0x0ULL;
  x[8] = x[2];
L_86f204:;
  { u128 t = 0; memcpy(&t, (const void *)(x[2]), 16); v[0] = (u128)t; }
  x[2] = x[2] + (16);
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = ~v[0];
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[8] = x[8] + (16);
  if ((fc && !fz)) goto L_86f204;
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + x[6];
  x[3] = x[3] + x[6];
  if (fz) goto L_86f388;
L_86f22c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (1);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (2);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (1))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (3);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (2))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (4);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (3))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (5);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (6);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (5))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (7);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (6))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (8);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (7))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (9);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (8))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (10);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (9))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (11);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (10))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (12);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (11))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[1] = (uint64_t)t; }
  x[2] = x[3] + (13);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (12))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[1] = (uint64_t)t; }
  x[3] = x[3] + (14);
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (13))), &t, 1); }
  if ((!fc || fz)) goto L_86f388;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (14))), &t, 1); }
L_86f388:;
  return lift_x01{x[0], x[1]};
L_86f38c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x804ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86f3e4;
  x[3] = (uint32_t)(0x1004ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86f388;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[4] = (uint64_t)t; }
  if (x[4] == 0) goto L_86f388;
  x[0] = x[1];
L_86f3b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (4);
  x[3] = (uint32_t)(~(uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-4))), &t, 1); }
  x[2] = (uint32_t)(~(uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-3))), &t, 1); }
  x[2] = x[0] - x[1];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86f3b0;
  return lift_x01{x[0], x[1]};
L_86f3dc:;
  x[3] = x[2];
  goto L_86f1cc;
L_86f3e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  if (x[3] == 0) goto L_86f388;
  x[0] = 0x0ULL;
L_86f3f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[0] << 0))), 1); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)(~(uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (x[0] << 0))), &t, 1); }
  x[0] = x[0] + (2);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86f3f0;
  return lift_x01{x[0], x[1]};
L_86f40c:;
  x[0] = x[1];
  x[3] = 0x0ULL;
  if (x[2] == 0) goto L_86f1d4;
  goto L_86f050;
L_86f41c:;
  x[3] = 0xfULL;
  goto L_86f1cc;
L_86f424:;
  x[3] = 0xaULL;
  goto L_86f1cc;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_do_invert(long param_1,byte *param_2) LIFT_C_LABEL("png_do_invert");
void lift_c_png_do_invert(long param_1,byte *param_2)
{
  asm_86f024((uint64_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_86f024(0x86f024UL, (void *)&asm_86f024);
