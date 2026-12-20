#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field18WaterB4FreezeLaserEP10ACTIONDATA @ 0x476c68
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

static lift_x01 asm_476c68(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[23] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_476cec;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (77))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xf0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (244))), &t, 4); }
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
L_476cec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 8); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)(0x41a00000ULL);
  v[2] = (u128)(uint64_t)(0xc1a00000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (262))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (152))), 4); v[0] = (u128)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[1] = lift_fbits((fz) ? lift_f32(v[2]) : lift_f32(v[1]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (68))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (156))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x41e00000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[20] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (70))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x200ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[28] = x[19] + (40);
  if ((uint32_t)x[9] == 0) goto L_476d88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_476d88;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (76))), &t, 1); }
L_476d88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_476e64;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_476ddc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4779bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_477004;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4779b8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_4779b8;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (32))), &t, 2); }
  goto L_4779b8;
L_476ddc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_476df4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[2] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0x3ULL) | (((uint32_t)x[0] >> 0) & 0x3ULL));
L_476df4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (28))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (30))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x477b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_477b3c
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (32))), &t, 2); }
  if ((fn != fv)) goto L_476efc;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0xf0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_477050;
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_4779b8;
L_476e64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x2ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  if ((fn == fv)) goto L_476e94;
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
L_476e94:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (32))), &t, 2); }
  if ((fn != fv)) goto L_476f70;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_476ec0;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (34))), &t, 2); }
L_476ec0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_477068;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[3] = (uint32_t)(0x60ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_4770a0;
L_476efc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_476f3c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
L_476f3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[10] = (uint32_t)(0xaULL);
  x[11] = (uint32_t)(0ULL | 0x2000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[10]);
  x[3] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_4779b8;
L_476f70:;
  x[10] = (uint32_t)(((uint32_t)x[9] >> 27) & 0xfULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (34))), &t, 2); }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[9] == 0) goto L_47717c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  if (fz) goto L_477834;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[8] + (31));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4770b4;
L_476fe8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4779b8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (36))), &t, 1); }
  goto L_4779b8;
L_477004:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4779b8;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (76))), &t, 1); }
  goto L_4779b8;
L_477050:;
  x[0] = (uint32_t)(0x33ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
  goto L_4779b8;
L_477068:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_4770a0;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
L_4770a0:;
  x[8] = (uint32_t)(0xffULL);
  x[20] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
L_4770ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_476fe8;
L_4770b4:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xb4ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (48))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x120ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_4770ec;
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 1); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_477878;
L_4770ec:;
  x[1] = sp + (120);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4435a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18GetCharDefenceRectEP8CHARDATAP11rectint_tag
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 4), 4); x[9] = (uint64_t)t; }
L_477100:;
  x[2] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[2] + (8)), &t, 2); }
  x[2] = x[2] + (8);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[2] + (4))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[2] + (2))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[2] + (6))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[2] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[2] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[2] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[2] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[2] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[2] + (24))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[2] + (32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (28))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (30))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (262))), 1); x[21] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (8))), &t, 1); }
  if ((uint32_t)x[21] == 0) goto L_4771b0;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (120))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (128))), &t, 4); }
  goto L_4771c0;
L_47717c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x21cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xf0ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (76))), &t, 1); }
  goto L_4779b8;
L_4771b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (128))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (120))), &t, 4); }
L_4771c0:;
  x[23] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (100))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((sp + (100))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (132))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (124))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47720c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47720c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_477a5c;
L_47720c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
L_477210:;
  x[25] = (uint32_t)(0ULL);
L_477214:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[21] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4773ac;
  x[22] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0x170ULL);
L_477248:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 4), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 4), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 1);
  goto L_477288;
L_477274:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[14] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4773ac;
L_477288:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_477274;
  x[14] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477274;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_477274;
  x[14] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477274;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_477360;
  x[20] = x[21] + (44);
