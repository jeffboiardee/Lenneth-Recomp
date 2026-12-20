#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN16CSplitDecompress17DecodeLZOnlySplitEP8COMPINFOi @ 0x3fc9a4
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

static lift_x01 asm_3fc9a4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (41))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3fc9b4;
  x[0] = (uint32_t)(0x1ULL);
  return lift_x01{x[0], x[1]};
L_3fc9b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (16))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (16))) + 8), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1]) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3fd078;
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[2];
  x[12] = x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[14] = (uint64_t)&LIFT_DATA_AT(0x901d64UL);
  if (!fz) goto L_3fc9fc;
  goto L_3fca08;
L_3fc9e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[15] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)(x[12]), &t, 1); }
  x[12] = x[12] + (1);
L_3fc9e8:;
  x[15] = x[12] - x[11];
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3fd068;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if (fz) goto L_3fca08;
L_3fc9fc:;
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3fc9e0;
  goto L_3fca14;
L_3fca08:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (1);
  x[10] = (uint32_t)(0x8ULL);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3fc9e0;
L_3fca14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[15] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[16] << 8);
  x[17] = x[17] & 0xf00ULL;
  x[15] = x[17] | x[15];
  if ((uint32_t)x[15] == 0) goto L_3fd080;
  x[16] = (uint32_t)((uint32_t)x[16] >> 4);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (2);
  if ((!fc || fz)) goto L_3fca70;
  x[17] = 0x3fca4cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (x[16] << 1))), 2); x[0] = (uint64_t)t; }
  x[17] = x[17] + (x[0] << 2);
  switch (x[17]) { case 0x3fca4cULL: goto L_3fca4c; case 0x3fca8cULL: goto L_3fca8c; case 0x3fcab8ULL: goto L_3fcab8; case 0x3fcaecULL: goto L_3fcaec; case 0x3fcb28ULL: goto L_3fcb28; case 0x3fcb6cULL: goto L_3fcb6c; case 0x3fcbb8ULL: goto L_3fcbb8; case 0x3fcc0cULL: goto L_3fcc0c; case 0x3fcc68ULL: goto L_3fcc68; case 0x3fcc7cULL: goto L_3fcc7c; case 0x3fcca8ULL: goto L_3fcca8; case 0x3fccccULL: goto L_3fcccc; case 0x3fccdcULL: goto L_3fccdc; case 0x3fcd18ULL: goto L_3fcd18; case 0x3fcd38ULL: goto L_3fcd38; case 0x3fcd5cULL: goto L_3fcd5c; case 0x3fcda8ULL: goto L_3fcda8; case 0x3fcdacULL: goto L_3fcdac; case 0x3fcdfcULL: goto L_3fcdfc; case 0x3fce28ULL: goto L_3fce28; case 0x3fce58ULL: goto L_3fce58; case 0x3fceacULL: goto L_3fceac; case 0x3fcebcULL: goto L_3fcebc; case 0x3fcf28ULL: goto L_3fcf28; case 0x3fcf38ULL: goto L_3fcf38; case 0x3fcf9cULL: goto L_3fcf9c; case 0x3fcfccULL: goto L_3fcfcc; case 0x3fd018ULL: goto L_3fd018; default: abort(); }  // jump table
L_3fca4c:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (2))), &t, 1); }
  x[12] = x[12] + (3);
  goto L_3fc9e8;
L_3fca70:;
  x[15] = -x[15];
  x[16] = (uint32_t)((uint32_t)x[16] + (3));
L_3fca78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[15] << 0))), 1); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)(x[12]), &t, 1); }
  x[12] = x[12] + (1);
  if (!fz) goto L_3fca78;
  goto L_3fc9e8;
L_3fca8c:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (3))), &t, 1); }
  x[12] = x[12] + (4);
  goto L_3fc9e8;
L_3fcab8:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (4))), &t, 1); }
  x[12] = x[12] + (5);
  goto L_3fc9e8;
L_3fcaec:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (5))), &t, 1); }
  x[12] = x[12] + (6);
  goto L_3fc9e8;
L_3fcb28:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (6))), &t, 1); }
  x[12] = x[12] + (7);
  goto L_3fc9e8;
L_3fcb6c:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (7))), &t, 1); }
  x[12] = x[12] + (8);
  goto L_3fc9e8;
L_3fcbb8:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (8))), &t, 1); }
  x[12] = x[12] + (9);
  goto L_3fc9e8;
L_3fcc0c:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (9))), &t, 1); }
  x[12] = x[12] + (10);
  goto L_3fc9e8;
L_3fcc68:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
L_3fcc7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
L_3fcca8:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (10))), &t, 1); }
  x[12] = x[12] + (11);
  goto L_3fc9e8;
L_3fcccc:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
L_3fccdc:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
L_3fcd18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (11))), &t, 1); }
  x[12] = x[12] + (12);
  goto L_3fc9e8;
L_3fcd38:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
L_3fcd5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (12))), &t, 1); }
  x[12] = x[12] + (13);
L_3fcda8:;
  goto L_3fc9e8;
L_3fcdac:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
L_3fcdfc:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (13))), &t, 1); }
  x[12] = x[12] + (14);
  goto L_3fc9e8;
L_3fce28:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
L_3fce58:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (14))), &t, 1); }
  x[12] = x[12] + (15);
  goto L_3fc9e8;
L_3fceac:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
L_3fcebc:;
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (14))), &t, 1); }
L_3fcf28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (15))), &t, 1); }
  x[12] = x[12] + (16);
  goto L_3fc9e8;
L_3fcf38:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
L_3fcf9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (15))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (16))), &t, 1); }
  x[12] = x[12] + (17);
  goto L_3fc9e8;
L_3fcfcc:;
  x[15] = x[12] - x[15];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[15]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)(x[12]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (1))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (5))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (7))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (8))), &t, 1); }
L_3fd018:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (9))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (10))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (11))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (13))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (13))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (14))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (14))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (15))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (15))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[12] + (16))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (17))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (17))), &t, 1); }
  x[12] = x[12] + (18);
  goto L_3fc9e8;
L_3fd068:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (41))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  goto L_3fd088;
L_3fd078:;
  x[0] = (uint32_t)(0ULL);
  goto L_3fd08c;
L_3fd080:;
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (41))), &t, 1); }
L_3fd088:;
  x[11] = x[12];
L_3fd08c:;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((x[1] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[1] + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[1]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[1]) + 4), &t, 4); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3fc9a4(0x3fc9a4UL, (void *)&asm_3fc9a4);
