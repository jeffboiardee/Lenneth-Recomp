#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field17TheSkyFreezeLaserEP10ACTIONDATA @ 0x47d95c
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

static lift_x01 asm_47d95c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[19] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47d9e4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (77))), &t, 1); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (20))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb4ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (244))), &t, 4); }
  x[9] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (76))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
L_47d9e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (56))), 8); x[20] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[27] = x[23] + (40);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x200ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  if ((uint32_t)x[9] == 0) goto L_47da38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47da38;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (76))), &t, 1); }
L_47da38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47db24;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47da8c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47e82c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_47dcc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_47e828;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_47e828;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (32))), &t, 2); }
  goto L_47e828;
L_47da8c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (28))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (152))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47dab4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[2] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0x3ULL) | (((uint32_t)x[0] >> 0) & 0x3ULL));
L_47dab4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (28))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (30))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47e8acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_47e8ac
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (32))), &t, 2); }
  if ((fn != fv)) goto L_47dbd4;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0xf0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (64))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (76))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_47dd2c;
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_47dd40;
L_47db24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x2ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_47db6c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_47db6c;
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (24))), &t, 4); }
L_47db6c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (32))), &t, 2); }
  if ((fn != fv)) goto L_47dc48;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47db98;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (34))), &t, 2); }
L_47db98:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  if (fz) goto L_47dd64;
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_47dd78;
L_47dbd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47dc14;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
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
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (36))), &t, 1); }
L_47dc14:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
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
  goto L_47e828;
L_47dc48:;
  x[10] = (uint32_t)(((uint32_t)x[9] >> 27) & 0xfULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (34))), &t, 2); }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[9] == 0) goto L_47e720;
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (36))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  if (fz) goto L_47e894;
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_47dd88;
L_47dcc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47e828;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (76))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (68))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (156))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (70))), &t, 2); }
  goto L_47e828;
L_47dd2c:;
  x[0] = (uint32_t)(0x33ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (36))), &t, 1); }
L_47dd40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (39))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[1] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_47e828;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (39))), &t, 1); }
  goto L_47e828;
L_47dd64:;
  x[0] = (uint32_t)(0x33ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (36))), &t, 1); }
L_47dd78:;
  x[8] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = (uint32_t)(0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
L_47dd88:;
  x[8] = x[21] + (6);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xb4ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x120ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  x[21] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x5780ULL);
  x[23] = (uint32_t)(0x50ULL);
  x[24] = (uint32_t)(0x7fffULL);
  x[26] = sp + (144);
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[8] = lift_vsplat(e, 2); }
  v[9] = ((u128)0x0ULL << 64) | 0xc1800000c1800000ULL;
  v[10] = ((u128)0x0ULL << 64) | 0x2000000020ULL;
  x[10] = x[9];
  x[28] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
L_47dde4:;
  x[9] = x[9] + x[20];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 2); x[9] = (uint64_t)t; }
  x[25] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47de18;
  if ((uint32_t)x[25] == 0) goto L_47de1c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (202))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47de98;
  goto L_47de1c;
L_47de18:;
  if ((uint32_t)x[25] != 0) goto L_47de98;
L_47de1c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (44))), &t, 1); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[28]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47de34;
  { int8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_47deb8;
L_47de34:;
  x[1] = sp + (144);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4435a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18GetCharDefenceRectEP8CHARDATAP11rectint_tag
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); v[0] = (u128)t; }
L_47de44:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 4), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (10))), &t, 2); }
  x[10] = x[26] + (12);
  { uint64_t e = (uint64_t)(v[0] >> 32) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[1] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  v[0] = lift_vshift(v[1], 0, 32, 2, 8);  // shl
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (8))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (14))), &t, 2); }
  x[8] = x[28] + (24);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[1] = v[0];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[28] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[28] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 0); memcpy((void *)((x[8]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 0); memcpy((void *)((x[8]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 32); memcpy((void *)((x[8]) + 8), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)((x[8]) + 12), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (40))), &t, 2); }
  x[28] = x[28] + (48);
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
L_47de98:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x5eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47dedc;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47dedc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = x[22] + (280);
  x[8] = (uint32_t)((uint32_t)x[25] + (1));
  goto L_47dde4;
