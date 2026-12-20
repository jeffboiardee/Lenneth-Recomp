#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field8FadeMainEP10ACTIONDATA @ 0x4748b4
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

static lift_x01 asm_4748b4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[20] = x[0];
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (38))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d8UL)), 8); x[23] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[25] = x[20] + (16);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 1); x[22] = (uint64_t)t; }
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474910;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a966cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw5beginEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (22))), 1); x[8] = (uint64_t)t; }
L_474910:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_47508c;
  x[10] = 0x474938ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9042b4UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9042b4UL);
  switch (x[10]) { case 0x474938ULL: goto L_474938; case 0x47497cULL: goto L_47497c; case 0x4749c0ULL: goto L_4749c0; case 0x4749f8ULL: goto L_4749f8; case 0x474ad8ULL: goto L_474ad8; case 0x474b7cULL: goto L_474b7c; case 0x474c60ULL: goto L_474c60; case 0x474d08ULL: goto L_474d08; case 0x474d20ULL: goto L_474d20; case 0x474d7cULL: goto L_474d7c; case 0x474d90ULL: goto L_474d90; default: abort(); }  // jump table
L_474938:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if (!fn) goto L_474ddc;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac45c0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_47508c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a93a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw5resetEv
  if ((((uint32_t)x[22] >> 1) & 1) == 0) goto L_475090;
  goto L_47509c;
L_47497c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if (fn) goto L_474fc4;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffULL);
  x[9] = (uint32_t)(0x437f0000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a9d74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw13drawFadeSlantEjfb
  goto L_475090;
L_4749c0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if ((fn != fv)) goto L_474f10;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (23))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10000ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (23))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (22))), &t, 1); }
  goto L_474dac;
L_4749f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_474a60;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474a60;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[1] = (uint32_t)(0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[1])));
  v[0] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[8] = (uint64_t)t; }
L_474a60:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_474fa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[21] = (uint64_t)t; }
  x[23] = (uint32_t)(0xf000ULL);
  x[24] = (uint32_t)(0x3b800000ULL);
L_474a80:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[9] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474ac0;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[4] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[2] = (u128)(uint64_t)((uint32_t)x[24]);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[23] >> 8);
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint32_t)x[9] & 0xf0ULL);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
L_474ac0:;
  if ((uint32_t)x[23] == 0) goto L_474fa8;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (-4096));
  x[8] = (uint32_t)((uint32_t)x[28]);
  if ((!fz && fn == fv)) goto L_474a80;
  goto L_474fa8;
L_474ad8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (12))), &t, 4); }
  x[26] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[25] + (12))), &t, 4); }
  if ((fn != fv)) goto L_474f08;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[21] = (uint64_t)t; }
  x[23] = (uint32_t)(0xfffffffffffff000ULL);
  x[8] = (uint32_t)(0x10ULL);
  x[28] = (uint32_t)(0x3b800000ULL);
  goto L_474b28;
L_474b1c:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[19]);
  if ((fz || fn != fv)) goto L_474f08;
L_474b28:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (4096));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(((uint32_t)x[9] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_474fe4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[8] + (16));
  x[26] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[9]);
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474b1c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[3] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  v[2] = (u128)(uint64_t)((uint32_t)x[28]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint32_t)x[8] & 0xf0ULL);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  goto L_474b1c;
L_474b7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (12))), &t, 4); }
  if ((fn != fv)) goto L_474bd4;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474bd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[1] = (uint32_t)(0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[8] = (uint64_t)t; }
L_474bd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint32_t)x[9] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_474f40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[21] = (uint64_t)t; }
  x[23] = (uint32_t)(0xf000ULL);
  x[24] = (uint32_t)(0x3b800000ULL);
L_474c00:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[10] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474c44;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = (u128)(uint64_t)((uint32_t)x[24]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  x[8] = (uint32_t)((uint32_t)x[23] >> 8);
  x[1] = (uint32_t)((uint32_t)x[8] & 0xf0ULL);
  v[2] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[1] = (u128)(uint64_t)(0ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
L_474c44:;
  if ((uint32_t)x[23] == 0) goto L_474f44;
  x[8] = (uint32_t)((uint32_t)x[9] << 8);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (-4096));
  x[8] = (uint32_t)((uint32_t)x[28]);
  if ((fn != fv)) goto L_474c00;
  goto L_474f44;
L_474c60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint32_t)x[8] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_474f5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[21] = (uint64_t)t; }
  x[24] = (uint32_t)(0xfffffffffffff000ULL);
  x[10] = (uint32_t)(0x10ULL);
  goto L_474cb0;
