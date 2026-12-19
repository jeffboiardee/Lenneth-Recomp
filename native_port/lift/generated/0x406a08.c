#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN2ss6Player8setFrameEif @ 0x306a08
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

static lift_x01 asm_306a08(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 8), &t, 8); }
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  sp = sp + (-752);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (28))), &t, 4); }
  x[9] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-168))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (1304))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (52))), &t, 4); }
  if (x[8] == 0) goto L_308684;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (1248))), 8); x[8] = (uint64_t)t; }
  x[23] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_308684;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[8] = (uint64_t)t; }
  x[0] = x[23];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x71667cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d6Sprite10isFlippedXEv
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[14] = (u128)(uint64_t)(0x3f800000ULL);
  v[9] = (u128)(uint64_t)(0xbf800000ULL);
  x[0] = x[23];
  v[8] = lift_fbits((!fz) ? lift_f32(v[9]) : lift_f32(v[14]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7166f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d6Sprite10isFlippedYEv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (1384))), 4); v[1] = (u128)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[0] = lift_fbits((!fz) ? lift_f32(v[9]) : lift_f32(v[14]));
  { double a = lift_f32(v[1]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_306ab0;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[19] + (1384))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1492))), &t, 1); }
L_306ab0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (1388))), 4); v[1] = (u128)t; }
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_306ac8;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (1388))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1492))), &t, 1); }
L_306ac8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1304))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1248))), 8); x[9] = (uint64_t)t; }
  v[1] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[8] + (48))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[8] + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[21] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffULL);
  { int32_t t = 0; memcpy(&t, (const void *)(((x[10] + (4))) + 0), 4); x[19] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[10] + (4))) + 4), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[22] = (uint64_t)(int64_t)t; }
  x[0] = sp + (272);
  x[8] = x[21] + x[8];
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 2))), 4); x[20] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (408))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93a0UL)), 16); v[1] = (u128)t; }
  x[8] = 0x3f80000000000000ULL;
  x[9] = sp + (368);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (400))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (368))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (368))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (416))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (68))), &t, 8); }
  x[8] = (uint32_t)(0x3f800000ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (52))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (444))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (87))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (128))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (512))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x309e10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d16V3F_C4B_T2F_QuadC2Ev
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3080f0;
  x[8] = (uint32_t)(0x1764ULL);
  x[10] = x[21] + x[22];
  x[28] = x[21] + x[19];
  x[25] = x[21] + x[20];
  x[16] = 0ULL;
  x[11] = (uint32_t)(0x7cULL);
  x[8] = x[23] + x[8];
  x[9] = 0ULL;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  goto L_306ba4;
L_306b84:;
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x7cULL);
  x[16] = x[16] + (1);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_30809c;
L_306ba4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); x[27] = (uint64_t)t; }
  x[9] = x[25] + (6);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[13] = (uint64_t)t; }
  x[8] = x[28] + x[12] * x[11];
  x[8] = x[8] + (8);
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = x[25] + (8);
  x[15] = (uint32_t)((uint32_t)x[27]);
  x[9] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[10]);
  if ((((uint32_t)x[27] >> 4) & 1) != 0) goto L_306c44;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 4); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (240))), &t, 16); }
  if ((((uint32_t)x[15] >> 5) & 1) == 0) goto L_306c50;
L_306bec:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = x[9] + (4);
  if ((((uint32_t)x[15] >> 6) & 1) == 0) goto L_306c5c;
L_306bf4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = x[9] + (4);
  if ((((uint32_t)x[15] >> 7) & 1) == 0) goto L_306c68;
L_306bfc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[8] = (u128)t; }
  x[9] = x[9] + (4);
  if ((((uint32_t)x[15] >> 8) & 1) == 0) goto L_306c74;
L_306c04:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[9] = (u128)t; }
  x[9] = x[9] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (112))), &t, 4); }
  if ((((uint32_t)x[15] >> 9) & 1) == 0) goto L_306c84;
L_306c10:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[14] = (u128)t; }
  x[9] = x[9] + (4);
  if ((((uint32_t)x[15] >> 10) & 1) == 0) goto L_306c90;
L_306c18:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = x[9] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (120))), &t, 4); }
  if ((((uint32_t)x[15] >> 11) & 1) == 0) goto L_306ca0;
L_306c24:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = x[9] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (124))), &t, 4); }
  if ((((uint32_t)x[15] >> 12) & 1) == 0) goto L_306cb0;
L_306c30:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = x[9] + (4);
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (224))), &t, 16); }
  if ((((uint32_t)x[15] >> 13) & 1) == 0) goto L_306cc0;
L_306c3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = x[9] + (4);
  goto L_306ccc;
L_306c44:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = x[9] + (4);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (240))), &t, 16); }
  if ((((uint32_t)x[15] >> 5) & 1) != 0) goto L_306bec;
L_306c50:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); v[0] = (u128)t; }
  if ((((uint32_t)x[15] >> 6) & 1) != 0) goto L_306bf4;