L_47deb8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_47de34;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (152))), 8); v[0] = (u128)t; }
  v[0] = lift_vf(1, v[0], v[8], 2);
  v[0] = lift_vf(2, v[0], v[9], 2);
  v[0] = lift_vf1(2, v[0], 2);
  v[1] = lift_vi(0, v[0], v[10], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  goto L_47de44;
L_47dedc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (28))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (30))), 2); x[8] = (uint64_t)t; }
  x[9] = x[10] + (8);
  x[22] = x[10] + (56);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9044e8UL)), 8); v[9] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9044f0UL)), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  x[9] = (uint32_t)(0x48ULL);
  x[9] = x[12] + x[13] * x[9];
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  v[8] = (u128)(uint64_t)(0x41800000ULL);
  x[26] = (uint32_t)(0x1ULL);
  x[28] = x[9] + (8);
  x[24] = x[9] + (12);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  goto L_47df4c;
L_47df44:;
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[20] + (20))), &t, 1); }
L_47df48:;
  x[20] = x[8];
L_47df4c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_47df74;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (152))), &t, 4); }
  goto L_47df84;
L_47df74:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (144))), &t, 4); }
L_47df84:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (132))) + 4), &t, 4); }
  if ((((uint32_t)x[12] >> 1) & 1) != 0) goto L_47dfac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (148))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (156))), &t, 4); }
  goto L_47dfbc;
L_47dfac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (156))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (148))), &t, 4); }
L_47dfbc:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (140))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (128))), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (120))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47e084;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47e084;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_47e084;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_47e084;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[2] = (uint64_t)t; }
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_47e084;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47e050;
  if ((fn == fv)) goto L_47e054;
L_47e044:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_47e058;
L_47e050:;
  if ((!fz && fn == fv)) goto L_47e044;
L_47e054:;
  x[9] = (uint32_t)(0ULL);
L_47e058:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_47e074;
  if ((fn != fv)) goto L_47e078;
L_47e06c:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_47e07c;
  goto L_47e084;
L_47e074:;
  if ((fz || fn != fv)) goto L_47e06c;
L_47e078:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_47e07c:;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (9))), &t, 1); }
L_47e084:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(0ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  if ((fn != fv)) goto L_47e144;
  x[25] = (uint32_t)(0x1ULL);
  x[23] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (-8))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_47e0d8;
  goto L_47e0c0;
L_47e0ac:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_47e0b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[19] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[20] + (10))), &t, 1); }
  x[25] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[20] + (9))), &t, 1); }
L_47e0c0:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (48);
  if ((fn == fv)) goto L_47e144;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (-8))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_47e0c0;
L_47e0d8:;
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[2] = x[23];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_47e0c0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47e118;
  if ((fn == fv)) goto L_47e11c;
L_47e10c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_47e120;
L_47e118:;
  if ((!fz && fn == fv)) goto L_47e10c;
L_47e11c:;
  x[9] = (uint32_t)(0ULL);
L_47e120:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_47e13c;
  if ((fn != fv)) goto L_47e0ac;
L_47e134:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_47e0b0;
  goto L_47e0c0;
L_47e13c:;
  if ((fz || fn != fv)) goto L_47e134;
  goto L_47e0ac;
L_47e144:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  x[0] = sp + (128);
  x[1] = sp + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[2] = (uint64_t)t; }
  x[8] = 0xf0000000f000ULL;
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(x[2] + (80)), &t, 8); }
  x[2] = x[2] + (80);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[2] + (8))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[2] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[2] + (32))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_47e1b4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_47e1bc;
  if ((fn == fv)) goto L_47e1c0;
L_47e1a4:;
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (4))), &t, 2); }
  goto L_47e1c4;
L_47e1b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
  goto L_47e1ec;
L_47e1bc:;
  if ((!fz && fn == fv)) goto L_47e1a4;
L_47e1c0:;
  x[10] = (uint32_t)(0ULL);
L_47e1c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_47e1e0;
  if ((fn != fv)) goto L_47e1e4;
L_47e1d8:;
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_47e1e8;
  goto L_47e1ec;
L_47e1e0:;
  if ((fz || fn != fv)) goto L_47e1d8;
L_47e1e4:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_47e1e8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_47e1ec:;
  x[9] = (uint32_t)(0xffffffffffffffefULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_47e214;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (39))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