L_474ca0:;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(((uint32_t)x[8] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[23]);
  x[9] = (uint32_t)((uint32_t)x[27]);
  if ((fn == fv)) goto L_474f60;
L_474cb0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[11] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (4096));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(((uint32_t)x[11] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_47504c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[12] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[10] + (16));
  x[27] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474ca0;
  x[8] = (uint32_t)(0x3b800000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  x[1] = (uint32_t)((uint32_t)x[10] & 0xf0ULL);
  v[2] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[1] = (u128)(uint64_t)(0ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  goto L_474ca0;
L_474d08:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if (!fn) goto L_474d60;
  goto L_474fc4;
L_474d20:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if ((fz || fn != fv)) goto L_474d60;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (23))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (23))), &t, 1); }
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474ef4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  goto L_474dd4;
L_474d60:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint32_t)x[8] | 0xffffff00ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw8drawFillEj
  goto L_475090;
L_474d7c:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474d90;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw8drawFillEj
L_474d90:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if ((fn != fv)) goto L_474ddc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (23))), 1); x[8] = (uint64_t)t; }
L_474dac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x10000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (39))), &t, 1); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_474e7c;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474ef4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffULL);
L_474dd4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw8drawFillEj
  goto L_474ef4;
L_474ddc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 1); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffULL);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_474e00;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw8drawFillEj
  goto L_475090;
L_474e00:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  x[22] = (uint32_t)((uint32_t)x[0]);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[8] + (2216);
  v[0] = (u128)(uint64_t)(0ULL);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = (u128)(uint64_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  goto L_475090;
L_474e7c:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_474ef4;
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[9];
  x[21] = (uint32_t)((uint32_t)x[0]);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[8] + (2216);
  v[0] = (u128)(uint64_t)(0ULL);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = (u128)(uint64_t)(0ULL);
  x[3] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
L_474ef4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  if ((((uint32_t)x[22] >> 1) & 1) == 0) goto L_475090;
  goto L_47509c;
L_474f08:;
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[26] >> 8));
  goto L_475020;
L_474f10:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffULL);
  x[9] = (uint32_t)(0x437f0000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a9d74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw13drawFadeSlantEjfb
  goto L_475090;
L_474f40:;
  x[28] = (uint32_t)((uint32_t)x[8]);
L_474f44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[28] >> 31) & 1) == 0) goto L_47508c;
  goto L_474fc4;
L_474f5c:;
  x[27] = (uint32_t)((uint32_t)x[9]);
L_474f60:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[27] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_475058;
L_474f68:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_475058;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[27]));
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = (u128)(uint64_t)(0ULL);
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
  goto L_475058;
L_474fa4:;
  x[28] = (uint32_t)((uint32_t)x[8]);
L_474fa8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[28] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47508c;
L_474fc4:;
  x[8] = (uint32_t)(0xffULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 1); }
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a93a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw5resetEv
  goto L_475090;
L_474fe4:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[26] >> 8);
  if ((fn != fv)) goto L_475020;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_475020;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  x[1] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a99b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw10drawTilePSEjffff
L_475020:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_475070;
  goto L_47508c;
L_47504c:;
  x[27] = (uint32_t)((uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[27] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_474f68;
L_475058:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac10d8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_47508c;
L_475070:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (23))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (22))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (23))), &t, 1); }
L_47508c:;
  if ((((uint32_t)x[22] >> 1) & 1) != 0) goto L_47509c;
L_475090:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0548UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a96c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8LiteDraw3endEv
L_47509c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_4750bc;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 1); }
  x[9] = (uint32_t)(0xffffffffffff7ffbULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
L_4750bc:;
  x[0] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4748b4(0x4748b4UL, (void *)&asm_4748b4);
