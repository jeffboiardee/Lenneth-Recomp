#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp10ScrollBarWEP10ACTIONDATA @ 0x42ef74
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

static lift_x01 asm_42ef74(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[10] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5800UL)), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (30))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42efd4;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_42efdc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint64_t)t; }
  goto L_42effc;
L_42efd4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_42f798;
L_42efdc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42effc;
  x[9] = (uint32_t)((uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (22))), &t, 2); }
L_42effc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
  goto L_42f7d0;
L_42f00c:;
  x[20] = (uint32_t)(0x7ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[12] = (uint64_t)t; }
  x[20] = (x[20] & ~0x7f8ULL) | ((x[10] << 3) & 0x7f8ULL);
  x[13] = x[14] + (x[10] << 2);
  x[15] = x[14];
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); x[11] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (-32));
  x[11] = x[11] << 2;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[11] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[24] = (uint32_t)(0xd2b4ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[25] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x7fc40000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (20))), &t, 4); }
  x[21] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((sp + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((sp + (4))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[22] << 16);
  x[9] = (uint32_t)((uint32_t)x[24] + (16));
  x[12] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[21] + (16));
  x[27] = (uint32_t)((uint32_t)x[23] + (131072));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x60000ULL);
  x[10] = (uint32_t)(0x8080ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[27]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x64800000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[11] >> 0) & 0xffffULL));
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[14] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[28] = x[20] << 3;
  x[26] = (uint32_t)((uint32_t)x[27]);
  x[8] = x[10] + x[8] * x[11];
  x[13] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0xd2ccULL);
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[13] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (12))), &t, 4); }
  x[25] = (uint32_t)((uint32_t)x[11] + (16));
  x[11] = x[9];
  x[26] = (uint32_t)(((uint32_t)x[26] & ~0xffffULL) | (((uint32_t)x[25] >> 0) & 0xffffULL));
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (40))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (24))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[24]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xd2b4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[15] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x7fc40000ULL);
  x[14] = (uint32_t)(0x2cULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
  x[10] = (uint32_t)((uint32_t)x[23] + (524288));
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[21] + (20));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffffULL) | (((uint32_t)x[12] >> 0) & 0xffffULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[12] >> 0) & 0xffffULL));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[11] = (uint32_t)(0xd8c8ULL);
  x[9] = (uint32_t)((uint32_t)x[12] >> 4);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[8] >> 6) & 0xfULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffULL) | (((uint32_t)x[25] >> 0) & 0xffffULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (32))), &t, 2); }
  x[11] = (uint32_t)(0xd8ccULL);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0x1f0000ULL) | (((uint32_t)x[9] << 16) & 0x1f0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[0] + (20))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[20] = x[0];
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[1] = sp + (32);
  x[27] = (uint32_t)(0xa00ULL);
  x[8] = x[25] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[26] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = x[25] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[9] = (uint64_t)t; }
  x[10] = x[26];
  x[21] = x[26] + (48);
  x[0] = x[21];
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbae8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu12SetTexWindowEP7DR_TWINP8PS1_RECT
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (48))), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[23] + (196608));
  x[8] = x[25] + x[8] * x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (12))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (12))) + 4), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (12))), &t, 4); }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[23] + (458752));
  x[13] = (uint32_t)((uint32_t)x[13] + (20));
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[26] + (48))), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffffULL) | (((uint32_t)x[13] >> 0) & 0xffffULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffffULL) | (((uint32_t)x[13] >> 0) & 0xffffULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffffULL) | (((uint32_t)x[15] >> 0) & 0xffffULL));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffffULL) | (((uint32_t)x[15] >> 0) & 0xffffULL));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  x[15] = x[15] + (16);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (369))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (368))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (370))), 1); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x7fc60000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (16))), &t, 4); }
  x[13] = x[15] | 0x3ULL;
  x[15] = (uint32_t)((uint32_t)x[16] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  x[15] = (uint32_t)((uint32_t)x[15] + (16384));
  x[11] = (uint32_t)((uint32_t)x[11] << 16);
  x[8] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] + (4194304));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 4); }
  x[8] = (uint32_t)(0x2cULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[8] = (uint64_t)t; }
  x[15] = (uint32_t)(0x400ULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (252));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[16] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[1] = sp + (32);
  x[23] = x[22];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[16]), 4); x[16] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (32))), &t, 2); }
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffULL) | (((uint32_t)x[13] >> 0) & 0xffULL));
  x[9] = (uint32_t)((uint32_t)x[16] >> 4);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[8] >> 6) & 0xfULL));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x1f0000ULL) | (((uint32_t)x[9] << 16) & 0x1f0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[20] + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[20] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[20] + (24))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  x[12] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902368UL)), 8); v[0] = (u128)t; }
  x[8] = x[25] + x[8] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[10] = (uint64_t)t; }
  x[9] = x[21];
  x[20] = x[21] + (48);
  x[0] = x[20];
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[22] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (32))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbae8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu12SetTexWindowEP7DR_TWINP8PS1_RECT
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[21] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[21] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (16);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[24]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[9] = (uint32_t)(0xcULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xa0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[16] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x64800000ULL);
  x[17] = (uint32_t)((uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[21] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  x[9] = (uint32_t)(0x7fc4ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] << 2;
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42f4c4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_42f4c4;
  x[8] = (uint32_t)(0x8cULL);
  goto L_42f4c8;
L_42f4c4:;
  x[8] = (uint32_t)(0x80ULL);
L_42f4c8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 1); }
  x[8] = (uint32_t)(0xd5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (17))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[23] = (uint64_t)t; }
  x[13] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = x[25] + x[9] * x[11];
  x[9] = x[9] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[13] = x[8];
  x[11] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-9));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[12] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (29))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (26))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[12] = x[12] << 2;
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (x[12] << 0))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_42f598;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 5) & 1) != 0) goto L_42f598;
  x[10] = (uint32_t)(0xa4ULL);
  goto L_42f59c;
L_42f598:;
  x[10] = (uint32_t)(0x98ULL);
L_42f59c:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 1); }
  x[10] = (uint32_t)(0xd2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (17))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x4ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x60000ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[11]), &t, 16); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (262144));
  x[20] = (uint32_t)((uint32_t)x[17] + (-12));
  x[22] = (uint32_t)((uint32_t)x[17]);
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[12] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[24]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = (uint32_t)((uint32_t)x[17] + (12));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  x[11] = (uint32_t)(0xd2b0ULL);
  x[10] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (64))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (72);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xd2c0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (88))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (72))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[12] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (96);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xd2b4ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x7fc40000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[9] = (uint32_t)(0x2cULL);
  x[8] = x[8] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[22] + (16));
  x[9] = (uint32_t)(0xd2bcULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xdcb4ULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[13] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 2); }
  x[8] = (uint32_t)(0xdcbcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xfULL) | (((uint32_t)x[10] >> 6) & 0xfULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x1f0000ULL) | (((uint32_t)x[11] << 16) & 0x1f0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + (655360));
  x[10] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | (((uint32_t)x[21] << 16) & 0xffff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0] + (32))), 16); v[2] = (u128)t; }
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (32))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[12] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[24]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 8); }
L_42f798:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_42f7c8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_42f7c8:;
  abort();
L_42f7d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (3368))), 8); x[14] = (uint64_t)t; }
  goto L_42f00c;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_42ef74(0x42ef74UL, (void *)&asm_42ef74);