L_4772c8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (-32))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477318;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_477318;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (-30))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477318;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (-34))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_477318;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_477334;
  x[8] = (uint32_t)((uint32_t)x[15] << ((uint32_t)x[8] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[24]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_477334;
L_477318:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_477360;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (120))), 4); x[9] = (uint64_t)t; }
  x[20] = x[20] + (36);
  goto L_4772c8;
L_477334:;
  x[2] = x[20] + (-36);
  x[0] = sp + (96);
  x[1] = sp + (120);
  x[3] = sp + (88);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  x[15] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[0] == 0) goto L_477318;
  x[8] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] != 0) goto L_477368;
  goto L_47737c;
L_477360:;
  x[8] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[8] == 0) goto L_47737c;
L_477368:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[21] = x[21] + x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_477248;
L_47737c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4773b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  if ((uint32_t)x[10] == 0) goto L_477b04;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477b0c;
L_47739c:;
  x[8] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (4))), &t, 2); }
  goto L_477b10;
L_4773ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[24] = (uint64_t)t; }
L_4773b0:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_477428;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[22] = x[9] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_477404;
L_4773e8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[22] = x[22] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_477428;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_4773e8;
L_477404:;
  x[0] = sp + (96);
  x[1] = sp + (120);
  x[3] = sp + (88);
  x[2] = x[22];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] != 0) goto L_4778bc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  goto L_4773e8;
L_477428:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
L_47742c:;
  x[8] = (uint32_t)(0xffffffffffffffefULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[26] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[10] + (6);
  if ((fn != fv)) goto L_47744c;
  x[25] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[27] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
L_47744c:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[24] + x[21] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  v[0] = (u128)(uint64_t)(0x41800000ULL);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_477480;
  x[25] = (uint32_t)(0ULL);
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[27] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
L_477480:;
  x[8] = (uint32_t)(0xffffffffffffffefULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47749c;
  x[25] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[27] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
L_47749c:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[24] + x[21] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d8UL)), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_477514;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_477520;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (90))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_477520;
  x[20] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x78ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (90))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_477520;
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[26] << 48)) >> 48) << 8);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[23] << 48)) >> 48) << 8);
  x[10] = (uint32_t)(0x82ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (44))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (52))), &t, 2); }
  goto L_477520;
L_477514:;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
L_477520:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 4), 4); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0xff00ULL);
  x[10] = (uint32_t)(0x48ULL);
  x[10] = x[24] + x[21] * x[10];
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] << 7);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff0000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[9] >> 0) & 0xffffULL));
  x[9] = x[10] + (28);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffULL) | (((uint32_t)x[11] >> 2) & 0xffULL));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[21] = (uint64_t)t; }
  x[26] = 0ULL;
  v[8] = (u128)(uint64_t)(0xc1000000ULL);
  v[9] = (u128)(uint64_t)(0x41000000ULL);
  x[25] = x[10] + (24);
L_47756c:;
  x[24] = x[27] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x477b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_477b3c
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[15] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_47780c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[1] = (u128)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_47780c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_47780c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[12] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[1] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_47780c;
  x[0] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[12] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[20] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[27] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[20]);
  x[22] = (uint32_t)((uint32_t)x[0] + (-1024));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[27] << 16) & 0xffff0000ULL));
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[20] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[14] << 16) & 0xffff0000ULL));
  x[16] = x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[13] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[13] + (24))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[5] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x3a000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (20))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[13]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[13] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[13] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[13] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(((x[13] + (32))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[14] = (uint64_t)t; }
  x[4] = (uint32_t)(0xa00ULL);
  x[0] = x[13];
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[21]);
  x[13] = x[15] + x[13] * x[4];
  x[17] = x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[21]);
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[14] = (uint64_t)t; }
  x[13] = x[17] + x[13] * x[4];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[15] = (uint64_t)t; }
  x[12] = x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[21] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[13] + (1032))), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14] + (40)), &t, 8); }
  x[14] = x[14] + (40);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[14] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[14] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)(((x[14] + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[8] = (uint64_t)t; }
  x[9] = x[14] + (40);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[16]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (1032))), &t, 8); }
