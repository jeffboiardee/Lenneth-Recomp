#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Staff15StaffRoleScrollEv @ 0x4cb3a8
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

static lift_x01 asm_4cb3a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51df4UL)), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc51e10UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fc && !fz)) goto L_4cb8c0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4348UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[24] = (uint64_t)t; }
  x[11] = 0x4cb440ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x910e48UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x910e48UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  switch (x[11]) { case 0x4cb440ULL: goto L_4cb440; case 0x4cb464ULL: goto L_4cb464; case 0x4cb484ULL: goto L_4cb484; case 0x4cb544ULL: goto L_4cb544; case 0x4cb560ULL: goto L_4cb560; case 0x4cb588ULL: goto L_4cb588; case 0x4cb5ccULL: goto L_4cb5cc; case 0x4cb5e8ULL: goto L_4cb5e8; case 0x4cb63cULL: goto L_4cb63c; case 0x4cb68cULL: goto L_4cb68c; case 0x4cb6acULL: goto L_4cb6ac; case 0x4cb6d8ULL: goto L_4cb6d8; case 0x4cb6fcULL: goto L_4cb6fc; default: abort(); }  // jump table
L_4cb440:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4cb7f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (137))), 1); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[8] & 0x20ULL);
  goto L_4cb7fc;
L_4cb464:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (3588))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (3588))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_4cb724;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  goto L_4cb8c0;
L_4cb484:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910e40UL)), 8); v[0] = (u128)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(0x60ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xfeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (10))), &t, 1); }
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[13] + (12))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[13]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xa00ULL);
  x[11] = x[22] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (104))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  x[11] = x[22] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (104))), 8); x[13] = (uint64_t)t; }
  x[9] = x[12] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (104))), &t, 8); }
  if ((fn != fv)) goto L_4cb8c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)(0xf8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  x[9] = (uint32_t)(0xf8f8ULL);
  x[10] = (uint32_t)(0xb4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (51))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (49))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[12] | 0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
  goto L_4cb8c0;
L_4cb544:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x5ULL);
  x[9] = (uint32_t)(0x3bULL);
  goto L_4cb748;
L_4cb560:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)(0xb4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (3628))), &t, 4); }
  goto L_4cb8c0;
L_4cb588:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb5b4;
  x[8] = (uint32_t)(0x7ULL);
  x[9] = (uint32_t)(0xe10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
L_4cb5b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (3628))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (3628))), &t, 4); }
  goto L_4cb8c0;
L_4cb5cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0xf8ULL);
  goto L_4cb748;
L_4cb5e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[11] = (uint32_t)((uint32_t)x[10] << 6);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (51))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (49))), &t, 1); }
  x[8] = (uint32_t)(0x843ULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x84210000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (3628))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x9ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  goto L_4cb8c0;
L_4cb63c:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ed684UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu24ClearOffscreenDrawBufferEi
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3db56cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDispMaskEi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cc814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Staff12StaffAllFreeEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (1478))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_4cb754;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (137))), 1); x[10] = (uint64_t)t; }
  x[9] = x[8] + (1284);
  if ((((uint32_t)x[10] >> 5) & 1) == 0) goto L_4cb758;
  x[0] = (uint32_t)(0x459ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = (uint32_t)(0xf1ULL);
  goto L_4cb764;
L_4cb68c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[15] + (3576))), &t, 4); }
  goto L_4cb8c0;
L_4cb6ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((fn != fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0x708ULL);
  x[9] = (uint32_t)(0xcULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cb8c0;
L_4cb6d8:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (3584))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  x[8] = (uint32_t)(0xdULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  goto L_4cb8c0;
L_4cb6fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  if ((!fz && fn == fv)) goto L_4cb8c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x9ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
  goto L_4cb8c0;
L_4cb724:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (3624))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c896cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12CheckExistSEEj
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((uint32_t)x[0] != 0) goto L_4cb8c0;
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x168ULL);
L_4cb748:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[15] + (3576))), &t, 4); }
  goto L_4cb8c0;
L_4cb754:;
  x[9] = x[8] + (1284);
L_4cb758:;
  x[0] = (uint32_t)(0x458ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 2); }
  x[9] = (uint32_t)(0xf0ULL);
L_4cb764:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4910))), &t, 2); }
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1286))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4512c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16GetHeroineFileNoi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (1280))), &t, 2); }
  x[8] = x[8] + (88);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (96))), &t, 4); }
  x[0] = x[8];
  x[9] = x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4bc0UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (1278))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa4f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD14OpenReadMallocEPPvi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ffcc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AfxAppDeleteReqv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5480UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  x[1] = (uint32_t)(0x8f4ULL);
  sp = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9fc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5CBios24checkAndChangeModuleFileEi
  return lift_x01{x[0], x[1]};
L_4cb7f8:;
  x[24] = (uint32_t)(0ULL);
