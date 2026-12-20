#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field10CBMagicEnvEP10ACTIONDATA @ 0x46c45c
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

static lift_x01 asm_46c45c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_46ce00;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[22] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] != 0) goto L_46c53c;
  x[20] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (42))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-256));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 15);
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (46))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_46c52c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] & 0x7ULL;
  x[9] = (uint32_t)((uint32_t)x[20] << ((uint32_t)x[9] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_46c52c;
  x[8] = (uint32_t)(0ULL);
  goto L_46c530;
L_46c52c:;
  x[8] = (uint32_t)(0x60ULL);
L_46c530:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (49))), &t, 1); }
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 1); }
L_46c53c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); x[21] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0x118ULL);
  x[10] = x[20] + x[21] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10] + (152)), 4); v[0] = (u128)t; }
  x[10] = x[10] + (152);
  x[8] = x[20] + x[9] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x45800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  if ((fz || fn != fv)) goto L_46c654;
  x[8] = (uint32_t)(0xffffffffc5800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_46c654;
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[20] + x[21] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (156)), 4); v[0] = (u128)t; }
  x[8] = x[8] + (156);
  x[9] = x[20] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (156))), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x45000000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_46c654;
  x[9] = (uint32_t)(0xffffffffc5000000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_46c654;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1ULL);
  x[26] = x[19] + (40);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[10] = x[10] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] & 0x7ULL;
  x[9] = (uint32_t)((uint32_t)x[12] << ((uint32_t)x[9] & 31));
  x[9] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_46c740;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (9))), &t, 1); }
  if (fz) goto L_46c720;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[3] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  if (fz) goto L_46c730;
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_46c740;
L_46c654:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[26] = x[19] + (40);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] & 0x7ULL;
  x[8] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[8] & 31));
  x[8] = (uint32_t)((uint32_t)x[10] & ~(uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_46c704;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (9))), &t, 1); }
  if (!fz) goto L_46c6b0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (10))), &t, 1); }
  goto L_46c704;
L_46c6b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[10] = x[20] + x[21] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (156))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[3] = (uint32_t)((uint32_t)x[8] + (25));
  if (fz) goto L_46c6f4;
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_46c704;
L_46c6f4:;
  x[0] = (uint32_t)(0x25ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (10))), &t, 1); }
L_46c704:;
  x[8] = (uint32_t)(0x118ULL);
  x[9] = x[20] + x[21] * x[8];
  { int8_t t = 0; memcpy(&t, (const void *)((x[9] + (265))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_46c774;
  x[9] = x[9] + (265);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_46c75c;
L_46c720:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (10))), &t, 1); }
  goto L_46c740;
L_46c730:;
  x[0] = (uint32_t)(0x25ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (10))), &t, 1); }
L_46c740:;
  x[8] = (uint32_t)(0x118ULL);
  x[9] = x[20] + x[21] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (265))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x41ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_46c774;
  x[9] = x[9] + (265);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_46c75c:;
  x[10] = (uint32_t)(0x118ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[20] + x[21] * x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (267))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (266))), &t, 1); }
L_46c774:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffff000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x1000ULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 2); }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_46c7d8;
  x[8] = (uint32_t)((uint32_t)x[8] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46c808;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  goto L_46c804;
L_46c7d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-5));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xffffffffffffff80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint64_t)(uint8_t)(uint32_t)x[0] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46c808;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
L_46c804:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_46c808:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_46c854;
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (6))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46c884;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  goto L_46c880;
L_46c854:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (6))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xffffffffffffff80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint64_t)(uint8_t)(uint32_t)x[0] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46c884;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
L_46c880:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_46c884:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[24] = x[20] + x[21] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[25] = (uint64_t)t; }
  x[8] = x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (198)), 1); x[23] = (uint64_t)t; }
  x[8] = x[8] + (198);
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[27] = (uint32_t)(0x48ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (9))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[0] = (u128)t; }
  x[25] = x[25] + x[21] * x[27];
  x[9] = (uint32_t)(0x3b800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (456))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x42280000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24] + (156)), 4); v[0] = (u128)t; }
  x[24] = x[24] + (156);
  x[20] = x[0];
  x[0] = (uint32_t)((uint32_t)x[22]);
  v[9] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (460))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0xffffffffc2000000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (460))), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0x47800000ULL);
  x[26] = x[25] + (480);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (480))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  v[8] = (u128)(uint64_t)(0xc1800000ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (8))), &t, 8); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_46ca4c;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_46ce00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[11] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
L_46ca4c:;
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 4));
  x[24] = x[19];
  x[21] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[28] = x[25] + (456);
  x[23] = x[25] + (460);
  x[22] = (uint32_t)((uint32_t)x[22] + (768));
  x[25] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46cb30;
  goto L_46ca90;
L_46ca78:;
  x[21] = (uint32_t)((uint32_t)x[21] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((0x1ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[22] + (768));
  if (fz) goto L_46cd70;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46cb30;
L_46ca90:;
  if ((((uint32_t)x[27] >> 0) & 1) == 0) goto L_46cb1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[13] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint64_t)(((int64_t)((uint64_t)x[25] << 32)) >> 32) << 3;
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[12] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[11] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[12] = (uint64_t)t; }
  x[9] = x[11] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  x[11] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[13]), &t, 8); }
L_46cb1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 4));
  x[25] = (uint32_t)((uint32_t)x[8] + (1));
L_46cb30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  v[10] = lift_fbits((lift_f32(v[0]) * lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  x[8] = (uint32_t)(0x2aULL);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[10]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[9] = lift_fbits((lift_f32(v[0]) * lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 2));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 33)) >> 44));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[19] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (30))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffe0ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint16_t)(uint32_t)x[19] << 0));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x47800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_46cc98;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_46ca78;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[10] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (30))), &t, 2); }
L_46cc98:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46ca78;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46ca78;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46ca78;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46ca78;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  x[13] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[15] = (uint32_t)(0xa00ULL);
  x[10] = (uint64_t)(((int64_t)((uint64_t)x[25] << 32)) >> 32) << 3;
  x[27] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[9] = (uint64_t)t; }
  x[14] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[15];
  x[12] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[13]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  goto L_46ca78;
L_46cd70:;
  if ((((uint32_t)x[27] >> 0) & 1) == 0) goto L_46ce00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[13] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint64_t)(((int64_t)((uint64_t)x[25] << 32)) >> 32) << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint32_t)(0xa00ULL);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[15] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[9] = x[12] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[9] = (uint64_t)t; }
  x[14] = x[12];
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[12] = (uint64_t)t; }
  x[9] = x[14] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 8); x[10] = (uint64_t)t; }
  x[12] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[13]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 8); }
L_46ce00:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); v[10] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_46c45c(0x46c45cUL, (void *)&asm_46c45c);
