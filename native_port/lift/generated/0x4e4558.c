#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x3e4558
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

static lift_x01 asm_3e4558(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  x[11] = (uint32_t)(((uint32_t)x[8] >> 7) & 0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[21]), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[10] & 0x3c0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (6))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[8] >> 2);
  x[9] = (uint32_t)((uint32_t)x[8] >> 4);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x200ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x100ULL) | (((uint32_t)x[9] << 8) & 0x100ULL));
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (49))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), 4); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (4))), &t, 2); }
  x[0] = (uint32_t)(((uint32_t)x[8] >> 5) & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | 0xffffffULL);
  x[9] = (uint32_t)((uint32_t)x[11] >> 4);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (39))), 1); x[8] = (uint64_t)t; }
  x[20] = x[1];
  x[1] = (uint32_t)((uint32_t)x[8]);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xaf6000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3e6258UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3e6258
  if ((uint32_t)x[23] == 0) goto L_3e4640;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[22] = (uint64_t)t; }
  if ((((uint32_t)x[23] >> 6) & 1) != 0) goto L_3e473c;
  if ((((uint32_t)x[23] >> 7) & 1) == 0) goto L_3e4784;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  if ((uint32_t)x[21] == 0) goto L_3e4b28;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3e4784;
L_3e4640:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f28UL)), 8); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)(0x100ULL);
  x[1] = x[21];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[5] = 0ULL;
  x[6] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = (uint32_t)(0x11eULL);
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[4] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_3e4724;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e4724;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3e4724;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[19] = (uint64_t)t; }
  x[0] = (uint32_t)(0xbe2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2c4dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glEnable
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2bd080UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // glGetError
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)(0x100ULL);
  x[1] = x[21];
  x[2] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[5] = 0ULL;
  x[6] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x11eULL);
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x800000ULL);
  x[21] = (uint32_t)((uint32_t)x[8] >> 24);
  x[8] = (uint32_t)((uint32_t)x[8] | 0xff000000ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[4] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xaf600cUL)), &t, 4); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xaf600cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3da07cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14subGuDrawArrayiiiPKvS0_
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (3))), &t, 1); }
L_3e4724:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_3e473c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e4754;
  { uint32_t r = (uint32_t)((uint32_t)x[23]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
L_3e4754:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[5] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[7] = (uint64_t)t; }
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
L_3e477c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3e4784:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0fb0UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 8); v[1] = (u128)t; }
  v[0] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  x[9] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  x[10] = (uint32_t)(((uint32_t)x[24] >> 8) & 0xffULL);
  x[11] = (uint32_t)(((uint32_t)x[24] >> 16) & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[2] = (u128)t; }
  x[8] = (uint32_t)(0x8081ULL);
  x[12] = (uint32_t)((uint32_t)x[24] >> 24);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x80800000ULL);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  x[16] = (uint32_t)(((uint32_t)x[14] >> 8) & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[14] >> 16) & 0xffULL);
  x[14] = (uint32_t)((uint32_t)x[14] >> 24);
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  x[15] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[15] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[16] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[16] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[17] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[17] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[14] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[15] = x[15] >> 39;
  x[16] = x[16] >> 39;
  x[17] = x[17] >> 39;
  x[14] = x[14] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (20))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[16] = (uint32_t)(((uint32_t)x[13] >> 8) & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[13] >> 16) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] >> 24);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[9]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[14] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[16] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[16] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[17] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[17] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[13] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[13] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[14] = x[14] >> 39;
  x[16] = x[16] >> 39;
  x[17] = x[17] >> 39;
  x[13] = x[13] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (31))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[1] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[16] = (uint32_t)(((uint32_t)x[13] >> 8) & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[13] >> 16) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] >> 24);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[9]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[14] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[16] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[16] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[17] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[17] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[13] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[13] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[14] = x[14] >> 39;
  x[16] = x[16] >> 39;
  x[17] = x[17] >> 39;
  x[13] = x[13] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (49))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (51))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (56))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (56))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[0] + (52))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (96))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); v[2] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[1], 2);
  v[2] = lift_vf1(1, v[2], 2);
  v[1] = lift_vf(0, v[1], v[2], 2);
  v[0] = lift_vf(2, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (60))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 4); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[15] & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[15] >> 8) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[9]);
  x[16] = (uint32_t)(((uint32_t)x[15] >> 16) & 0xffULL);
  x[15] = (uint32_t)((uint32_t)x[15] >> 24);
  x[10] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[12]);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[11] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[12] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[9] = x[9] >> 39;
  x[10] = x[10] >> 39;
  x[11] = x[11] >> 39;
  x[8] = x[8] >> 39;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (68))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (71))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (84))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (84))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (72))) + 4), &t, 4); }
  if ((((uint32_t)x[23] >> 4) & 1) != 0) goto L_3e49c0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); v[1] = (u128)t; }
  x[1] = (uint32_t)(0x4ULL);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x3db09cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_3db09c
  goto L_3e4afc;
