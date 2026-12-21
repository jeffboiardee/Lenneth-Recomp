#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x46ec14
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

static lift_x01 asm_46ec14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (64))), &t, 8); }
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_46ec84;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (52))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (88))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (100))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (148))), &t, 4); }
L_46ec84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[23] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23] + (16)), 8); x[20] = (uint64_t)t; }
  x[23] = x[23] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46ecc4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4dULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x80ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1470))), &t, 2); }
L_46ecc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (198))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (197))), 1); x[22] = (uint64_t)t; }
  x[24] = x[8] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x48ULL);
  x[25] = x[9] + x[10] * x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2e800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = (uint32_t)(0x7e00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (18))), &t, 2); }
  x[8] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (480))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x47800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[21] = x[0];
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (16))), &t, 8); }
  if (fz) goto L_46ed40;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 12));
  goto L_46ed44;
L_46ed40:;
  x[8] = (uint32_t)(0ULL);
L_46ed44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (208))), 8); x[9] = (uint64_t)t; }
  x[10] = x[24] + x[22];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[23] == 0) goto L_46f1a0;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (168))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (168))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[2] = (u128)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 4); x[11] = (uint64_t)t; }
  x[22] = x[9] + (16);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (160))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (160))) + 4), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[3] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (456))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (460))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x10000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + (1);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[28] = x[10] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  goto L_46eea0;
L_46edd8:;
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[14]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffffff00ULL) | (((uint32_t)x[11] << 8) & 0xffffff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffff00ULL) | (((uint32_t)x[15] << 8) & 0xffffff00ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (32))), &t, 2); }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffULL) | (((uint32_t)x[10] >> 0) & 0xffULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffff00ULL) | (((uint32_t)x[15] << 8) & 0xffffff00ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (24))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  x[14] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[12] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[11] + x[9] * x[14];
  x[13] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[28] << 0))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  x[9] = x[13] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[28] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[10] + (48);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[26]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (x[28] << 0))), &t, 8); }
L_46ee90:;
  x[23] = (uint32_t)((uint32_t)x[23] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (14);
  if ((fz || fn != fv)) goto L_46f1a0;
L_46eea0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46ee90;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (13))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (262))), 1); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  x[2] = sp + (48);
  x[8] = (uint32_t)(((uint32_t)x[9] >> 4) & 0x3ULL);
  x[3] = sp + (44);
  x[4] = sp + (40);
  x[0] = x[20];
  x[1] = x[22];
  x[27] = (uint32_t)((uint32_t)x[8] ^ (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6bb8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14GetUVTPageClutEP8CHARDATAP14MOTION_TEXDATAR13pointchar_tagRtS6_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (6))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[27] >> 0) & 1) != 0) goto L_46ef08;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_46ef1c;
L_46ef08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
L_46ef1c:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24] | (uint32_t)x[27]);
  if ((fn == fv)) goto L_46efd4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[13] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (30))), &t, 2); }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_46f00c;
L_46ef60:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_46f00c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[15] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[9] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[14]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 4); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[11] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[14]) : 0);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[15]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 4); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[15]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[10] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[14]) : 0);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (188))), 4); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[12] << 16);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (30))), &t, 2); }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_46f010;
  goto L_46f0e0;
L_46efd4:;
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (5))), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[14] + ((uint64_t)(uint16_t)(uint32_t)x[10] << 0));
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (30))), &t, 2); }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_46ef60;
L_46f00c:;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_46f0e0;
L_46f010:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03f8UL)), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (480))), 4); v[2] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[0] = (u128)t; }
  x[14] = (uint32_t)(0x47800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[14]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[14] = (uint64_t)t; }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[3] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[3])));
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[5]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[14] = (uint32_t)((uint32_t)x[9]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[10] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (12))), &t, 4); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (480))), 4); v[2] = (u128)t; }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[0])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[1])));
  v[2] = lift_fbits((lift_f32(v[4]) / lift_f32(v[2])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (486))), 2); v[4] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[4])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (480))), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (486))), 2); v[4] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((lift_f32(v[3]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (30))), &t, 2); }
L_46f0e0:;
  x[14] = (uint32_t)((uint32_t)x[11]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[12] << 16) & 0xffff0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (49))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (3))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (48))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 1); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[13]);
  if ((uint32_t)x[8] == 0) goto L_46f130;
  if ((uint32_t)x[17] != 0) goto L_46f134;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46f180;
  if ((uint32_t)x[14] == 0) goto L_46f170;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  goto L_46f180;