L_4cb7fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4cbf54;
L_4cb80c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59b8UL)), 8); x[0] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_4cb848;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x910e5dUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30152cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib21Lib_GameCenterManager16SetAchievementIDEPKc
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xbULL);
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51df8UL)), &t, 4); }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cb8c0;
L_4cb848:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x910e70UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30152cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib21Lib_GameCenterManager16SetAchievementIDEPKc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f58UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1e10UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x7f40ULL);
  x[2] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[4] = (uint64_t)t; }
  x[3] = 0ULL;
  x[24] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe8e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEPhtiPii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51df8UL)), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (3624))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[27] + (3572))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (3588))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e08UL)), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[26]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[26]) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (3620))), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4cb8c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a90UL)), 8); x[28] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4cb908;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4cb9ac;
L_4cb8d4:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4cbacc;
L_4cb8d8:;
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4cbe30;
L_4cb8dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_4cb908:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (3620))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5fULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (3620))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[8] << 16));
  x[0] = x[19];
  x[20] = (uint32_t)((uint32_t)x[8] | 0x2000000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[2] = (uint64_t)t; }
  x[8] = x[22] + x[8] * x[9];
  x[12] = (uint32_t)(0x43180000ULL);
  x[1] = x[8] + (104);
  x[8] = (uint32_t)(0x43200000ULL);
  x[9] = (uint32_t)(0x42b40000ULL);
  x[10] = (uint32_t)(0x42980000ULL);
  x[11] = (uint32_t)(0x43980000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[12]);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[5] = (uint32_t)(0xffULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[6] = (u128)(uint64_t)((uint32_t)x[11]);
  v[7] = v[2];
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4cb8d4;
L_4cb9ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[20] = x[8] + (96);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (3628))), 4); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0xfeULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[19] = (uint64_t)t; }
  x[24] = (uint32_t)(0xa00ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[22] + x[9] * x[24];
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)(0x43000000ULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[1] = x[9] + (104);
  x[8] = (uint32_t)(0x43700000ULL);
  x[9] = (uint32_t)(0x431c0000ULL);
  x[10] = (uint32_t)(0x42800000ULL);
  x[11] = (uint32_t)(0x439c0000ULL);
  x[4] = (uint32_t)(0x8080ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[12]);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[6] = (u128)(uint64_t)((uint32_t)x[11]);
  v[7] = v[1];
  x[0] = x[20];
  x[2] = x[19];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (3628))), 4); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[20] = x[8] + (192);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[0] = x[20];
  x[21] = (uint32_t)((uint32_t)x[8] | 0x2000000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x432d0000ULL);
  x[10] = (uint32_t)(0x43260000ULL);
  x[11] = (uint32_t)(0x42080000ULL);
  x[8] = x[22] + x[8] * x[24];
  x[1] = x[8] + (104);
  x[8] = (uint32_t)(0x436b0000ULL);
  x[12] = (uint32_t)(0x43a60000ULL);
  x[13] = (uint32_t)(0x42880000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[5] = (uint32_t)(0xffULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  v[6] = (u128)(uint64_t)((uint32_t)x[12]);
  v[7] = (u128)(uint64_t)((uint32_t)x[13]);
  x[0] = x[20];
  x[2] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_4cb8d8;
L_4cbacc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e08UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fc && !fz)) goto L_4cbc70;
  x[11] = 0x4cbaf4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x910e55UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x910e55UL);
  switch (x[11]) { case 0x4cbaf4ULL: goto L_4cbaf4; case 0x4cbb14ULL: goto L_4cbb14; case 0x4cbb3cULL: goto L_4cbb3c; case 0x4cbb48ULL: goto L_4cbb48; case 0x4cbb7cULL: goto L_4cbb7c; case 0x4cbbb0ULL: goto L_4cbbb0; case 0x4cbbe4ULL: goto L_4cbbe4; case 0x4cbc08ULL: goto L_4cbc08; default: abort(); }  // jump table
L_4cbaf4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fn != fv)) goto L_4cbc38;
  x[8] = (uint32_t)(0x1ULL);
  goto L_4cbb30;
L_4cbb14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fn != fv)) goto L_4cbc44;
  x[8] = (uint32_t)(0x2ULL);
L_4cbb30:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (3584))), &t, 4); }
  goto L_4cbc70;
L_4cbb3c:;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  goto L_4cbc70;
L_4cbb48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fn != fv)) goto L_4cbc50;
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (3584))), &t, 4); }
  x[10] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e18UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbb7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fn != fv)) goto L_4cbc5c;
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (3584))), &t, 4); }
  x[10] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e1cUL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbbb0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((fn != fv)) goto L_4cbc68;
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (3584))), &t, 4); }
  x[10] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e20UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbbe4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (3572))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4cbc70;
  x[8] = (uint32_t)(0x7ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (3592))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbc08:;
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51e00UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (3584))), &t, 4); }
  if (!fz) goto L_4cbc28;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3580))), &t, 4); }