L_3e49c0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (12))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (12))) + 4), 4); v[2] = (u128)t; }
  v[0] = (u128)(uint64_t)(0x3fe0000000000000ULL);
  v[4] = lift_fbits((float)((uint32_t)x[10]));
  v[3] = lift_dbits((double)((uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[3] = lift_dbits((lift_f64(v[0]) / lift_f64(v[3])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[1] = lift_dbits((lift_f64(v[3]) + lift_f64(v[1])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); x[10] = (uint64_t)t; }
  v[3] = lift_fbits((float)((uint32_t)x[10]));
  v[1] = lift_dbits((double)((uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
  v[1] = lift_dbits((lift_f64(v[0]) / lift_f64(v[1])));
  v[2] = lift_dbits((double)lift_f32(v[2]));
  v[1] = lift_dbits((lift_f64(v[1]) + lift_f64(v[2])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 4), 4); v[2] = (u128)t; }
  v[4] = lift_fbits((float)((uint32_t)x[10]));
  v[3] = lift_dbits((double)((uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[3] = lift_dbits((lift_f64(v[0]) / lift_f64(v[3])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[1] = lift_dbits((lift_f64(v[3]) + lift_f64(v[1])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); x[10] = (uint64_t)t; }
  v[3] = lift_fbits((float)((uint32_t)x[10]));
  v[1] = lift_dbits((double)((uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
  v[1] = lift_dbits((lift_f64(v[0]) / lift_f64(v[1])));
  v[2] = lift_dbits((double)lift_f32(v[2]));
  v[1] = lift_dbits((lift_f64(v[1]) + lift_f64(v[2])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[10] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[14]);
  v[3] = lift_fbits((float)((uint32_t)x[10]));
  v[2] = lift_dbits((double)((uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[2] = lift_dbits((lift_f64(v[0]) / lift_f64(v[2])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[1] = lift_dbits((lift_f64(v[2]) + lift_f64(v[1])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (52))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); x[10] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[13]);
  v[3] = lift_fbits((float)((uint32_t)x[10]));
  v[2] = lift_dbits((double)((uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[2] = lift_dbits((lift_f64(v[0]) / lift_f64(v[2])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[1] = lift_dbits((lift_f64(v[2]) + lift_f64(v[1])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 2); x[10] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[3] = lift_fbits((float)((uint32_t)x[10]));
  v[2] = lift_dbits((double)((uint32_t)x[10]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[2] = lift_dbits((lift_f64(v[0]) / lift_f64(v[2])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[1] = lift_dbits((lift_f64(v[2]) + lift_f64(v[1])));
  v[1] = lift_fbits((float)lift_f64(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[0] + (72))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (98))), 2); x[9] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = lift_fbits((float)((uint32_t)x[9]));
  v[2] = lift_dbits((double)((uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[0] = lift_dbits((lift_f64(v[0]) / lift_f64(v[2])));
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[0] = lift_dbits((lift_f64(v[0]) + lift_f64(v[1])));
  v[0] = lift_fbits((float)lift_f64(v[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (76))), &t, 4); }
L_3e4afc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
  sp = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  return lift_x01{x[0], x[1]};
L_3e4b28:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38b8UL)), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x2ULL);
  x[7] = (uint32_t)(0x100ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = 0ULL;
  x[6] = 0ULL;
  goto L_3e477c;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void FUN_004e4558(long param_1,undefined8 *param_2) LIFT_C_LABEL("FUN_004e4558");
void FUN_004e4558(long param_1,undefined8 *param_2)
{
  asm_3e4558((uint64_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3e4558(0x3e4558UL, (void *)&asm_3e4558);
