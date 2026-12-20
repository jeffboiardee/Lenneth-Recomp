#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x3e52d8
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

static lift_x01 asm_3e52d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[20] = x[0];
  x[0] = (uint32_t)(0x88ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebc30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11GetGuMemoryEj
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[21] = (uint64_t)t; }
  x[19] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)(x[0]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (48))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (48))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[0] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[0] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[0] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (96))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (80))), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (128))), &t, 8); }
  x[8] = (x[8] >> 32) & 0xffffULL;
  x[11] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[0] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[0] + (80))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (4))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  x[9] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (6))), &t, 2); }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  x[0] = (uint32_t)(0xbe2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (49))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (34))), 1); x[8] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  if ((uint32_t)x[8] == 0) goto L_3e53b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  goto L_3e5454;
L_3e53b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (9))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e53ec;
  x[8] = (uint32_t)((uint32_t)x[8] + (-255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  x[8] = (uint32_t)(0xffULL);
  goto L_3e53f0;
L_3e53ec:;
  x[10] = (uint32_t)(0ULL);
L_3e53f0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  if (!fc) goto L_3e5414;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e5410;
  x[13] = (uint32_t)(0xffffffffffff0100ULL);
  x[9] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[9] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
L_3e5410:;
  x[9] = (uint32_t)(0xffULL);
L_3e5414:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e5434;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3e5430;
  x[11] = (uint32_t)((uint32_t)x[12] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (-16711680));
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
L_3e5430:;
  x[12] = (uint32_t)(0xffULL);
L_3e5434:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), 1); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (44))), &t, 4); }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff000000ULL) | (((uint32_t)x[13] << 24) & 0xff000000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), &t, 4); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
L_3e5454:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[19] + (134))), 1); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e5474;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e5474;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e62f0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e62f0
  goto L_3e5480;
L_3e5474:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 1); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 2); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
L_3e5480:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (93))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_3e54e0;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_3e5518;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[5] = (uint64_t)t; }
  if (x[5] == 0) goto L_3e5548;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 4), 4); v[1] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[1])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[7] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint32_t)(0ULL);
  goto L_3e55c4;
L_3e54e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1488UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ba0UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  goto L_3e5538;
L_3e5518:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[20]);
L_3e5538:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3e55c8;
L_3e5548:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 8); x[6] = (uint64_t)t; }
  if (x[6] == 0) goto L_3e557c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
  goto L_3e55b8;
L_3e557c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  x[7] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[1])));
L_3e55b8:;
  x[4] = (uint32_t)(0ULL);
  x[5] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
L_3e55c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3e55c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (93))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3e5620;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x43f00000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 8); v[4] = (u128)t; }
  v[1] = lift_vf(1, v[1], lift_vsplat((uint32_t)(v[0] >> (32 * 0)), 2), 2);
  v[2] = lift_vf(1, v[2], lift_vsplat((uint32_t)(v[0] >> (32 * 0)), 2), 2);
  v[3] = lift_vf(1, v[3], lift_vsplat((uint32_t)(v[0] >> (32 * 0)), 2), 2);
  v[0] = lift_vf(1, v[4], lift_vsplat((uint32_t)(v[0] >> (32 * 0)), 2), 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (20))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (60))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (80))), &t, 8); }
L_3e5620:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 8); v[0] = (u128)t; }
  v[1] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[9] = (uint32_t)((uint32_t)x[24] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  x[10] = (uint32_t)((uint32_t)x[24] >> 16);
  x[11] = (uint32_t)((uint32_t)x[24] >> 24);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[0], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (29))), &t, 1); }
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (49))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (68))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (69))), &t, 1); }
  v[0] = lift_vf(2, v[0], v[0], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[0] = lift_vf(0, v[0], v[2], 2);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (71))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (72))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (124))) + 4), 4); v[1] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3db09cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3db09c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[10] = (uint32_t)((uint32_t)x[22] >> 2);
  x[8] = (uint32_t)((uint32_t)x[22] >> 4);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x200ULL);
  x[9] = (uint32_t)((uint32_t)x[22] << 6);
  x[11] = (uint32_t)(((uint32_t)x[22] >> 7) & 0x3ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x100ULL) | (((uint32_t)x[8] << 8) & 0x100ULL));
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[21]), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[9] & 0x3c0ULL);
  x[8] = (uint32_t)((uint32_t)x[10] >> 4);
  x[0] = (uint32_t)(((uint32_t)x[22] >> 5) & 0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (6))), &t, 2); }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[9] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[21] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (49))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
  sp = sp + (80);
  goto L_3e6258;
L_3e6258:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp + (-32)), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e6288;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  goto L_3e62f0;
L_3e6288:;
  x[0] = (uint32_t)(0xbe2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x8006ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x302ULL);
  x[1] = (uint32_t)(0x303ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)(~(uint32_t)x[19]);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  if (fz) goto L_3e62e4;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  return lift_x01{x[0], x[1]};
L_3e62e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_3e62f0:;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[21] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  x[0] = (uint32_t)(0xbe2ULL);
  x[19] = (uint32_t)((uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3e6418;
  x[8] = x[20] & 0xffffULL;
  x[10] = 0x3e633cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e982aUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e982aUL);
  switch (x[10]) { case 0x3e633cULL: goto L_3e633c; case 0x3e6370ULL: goto L_3e6370; case 0x3e6374ULL: goto L_3e6374; case 0x3e6398ULL: goto L_3e6398; case 0x3e63e8ULL: goto L_3e63e8; default: abort(); }  // jump table
L_3e633c:;
  x[0] = (uint32_t)(0x8006ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x302ULL);
  x[1] = (uint32_t)(0x303ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  goto L_3e63c4;
L_3e6370:;
  x[0] = (uint32_t)(0x8006ULL);
L_3e6374:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  goto L_3e6418;
L_3e6398:;
  x[0] = (uint32_t)(0x8006ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[1] = (uint32_t)(0x301ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
L_3e63c4:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b7400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glColorMask
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  return lift_x01{x[0], x[1]};
L_3e63e8:;
  x[0] = (uint32_t)(0x8006ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2b78b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendEquation
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c1c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glBlendFunc
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  x[8] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600fUL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
L_3e6418:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_004e52d8(undefined8 *param_1) LIFT_C_LABEL("FUN_004e52d8");
void FUN_004e52d8(undefined8 *param_1)
{
  asm_3e52d8((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3e52d8(0x3e52d8UL, (void *)&asm_3e52d8);
