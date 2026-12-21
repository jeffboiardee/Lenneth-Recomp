#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13FrameWallNode4initEv @ 0x3caf14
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

static lift_x01 asm_3caf14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6fe798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node4initEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3cb134;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b40UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (804))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f48UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c71f0UL)), 8); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (752))), &t, 4); }
  x[0] = x[19] + (752);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2450UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (760))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (756))), &t, 4); }
  x[1] = x[19] + (760);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4640UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (768))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1c70UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (772))), &t, 4); }
  x[8] = sp + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (776))), &t, 4); }
  x[10] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7322b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d4SizemiERKS0_
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 4), 4); v[10] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x40800000ULL);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_3cafdc;
  { double a = lift_f32(v[10]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_3cb830;
L_3cafdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (776))), 4); v[14] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (764))), 4); v[8] = (u128)t; }
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  v[11] = lift_fbits((lift_f32(v[0]) * lift_f32(v[9])));
  { double a = lift_f32(v[11]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[13] = lift_fbits((lift_f32(v[11]) + lift_f32(v[1])));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (800))), &t, 1); }
  if ((fz || fn != fv)) goto L_3cb13c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 4); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (756))), 4); v[15] = (u128)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (800))), &t, 1); }
  if (x[8] == 0) goto L_3cb2f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cb16c;
