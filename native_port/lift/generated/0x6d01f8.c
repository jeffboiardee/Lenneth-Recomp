#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Set_LichAttackP11CHAR_ACTIONi @ 0x5d01f8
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

static lift_x01 asm_5d01f8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(sp + (-96)), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[8] = (uint32_t)((uint32_t)x[1] | 0x1ULL);
  x[20] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x23ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc536c0UL);
  if (fz) goto L_5d0254;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x21ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5d08bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (x[8] << 0))), &t, 1); }
  if (!fz) goto L_5d02cc;
  x[8] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (430))), &t, 1); }
  goto L_5d0924;
L_5d0254:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5d042c;
  x[10] = 0x5d027cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91a196UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91a196UL);
  switch (x[10]) { case 0x5d027cULL: goto L_5d027c; case 0x5d02d8ULL: goto L_5d02d8; case 0x5d0384ULL: goto L_5d0384; case 0x5d0488ULL: goto L_5d0488; case 0x5d0668ULL: goto L_5d0668; default: abort(); }  // jump table
L_5d027c:;
  x[8] = x[22] << 1;
  x[11] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53720UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[9] = (uint64_t)t; }
  x[11] = x[19] + (282);
  x[12] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536e0UL) + (x[8] << 0))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[11]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (x[22] << 0))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc536e0UL);
  if ((fz || fn != fv)) goto L_5d08c4;
  goto L_5d0924;
L_5d02cc:;
  x[8] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (430))), &t, 1); }
  goto L_5d0924;
L_5d02d8:;
  x[8] = x[22] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53708UL) + (x[8] << 0))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53710UL) + (x[8] << 0))), 2); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (16));
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f8UL) + (x[8] << 0))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53708UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[8] << 0))), 2); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53710UL) + (x[8] << 0))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536f8UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2168))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (2170))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536e8UL) + (x[8] << 0))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[8] << 0))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536e0UL) + (x[8] << 0))), 2); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[12] >> 7));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[8] << 0))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc536f0UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc536f8UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc536e8UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc536e0UL);
  if (!fz) goto L_5d06fc;
  x[8] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (x[22] << 1))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_5d08bc;
  goto L_5d0718;
L_5d0384:;
  x[9] = x[22] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53708UL) + (x[9] << 0))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f8UL) + (x[9] << 0))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53710UL) + (x[9] << 0))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[9] << 0))), 2); x[16] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[13] + (-16));
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[15] + (-12));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536f8UL) + (x[9] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[9] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53708UL) + (x[9] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53710UL) + (x[9] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (2168))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[9] << 0))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (2170))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536e8UL) + (x[9] << 0))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[9] << 0))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536e0UL) + (x[9] << 0))), 2); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[13] >> 7));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[9] << 0))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc536e0UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc536f8UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc536e8UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc536f0UL);
  if (!fz) goto L_5d073c;
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (x[22] << 1))), &t, 2); }
  goto L_5d0750;
L_5d042c:;
  x[9] = x[22] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[9] << 0))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53720UL) + (x[9] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[9] << 0))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc53718UL);
  if ((fn == fv)) goto L_5d08bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_5d046c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (11))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (11))), &t, 1); }
L_5d046c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (2156))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (x[22] << 1))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (x[22] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5d08c4;
  goto L_5d0924;
L_5d0488:;
  x[8] = x[22] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[8] << 0))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53720UL) + (x[8] << 0))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[8] << 0))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc53718UL);
  if ((fn == fv)) goto L_5d08bc;
  x[10] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536e8UL) + (x[8] << 0))), &t, 2); }
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[8] << 0))), &t, 2); }
  x[10] = (uint32_t)(0x480ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536f8UL) + (x[8] << 0))), &t, 2); }
  x[10] = (uint32_t)(0x3c0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53700UL) + (x[8] << 0))), &t, 2); }
  x[0] = x[19];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53708UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53710UL) + (x[8] << 0))), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53708UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc53710UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5d18d0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5d18d0
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[26] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d0574;
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915668UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[26] >> 1));
  { uint64_t t = (uint64_t)(0x5d1d90ULL); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d0574:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[26] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d05d8;
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915668UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[26] >> 1));
  x[9] = (uint32_t)(0x14ULL);
  { uint64_t t = (uint64_t)(0x5d1d90ULL); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[8] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d05d8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[25] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[26] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d063c;
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915668UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[26] >> 1));
  x[9] = (uint32_t)(0x14ULL);
  { uint64_t t = (uint64_t)(0x5d1d90ULL); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d063c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8fULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2156))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (x[22] << 1))), &t, 2); }
  goto L_5d08b4;
L_5d0668:;
  x[8] = x[22] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[8] << 0))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53718UL) + (x[8] << 0))), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53718UL);
  if ((fn != fv)) goto L_5d08bc;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (x[8] << 0))), &t, 2); }
  x[10] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53720UL) + (x[8] << 0))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc536e0UL) + (x[8] << 0))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536e8UL) + (x[8] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc536f0UL) + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x134ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 7));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (258))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (4))), &t, 2); }
  if ((fn == fv)) goto L_5d0770;
  x[8] = (uint32_t)(0x134ULL);
  goto L_5d077c;
L_5d06fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (x[8] << 0))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[12] + (208));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_5d08bc;
L_5d0718:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5d072c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5d072c:;
  x[8] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (2168))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  goto L_5d08b0;
L_5d073c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 2); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (x[9] << 0))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[13] + (-208));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 2); }
L_5d0750:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d08bc;
  x[8] = (uint32_t)(0x4000400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2168))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[22] << 1))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 2); }
  goto L_5d08b0;
L_5d0770:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d0780;
  x[8] = (uint32_t)(0x400ULL);
L_5d077c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (254))), &t, 2); }
L_5d0780:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5d18d0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5d18d0
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[27] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  x[24] = 0x5d1d90ULL;
  x[23] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  if (x[0] == 0) goto L_5d07e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1640))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[27] >> 1));
  x[10] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d07e8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[27] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d0840;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1640))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[27] >> 1));
  x[9] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[8] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)(0x400ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  x[9] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d0840:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[25] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[27] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5d0898;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1640))), 8); v[0] = (u128)t; }
  x[12] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[27] >> 1));
  x[9] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)(0x400ULL);
  x[11] = (uint32_t)(0xcULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x1000000ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (44))), &t, 4); }
L_5d0898:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8fULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
L_5d08b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
L_5d08b4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (x[22] << 0))), &t, 1); }
L_5d08bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5d0924;
L_5d08c4:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[20];
  x[8] = x[8] + (-4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5d0924;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8fb58UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 3))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xa8fb58UL);
  if ((!fz && fn == fv)) goto L_5d08f8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (2208))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (2211))), &t, 1); }
  goto L_5d0920;
L_5d08f8:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5d0920;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  return lift_x01{x[0], x[1]};
L_5d0920:;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (16))), &t, 8); }
L_5d0924:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5d01f8(0x5d01f8UL, (void *)&asm_5d01f8);