L_306c5c:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (20))), 4); v[1] = (u128)t; }
  if ((((uint32_t)x[15] >> 7) & 1) != 0) goto L_306bfc;
L_306c68:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 4); v[8] = (u128)t; }
  if ((((uint32_t)x[15] >> 8) & 1) != 0) goto L_306c04;
L_306c74:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 4); v[9] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (112))), &t, 4); }
  if ((((uint32_t)x[15] >> 9) & 1) != 0) goto L_306c10;
L_306c84:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 4); v[14] = (u128)t; }
  if ((((uint32_t)x[15] >> 10) & 1) != 0) goto L_306c18;
L_306c90:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (36))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (120))), &t, 4); }
  if ((((uint32_t)x[15] >> 11) & 1) != 0) goto L_306c24;
L_306ca0:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (124))), &t, 4); }
  if ((((uint32_t)x[15] >> 12) & 1) != 0) goto L_306c30;
L_306cb0:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (44))), 4); v[1] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (224))), &t, 16); }
  if ((((uint32_t)x[15] >> 13) & 1) != 0) goto L_306c3c;
L_306cc0:;
  x[10] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (48))), 4); v[1] = (u128)t; }
L_306ccc:;
  x[10] = x[28] + x[12] * x[11];
  x[10] = x[10] + (10);
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x4000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[7] = (uint64_t)t; }
  x[10] = x[9] + (2);
  x[25] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[10]);
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (80))), &t, 16); }
  if ((((uint32_t)x[13] >> 1) & 1) == 0) goto L_306d84;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (132))), &t, 4); }
  if ((((uint32_t)x[13] >> 2) & 1) != 0) goto L_306d94;
L_306cfc:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (136))), &t, 4); }
  if ((((uint32_t)x[13] >> 3) & 1) != 0) goto L_306da0;
L_306d0c:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (60))), 4); v[10] = (u128)t; }
  if ((((uint32_t)x[13] >> 4) & 1) != 0) goto L_306da8;
L_306d18:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (64))), 4); v[11] = (u128)t; }
  if ((((uint32_t)x[13] >> 5) & 1) != 0) goto L_306db0;
L_306d24:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (68))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (152))), &t, 4); }
  if ((((uint32_t)x[13] >> 6) & 1) != 0) goto L_306dbc;
L_306d34:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (72))), 4); v[13] = (u128)t; }
  if ((((uint32_t)x[13] >> 7) & 1) != 0) goto L_306dc4;
L_306d40:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (76))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (148))), &t, 4); }
  if ((((uint32_t)x[13] >> 8) & 1) == 0) goto L_306dd0;
L_306d50:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[12] = (u128)t; }
  x[25] = x[25] + (4);
  if ((((uint32_t)x[13] >> 9) & 1) == 0) goto L_306ddc;
L_306d58:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (16))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (156))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (164))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (20))), 4); x[9] = (uint64_t)t; }
  x[25] = x[25] + (24);
  goto L_306e04;
L_306d84:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (52))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (132))), &t, 4); }
  if ((((uint32_t)x[13] >> 2) & 1) == 0) goto L_306cfc;
L_306d94:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (136))), &t, 4); }
  if ((((uint32_t)x[13] >> 3) & 1) == 0) goto L_306d0c;
L_306da0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[10] = (u128)t; }
  x[25] = x[25] + (4);
  if ((((uint32_t)x[13] >> 4) & 1) == 0) goto L_306d18;
L_306da8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[11] = (u128)t; }
  x[25] = x[25] + (4);
  if ((((uint32_t)x[13] >> 5) & 1) == 0) goto L_306d24;
L_306db0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (152))), &t, 4); }
  if ((((uint32_t)x[13] >> 6) & 1) == 0) goto L_306d34;
L_306dbc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[13] = (u128)t; }
  x[25] = x[25] + (4);
  if ((((uint32_t)x[13] >> 7) & 1) == 0) goto L_306d40;
L_306dc4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (148))), &t, 4); }
  if ((((uint32_t)x[13] >> 8) & 1) != 0) goto L_306d50;
L_306dd0:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (80))), 4); v[12] = (u128)t; }
  if ((((uint32_t)x[13] >> 9) & 1) != 0) goto L_306d58;
L_306ddc:;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (84))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (84))) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (100))), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (156))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (92))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (160))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (164))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (96))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (144))), &t, 4); }
L_306e04:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (116))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (100))), &t, 4); }
  if ((((uint32_t)x[13] >> 10) & 1) != 0) goto L_306e24;
  x[9] = x[28] + x[12] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (108))) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (108))) + 4), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (116))), 4); v[15] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (120))), 4); x[5] = (uint64_t)t; }
  goto L_306e34;
L_306e24:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25]) + 4), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 4); v[15] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 4); x[5] = (uint64_t)t; }
  x[25] = x[25] + (16);