L_47e214:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_47e244;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (39))), &t, 1); }
L_47e244:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47e26c;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (39))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint64_t)t; }
L_47e26c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_47e29c;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (39))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (39))), &t, 1); }
L_47e29c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47e37c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[11] + (x[8] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8] + (12)), &t, 4); }
  x[8] = x[8] + (12);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-4))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47df48;
  x[10] = 0x47e308ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904500UL) + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x904500UL);
  switch (x[10]) { case 0x47e308ULL: goto L_47e308; case 0x47e31cULL: goto L_47e31c; case 0x47e338ULL: goto L_47e338; case 0x47e354ULL: goto L_47e354; default: abort(); }  // jump table
L_47e308:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47df44;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47e344;
  goto L_47df48;
L_47e31c:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47e360;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47df48;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_47df4c;
L_47e338:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47df44;
  if ((uint32_t)x[19] != 0) goto L_47df48;
L_47e344:;
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_47df4c;
L_47e354:;
  if ((uint32_t)x[19] == 0) goto L_47e370;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47df48;
L_47e360:;
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_47df4c;
L_47e370:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_47df4c;
L_47e37c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d8UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47e3e8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x30ULL);
  x[8] = x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (90))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_47e3e8;
  x[19] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x78ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (90))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_47e3e8;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x82ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 4); }
L_47e3e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)(0xff00ULL);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] << 7);
  x[10] = (uint32_t)(0x48ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff0000ULL);
  x[10] = x[11] + x[13] * x[10];
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[9] >> 0) & 0xffffULL));
  x[20] = 0ULL;
  v[8] = (u128)(uint64_t)(0xc1000000ULL);
  v[9] = (u128)(uint64_t)(0x41000000ULL);
  x[25] = x[10] + (24);
  x[9] = x[10] + (28);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffULL) | (((uint32_t)x[12] >> 2) & 0xffULL));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
L_47e448:;
  x[28] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47e8acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_47e8ac
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (24))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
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
  if (!fn) goto L_47e6f8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[1] = (u128)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_47e6f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_47e6f8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[1] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_47e6f8;
  x[0] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (6))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  x[22] = (uint32_t)((uint32_t)x[0] + (-1024));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[4]) - lift_f32(v[2])));
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[24] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[23] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[21] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[19] = (uint32_t)((uint32_t)x[8] >> 12);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[26]);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[15] = x[10];
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[23]);
  x[17] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)(0xa00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (12))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[1] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x3a000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (20))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[10] = x[13] + x[10] * x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[11]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[11] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[11] + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[11] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[11] + (30))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[11] + (32))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[11] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[11] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1032))), 8); x[9] = (uint64_t)t; }
  x[16] = x[13];
  x[12] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[19]);
  x[13] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[19]);
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1032))), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[15] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[8]);
  x[11] = (x[11] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (1032))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[19] = (uint64_t)t; }
  x[15] = x[16] + x[15] * x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[9] + (40)), &t, 8); }
  x[9] = x[9] + (40);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[9] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[9] + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[9] + (28))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[26] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[9] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[9] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1032))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[21] = (uint64_t)t; }
  x[10] = x[9] + (40);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1032))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[17]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[15] + (1032))), &t, 8); }
L_47e6f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47e7c0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47e754;
  if ((uint32_t)x[8] == 0) goto L_47e7e0;
  x[20] = x[20] + (12);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xb4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47e448;
  goto L_47e804;
L_47e720:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (78))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (76))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x21cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xb4ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (72))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (76))), &t, 1); }
  goto L_47e828;
L_47e754:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47e8acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_47e8ac
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_47e804;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_47e794;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
L_47e794:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (78))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4930f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetupActuaterEchhi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x433078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field7SceCallEj
  goto L_47e804;
L_47e7c0:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[8] + (8));
  goto L_47e7f8;
L_47e7e0:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
L_47e7f8:;
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x47e8acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_47e8ac
L_47e804:;
  x[0] = x[21];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[25] = (uint64_t)t; }
L_47e828:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[8] = (uint64_t)t; }
L_47e82c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_47e85c;
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  x[8] = x[24] + x[8] * x[9];
  x[0] = x[8] + (1032);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
L_47e85c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47e8a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); v[10] = (u128)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_47e894:;
  x[0] = (uint32_t)(0x33ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (36))), &t, 1); }
  goto L_47dd88;
L_47e8a8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_47d95c(0x47d95cUL, (void *)&asm_47d95c);
