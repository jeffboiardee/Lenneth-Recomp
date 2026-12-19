#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN2ss16SsEffectRenderV26reloadEv @ 0x312a60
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

static lift_x01 asm_312a60(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (48))), &t, 8); }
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (88))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[20] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20] + (16)), 8); x[8] = (uint64_t)t; }
  x[20] = x[20] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_312ac4;
  x[8] = x[9];
  goto L_312afc;
L_312ac4:;
  x[21] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_312ae8;
L_312ad0:;
  x[21] = x[21] + (1);
  x[10] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_312afc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_312ad0;
L_312ae8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  goto L_312ad0;
L_312afc:;
  x[10] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (40)), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + (40);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (-32))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[10] + (-16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (8))), &t, 8); }
  x[8] = (uint32_t)(0x42c80000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (104))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(sp), &t, 8); }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[10] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (108))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[10] + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[8] >> 3);
  x[8] = (uint64_t)((int64_t)x[8] >> 1);
  { uint64_t a = (uint64_t)(0ULL), b = (uint64_t)((x[9] >> 62)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (fz) ? (uint64_t)x[8] : (uint64_t)(~0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[22] = x[0];
  x[8] = x[9] - x[8];
  x[2] = (uint64_t)((int64_t)x[8] >> 1);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)(0ULL);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_312d78;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c30UL)), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8ca4d0UL)), 16); v[0] = (u128)t; }
  x[27] = (uint32_t)(0ULL);
  x[28] = 0ULL;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  v[8] = (u128)0x0ULL;
  x[25] = x[9] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8ca000UL);
  goto L_312bdc;
L_312bac:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (136))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[0] = x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (32))), &t, 8); }
L_312bc8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  x[28] = x[28] + (1);
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_312d78;
L_312bdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 3))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_312d28;
  x[0] = (uint32_t)(0x220ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = (uint32_t)(0x1ULL);
  x[23] = x[0];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[0] = x[0] + (32);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (16))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x73232cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4RectC1Ev
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[0] = (u128)t; }
  x[9] = 0xf0000000fULL;
  x[8] = x[23] + (261);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[23] + (124))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (108))), &t, 16); }
  v[0] = ((u128)0xffffffffffffffffULL << 64) | (u128)0xffffffffffffffffULL;
  x[9] = x[23] + (300);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[23] + (72))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (88))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (80))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (132))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((x[23] + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((x[23] + (152))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (188))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (200))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (200))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (9))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((x[23] + (280))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (71))), &t, 8); }
  x[8] = x[23] + (308);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  x[9] = (uint32_t)(0x4650ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[23] + (388);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[23] + (464))), &t, 8); }
  x[9] = (uint32_t)(0x1d95ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[23] + (400))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[23] + (400))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[23] + (432))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (448))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (472))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[23] + (472))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[23] + (496))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (520))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (32))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[24] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (496))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_312cbc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (496))), &t, 4); }
L_312cbc:;
  x[9] = (uint64_t)(((int64_t)(x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (x[9] << 0))), &t, 4); }
  if ((fn == fv)) goto L_312bac;
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((uint32_t)x[9] == 0) goto L_312cfc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 3))), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (44))), 4); x[9] = (uint64_t)(int64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_312cfc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 3))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_312bac;
L_312cfc:;
  x[0] = x[19];
  x[1] = x[23];
  x[2] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x312638UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss16SsEffectRenderV211initEmitterEPNS_15SsEffectEmitterEPNS_12SsEffectNodeE
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_312d54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_312d60;
L_312d28:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_312d44;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
  goto L_312bc8;
L_312d44:;
  x[1] = sp + (32);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3142c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss15SsEffectEmitterENS_9allocatorIS3_EEE21__push_back_slow_pathIS3_EEvOT_
  goto L_312bc8;
L_312d54:;
  x[1] = sp + (32);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3141ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss15SsEffectEmitterENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
L_312d60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (132))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[27] = (uint32_t)((uint32_t)x[27] | (uint32_t)x[8]);
  goto L_312bc8;
L_312d78:;
  x[0] = x[22];
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (112))), &t, 1); }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 8); }
  if (fz) goto L_312ea0;
  x[21] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_312dc4;
L_312da8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[9] = (uint64_t)t; }
  x[21] = x[21] + (1);
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 3)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_312ea0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_312da8;
L_312dc4:;
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (536))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[22] = x[21] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x311b4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss15SsEffectEmitter13precalculate2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (496))), 4); x[10] = (uint64_t)(int64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_312e30;
  x[10] = x[10] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (488))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (108))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (124))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (124))) + 4), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (108))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (124))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (124))) + 4), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (520))), &t, 8); }
  goto L_312e54;
L_312e30:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (488))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (108))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (124))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (124))) + 4), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (520))), &t, 8); }
L_312e54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (48))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[10] + x[22];
  if (fz) goto L_312e78;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = x[8] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (48))), &t, 8); }
  goto L_312e80;
L_312e78:;
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3141ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPN2ss15SsEffectEmitterENS_9allocatorIS3_EEE21__push_back_slow_pathIRKS3_EEvOT_
L_312e80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 3))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (520))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_312da8;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (104))), &t, 8); }
  goto L_312da8;
L_312ea0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (40))) + 8), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3a88UL)), 8); x[8] = (uint64_t)t; }
  x[2] = sp + (32);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3143bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16__sortIRPFbPN2ss15SsEffectEmitterES3_EPS3_EEvT0_S8_T_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_312ef0;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); v[8] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_312ef0:;
  abort();
  x[19] = x[0];
  x[0] = x[23];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall ss_SsEffectRenderV2_reload(SsEffectRenderV2 *self)
{
  asm_312a60((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_312a60(0x312a60UL, (void *)&asm_312a60);