L_306e34:;
  x[9] = x[23] + x[16];
  x[10] = x[23] + (x[16] << 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1376))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (1888))), 4); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[1] = (u128)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[0] >> (32 * 0)) << 32);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (3936))), &t, 4); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (240))), &t, 16); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (140))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (128))), &t, 4); }
  if ((uint32_t)x[12] != 0) goto L_306ea4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6040))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_306ea4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6056))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6048))), 8); v[1] = (u128)t; }
  v[2] = ((u128)0x0ULL << 64) | 0x3f0000003f000000ULL;
  v[0] = lift_vf(2, v[0], v[2], 2);
  v[0] = lift_vf(1, v[1], v[0], 2);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[1] = (u128)t; }
  v[1] = lift_vf(2, v[1], v[0], 2);
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (240))), &t, 16); }
L_306ea4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (5984))), 4); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[27] & 0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (220))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[27] & 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (216))), &t, 4); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[6] >> 31) & 1) != 0) goto L_306f90;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (200))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)(((sp + (200))) + 4), &t, 4); }
  x[8] = x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1248))), 8); x[8] = (uint64_t)t; }
  x[28] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[6];
  x[19] = (uint32_t)((uint32_t)x[5]);
  x[20] = (uint32_t)((uint32_t)x[4]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[26] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[3]);
  x[21] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21] + (48)), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((sp + (208))), &t, 8); }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_306f38;
  x[0] = (uint32_t)(0x6ULL);
  x[5] = (uint32_t)(0xb0ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c9555UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8c9566UL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x8c957dUL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x8c95aaUL);
  x[0] = (uint64_t)(0 /* logcat output dropped */);  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (48))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
L_306f38:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3086c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 3))), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)((uint32_t)x[19]);
  if (x[8] == 0) goto L_306fa8;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (168))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (20))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (20))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (220))), 4); x[8] = (uint64_t)t; }
  v[2] = lift_fbits(-(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (216))), 4); x[8] = (uint64_t)t; }
  v[3] = lift_fbits(-(lift_f32(v[1])));
  v[2] = lift_fbits((!fz) ? lift_f32(v[2]) : lift_f32(v[0]));
  v[8] = lift_fbits((lift_f32(v[8]) + lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  v[0] = lift_fbits((!fz) ? lift_f32(v[3]) : lift_f32(v[1]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (180))), &t, 4); }
  goto L_306fb8;
L_306f90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffff80000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (180))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (168))), &t, 8); }
  goto L_306fc8;
L_306fa8:;
  x[8] = (uint32_t)(0xffffffff80000000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (180))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (168))), &t, 8); }
L_306fb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (208))), 8); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 4), 4); x[7] = (uint64_t)t; }
L_306fc8:;
  v[1] = lift_fbits(-(lift_f32(v[14])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (204))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (120))), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x8081ULL);
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[7]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80800000ULL);
  v[1] = lift_fbits(-(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (200))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); v[1] = (u128)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  v[1] = lift_fbits(-(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (196))), &t, 4); }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[1] = (u128)(uint64_t)(0x3f000000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 31));
  v[8] = lift_fbits((lift_f32(v[8]) + lift_f32(v[1])));
  v[9] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (80))), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (208))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6064))), 8); x[9] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[22]);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | (((uint32_t)x[19] << 16) & 0xffff0000ULL));
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[1] >> (32 * 0)) << 32);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (224))), &t, 16); }
  if (x[9] == 0) goto L_307128;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1320))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  x[10] = x[10] - x[9];
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_307120;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[0] << 3))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_307120;
  v[4] = (u128)(uint64_t)(0xc1200000ULL);
  v[4] = lift_fbits((lift_f32(v[14]) * lift_f32(v[4])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (1804))), 4); v[4] = (u128)t; }
  x[14] = (uint32_t)(0xb3c5ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x91a20000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[11] = x[11] >> 32;
  v[5] = (u128)(uint64_t)(0x41200000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 11));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[11] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[11] >> 31));
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[15] = (uint32_t)(0xe10ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11] * (uint32_t)x[15]);
  x[11] = x[12] >> 32;
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[10] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 11));
  x[11] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[11] >> 31));
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11] * (uint32_t)x[15]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6072))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6076))), 4); v[3] = (u128)t; }
  x[12] = (uint32_t)((uint32_t)x[11] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1784))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1816))), 8); v[1] = (u128)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[11] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0xe10ULL);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
  if ((uint32_t)x[11] == 0) goto L_307148;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x709ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  if ((fn != fv)) goto L_307138;
  x[10] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[11]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[4] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[4])));
  goto L_307144;
L_307120:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[17] = (u128)t; }
  goto L_307318;
L_307128:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[17] = (u128)t; }
  goto L_307318;
