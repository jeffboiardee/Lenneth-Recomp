#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);
// _ZN19SpriteNumberManager4drawEv @ 0x3b119c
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

static lift_x01 asm_3b119c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-128)), &t, 8); }
  sp = sp + (-128);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  sp = sp + (-400);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (36))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3b1210;
  x[19] = 0ULL;
L_3b11e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (36))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3b11e8;
L_3b1210:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3b189c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2f10UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[10] = (uint64_t)t; }
  x[8] = sp + (112);
  x[19] = x[8] + (112);
  x[25] = x[8] | 0x8ULL;
  x[22] = x[8] + (16);
  x[12] = x[8] + (24);
  x[8] = x[8] + (72);
  x[11] = sp + (88);
  x[27] = (uint32_t)(0x902eULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[8] = x[9] + (16);
  x[28] = 0ULL;
  x[23] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0x28ULL);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | 0x3ca00000ULL);
  x[24] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = x[10] + (16);
  v[9] = (u128)(uint64_t)(0xbf000000ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  goto L_3b12b8;
L_3b1288:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[22];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[19];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_3b189c;
L_3b12b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1270UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[9] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  x[0] = x[19];
  x[1] = x[25];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (368))), &t, 4); }
  x[8] = x[20] + (64);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (224))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[20] + (24);
  v[0] = (u128)(uint64_t)(x[9]);
  x[0] = x[22];
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[8] << 64);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (360))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (112))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[9] = x[28] * x[26];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[8] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (216))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 4); x[1] = (uint64_t)t; }
  x[0] = sp + (112);
  lift_ostringstream_put_int(x[0], (int)x[1]);  // ostream << int (returns the stream in x0)
  x[8] = sp + (88);
  x[0] = x[25];
  lift_ostringstream_str(x[0] - 8, (void *)x[8]);  // stringbuf::str(): result string at x8
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3b1858;
  x[22] = 0ULL;
  x[25] = (uint64_t)(((int64_t)(x[23] << 32)) >> 32) << 3;
  v[10] = (u128)(uint64_t)(0ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (64))), &t, 8); }
L_3b1380:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 3))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (664))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3b14f4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3b1454;
  if ((uint32_t)x[8] != 0) goto L_3b1720;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  v[8] = (u128)(uint64_t)(0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-49));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3b1400;
  x[10] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e65d8UL) + (x[10] << 2))), 4); v[8] = (u128)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x8e65d8UL);
L_3b1400:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = x[8] >> 1;
  x[8] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[9]);
  x[19] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[8] = x[8] - x[23];
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (!fc) goto L_3b18ec;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  if (fz) goto L_3b143c;
  x[0] = x[23] + x[8];
  x[1] = x[0] + x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3b143c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[9] = (uint64_t)t; }
  x[8] = x[19] - x[20];
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3b16ac;
  x[9] = (uint32_t)((uint32_t)x[8] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 1); }
  goto L_3b16b0;
L_3b1454:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[10] = (uint64_t)t; }
  v[8] = (u128)(uint64_t)(0ULL);
  x[11] = x[8] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[10]);
  x[12] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[9]);
  x[12] = x[23] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (-1))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-49));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3b1494;
  x[12] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e65d8UL) + (x[12] << 2))), 4); v[8] = (u128)t; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0x8e65d8UL);
L_3b1494:;
  x[12] = sp + (88);
  x[13] = x[10] + x[9];
  x[12] = x[12] + x[11];
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = x[13] + (-1);
  x[10] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[10]);
  x[8] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[8]);
  x[19] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[9]);
  x[8] = x[8] - x[10];
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (!fc) goto L_3b18f4;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  if (fz) goto L_3b14dc;
  x[0] = x[23] + x[8];
  x[1] = x[0] + x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3b14dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[9] = (uint64_t)t; }
  x[8] = x[19] - x[20];
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3b157c;
  x[9] = (uint32_t)((uint32_t)x[8] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 1); }
  goto L_3b1580;
L_3b14f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[9] = (uint64_t)t; }
  v[8] = (u128)(uint64_t)(0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-49));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3b1528;
  x[10] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e65d8UL) + (x[10] << 2))), 4); v[8] = (u128)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x8e65d8UL);
L_3b1528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = x[8] >> 1;
  x[8] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[9]);
  x[19] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  x[8] = x[8] - x[23];
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (!fc) goto L_3b18e4;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  if (fz) goto L_3b1564;
  x[0] = x[23] + x[8];
  x[1] = x[0] + x[20];
  x[0] = (uint64_t)(memmove((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3b1564:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[9] = (uint64_t)t; }
  x[8] = x[19] - x[20];
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3b15f4;
  x[9] = (uint32_t)((uint32_t)x[8] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 1); }
  goto L_3b15f8;
L_3b157c:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
L_3b1580:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (x[8] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)(0x42820000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x42ae0000ULL);
  x[0] = sp + (72);
  v[1] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Effff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (72);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (184))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[10])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3b1720;
L_3b15f4:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
L_3b15f8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (x[8] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)(0x42820000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x42ae0000ULL);
  x[0] = sp + (72);
  v[1] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Effff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (72);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  x[8] = x[8] + x[28] * x[26];
  x[9] = x[9] + x[25];
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[2])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (184))), 8); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_3b1720;
L_3b16ac:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
L_3b16b0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (x[8] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)(0x42820000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)(0x42ae0000ULL);
  x[0] = sp + (72);
  v[1] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Effff
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (72);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (8))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (184))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3b1720:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  x[9] = x[9] + x[28] * x[26];
  x[1] = x[9] + (28);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (128))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  x[9] = x[9] + x[28] * x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (26))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (25))), 1); x[2] = (uint64_t)t; }
  x[0] = sp + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x75fde8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color3BC1Ehhh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1200))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (72);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28] * x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1152))), 8); x[9] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[27]);
  x[22] = x[22] + (1);
  x[9] = x[8] + x[28] * x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[10] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  if ((fn != fv)) goto L_3b1380;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[23] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[22]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2f10UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[25] = (uint64_t)t; }
L_3b1858:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b1868;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b1868:;
  x[8] = x[20] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (184))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[20] + (64);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (224))), &t, 8); }
  x[10] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3b1288;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_3b1288;
L_3b189c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (44))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[21] + (40))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3b18fc;
  sp = sp + (400);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[10] = (u128)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_3b18e4:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_out_of_rangeEv
L_3b18ec:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_out_of_rangeEv
L_3b18f4:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_out_of_rangeEv
L_3b18fc:;
  abort();
  goto L_3b1944;
L_3b1944:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2f10UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  x[21] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3b1964;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b1964:;
  x[8] = x[20] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (184))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[20] + (64);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (224))), &t, 8); }
  x[10] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3b1994;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (200))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3b1994:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[22];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[19];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  x[0] = x[21];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3b119c(0x3b119cUL, (void *)&asm_3b119c);