L_46f130:;
  if ((uint32_t)x[17] == 0) goto L_46f15c;
L_46f134:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
L_46f13c:;
  x[9] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[14]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[9]);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
L_46f15c:;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_46edd8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (486))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
  goto L_46edd8;
L_46f170:;
  x[16] = (uint32_t)((uint32_t)x[16] + (-1));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (28))), &t, 2); }
L_46f180:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46f13c;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  goto L_46f13c;
L_46f1a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_46f308;
  x[21] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (40)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (40);
  if ((uint32_t)x[8] == 0) goto L_46f23c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  x[21] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (36)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (36);
  if ((uint32_t)x[8] == 0) goto L_46f248;
  x[21] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (64)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (64);
  if ((uint32_t)x[8] == 0) goto L_46f250;
  x[21] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (60)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (60);
  if ((uint32_t)x[8] == 0) goto L_46f258;
  x[21] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (88)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (88);
  if ((uint32_t)x[8] == 0) goto L_46f260;
  x[21] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (84)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (84);
  if ((uint32_t)x[8] == 0) goto L_46f268;
  x[21] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (112)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (112);
  if ((uint32_t)x[8] == 0) goto L_46f270;
  x[21] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (108)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (108);
  if ((uint32_t)x[8] == 0) goto L_46f278;
  x[21] = x[19];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (136)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (136);
  if ((uint32_t)x[8] == 0) goto L_46f280;
  x[21] = x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21] + (132)), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (132);
  if ((uint32_t)x[8] != 0) goto L_46f308;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  x[23] = (uint32_t)(0x9ULL);
  goto L_46f284;
L_46f23c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  x[23] = 0ULL;
  goto L_46f284;
L_46f248:;
  x[23] = (uint32_t)(0x1ULL);
  goto L_46f284;
L_46f250:;
  x[23] = (uint32_t)(0x2ULL);
  goto L_46f284;
L_46f258:;
  x[23] = (uint32_t)(0x3ULL);
  goto L_46f284;
L_46f260:;
  x[23] = (uint32_t)(0x4ULL);
  goto L_46f284;
L_46f268:;
  x[23] = (uint32_t)(0x5ULL);
  goto L_46f284;
L_46f270:;
  x[23] = (uint32_t)(0x6ULL);
  goto L_46f284;
L_46f278:;
  x[23] = (uint32_t)(0x7ULL);
  goto L_46f284;
L_46f280:;
  x[23] = (uint32_t)(0x8ULL);
L_46f284:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (152))), 4); v[8] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[0] / (uint32_t)x[9]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[9] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[10] = (uint32_t)(0xcULL);
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[23] = x[24] + x[23] * x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (156))), 4); v[8] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x780000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (28))), &t, 4); }
L_46f308:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3848ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x60300000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (2));
  x[21] = x[0];
  x[23] = 0ULL;
  x[10] = (uint32_t)(0x20002ULL);
  x[24] = (uint32_t)(0xa00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  x[27] = x[11] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  goto L_46f380;
L_46f348:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[28] + (36))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[28] + (36))) + 4), 4); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442cbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15SearchAttribMapEiiiib
  if (x[0] == 0) goto L_46f440;
L_46f370:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (40))), &t, 4); }
L_46f374:;
  x[23] = x[23] + (12);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x78ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_46f474;
L_46f380:;
  x[28] = x[19] + x[23];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_46f374;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (456))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (460))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[11] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[24];
  x[12] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  x[8] = x[12] + x[8] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[26]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[27] << 0))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46f348;
  x[8] = (uint32_t)((uint32_t)x[8] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (44))), &t, 2); }
  goto L_46f348;
L_46f440:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_46f370;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (464))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_46f370;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_46f370;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (468))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_46f370;
  goto L_46f374;
L_46f474:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46f498;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_46f488:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f4a4;
  goto L_46f4ec;
L_46f498:;
  if ((uint32_t)x[8] == 0) goto L_46f4b8;
L_46f49c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_46f4ec;
L_46f4a4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f51c;
  goto L_46f518;
L_46f4b8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46f564;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_46f49c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f4a4;
L_46f4ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_46f504;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 2); }
L_46f504:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46f554;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f51c;
L_46f518:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
L_46f51c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46f56c;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); v[8] = (u128)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_46f554:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46f51c;
  goto L_46f518;
L_46f564:;
  x[8] = (uint32_t)(0xffffULL);
  goto L_46f488;
L_46f56c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_46ec14(0x46ec14UL, (void *)&asm_46ec14);
