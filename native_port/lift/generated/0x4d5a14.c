#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN10VirtualPad11setDispCtrlEb @ 0x3d5a14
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

static lift_x01 asm_3d5a14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[20] = (uint32_t)((uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (344))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d5ab4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[22] + (56))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 4), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x43180000ULL);
  x[9] = (uint32_t)(0x43650000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)(0x44340000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
L_3d5ab4:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_3d5b50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (349))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d5b50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (351))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3d6088;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_3d5b10;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[26]), &t, 8); }
L_3d5b10:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee89cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsPushEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3d6088;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (347))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d6088;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2450UL)), 8); x[28] = (uint64_t)t; }
  x[22] = 0ULL;
  x[23] = 0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3d5c30;
  goto L_3d5e88;
L_3d5b50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3d5b84;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (56))), &t, 1); }
L_3d5b84:;
  x[20] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20] + (216)), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (216);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d5bf8;
  x[22] = 0ULL;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (349))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_3d5bc4;
L_3d5ba8:;
  x[22] = (uint32_t)((uint32_t)x[21]);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  if (fc) goto L_3d5bf8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (349))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_3d5ba8;
L_3d5bc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3d6164;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 3))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 8), 8); x[9] = (uint64_t)t; }
  goto L_3d5ba8;
L_3d5bf8:;
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (351))), &t, 1); }
  goto L_3d612c;
L_3d5c04:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
L_3d5c08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5408UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d5cd0;
L_3d5c18:;
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (8);
  if (fz) goto L_3d6088;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d5e88;
L_3d5c30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 2))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3d5c18;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3d5ed0;
L_3d5c4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[24] = (uint64_t)t; }
  if (x[9] != 0) goto L_3d5c98;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[26]), &t, 8); }
L_3d5c98:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor6IsTrigEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3d5c08;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[25]);
  x[8] = (uint32_t)(0x448c0000ULL);
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3d5df4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5408UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[23];
  goto L_3d5e44;
L_3d5cd0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); v[0] = (u128)t; }
  v[8] = (u128)(uint64_t)((uint32_t)x[25]);
  x[8] = (uint32_t)(0x448c0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_3d5d30;
  x[8] = (uint32_t)(0x44400000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3d5f18;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03a0UL)), 8); x[8] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0da8UL)), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x43b40000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3d5f18;
L_3d5d30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (348))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3d5f18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d5e58;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 4), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x43180000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[20] = x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 8); x[28] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[8] = (uint32_t)(0x43650000ULL);
  x[25] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[26] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if (x[28] == 0) goto L_3d5dc8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (72))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[25]));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((sp) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[28]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[28]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (28))), &t, 4); }
L_3d5dc8:;
  x[3] = (uint32_t)(0x46ULL);
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f99a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton14setTouchCircleEiii
  x[28] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[20] = (uint64_t)t; }
  goto L_3d5c18;
L_3d5df4:;
  x[8] = (uint32_t)(0x44400000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5408UL)), 8); x[8] = (uint64_t)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = x[8] + x[23];
  if ((fz || fn != fv)) goto L_3d5c04;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03a0UL)), 8); x[9] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[24]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0da8UL)), 8); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x43b40000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_3d5c04;
L_3d5e44:;
  x[9] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  goto L_3d5c08;
L_3d5e58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[24] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (56))), &t, 1); }
  goto L_3d5c18;
L_3d5e88:;
  x[0] = x[20];
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_3d5c30;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = x[20];
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[26] = (uint64_t)t; }
  goto L_3d5c30;
L_3d5ed0:;
  x[0] = x[20];
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_3d5c4c;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = x[20];
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[26] = (uint64_t)t; }
  goto L_3d5c4c;
L_3d5f18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3d5fbc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (208))) + 4), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0x43180000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)(0x43650000ULL);
  x[21] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[22] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if (x[23] == 0) goto L_3d5fa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((sp) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[23]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[23]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (28))), &t, 4); }
L_3d5fa4:;
  x[3] = (uint32_t)(0x46ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f99a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton14setTouchCircleEiii
  goto L_3d6080;
L_3d5fbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44340000ULL);
  v[9] = (u128)(uint64_t)((uint32_t)x[24]);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[0] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[20] = (uint64_t)t; }
  x[22] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[8])));
  x[21] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[9])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[24] = (uint64_t)t; }
  if (x[24] == 0) goto L_3d6050;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((sp) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((sp) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[24]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[24]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (28))), &t, 4); }
L_3d6050:;
  x[3] = (uint32_t)(0x46ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f99a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton14setTouchCircleEiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (56))), &t, 1); }
L_3d6080:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (351))), &t, 1); }
L_3d6088:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3d60a0;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (368))), &t, 4); }
  goto L_3d6128;
L_3d60a0:;
  x[20] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20] + (216)), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (216);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3d6128;
  x[23] = 0ULL;
  x[21] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)(0x101ULL);
  goto L_3d60e0;
L_3d60c4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
L_3d60c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 8), 8); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[21]);
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3d6128;
L_3d60e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3d60c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (242))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_3d60c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (216))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3d6164;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 3))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (9))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_3d60c4;
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[8] + (5))), &t, 2); }
  goto L_3d60c8;
L_3d6128:;
  x[8] = (uint32_t)(0x1ULL);
L_3d612c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (346))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3d616c;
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
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_3d6164:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3d616c:;
  abort();
  goto L_3d6174;
L_3d6174:;
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  (void)0;  // __cxa_guard_abort
  x[0] = x[19];
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3d5a14(0x3d5a14UL, (void *)&asm_3d5a14);