L_307138:;
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[4] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[4]) + lift_f32(v[3])));
L_307144:;
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
L_307148:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (120))), 4); v[6] = (u128)t; }
  v[5] = (u128)(uint64_t)(0xc1200000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (1808))), 4); v[4] = (u128)t; }
  x[15] = (uint32_t)(0xb3c5ULL);
  v[5] = lift_fbits((lift_f32(v[6]) * lift_f32(v[5])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[5])));
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x91a20000ULL);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[12] = x[12] >> 32;
  v[5] = (u128)(uint64_t)(0x41200000ULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 11));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[12] >> 31));
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[16] = (uint32_t)(0xe10ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12] * (uint32_t)x[16]);
  x[12] = x[13] >> 32;
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[11] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 11));
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[12] >> 31));
  x[12] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12] * (uint32_t)x[16]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[3] = (u128)t; }
  x[13] = (uint32_t)((uint32_t)x[12] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (112))), 4); v[17] = (u128)t; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  x[14] = (uint32_t)((uint32_t)x[12] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[3] = lift_vf(3, v[3], v[0], 2);
  x[15] = (uint32_t)(0xe10ULL);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  v[4] = lift_vf(3, v[4], v[1], 2);
  if ((uint32_t)x[12] == 0) goto L_307218;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x709ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  if ((fn != fv)) goto L_307208;
  x[11] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[12]);
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[6] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[6])));
  goto L_307214;
L_307208:;
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[6] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  v[5] = lift_fbits((lift_f32(v[6]) + lift_f32(v[5])));
L_307214:;
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[5])));
L_307218:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); v[16] = (u128)t; }
  v[7] = (u128)(uint64_t)(0xc1200000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (1812))), 4); v[6] = (u128)t; }
  x[14] = (uint32_t)(0xb3c5ULL);
  v[7] = lift_fbits((lift_f32(v[16]) * lift_f32(v[7])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[7])));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x91a20000ULL);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[10] = x[10] >> 32;
  v[7] = (u128)(uint64_t)(0x41200000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[7])));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 11));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[6])));
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] >> 31));
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[15] = (uint32_t)(0xe10ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10] * (uint32_t)x[15]);
  x[10] = x[12] >> 32;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[9] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 11));
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] >> 31));
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10] * (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[10] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[10] + (3600));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0xe10ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  v[6] = lift_vf(1, v[3], lift_vsplat((uint32_t)(v[2] >> (32 * 0)), 2), 2);
  v[4] = lift_vf(1, v[4], lift_vsplat((uint32_t)(v[2] >> (32 * 0)), 2), 2);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  if ((uint32_t)x[10] == 0) goto L_3072e4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x709ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  if ((fn != fv)) goto L_3072d4;
  x[9] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[10]);
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[7]) - lift_f32(v[2])));
  goto L_3072e0;
L_3072d4:;
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[16])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[7])));
L_3072e0:;
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
L_3072e4:;
  v[0] = lift_vf(2, v[0], v[6], 2);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (240))), &t, 16); }
  v[0] = lift_vf(2, v[1], v[4], 2);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (224))), &t, 16); }
  v[0] = (u128)(uint64_t)(0x41200000ULL);
  v[1] = v[0];
  v[0] = lift_fbits((lift_f32(v[5]) / lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (204))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (200))), &t, 4); }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (196))), &t, 4); }
L_307318:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (216))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (208))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((sp + (372))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (376))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (204))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 2);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (461))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (396))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (196))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (368))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp + (388))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (404))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (200))), 4); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[17] & 0xffffffffULL)); memcpy((void *)((sp + (384))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((sp + (392))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (416))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (400))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((sp + (432))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)((sp + (428))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[13] & 0xffffffffULL)); memcpy((void *)((sp + (440))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (408))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[12] & 0xffffffffULL)); memcpy((void *)((sp + (448))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((sp + (462))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (460))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (424))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (254));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (420))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); v[0] = (u128)t; }
  x[22] = (uint32_t)((uint32_t)x[17]);
  x[21] = (uint32_t)((uint32_t)x[2]);
  x[24] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (436))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (148))), 4); v[0] = (u128)t; }
  x[26] = (uint32_t)(((fc && !fz)) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (444))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (160))), 4); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (464))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (5996))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (476))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((sp + (480))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (492))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((sp + (504))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (488))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (164))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((sp + (500))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[15] & 0xffffffffULL)); memcpy((void *)((sp + (508))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (472))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (484))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[5]); memcpy((void *)((sp + (512))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (496))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[0] << 3))), 8); x[27] = (uint64_t)t; }
  x[1] = sp + (368);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x309fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss12CustomSprite8setStateERKNS_5StateE
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1424))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1408))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1392))), 16); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1488))), 4); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[27] + (1856))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1376))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[27] + (1840))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1472))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[27] + (1808))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1456))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[27] + (1904))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1440))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[27] + (1824))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[27] + (1888))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1344))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[27] + (1872))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[27] + (1360))), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1920))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[27] + (1776))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[27] + (1792))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (184))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { u128 t = 0; memcpy(&t, (const void *)((sp + (240))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-240))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-240);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  v[14] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (200))) + 4), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (196))), 4); v[2] = (u128)t; }
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7361bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3C1Efff
  v[12] = (u128)(uint64_t)(0x3f000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (384))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (592);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (180))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_307574;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1328))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[1] = (uint64_t)t; }
  if (x[1] == 0) goto L_3075a8;
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = x[9] + (16);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1cULL);
  x[21] = (uint32_t)((uint32_t)x[19]);
  x[19] = x[8] + x[24] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(x[19] + (12)), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[19] + (12);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1264))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1456))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-240))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1248))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 15) & 1) != 0) goto L_3075d0;
  if ((uint32_t)x[8] == 0) goto L_307560;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1240))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (760))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (1248))), &t, 1); }
