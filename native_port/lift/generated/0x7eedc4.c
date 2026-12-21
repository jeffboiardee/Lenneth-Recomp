#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7cocos2d8DrawNode7drawDotERKNS_4Vec2EfRKNS_7Color4FE @ 0x6eedc4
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

static lift_x01 asm_6eedc4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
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
  x[20] = x[2];
  x[19] = x[0];
  x[21] = x[1];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-72))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (732))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (728))), 4); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  x[9] = (uint32_t)((uint32_t)x[9] + (6));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_6eee3c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x6ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (736))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[1] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (728))), &t, 4); }
  x[0] = (uint64_t)(realloc((void *)x[0], (size_t)x[1]));  // libc
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (736))), &t, 8); }
L_6eee3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[1] = (u128)t; }
  { uint64_t e = (uint64_t)(v[0] >> 0) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 2; ++k) r |= (u128)e << (32 * k); v[8] = r; }
  x[8] = x[29] + (-96);
  x[0] = x[8] + (8);
  v[1] = lift_vf(3, v[1], v[8], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-96))), &t, 8); }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7600d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1ERKNS_7Color4FE
  x[23] = sp + (144);
  v[0] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (60))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21]) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21]) + 4), 4); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[2] = (u128)t; }
  x[8] = x[29] + (-120);
  x[0] = x[8] + (8);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-120))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-120))) + 4), &t, 4); }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7600d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1ERKNS_7Color4FE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047c8UL)), 8); v[0] = (u128)t; }
  x[8] = sp + (144);
  x[0] = x[8] + (8);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (36))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); v[0] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[8], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (144))), &t, 8); }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7600d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1ERKNS_7Color4FE
  v[0] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (12))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21]) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21]) + 4), 4); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[2] = (u128)t; }
  x[8] = sp + (120);
  x[0] = x[8] + (8);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (120))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((sp + (120))) + 4), &t, 4); }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7600d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1ERKNS_7Color4FE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047d0UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-120))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (-120))) + 8), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-80))), 4); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (132))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (736))), 8); x[14] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (732))), 4); x[16] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (112))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (160))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (96))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (160))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-80))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (80))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[29] + (-96))) + 4), 4); x[13] = (uint64_t)t; }
  x[9] = x[14] + x[16] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 4), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[9]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[9]) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[16] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (20))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[9] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[9] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (40))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (28))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[9] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[9] + (60))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[9] + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[9] + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (80))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (68))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (76))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (100))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (88))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (116))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (108))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (732))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (1056))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (6));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (732))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_6ef020;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (224))), 8); v[8] = (u128)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_6ef020:;
  abort();
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall cocos2d_DrawNode_drawDot(DrawNode *self,Vec2 *param_1,float param_2,Color4F *param_3)
{
  asm_6eedc4((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_3, 0, 0, 0, 0, 0, lift_f64(lift_fbits(param_2)), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_6eedc4(0x6eedc4UL, (void *)&asm_6eedc4);
