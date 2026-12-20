#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14drawSpectaclesv @ 0x34c274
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

static lift_x01 asm_34c274(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-400);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  x[29] = sp + (384);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb24000UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (74))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[19] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb24000UL);
  if ((uint32_t)x[9] == 0) goto L_34c2e0;
  if (x[19] == 0) goto L_34c32c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (128))), 4); v[0] = (u128)t; }
  goto L_34c3f4;
L_34c2e0:;
  if (x[19] == 0) goto L_34c314;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (112))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_34c314;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (112))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1116))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_34c314;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34c30c;
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_34c30c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1116))), &t, 1); }
L_34c314:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (128))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0ULL);
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xbc230000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  goto L_34c400;
L_34c32c:;
  x[0] = (uint32_t)(0x468ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (112))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  x[1] = (uint32_t)(0x2b8ULL);
  x[2] = (uint32_t)(0x1bcULL);
  x[3] = (uint32_t)(0x500ULL);
  x[4] = (uint32_t)(0x2d0ULL);
  x[5] = (uint32_t)(0x271aULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ac94UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindowC2Eiiiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34aeacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow4InitEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x118ULL);
  x[2] = (uint32_t)(0x30ULL);
  x[3] = (uint32_t)(0x3ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8e3710UL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x8ca9d5UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b250UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow10AppendSSAEEiiiPKcS1_
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[26] + (120))), &t, 8); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3723UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3729UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e372fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3735UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (128))), &t, 4); }
  v[0] = (u128)(uint64_t)(0ULL);
L_34c3f4:;
  x[8] = (uint32_t)(0xd70aULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c230000ULL);
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
L_34c400:;
  v[3] = (u128)(uint64_t)(0x41200000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[3])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[4] = (u128)(uint64_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits(({ __typeof__(lift_f32(v[0])) a_ = lift_f32(v[0]), b_ = lift_f32(v[4]); (a_ != a_ || b_ != b_) ? a_ + b_ : __builtin_fmax(a_, b_); }));
  { double a = lift_f32(v[0]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits(((!fz && fn == fv)) ? lift_f32(v[8]) : lift_f32(v[1]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[25] + (128))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34c69c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[28] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (421))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[19] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[20] = (uint32_t)(int32_t)t; }
  if (x[21] != 0) goto L_34c480;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_34c480:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3219c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20GetTargetMonsterNameEi
  x[3] = x[0];
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (2016))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (2020))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e373bUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[19] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (1864))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5457e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Exchg_Experiencei
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[19];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3741UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (16))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2314))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1210UL)), 8); x[19] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c530;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  x[20] = (uint32_t)(0x1ULL);
L_34c530:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2316))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c558;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_34c558:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2318))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c580;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_34c580:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2320))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c5a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_34c5a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2322))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c5d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_34c5d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2324))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c5f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[4] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = sp + (16);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e3745UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
  goto L_34c618;
L_34c5f8:;
  if ((uint32_t)x[20] != 0) goto L_34c618;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac16b0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x34c6f4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_34c6f4
L_34c618:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (16);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (120))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (128))), 4); v[0] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetAlphaEf
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b354UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow6UpdateEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b3d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindow4DrawEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34c69c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34c69c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_34c68c;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34adecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CScrollWindowD2Ev
  x[0] = x[19];
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
L_34c68c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (74))), &t, 1); }
L_34c69c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34c6d0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (288))), 8); v[8] = (u128)t; }
  sp = sp + (400);
  return lift_x01{x[0], x[1]};
L_34c6d0:;
  abort();
  x[20] = x[0];
  x[0] = x[21];
  goto L_34c6e8;
L_34c6e8:;
  lift_delete((void *)x[0]);
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_34c274(0x34c274UL, (void *)&asm_34c274);