L_307560:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3075f0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30761c;
  goto L_30763c;
L_307574:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1328))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73232cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-240);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_30775c;
L_3075a8:;
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73232cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1344))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-240);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_30775c;
L_3075d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3076cc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30a71cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss12CustomSprite22getCustomShaderProgramEv
  if (x[0] == 0) goto L_307698;
  x[20] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1272))), 8); x[1] = (uint64_t)t; }
  if (x[1] != 0) goto L_3076b8;
  goto L_3076a8;
L_3075f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x302ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[9] = (uint32_t)(0x303ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[29] + (-240))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[29] + (-240))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_30763c;
L_30761c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x302ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[29] + (-240))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[29] + (-240))) + 4), &t, 4); }
L_30763c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_307674;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x306ULL);
  x[9] = (uint32_t)(0x303ULL);
  x[10] = (uint32_t)(0x300ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[29] + (-240))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[29] + (-240))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
L_307674:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_30773c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_307730;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  goto L_307738;
L_307698:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1240))), 8); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1272))), 8); x[1] = (uint64_t)t; }
  if (x[1] != 0) goto L_3076b8;
L_3076a8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x772a88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d14GLProgramState6createEPNS_9GLProgramE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (1272))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x74f464UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d3Ref6retainEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1272))), 8); x[1] = (uint64_t)t; }
L_3076b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (768))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[27] + (1248))), &t, 1); }
L_3076cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93d0UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-240))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_307714;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93d8UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-240))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_30771c;
L_307708:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_307730;
  goto L_30773c;
L_307714:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_307708;
L_30771c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-236))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_30773c;
L_307730:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93e0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
L_307738:;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[29] + (-240))), &t, 8); }
L_30773c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1448))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-240);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[19] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[21] = (uint64_t)t; }
L_30775c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22] & (uint32_t)x[26]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  v[0] = lift_fbits((lift_f32(v[14]) - lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-240))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[29] + (-240))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  x[1] = x[29] + (-240);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (220))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x716610UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite11setFlippedXEb
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (216))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x716684UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d6Sprite11setFlippedYEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1152))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (208))), 4); x[1] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1368))), 1); x[8] = (uint64_t)t; }
  x[22] = x[24];
  x[24] = x[20];
  if ((uint32_t)x[8] == 0) goto L_307818;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73b614UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8Director11getInstanceEv
  x[8] = x[27] + (1044);
  x[9] = x[0] + (392);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = lift_vsplat(t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); v[4] = (u128)t; }
  v[0] = lift_vf(0, v[0], v[1], 2);
  v[2] = lift_vf(0, v[2], v[1], 2);
  v[3] = lift_vf(0, v[3], v[1], 2);
  v[1] = lift_vf(0, v[4], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (72))), &t, 8); }
L_307818:;
  if ((((uint32_t)x[19] >> 1) & 1) == 0) goto L_307860;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1076))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1028))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[12])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_307860;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1052))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1028))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1076))), &t, 4); }
L_307860:;
  if ((((uint32_t)x[19] >> 2) & 1) == 0) goto L_3078a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1032))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[12])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_3078a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1056))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1104))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1032))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1080))), &t, 4); }
L_3078a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (224))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[8] = (uint64_t)t; }
  v[1] = (u128)(uint32_t)(v[0] >> (32 * 1));
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[19] >> 0) & 1) == 0) goto L_307984;
  x[9] = x[25];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] + (2);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3078dc;
  x[25] = x[9];
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_307914;
  goto L_307948;
L_3078dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1028))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1028))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1032))), 4); v[1] = (u128)t; }
  x[25] = x[25] + (6);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1032))), &t, 4); }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_307948;
L_307914:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1076))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1076))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1080))), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1080))), &t, 4); }
L_307948:;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_307a70;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_307984;
L_307950:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1100))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1100))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1104))), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1104))), &t, 4); }
L_307984:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (208))), 4); x[4] = (uint64_t)t; }
  x[0] = x[29] + (-240);
  x[1] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0xffULL);
  x[3] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x76009cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d7Color4BC1Ehhhh
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (180))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[27] + (1256))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_307b1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (168))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_307b1c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x782448UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d9Texture2D21hasPremultipliedAlphaEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_307aac;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (208))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6004))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8203ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x81010000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 15);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-239))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6008))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 15);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-238))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6012))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 15);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1cULL);
  x[8] = x[8] + x[22] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_307a64;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-237))), &t, 1); }
