#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN11CDecompress12DecodeLZOnlyEPKhPh @ 0x3feda4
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

static lift_x01 asm_3feda4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x901eccUL);
  if (!fz) goto L_3fedd0;
  goto L_3feddc;
L_3fedc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[11] = (uint64_t)t; }
  x[0] = x[0] + (1);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if (fz) goto L_3feddc;
L_3fedd0:;
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3fedc0;
  goto L_3fede8;
L_3feddc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[8] = (uint64_t)t; }
  x[0] = x[0] + (1);
  x[10] = (uint32_t)(0x8ULL);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3fedc0;
L_3fede8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] << 8);
  x[13] = x[13] & 0xf00ULL;
  x[11] = x[13] | x[11];
  if ((uint32_t)x[11] == 0) goto L_3ff460;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] >> 4);
  if ((!fc || fz)) goto L_3fee40;
  x[13] = 0x3fee1cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 1))), 2); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  switch (x[13]) { case 0x3fee1cULL: goto L_3fee1c; case 0x3fee5cULL: goto L_3fee5c; case 0x3fee88ULL: goto L_3fee88; case 0x3feebcULL: goto L_3feebc; case 0x3feef8ULL: goto L_3feef8; case 0x3fef3cULL: goto L_3fef3c; case 0x3fef88ULL: goto L_3fef88; case 0x3fefdcULL: goto L_3fefdc; case 0x3ff038ULL: goto L_3ff038; case 0x3ff048ULL: goto L_3ff048; case 0x3ff074ULL: goto L_3ff074; case 0x3ff0a4ULL: goto L_3ff0a4; case 0x3ff0a8ULL: goto L_3ff0a8; case 0x3ff0e4ULL: goto L_3ff0e4; case 0x3ff118ULL: goto L_3ff118; case 0x3ff128ULL: goto L_3ff128; case 0x3ff174ULL: goto L_3ff174; case 0x3ff194ULL: goto L_3ff194; case 0x3ff1c8ULL: goto L_3ff1c8; case 0x3ff218ULL: goto L_3ff218; case 0x3ff224ULL: goto L_3ff224; case 0x3ff288ULL: goto L_3ff288; case 0x3ff2a4ULL: goto L_3ff2a4; case 0x3ff2f4ULL: goto L_3ff2f4; case 0x3ff338ULL: goto L_3ff338; case 0x3ff368ULL: goto L_3ff368; case 0x3ff3d4ULL: goto L_3ff3d4; case 0x3ff3e4ULL: goto L_3ff3e4; default: abort(); }  // jump table
L_3fee1c:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[16] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2ULL);
  x[13] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x1ULL);
  x[15] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[1]), &t, 1); }
  x[16] = (uint32_t)(0x3ULL);
  goto L_3ff434;
L_3fee40:;
  x[11] = -x[11];
  x[12] = (uint32_t)((uint32_t)x[12] + (3));
L_3fee48:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[11] << 0))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  if (!fz) goto L_3fee48;
  goto L_3ff450;
L_3fee5c:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x3ULL);
  x[15] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x2ULL);
  x[14] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (1))), &t, 1); }
  x[16] = (uint32_t)(0x4ULL);
  goto L_3ff434;
L_3fee88:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x3ULL);
  x[14] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (2))), &t, 1); }
  x[16] = (uint32_t)(0x5ULL);
  goto L_3ff434;
L_3feebc:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x4ULL);
  x[14] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (3))), &t, 1); }
  x[16] = (uint32_t)(0x6ULL);
  goto L_3ff434;
L_3feef8:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x5ULL);
  x[14] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (4))), &t, 1); }
  x[16] = (uint32_t)(0x7ULL);
  goto L_3ff434;
L_3fef3c:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x6ULL);
  x[14] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (5))), &t, 1); }
  x[16] = (uint32_t)(0x8ULL);
  goto L_3ff434;
L_3fef88:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x7ULL);
  x[14] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (6))), &t, 1); }
  x[16] = (uint32_t)(0x9ULL);
  goto L_3ff434;
L_3fefdc:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x8ULL);
  x[14] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (7))), &t, 1); }
  x[16] = (uint32_t)(0xaULL);
  goto L_3ff434;
L_3ff038:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
L_3ff048:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
L_3ff074:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xaULL);
  x[14] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (9))), &t, 1); }
  x[16] = (uint32_t)(0xcULL);
  goto L_3ff434;
L_3ff0a4:;
  x[13] = x[1] - x[11];
L_3ff0a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
L_3ff0e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xbULL);
  x[14] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (10))), &t, 1); }
  x[16] = (uint32_t)(0xdULL);
  goto L_3ff434;
L_3ff118:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
L_3ff128:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[14] = (uint64_t)t; }
L_3ff174:;
  x[12] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (11))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xcULL);
  x[14] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (11))), &t, 1); }
  x[16] = (uint32_t)(0xeULL);
  goto L_3ff434;
L_3ff194:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
L_3ff1c8:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (11))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xdULL);
  x[14] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (12))), &t, 1); }
  x[16] = (uint32_t)(0xfULL);
  goto L_3ff434;
L_3ff218:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xfULL);
L_3ff224:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (11))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xfULL);
L_3ff288:;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (13))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xeULL);
  x[14] = (uint32_t)(0xeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (13))), &t, 1); }
  x[16] = (uint32_t)(0x10ULL);
  goto L_3ff434;
L_3ff2a4:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
L_3ff2f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (11))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (13))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (14))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0xfULL);
  x[14] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (14))), &t, 1); }
  x[16] = (uint32_t)(0x11ULL);
  goto L_3ff434;
L_3ff338:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0x11ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
L_3ff368:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (9))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (11))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (13))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (14))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x11ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (15))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x10ULL);
  x[14] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (15))), &t, 1); }
  x[16] = (uint32_t)(0x12ULL);
  goto L_3ff434;
L_3ff3d4:;
  x[13] = x[1] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[13]), 1); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[1]), &t, 1); }
L_3ff3e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (3))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (7))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 1); x[16] = (uint64_t)t; }
  x[13] = (uint32_t)(0x9ULL);
  x[14] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[1] + (8))), &t, 1); }
  x[16] = (uint32_t)(0xbULL);
L_3ff434:;
  x[13] = x[13] - x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[13] << 0))), 1); x[13] = (uint64_t)t; }
  x[11] = x[12] - x[11];
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[1] + (x[14] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (x[15] << 0))), &t, 1); }
  x[1] = x[1] + x[16];
L_3ff450:;
  x[0] = x[0] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if (!fz) goto L_3fedd0;
  goto L_3feddc;
L_3ff460:;
  x[0] = (uint32_t)(0x1ULL);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 CDecompress_DecodeLZOnly(uchar *param_1,uchar *param_2)
{
  return (undefined8)asm_3feda4((uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3feda4(0x3feda4UL, (void *)&asm_3feda4);