L_3cb020:;
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8adcUL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (712))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  v[9] = lift_fbits((lift_f32(v[12]) - lift_f32(v[13])));
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3cb058;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[1] = (uint64_t)t; }
L_3cb058:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (504))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  { double a = lift_f32(v[9]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb438;
  { double a = lift_f32(v[15]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb438;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac31a0UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x448c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[8] = lift_fbits((lift_f32(v[15]) / lift_f32(v[0])));
  v[0] = v[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)(0x435a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[12] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { double a = lift_f32(v[9]), b = lift_f32(v[12]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3cb100;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x435a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[9]) / lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[9]) / lift_f32(v[12])));
  v[0] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb100:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  v[0] = lift_fbits((lift_f32(v[15]) * lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[13] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  goto L_3cb164;
L_3cb134:;
  x[0] = (uint32_t)(0ULL);
  goto L_3cb834;
L_3cb13c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3cb154;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb154:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3cb16c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
L_3cb164:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb16c:;
  v[10] = lift_fbits((lift_f32(v[10]) * lift_f32(v[14])));
  x[8] = x[19] + (801);
  { double a = lift_f32(v[10]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (803))), &t, 1); }
  if ((fz || fn != fv)) goto L_3cb2c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (756))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[9] = (uint64_t)t; }
  v[12] = lift_fbits((lift_f32(v[10]) + lift_f32(v[8])));
  x[8] = (uint32_t)(0x1ULL);
  v[13] = lift_fbits((lift_f32(v[13]) - lift_f32(v[11])));
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[19] + (784))), &t, 4); }
  v[11] = lift_fbits((lift_f32(v[0]) - lift_f32(v[12])));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (801))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[12] & 0xffffffffULL)); memcpy((void *)((x[19] + (788))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[13] & 0xffffffffULL)); memcpy((void *)((x[19] + (792))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[19] + (796))), &t, 4); }
  if (x[9] != 0) goto L_3cb460;
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8aefUL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (720))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3cb1e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[1] = (uint64_t)t; }
L_3cb1e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (504))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  { double a = lift_f32(v[10]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb450;
  { double a = lift_f32(v[13]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb450;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[14] = v[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d0UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x452a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[8] = lift_fbits((lift_f32(v[13]) / lift_f32(v[0])));
  v[0] = v[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)(0x43000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[9] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { double a = lift_f32(v[10]), b = lift_f32(v[9]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3cb290;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3c000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[10]) * lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[10]) / lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb290:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[13]) * lift_f32(v[14])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  v[9] = v[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  goto L_3cb458;
L_3cb2c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (720))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3cb2d8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb2d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3cb81c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3cb81c;
L_3cb2f4:;
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8acaUL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (704))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3cb328;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[1] = (uint64_t)t; }
L_3cb328:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (504))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  { double a = lift_f32(v[11]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb41c;
  { double a = lift_f32(v[15]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb41c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[12] & 0xffffffffULL)); memcpy((void *)((sp + (4))), &t, 4); }
  v[12] = v[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a20UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x448c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[8] = lift_fbits((lift_f32(v[15]) / lift_f32(v[0])));
  v[0] = v[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)(0x435a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[9] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { double a = lift_f32(v[11]), b = lift_f32(v[9]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3cb3d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x435a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[11]) / lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[11]) / lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb3d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  v[0] = lift_fbits((lift_f32(v[15]) * lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (704))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  v[8] = v[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cb16c;
  goto L_3cb020;
L_3cb41c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (712))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cb16c;
  goto L_3cb020;
L_3cb438:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  v[9] = (u128)(uint64_t)(0x3f000000ULL);
  goto L_3cb16c;
L_3cb450:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
L_3cb458:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb460:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3cb584;
  x[0] = sp + (8);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b00UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  x[1] = x[0];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[19] + (728))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3cb49c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[1] = (uint64_t)t; }
L_3cb49c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (504))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  { double a = lift_f32(v[13]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb574;
  { double a = lift_f32(v[11]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3cb574;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[14] = v[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0ea8UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x452a0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[8] = lift_fbits((lift_f32(v[13]) / lift_f32(v[0])));
  v[0] = v[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (128))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[8] = (uint32_t)(0x43c00000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[9] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { double a = lift_f32(v[11]), b = lift_f32(v[9]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3cb544;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x43c00000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[11]) / lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[11]) / lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb544:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[13]) * lift_f32(v[14])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[12] & 0xffffffffULL)); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  v[9] = v[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (728))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  goto L_3cb57c;
L_3cb574:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
L_3cb57c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb584:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x42200000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_3cb804;
  x[8] = (uint32_t)(0x1ULL);
  x[0] = sp + (8);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (802))), &t, 1); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b11UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x714668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite6createERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (744))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3cb5d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[0] = (uint64_t)t; }
L_3cb5d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37d0UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (784))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (788))), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[3] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (184))), 8); x[8] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x44a00000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3cb66c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3cb66c:;
  x[1] = (uint32_t)(0xbULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  x[2] = (uint32_t)(0ULL);
  x[3] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b27UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10CreateSSAEEPKciPN7cocos2d4NodeE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (808))), &t, 8); }
  if (x[0] == 0) goto L_3cb830;
  x[2] = (uint32_t)(0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b2eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (808))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2789ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (808))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits(-(lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[1])));
  v[9] = (u128)(uint64_t)(0x41700000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (808))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3abcf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel11setDrawTypeENS_16S_FONT_DRAW_TYPEE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (808))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x42200000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac54cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel12addPositionXEf
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3cb714;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3cb714:;
  x[1] = (uint32_t)(0xbULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  x[2] = (uint32_t)(0ULL);
  x[3] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b33UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10CreateSSAEEPKciPN7cocos2d4NodeE
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (816))), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b3fUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (816))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2789ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (816))), 8); x[0] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)(0xc1f00000ULL);
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3cb790;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3cb790:;
  x[1] = (uint32_t)(0xbULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  x[2] = (uint32_t)(0ULL);
  x[3] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b47UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10CreateSSAEEPKciPN7cocos2d4NodeE
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (824))), &t, 8); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e8b59UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (824))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2789ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (824))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffc28c0000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (824))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (796))), 4); v[0] = (u128)t; }
L_3cb804:;
  x[8] = (uint32_t)(0x42a80000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_3cb81c;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (803))), &t, 1); }
L_3cb81c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3cb830:;
  x[0] = (uint32_t)(0x1ULL);
L_3cb834:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3cb868;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_3cb868:;
  abort();
  goto L_3cb874;
L_3cb874:;
  x[19] = x[0];
  x[0] = x[20];
  goto L_3cb8c0;
L_3cb8c0:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
unsigned long __thiscall FrameWallNode_init(FrameWallNode *self)
{
  return (unsigned long)asm_3caf14((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3caf14(0x3caf14UL, (void *)&asm_3caf14);