L_47780c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_477948;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4778e8;
  if ((uint32_t)x[8] == 0) goto L_477968;
  x[26] = x[26] + (12);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0xb4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47756c;
  goto L_47798c;
L_477834:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4770ac;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[3] = (uint32_t)((uint32_t)x[8] + (31));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)(0x33ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_4770b4;
  goto L_476fe8;
L_477878:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (160))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4770ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[8]); v[1] = lift_vsplat(e, 2); }
  v[0] = lift_vf(1, v[0], v[1], 2);
  v[1] = ((u128)0x0ULL << 64) | 0xc1800000c1800000ULL;
  v[0] = lift_vf(2, v[0], v[1], 2);
  v[1] = ((u128)0x0ULL << 64) | 0x2000000020ULL;
  v[0] = lift_vf1(2, v[0], 2);
  v[1] = lift_vi(0, v[0], v[1], 32, 2);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (120))) + 8), &t, 8); }
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[9] = (uint32_t)((uint32_t)(v[1] >> (32 * 1)));
  x[11] = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL));
  goto L_477100;
L_4778bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  if ((uint32_t)x[10] == 0) goto L_477a9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477aa8;
L_4778d8:;
  x[8] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (4))), &t, 2); }
  goto L_477aac;
L_4778e8:;
  x[8] = x[27] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x477b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_477b3c
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47798c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_477928;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
L_477928:;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (38))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4930f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetupActuaterEchhi
  goto L_47798c;
L_477948:;
  x[8] = x[27] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[8] + (8));
  goto L_477980;
L_477968:;
  x[8] = x[27] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
L_477980:;
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x477b3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_477b3c
L_47798c:;
  x[0] = x[27];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[26] = (uint64_t)t; }
L_4779b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
L_4779bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_477a28;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint32_t)(0xa00ULL);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[25] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1032))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  x[9] = x[25] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1032))), 8); x[10] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (1032))), &t, 8); }
L_477a28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_477b38;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_477a5c:;
  x[0] = sp + (96);
  x[1] = sp + (120);
  x[3] = sp + (88);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_477210;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((uint32_t)x[21] == 0) goto L_477ad4;
  if ((fn == fv)) goto L_477ad8;
L_477a8c:;
  x[8] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (4))), &t, 2); }
  goto L_477adc;
L_477a9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4778d8;
L_477aa8:;
  x[8] = (uint32_t)(0ULL);
L_477aac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477ac4;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (6))), &t, 2); }
  x[23] = (uint32_t)((uint32_t)x[9]);
  goto L_477ac8;
L_477ac4:;
  if ((uint32_t)x[8] == 0) goto L_47742c;
L_477ac8:;
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
  goto L_47742c;
L_477ad4:;
  if ((!fz && fn == fv)) goto L_477a8c;
L_477ad8:;
  x[8] = (uint32_t)(0ULL);
L_477adc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477af4;
  x[23] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (6))), &t, 2); }
  goto L_477af8;
L_477af4:;
  if ((uint32_t)x[8] == 0) goto L_477210;
L_477af8:;
  x[25] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[27] + (9))), &t, 1); }
  goto L_477214;
L_477b04:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47739c;
L_477b0c:;
  x[8] = (uint32_t)(0ULL);
L_477b10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_477b28;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (6))), &t, 2); }
  x[23] = (uint32_t)((uint32_t)x[9]);
  goto L_477b2c;
L_477b28:;
  if ((uint32_t)x[8] == 0) goto L_4773b0;
L_477b2c:;
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (9))), &t, 1); }
  goto L_4773b0;
L_477b38:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_476c68(0x476c68UL, (void *)&asm_476c68);