L_307a64:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1256))), &t, 4); }
  goto L_307b1c;
L_307a70:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1052))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1052))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1056))), 4); v[1] = (u128)t; }
  x[25] = x[25] + (4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1056))), &t, 4); }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_307950;
  goto L_307984;
L_307aac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6004))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8081ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x80800000ULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 7);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-239))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6008))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 7);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-238))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6012))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] >> 7);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-238))), &t, 1); }
L_307b1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1064))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1088))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1040))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_307bb8;
  if ((((uint32_t)x[19] >> 3) & 1) == 0) goto L_307c34;
L_307b3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1044))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1092))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1068))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1116))), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[10]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[10]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[10]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1044))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[27] + (1092))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1068))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[27] + (1116))), &t, 4); }
  if ((((uint32_t)x[19] >> 4) & 1) != 0) goto L_307c38;
L_307b70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (220))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_307c70;
L_307b78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1044))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1092))), 4); v[10] = (u128)t; }
  v[3] = (u128)(uint64_t)(0xbf800000ULL);
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[10])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[12])));
  v[8] = lift_fbits((lift_f32(v[10]) + lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (216))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_307c90;
L_307b98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1072))), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1048))), 4); v[1] = (u128)t; }
  v[5] = v[14];
  v[4] = lift_fbits((lift_f32(v[11]) - lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[12])));
  v[9] = lift_fbits((lift_f32(v[1]) + lift_f32(v[4])));
  if ((((uint32_t)x[19] >> 6) & 1) != 0) goto L_307cac;
  goto L_307ccc;
L_307bb8:;
  x[9] = x[25];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] + (2);
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (1260))), &t, 4); }
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_307be8;
  if ((((uint32_t)x[8] >> 8) & 1) != 0) goto L_307fa0;
  if ((((uint32_t)x[8] >> 9) & 1) != 0) goto L_307fe0;
L_307bd4:;
  if ((((uint32_t)x[8] >> 10) & 1) != 0) goto L_30801c;
L_307bd8:;
  if ((((uint32_t)x[8] >> 11) & 1) != 0) goto L_308058;
L_307bdc:;
  x[25] = x[9];
  if ((((uint32_t)x[19] >> 3) & 1) == 0) goto L_307c34;
  goto L_307b3c;
L_307be8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] >> 8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-237))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[8] = (uint64_t)t; }
  x[25] = x[25] + (10);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1064))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1088))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1040))), &t, 4); }
  if ((((uint32_t)x[19] >> 3) & 1) != 0) goto L_307b3c;
L_307c34:;
  if ((((uint32_t)x[19] >> 4) & 1) == 0) goto L_307b70;
L_307c38:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1048))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1096))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1072))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1120))), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[11]) + lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[11]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1048))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[27] + (1096))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1072))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[27] + (1120))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (220))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_307b78;
L_307c70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1092))), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1044))), 4); v[0] = (u128)t; }
  v[3] = v[14];
  v[1] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[12])));
  v[8] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (216))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_307b98;
L_307c90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1048))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1072))), 4); v[11] = (u128)t; }
  v[5] = (u128)(uint64_t)(0xbf800000ULL);
  v[4] = lift_fbits((lift_f32(v[1]) - lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[12])));
  v[9] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  if ((((uint32_t)x[19] >> 6) & 1) == 0) goto L_307ccc;
L_307cac:;
  v[0] = lift_fbits((lift_f32(v[13]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[2])));
  v[10] = lift_fbits((lift_f32(v[8]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1044))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)((x[27] + (1092))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1068))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)((x[27] + (1116))), &t, 4); }
L_307ccc:;
  if ((((uint32_t)x[19] >> 7) & 1) == 0) goto L_307cfc;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (148))), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[2])));
  v[11] = lift_fbits((lift_f32(v[9]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[27] + (1048))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[27] + (1096))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[27] + (1072))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[27] + (1120))), &t, 4); }
  if ((((uint32_t)x[19] >> 5) & 1) != 0) goto L_307d00;
  goto L_307df8;
L_307cfc:;
  if ((((uint32_t)x[19] >> 5) & 1) == 0) goto L_307df8;
