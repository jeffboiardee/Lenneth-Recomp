#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13Valhara2PetalEP10ACTIONDATA @ 0x4786a8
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

static lift_x01 asm_4786a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-144)), &t, 8); }
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_478708;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (104))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (164))), &t, 4); }
L_478708:;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_478724;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[9] = (uint64_t)t; }
  x[21] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[21] + (16)), &t, 2); }
  x[21] = x[21] + (16);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (-8))), &t, 1); }
  goto L_47872c;
L_478724:;
  x[21] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21] + (16)), 2); x[9] = (uint64_t)t; }
  x[21] = x[21] + (16);
L_47872c:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_478ae4;
  x[8] = (uint32_t)((uint32_t)x[9] + (-8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
L_478740:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[25] = (uint64_t)t; }
  x[22] = 0ULL;
  x[28] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  v[9] = (u128)(uint64_t)(0x40800000ULL);
  v[10] = (u128)(uint64_t)(0x41800000ULL);
  v[11] = (u128)(uint64_t)(0x41000000ULL);
  v[12] = (u128)(uint64_t)(0x41c00000ULL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x90436bUL);
  goto L_478794;
L_478780:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (24))), &t, 4); }
L_478788:;
  x[22] = x[22] + (20);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0xa0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_478a60;
L_478794:;
  x[23] = x[19] + x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_478788;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (28))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (28))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[23] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[23] + (24))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4787e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4787d4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (32))), &t, 4); }
L_4787d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (36))), &t, 4); }
L_4787e0:;
  x[8] = x[19] + x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] + (x[9] << 4);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[9] + (1);
  if ((fc && !fz)) goto L_478788;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[23] + (24))) + 4), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[24]);
  x[9] = 0x478824ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  switch (x[9]) { case 0x478824ULL: goto L_478824; case 0x478878ULL: goto L_478878; case 0x4788e8ULL: goto L_4788e8; case 0x478954ULL: goto L_478954; case 0x4789c0ULL: goto L_4789c0; default: abort(); }  // jump table
L_478824:;
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_478780;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_478780;
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[8] = x[9] + x[8] * x[10];
  x[0] = x[8] + (x[28] << 3);
  x[2] = (uint32_t)(0xffffffULL);
  x[3] = (uint32_t)(0xffULL);
  v[2] = v[8];
  v[3] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  goto L_478788;
L_478878:;
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_478780;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_478780;
  x[20] = x[19] + x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  x[8] = x[10] + x[8] * x[11];
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  x[3] = (uint32_t)(0x8080ULL);
  x[0] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[2] = (uint32_t)(0x7e00ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)(0xffULL);
  v[2] = v[9];
  v[3] = v[9];
  v[5] = v[10];
  goto L_478a44;
L_4788e8:;
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[11])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_478780;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_478780;
  x[20] = x[19] + x[22];
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[8] = x[10] + x[8] * x[11];
  x[9] = (uint32_t)((uint32_t)x[9] << 3);
  x[3] = (uint32_t)(0x8080ULL);
  x[0] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[2] = (uint32_t)(0x7e00ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)(0xffULL);
  v[2] = v[11];
  v[3] = v[11];
  v[5] = v[10];
  goto L_478a44;
L_478954:;
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[10])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_478780;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_478780;
  x[20] = x[19] + x[22];
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[8] = x[10] + x[8] * x[11];
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[3] = (uint32_t)(0x8080ULL);
  x[0] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[5] = (u128)(uint64_t)(0ULL);
  x[2] = (uint32_t)(0x7e00ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)(0xffULL);
  v[2] = v[10];
  v[3] = v[10];
  goto L_478a44;
L_4789c0:;
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[12])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_478780;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_478780;
  x[20] = x[19] + x[22];
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[11];
  x[10] = (uint32_t)((uint32_t)x[9] & 0x7ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 3) & 0x1ULL);
  x[0] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)(0ULL | 0x18ULL);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  x[3] = (uint32_t)(0x8080ULL);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[2] = (uint32_t)(0x7e00ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)(0xffULL);
  v[2] = v[12];
  v[3] = v[12];
L_478a44:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eaed0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimSprtFPPmRPhjjffffffi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (42))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (42))), &t, 1); }
  x[20] = (uint32_t)(0x1ULL);
  goto L_478788;
L_478a60:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_478abc;
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  x[0] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x15ULL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[12] = (u128)t; }
  sp = sp + (144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  return lift_x01{x[0], x[1]};
L_478abc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[12] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_478ae4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[20] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  if ((uint32_t)x[22] == 0) goto L_478cac;
  if ((uint32_t)x[20] == 0) goto L_478740;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x2ULL);
  x[25] = (uint32_t)(0x851fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[19] + (24);
  x[24] = (uint32_t)(0x1ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[26] = (uint32_t)(0x190ULL);
  x[27] = (uint32_t)(0xffffffffffff3800ULL);
  x[22] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[10]);
L_478b24:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_478c90;
  x[20] = (uint32_t)((uint32_t)x[20] + (-1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[25]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_478c84;
  x[9] = 0x478b74ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904367UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x904367UL);
  switch (x[9]) { case 0x478b74ULL: goto L_478b74; case 0x478bc8ULL: goto L_478bc8; case 0x478c04ULL: goto L_478c04; case 0x478c30ULL: goto L_478c30; default: abort(); }  // jump table
L_478b74:;
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 40;
  x[9] = (uint32_t)(0x180ULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[28] = (uint32_t)((uint32_t)x[8] + (80));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xbe83ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2fa00000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 37;
  x[9] = (uint32_t)(0xacULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[28] >> 1));
  x[9] = (uint32_t)(0x58ULL);
  goto L_478bf0;
L_478bc8:;
  x[8] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[28] = (uint32_t)((uint32_t)x[8] + (64));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[28] >> 1));
  x[9] = (uint32_t)(0x40ULL);
L_478bf0:;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  x[8] = (uint32_t)(0xd200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (4))), &t, 4); }
  goto L_478c84;
L_478c04:;
  x[8] = (uint32_t)(0xaULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[28] = (uint32_t)((uint32_t)x[8] + (512));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[28] >> 1));
  x[9] = (uint32_t)(0x80ULL);
  goto L_478c58;
L_478c30:;
  x[8] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[28] = (uint32_t)((uint32_t)x[8] + (1000));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[23] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[28] >> 1));
  x[9] = (uint32_t)(0x200ULL);
L_478c58:;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  x[8] = (uint32_t)(0xf000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[25]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[26]);
  x[9] = (uint32_t)(0xffffffffffff0600ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_478c84:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (18))), &t, 1); }
L_478c90:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_478740;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (1);
  x[23] = x[23] + (20);
  if (!fc) goto L_478b24;
  goto L_478740;
L_478cac:;
  if ((uint32_t)x[20] == 0) goto L_478740;
  x[23] = 0ULL;
  x[22] = x[19] + (24);
  x[24] = (uint32_t)(0x5ULL);
  x[25] = (uint32_t)(0x40ULL);
  x[26] = (uint32_t)(0xa600ULL);
L_478cc4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_478d20;
  x[20] = (uint32_t)((uint32_t)x[20] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (64));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] >> 1));
  x[8] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[27] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-36864));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[22]) + 4), &t, 4); }
L_478d20:;
  if ((uint32_t)x[20] == 0) goto L_478740;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (1);
  x[22] = x[22] + (20);
  if ((!fc || fz)) goto L_478cc4;
  goto L_478740;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4786a8(0x4786a8UL, (void *)&asm_4786a8);
