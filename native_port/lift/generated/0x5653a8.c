#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field8TuruProcEP10ACTIONDATA @ 0x4653a8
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

static lift_x01 asm_4653a8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_46540c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x46ULL);
  x[3] = (uint32_t)((uint32_t)x[9] >> 16);
  x[0] = (uint32_t)((uint32_t)x[10] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[2] = (uint32_t)((uint32_t)x[9] + (-12));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (91))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (76))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (78))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48caacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBlockDataEttssh
L_46540c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[23] = x[9] + (6);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  x[10] = (uint32_t)(0x7e00ULL);
  x[11] = (uint32_t)(0x15ULL);
  x[8] = x[8] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (91))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] == 0) goto L_4656a4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_465470;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (82))), &t, 2); }
L_465470:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_465484;
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (84))), &t, 2); }
L_465484:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_465498;
  x[8] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (88))), &t, 2); }
L_465498:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(0x26ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (40))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x48ULL);
  x[9] = x[22] + x[23] * x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = (u128)(uint64_t)(0xc1900000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[10] = (uint32_t)((uint32_t)x[12] + (36));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9] + (28)), 4); v[1] = (u128)t; }
  x[9] = x[9] + (28);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[8] == 0) goto L_465564;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (30))), &t, 2); }
L_465564:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[22] + x[23] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (48)), 4); v[0] = (u128)t; }
  x[8] = x[8] + (48);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4660c4;
  x[13] = (uint32_t)(0x47800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_465a50;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 1));
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] << 16);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[1] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[4]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[3] = (u128)(uint64_t)(0xc1800000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[4]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  goto L_465a54;
L_4656a4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 2); x[8] = (uint64_t)t; }
  x[0] = sp + (16);
  x[1] = sp + (8);
  x[2] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (-12));
  x[8] = (uint32_t)((uint32_t)x[8] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (18))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (240));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (22))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4437c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CheckAttackRectEPK8PS1_RECTPS0_b
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_465744;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (91))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (10))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (8))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x66ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffcULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (10))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (25))), 1); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1000100ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (82))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xefULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xe8ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (86))), &t, 2); }
  x[8] = (uint32_t)(0xb4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48cddcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15DeleteBlockDataEi
L_465744:;
  x[8] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 1); }
  x[9] = (uint32_t)(0x26ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 2); }
  x[8] = (uint32_t)(0xf002ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 2); }
  x[9] = (uint32_t)(0xf026ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 2); }
  x[8] = (uint32_t)(0x48ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 2); v[0] = (u128)t; }
  x[8] = x[22] + x[23] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = (u128)(uint64_t)(0xc1900000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[11] = (uint32_t)((uint32_t)x[12] + (36));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[10] + (240));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (48)), 4); v[0] = (u128)t; }
  x[8] = x[8] + (48);
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4660c4;
  x[13] = (uint32_t)(0x47800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[13]);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_465900;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 1));
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] << 16);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[1] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[4]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[3]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[3] = (u128)(uint64_t)(0xc1800000ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[4]) / lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_465900:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[9] = x[13] + x[9] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1016))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[10] = x[13] + x[10] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1016))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9];
  x[13] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[8]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (1016))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (28))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (30))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (80))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1016))), 8); x[12] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1016))), 8); x[11] = (uint64_t)t; }
  x[12] = x[9] + (96);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[10] + (1016))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[13] + (-2));
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (128))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (96))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (984))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[9] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (984))), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (144);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (984))), &t, 8); }
  goto L_4660c4;
L_465a50:;
  x[10] = (uint32_t)(0ULL);
L_465a54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[14] = (uint64_t)t; }
  x[16] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[12]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[17] = (uint64_t)t; }
  x[12] = x[13] + x[12] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1016))), 8); x[12] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[15]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  x[15] = x[13] + x[14] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1016))), 8); x[16] = (uint64_t)t; }
  x[0] = x[12];
  x[17] = x[12] + (48);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[11]), &t, 8); }
  x[0] = (x[0] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[15] + (1016))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  x[16] = (uint32_t)(0x43700000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[16]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 2); x[0] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[0] == 0) goto L_465b34;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xf000ULL);
  x[1] = (uint32_t)((uint32_t)x[2] - ((uint32_t)x[1] << 8));
  x[0] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  x[0] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