L_4cbc28:;
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[0] = lift_vsplat(e, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (16))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  goto L_4cbc70;
L_4cbc38:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e10UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbc44:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e14UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbc50:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e18UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbc5c:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e1cUL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4cbc70;
L_4cbc68:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e20UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4cbc70:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[19] = x[8] + (288);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 1); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[8]);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[20] = (uint64_t)t; }
  x[24] = (uint32_t)(0xa00ULL);
  x[5] = (uint32_t)((uint32_t)x[9]);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(0x42b40000ULL);
  x[10] = x[22] + x[10] * x[24];
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  v[10] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x42d80000ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[1] = x[10] + (112);
  x[9] = (uint32_t)(0x42d00000ULL);
  x[10] = (uint32_t)(0x431c0000ULL);
  x[11] = (uint32_t)(0x441c0000ULL);
  v[8] = (u128)(uint64_t)(0x41d80000ULL);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  x[4] = (uint32_t)((uint32_t)x[6] | 0x2000000ULL);
  x[27] = (uint32_t)(0xffULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[6] = (u128)(uint64_t)((uint32_t)x[11]);
  x[0] = x[19];
  x[2] = x[20];
  v[0] = v[10];
  v[3] = v[8];
  v[7] = v[9];
  x[3] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[5]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8c24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture9drawRectGEPmRPhffffffffijjjji
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 1); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x44800000ULL);
  x[6] = (uint32_t)((uint32_t)x[8]);
  x[21] = (uint32_t)((uint32_t)x[9]);
  x[10] = x[22] + x[10] * x[24];
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[1] = x[10] + (112);
  x[8] = (uint32_t)(0x43060000ULL);
  x[10] = (uint32_t)(0x42f00000ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[9] = (uint32_t)(0x43800000ULL);
  v[11] = (u128)(uint64_t)((uint32_t)x[8]);
  v[12] = (u128)(uint64_t)((uint32_t)x[10]);
  v[13] = (u128)(uint64_t)((uint32_t)x[11]);
  x[4] = (uint32_t)((uint32_t)x[6] | 0x2000000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[0] = x[19];
  x[2] = x[20];
  v[0] = v[10];
  v[1] = v[11];
  v[3] = v[8];
  v[5] = v[12];
  v[6] = v[13];
  v[7] = v[9];
  x[3] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8c24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture9drawRectGEPmRPhffffffffijjjji
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 1); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x43860000ULL);
  x[4] = (uint32_t)((uint32_t)x[21] | 0x2000000ULL);
  x[5] = (uint32_t)((uint32_t)x[8]);
  x[9] = x[22] + x[9] * x[24];
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  x[1] = x[9] + (112);
  x[8] = (uint32_t)(0x43ad0000ULL);
  x[9] = (uint32_t)(0x42860000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[6] = (u128)(uint64_t)((uint32_t)x[10]);
  v[1] = v[11];
  v[3] = v[8];
  v[4] = v[13];
  v[5] = v[12];
  v[7] = v[9];
  x[0] = x[19];
  x[2] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)((uint32_t)x[5]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8c24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture9drawRectGEPmRPhffffffffijjjji
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3580))), 4); x[8] = (uint64_t)t; }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4cb8dc;
L_4cbe30:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (3576))), 4); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[19] = x[8] + (384);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 16));
  x[0] = x[19];
  x[20] = (uint32_t)((uint32_t)x[8] | 0x2000000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[21] = (uint64_t)t; }
  x[24] = (uint32_t)(0xa00ULL);
  x[8] = x[22] + x[8] * x[24];
  x[9] = (uint32_t)(0x42d20000ULL);
  x[11] = (uint32_t)(0x42580000ULL);
  x[13] = (uint32_t)(0x42d80000ULL);
  x[1] = x[8] + (104);
  x[8] = (uint32_t)(0x42fa0000ULL);
  x[10] = (uint32_t)(0x42e80000ULL);
  x[12] = (uint32_t)(0x43680000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[9]);
  v[9] = (u128)(uint64_t)((uint32_t)x[11]);
  v[10] = (u128)(uint64_t)((uint32_t)x[13]);
  v[4] = (u128)(uint64_t)(0ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  x[5] = (uint32_t)(0xffULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[6] = (u128)(uint64_t)((uint32_t)x[12]);
  x[0] = x[19];
  x[2] = x[21];
  v[1] = v[8];
  v[3] = v[9];
  v[7] = v[10];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture6setAbrEj
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  v[1] = v[8];
  v[3] = v[9];
  v[7] = v[10];
  x[8] = x[22] + x[8] * x[24];
  x[0] = x[19];
  x[2] = x[21];
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x43800000ULL);
  x[10] = (uint32_t)(0x43200000ULL);
  x[11] = (uint32_t)(0x42dc0000ULL);
  x[12] = (uint32_t)(0x43a00000ULL);
  v[4] = (u128)(uint64_t)(0ULL);
  x[1] = x[8] + (104);
  x[5] = (uint32_t)(0xffULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[5] = (u128)(uint64_t)((uint32_t)x[11]);
  v[6] = (u128)(uint64_t)((uint32_t)x[12]);
  x[3] = (uint32_t)(0ULL);
  sp = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f873cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture8drawRectEPmRPhffffffffiji
  return lift_x01{x[0], x[1]};
L_4cbf54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_4cb80c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59b8UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x420ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = x[8] + (8);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3408UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59b8UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b70UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_4cb80c;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4cb3a8(0x4cb3a8UL, (void *)&asm_4cb3a8);
