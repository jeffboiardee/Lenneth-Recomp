#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8fine_lib12Lib_Graphics11setFillRectEPN7cocos2d4NodeENS1_4RectEiNS1_7Color4FEb @ 0x2e8988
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

static lift_x01 asm_2e8988(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[21] = (uint32_t)((uint32_t)x[4]);
  x[19] = (uint32_t)((uint32_t)x[3]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((sp + (80))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((sp + (80))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[0] = (uint64_t)t; }
  x[23] = x[2];
  x[22] = x[1];
  if (x[0] == 0) goto L_2e89f0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (616))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (64))), &t, 8); }
L_2e89f0:;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6ed1a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8DrawNode6createEi
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (64))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[1] = x[23] + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[8] = (uint64_t)t; }
  x[23] = x[20] + (24);
  x[0] = x[23];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73227cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4SizeaSERKS0_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (48))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  x[0] = (uint32_t)(0x8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[1] = (u128)t; }
  v[0] = ((u128)0x0ULL << 64) | 0xbf000000bf000000ULL;
  x[8] = x[0];
  x[25] = x[0];
  v[0] = lift_vf(1, v[1], v[0], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[0] = (uint32_t)(0x10ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  x[24] = x[0] + (16);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[9] = x[0] + (12);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)(x[9]), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (64))), &t, 8); }
  if (x[8] == 0) goto L_2e8a9c;
  x[0] = x[8];
  lift_delete((void *)x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
L_2e8a9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  x[8] = x[24] - x[27];
  x[25] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = x[25] + (1);
  x[10] = x[9] >> 61;
  if (x[10] != 0) goto L_2e8cd4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); v[9] = (u128)t; }
  x[10] = 0xffffffffffffffeULL;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)((uint64_t)((int64_t)x[8] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e8ae8;
  x[8] = (uint64_t)((int64_t)x[8] >> 2);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (!fc) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  if (x[23] == 0) goto L_2e8c14;
  x[8] = x[23] >> 61;
  if (x[8] == 0) goto L_2e8aec;
  x[0] = (uint64_t)&LIFT_DATA_AT(0x8c724bUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2df284
L_2e8ae8:;
  x[23] = 0x1fffffffffffffffULL;
L_2e8aec:;
  x[0] = x[23] << 3;
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
L_2e8af8:;
  x[25] = x[0] + (x[25] << 3);
  v[0] = lift_vf(2, v[1], v[9], 2);
  x[28] = x[0] + (x[23] << 3);
  x[23] = x[25];
  v[8] = (u128)(uint32_t)(v[1] >> (32 * 1));
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[23]), &t, 8); }
  x[23] = x[23] + (8);
  if (fz) goto L_2e8b40;
  x[8] = x[25];
L_2e8b1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24] + (-8)), 8); x[9] = (uint64_t)t; }
  x[24] = x[24] + (-8);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8] + (-8)), &t, 8); }
  x[8] = x[8] + (-8);
  if (!fz) goto L_2e8b1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (64))), &t, 8); }
  if (x[24] != 0) goto L_2e8b48;
  goto L_2e8b54;
L_2e8b40:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (64))), &t, 8); }
L_2e8b48:;
  x[0] = x[24];
  lift_delete((void *)x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
L_2e8b54:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[8] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  if (fc) goto L_2e8b78;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[23]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[23]) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[24] = (uint64_t)t; }
  x[8] = x[23] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  goto L_2e8c2c;
L_2e8b78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  x[8] = x[23] - x[27];
  x[24] = (uint64_t)((int64_t)x[8] >> 3);
  x[8] = x[24] + (1);
  x[9] = x[8] >> 61;
  if (x[9] != 0) goto L_2e8ce0;
  x[9] = x[28] - x[27];
  x[10] = 0xffffffffffffffeULL;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_2e8bc4;
  x[9] = (uint64_t)((int64_t)x[9] >> 2);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  if (x[28] == 0) goto L_2e8ccc;
  x[8] = x[28] >> 61;
  if (x[8] == 0) goto L_2e8bc8;
  x[0] = (uint64_t)&LIFT_DATA_AT(0x8c724bUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_2df284
L_2e8bc4:;
  x[28] = 0x1fffffffffffffffULL;
L_2e8bc8:;
  x[0] = x[28] << 3;
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
L_2e8bd4:;
  x[24] = x[0] + (x[24] << 3);
  x[8] = x[0] + (x[28] << 3);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[24] + (8);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[24]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[24]) + 4), &t, 4); }
  if (fz) goto L_2e8c1c;
  x[10] = x[27] + (-8);
L_2e8bf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[11] = (uint64_t)t; }
  x[25] = x[25] + (-8);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[25]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24] + (-8)), &t, 8); }
  x[24] = x[24] + (-8);
  if (!fz) goto L_2e8bf0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
  if (x[23] != 0) goto L_2e8c24;
  goto L_2e8c2c;
L_2e8c14:;
  x[0] = 0ULL;
  goto L_2e8af8;
L_2e8c1c:;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (64))), &t, 8); }
L_2e8c24:;
  x[0] = x[23];
  lift_delete((void *)x[0]);
L_2e8c2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (72);
  x[2] = (uint32_t)(0x4ULL);
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6efba8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8DrawNode13drawSolidPolyEPKNS_4Vec2EjRKNS_7Color4FE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21] & 0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (512))), 8); x[8] = (uint64_t)t; }
  x[0] = x[22];
  x[2] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2e8c98;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  lift_delete((void *)x[0]);
L_2e8c98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2e8cdc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_2e8ccc:;
  x[0] = 0ULL;
  goto L_2e8bd4;
L_2e8cd4:;
  x[0] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
L_2e8cdc:;
  abort();
L_2e8ce0:;
  x[0] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1b98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_length_errorEv
  goto L_2e8cfc;
L_2e8cfc:;
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2e8d10;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (56))), &t, 8); }
  lift_delete((void *)x[0]);
L_2e8d10:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2e8988(0x2e8988UL, (void *)&asm_2e8988);