L_465b34:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x47800000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[0]);
  x[15] = x[15] + (1016);
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  if (fz) goto L_465bc8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[0] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[16] << 16);
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_465bc8:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[17] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[17] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(x[17]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (48))), 8); x[0] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)(0xc0000000ULL);
  x[16] = (x[16] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[12] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[0] = (uint64_t)t; }
  x[16] = x[12] + (96);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[11]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[15]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  x[17] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[17]) : (uint64_t)(uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 2); x[0] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[0] == 0) goto L_465c80;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[0] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  x[0] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (30))), &t, 2); }
L_465c80:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  x[0] = (uint32_t)(0x47800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[0]);
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_465d0c;
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[2] = lift_fbits((lift_f32(v[3]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[17] = (uint64_t)t; }
  v[2] = lift_fbits((lift_f32(v[3]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[2] = lift_fbits((lift_f32(v[3]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[2] = lift_fbits((lift_f32(v[3]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_465d0c:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(x[16]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (96))), 8); x[0] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[12] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[0] = (uint64_t)t; }
  x[17] = x[12] + (144);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[11]), &t, 8); }
  x[16] = (x[16] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[15]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[16] = (uint64_t)t; }
  x[0] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[3] = (u128)t; }
  x[16] = (uint32_t)(0x43700000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[16]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[4])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 2); x[0] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[0] == 0) goto L_465dac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xf000ULL);
  x[1] = (uint32_t)((uint32_t)x[2] - ((uint32_t)x[1] << 8));
  x[0] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[0]) : 0);
  x[0] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
L_465dac:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x47800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[0]);
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_465e38;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[0] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[16] << 16);
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_465e38:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[17] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[17] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(x[17]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (144))), 8); x[0] = (uint64_t)t; }
  v[3] = (u128)(uint64_t)(0xc0800000ULL);
  x[16] = (x[16] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[12] + (144))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[0] = (uint64_t)t; }
  x[16] = x[12] + (192);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[11]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[0] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[15]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 2); x[17] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[17] == 0) goto L_465ec8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] << 8);
  x[17] = (uint32_t)(((uint32_t)x[17]) ? (uint64_t)((int32_t)(uint32_t)x[0] / (int32_t)(uint32_t)x[17]) : 0);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (14))), &t, 2); }
L_465ec8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[17] = (uint32_t)(0x47800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[17]);
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_465f54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 2); x[17] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[15] << 16);
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_465f54:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[2] = (u128)t; }
  x[15] = (uint32_t)(0xa00ULL);
  x[14] = x[13] + x[14] * x[15];
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(x[16]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (984))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (192))), 8); x[15] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)(0xc0c00000ULL);
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (192))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (984))), 8); x[15] = (uint64_t)t; }
  x[13] = x[12] + (240);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[11]), &t, 8); }
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[14] + (984))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 1); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[3] = (u128)t; }
  x[9] = (uint32_t)(0x43700000ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[9] == 0) goto L_466000;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (86))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)(0xf000ULL);
  x[16] = (uint32_t)((uint32_t)x[17] - ((uint32_t)x[16] << 8));
  x[9] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[9]) : 0);
  x[9] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (30))), &t, 2); }
L_466000:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x47800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[9] = x[14] + (984);
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_466090;
  x[14] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[14] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (30))), 2); x[14] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[10]);
  x[14] = (uint32_t)((uint32_t)x[14] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 16);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_466090:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (240))), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[12] + (240))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[10] = x[12] + (288);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
L_4660c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4660ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_4660ec:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4653a8(0x4653a8UL, (void *)&asm_4653a8);