L_307d00:;
  v[13] = lift_fbits((lift_f32(v[1]) - lift_f32(v[9])));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0xfa35ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c8e0000ULL);
  v[12] = lift_fbits((lift_f32(v[0]) - lift_f32(v[8])));
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  x[0] = sp + (268);
  x[1] = sp + (264);
  { float a = lift_f32(v[0]); float sv = sinf(a), cv = cosf(a); memcpy((void *)x[0], &sv, 4); memcpy((void *)x[1], &cv, 4); }  // sincosf
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (268))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (264))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1096))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1068))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1116))), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1120))), 4); v[7] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[10]) - lift_f32(v[8])));
  v[5] = lift_fbits((lift_f32(v[11]) - lift_f32(v[9])));
  v[16] = lift_fbits((lift_f32(v[1]) * lift_f32(v[12])));
  v[17] = lift_fbits((lift_f32(v[0]) * lift_f32(v[13])));
  v[18] = lift_fbits((lift_f32(v[0]) * lift_f32(v[12])));
  v[19] = lift_fbits((lift_f32(v[1]) * lift_f32(v[13])));
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[9])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[8])));
  v[6] = lift_fbits((lift_f32(v[6]) - lift_f32(v[8])));
  v[7] = lift_fbits((lift_f32(v[7]) - lift_f32(v[9])));
  v[20] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[21] = lift_fbits((lift_f32(v[0]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[16] = lift_fbits((lift_f32(v[16]) - lift_f32(v[17])));
  v[17] = lift_fbits((lift_f32(v[18]) + lift_f32(v[19])));
  v[18] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[19] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[22] = lift_fbits((lift_f32(v[1]) * lift_f32(v[6])));
  v[6] = lift_fbits((lift_f32(v[0]) * lift_f32(v[6])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[7])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[7])));
  v[7] = lift_fbits((lift_f32(v[20]) - lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[19]) - lift_f32(v[21])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[22]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[6]) + lift_f32(v[1])));
  v[5] = lift_fbits((lift_f32(v[8]) + lift_f32(v[16])));
  v[6] = lift_fbits((lift_f32(v[9]) + lift_f32(v[17])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[27] + (1044))), &t, 4); }
  v[5] = lift_fbits((lift_f32(v[8]) + lift_f32(v[7])));
  v[2] = lift_fbits((lift_f32(v[9]) + lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[8]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[9]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[27] + (1048))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[27] + (1092))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[27] + (1096))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[27] + (1068))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[27] + (1072))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1116))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[27] + (1120))), &t, 4); }
L_307df8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1cULL);
  x[8] = x[8] + x[22] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_306b84;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1504))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1780ULL);
  x[9] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_307f84;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6024))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (21))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (22))), 1); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6020))), 4); x[21] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (164))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6032))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6028))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (23))), 1); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (160))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  if ((uint32_t)x[13] == 0) goto L_307e94;
L_307e70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6000))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (1512))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[14]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (1512))), &t, 4); }
L_307e94:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  if ((fn != fv)) goto L_306b84;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (160))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_306b84;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (164))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  if (fn) goto L_306b84;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (208))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (204))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[8] + (5984))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1504))), 8); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] << ((uint32_t)x[10] & 31));
  x[8] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[17] + (5988))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (200))), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[15] + (-1));
  x[15] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[17] + (5992))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (196))), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[16]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[17] + (5996))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1504))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1368))), 1); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[14]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[15] * (uint32_t)x[14]);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (1368))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[14] = (uint32_t)((uint32_t)x[14] & 0xfffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1504))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (16))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6012))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (164))), 4); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[14]);
  x[9] = (uint32_t)((uint32_t)x[9] ^ (uint32_t)x[10]);
  x[10] = (uint32_t)(0x1774ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (6012))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (1504))), 8); x[8] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (1348))), &t, 4); }
  goto L_306b84;
L_307f84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] & 0x1ULL);
  x[9] = (uint32_t)(((uint32_t)x[13] >> 1) & 0x1ULL);
  x[10] = (uint32_t)(((uint32_t)x[13] >> 2) & 0x1ULL);
  if ((((uint32_t)x[13] >> 3) & 1) != 0) goto L_307e70;
  goto L_307e94;
L_307fa0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] >> 8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-237))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[10] = (uint64_t)t; }
  x[9] = x[25] + (10);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (1040))), &t, 4); }
  if ((((uint32_t)x[8] >> 9) & 1) == 0) goto L_307bd4;
L_307fe0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = x[9] + (8);
  x[12] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[12]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[11] >> 8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-237))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (1088))), &t, 4); }
  if ((((uint32_t)x[8] >> 10) & 1) == 0) goto L_307bd8;
L_30801c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[9] = x[9] + (8);
  x[12] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[12]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[11] >> 8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-237))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (1064))), &t, 4); }
  if ((((uint32_t)x[8] >> 11) & 1) == 0) goto L_307bdc;
L_308058:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)(0x437f0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-240))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[10] >> 8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-239))), &t, 1); }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-238))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-237))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-240))), 4); x[8] = (uint64_t)t; }
  x[25] = x[9] + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1112))), &t, 4); }
  if ((((uint32_t)x[19] >> 3) & 1) == 0) goto L_307c34;
  goto L_307b3c;
L_30809c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3080f0;
  x[10] = x[22] + x[21];
  x[9] = (uint32_t)(0x1ULL);
  x[10] = x[10] + (34);
  x[11] = (uint32_t)(0x1ULL);
  goto L_3080cc;
