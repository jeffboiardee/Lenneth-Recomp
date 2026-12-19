#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN2ss6Player12getPartStateERNS_12ResluteStateEPKci @ 0x309058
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

static lift_x01 asm_309058(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (1304))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_3090d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (1348))), 4); v[0] = (u128)t; }
  x[24] = (uint32_t)((uint32_t)x[3]);
  x[22] = x[2];
  x[19] = x[0];
  x[21] = x[1];
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if (fz) goto L_3090dc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3090e0;
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x306a08UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player8setFrameEif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1304))), 8); x[8] = (uint64_t)t; }
  goto L_3090e0;
L_3090d4:;
  x[0] = (uint32_t)(0ULL);
  goto L_30946c;
L_3090dc:;
  x[24] = (uint32_t)((uint32_t)x[9]);
L_3090e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[27] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_309144;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1248))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (4))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 8); x[24] = (uint64_t)t; }
  x[28] = 0ULL;
  x[23] = x[19] + (3936);
  x[20] = (uint32_t)(0x1cULL);
  x[25] = x[24] + x[8];
L_309114:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[28] << 2))), 4); x[26] = (uint64_t)(int64_t)t; }
  x[1] = x[22];
  x[8] = x[26] * x[20];
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (x[8] << 0))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[0] = x[24] + x[8];
  x[0] = (uint64_t)(strcmp((const char *)x[0], (const char *)x[1]));  // libc
  if ((uint32_t)x[0] == 0) goto L_30914c;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_309114;
  x[20] = (uint32_t)(0ULL);
  goto L_309440;
L_309144:;
  x[20] = (uint32_t)(0ULL);
  goto L_309448;
L_30914c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[26] << 3))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (168))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0]) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0]) + 4), 4); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1280))), 4); v[11] = (u128)t; }
  v[8] = v[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1344))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1300))), 4); v[1] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[8]) * lift_f32(v[11])));
  x[9] = (uint32_t)(0x1cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1348))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1328))), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[10]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[21] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1332))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[9]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (12))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1360))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1364))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1368))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1372))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1376))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1380))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1384))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1388))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1392))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1396))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1400))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (56))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1396))), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[3]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1400))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1404))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1408))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1412))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1416))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1420))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (84))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1424))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (88))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1428))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (92))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1432))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (96))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1436))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (100))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1437))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (101))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1438))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (102))), &t, 1); }
  x[8] = x[25] + x[26] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (104))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (108))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (112))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[1] = x[24] + x[8];
  x[0] = sp + (16);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  x[9] = x[24] >> 1;
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_309430;
  x[10] = 0x3092fcULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8c9438UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c9438UL);
  switch (x[10]) { case 0x3092fcULL: goto L_3092fc; case 0x309308ULL: goto L_309308; case 0x309338ULL: goto L_309338; case 0x309384ULL: goto L_309384; case 0x3093bcULL: goto L_3093bc; case 0x309430ULL: goto L_309430; default: abort(); }  // jump table
L_3092fc:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (116))), &t, 4); }
  if ((((uint32_t)x[24] >> 0) & 1) != 0) goto L_309434;
  goto L_30943c;
L_309308:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (16);
  x[9] = x[9] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[2] = (uint32_t)(0x3ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c94b6UL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] != 0) goto L_309430;
  x[8] = (uint32_t)(0x1ULL);
  goto L_3093b0;
L_309338:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (16);
  x[9] = x[9] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6c42ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x65750000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_309368;
  x[9] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (116))), &t, 4); }
L_309368:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7247ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x79610000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_309430;
  x[8] = (uint32_t)(0x7ULL);
  goto L_3093b0;
L_309384:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (16);
  x[9] = x[9] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[0] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c94c8UL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] != 0) goto L_309430;
  x[8] = (uint32_t)(0x4ULL);
L_3093b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (116))), &t, 4); }
  if ((((uint32_t)x[24] >> 0) & 1) != 0) goto L_309434;
  goto L_30943c;
L_3093bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (16);
  x[9] = x[9] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[22] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[2] = (uint32_t)(0x6ULL);
  x[0] = x[22];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c94baUL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] != 0) goto L_3093f0;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (116))), &t, 4); }
L_3093f0:;
  x[2] = (uint32_t)(0x6ULL);
  x[0] = x[22];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c94c1UL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] != 0) goto L_309410;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (116))), &t, 4); }
L_309410:;
  x[2] = (uint32_t)(0x6ULL);
  x[0] = x[22];
  x[20] = (uint32_t)(0x6ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8c94d3UL);
  x[0] = (uint64_t)(memcmp((const void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  if ((uint32_t)x[0] != 0) goto L_309430;
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (116))), &t, 4); }
L_309430:;
  if ((((uint32_t)x[24] >> 0) & 1) == 0) goto L_30943c;
L_309434:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_30943c:;
  x[20] = (uint32_t)(0x1ULL);
L_309440:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[24] = (uint64_t)t; }
L_309448:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (1348))), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_309464;
  v[0] = (u128)(uint64_t)(0ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x306a08UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player8setFrameEif
L_309464:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_30946c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3094a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_3094a4:;
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
unsigned long __thiscall ss_Player_getPartState(Player *self,ResluteState *param_1,char *param_2,int param_3)
{
  return (unsigned long)asm_309058((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_309058(0x309058UL, (void *)&asm_309058);