L_3080bc:;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (28);
  if ((fn == fv)) goto L_3080f0;
L_3080cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 3))), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1492))), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_3080bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 3))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1492))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint64_t)t; }
  goto L_3080bc;
L_3080f0:;
  x[0] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7326acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1Ev
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7326acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1Ev
  x[19] = sp + (368);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_308408;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2df0UL)), 8); x[27] = (uint64_t)t; }
  x[9] = x[22] + x[21];
  x[25] = (uint32_t)(0xfa35ULL);
  x[20] = 0ULL;
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0xbc8e0000ULL);
  x[26] = x[9] + (6);
  goto L_308140;
L_308130:;
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (28);
  if ((fn == fv)) goto L_308408;
L_308140:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[20] << 3))), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1492))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_308130;
  if (x[20] == 0) goto L_308178;
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (1312))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (1328))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (1280))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8] + (1296))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  goto L_30827c;
L_308178:;
  { u128 t = 0; memcpy(&t, (const void *)((x[27]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[27]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[27] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[27] + (32))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1440))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732fdcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat415createRotationXEfPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1444))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733030UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat415createRotationYEfPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  x[0] = x[23];
  x[28] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x71667cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d6Sprite10isFlippedXEv
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x7166f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK7cocos2d6Sprite10isFlippedYEv
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  v[1] = v[0];
  v[0] = lift_fbits((!fz) ? lift_f32(v[0]) : lift_f32(v[14]));
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[1] = lift_fbits((!fz) ? lift_f32(v[1]) : lift_f32(v[14]));
  x[0] = sp + (592);
  v[2] = v[14];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732e04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat411createScaleEfffPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
L_30827c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1352))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1356))), 4); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)(0ULL);
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat417createTranslationEfffPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1372))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732fdcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat415createRotationXEfPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1376))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733030UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat415createRotationYEfPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1380))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[0] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73308cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat415createRotationZEfPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1384))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1388))), 4); v[1] = (u128)t; }
  x[0] = sp + (592);
  v[2] = v[14];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732e04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2])); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat411createScaleEfffPS0_
  x[0] = sp + (528);
  x[1] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x732778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4C1ERKS0_
  x[0] = sp + (528);
  x[1] = sp + (592);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x733b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat48multiplyERKS0_
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (192))) + 16), 16); v[3] = (u128)t; }
  x[0] = sp + (528);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (288))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (288))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (288))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (288))) + 16), 16); v[2] = (u128)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (1492))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (1328))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21] + (1312))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (1296))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[21] + (1280))), &t, 16); }
  x[0] = x[21];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x702270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node22setAdditionalTransformEPKNS_4Mat4E
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint64_t)t; }
  goto L_308130;
L_308408:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1367))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_308640;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_308594;
  x[19] = 0ULL;
  x[20] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x437f0000ULL);
  goto L_30844c;
L_30842c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (112))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_30843c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_308594;
L_30844c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 3))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_30843c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1480))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1476))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1484))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1924))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1488))), 4); x[10] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  if ((uint32_t)x[12] != 0) goto L_308480;
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[22] + (1924))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[22] + (1928))), &t, 4); }
L_308480:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1392))), 4); v[2] = (u128)t; }
  v[3] = (u128)(uint64_t)((uint32_t)x[21]);
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[22] + (1768))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1368))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (137))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[9] + (144))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1438))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_30843c;
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_30851c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if (fn) goto L_30842c;
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (1928))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6088))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (44))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (132))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_30842c;
L_30851c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1924))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_30842c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (6000))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1928))), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[14]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[3]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (1928))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1928))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1520))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_30842c;
L_308594:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6040))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_308640;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1336))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (45))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6040))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6040))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1312))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  v[2] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_308628;
  x[19] = 0ULL;
  x[20] = x[23] + (3936);
L_3085f0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (x[19] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1312))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[21] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x700ef0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node5visitEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3085f0;
L_308628:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (6040))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1336))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1336))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (45))), &t, 1); }
L_308640:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (592);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (1367))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1372))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  x[0] = x[29] + (-240);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73278cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Mat4D1Ev
  x[19] = sp + (272);
  x[0] = x[19] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = x[19] + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = x[19] + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = sp + (272);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
L_308684:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-168))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3086cc;
  sp = sp + (752);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_3086c4:;
  x[0] = x[21];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3086cc:;
  abort();
  x[19] = x[0];
  goto L_3087bc;
L_3087bc:;
  x[20] = sp + (272);
  x[0] = x[20] + (72);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = x[20] + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = x[20] + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = sp + (272);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73627cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Vec3D1Ev
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall ss_Player_setFrame(Player *self,int param_1,float param_2)
{
  asm_306a08((uint64_t)(uintptr_t)self, (uint64_t)param_1, 0, 0, 0, 0, 0, 0, lift_f64(lift_fbits(param_2)), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_306a08(0x306a08UL, (void *)&asm_306a08);
