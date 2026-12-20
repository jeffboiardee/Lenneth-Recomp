#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field16ValkyrieHaveHandEP10ACTIONDATA @ 0x44b204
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

static lift_x01 asm_44b204(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[19] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_44b25c;
  x[11] = (uint32_t)((uint32_t)x[11] | 0x1ULL);
  x[8] = (uint32_t)(0xffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 1); }
L_44b25c:;
  if ((((uint32_t)x[11] >> 4) & 1) != 0) goto L_44b470;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b470;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_44b470;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 1); }
  x[14] = (uint32_t)(0xffULL);
  x[11] = x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (208)), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + (208);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902fc0UL)), 8); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (14))), 2); x[15] = (uint64_t)(int64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (50))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (244))), 8); v[1] = (u128)t; }
  x[14] = (uint32_t)(0xaf8bULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x8af80000ULL);
  x[16] = (uint32_t)((uint32_t)x[16] >> 3);
  v[0] = (v[1] & v[0]) & (u128)0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[12] + (244))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (248))), 4); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[14]);
  x[16] = (uint32_t)(0xfffffffffffff3f1ULL);
  x[10] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (197))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (37))), &t, 1); }
  x[9] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (244))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (244))) + 4), 4); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[14] | 0xcULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[12] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[12] + (244))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (197))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (197))), &t, 1); }
  x[12] = x[13] + x[15];
  x[11] = (uint32_t)(0x7fffULL);
  x[13] = (uint64_t)&LIFT_DATA_AT(0x903286UL);
  goto L_44b328;
L_44b31c:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44b3d4;
L_44b328:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[10] << 1))), 2); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[16] = (uint64_t)t; }
  x[15] = x[16] + (x[14] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 2); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_44b31c;
  x[15] = x[15] + (8);
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[17] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)(0ULL);
  x[16] = x[16] + x[17];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (10))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] != 0) goto L_44b374;
L_44b354:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 2); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[0] = (uint64_t)(int64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = x[16] + x[0];
  if (fc) goto L_44b31c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (10))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_44b354;
L_44b374:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_44b354;
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (12))), 2); x[17] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (14))), 2); x[0] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (5))), 1); x[2] = (uint64_t)t; }
  x[1] = x[16] + x[17];
  x[17] = x[16] + x[0];
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_44b3b4;
  x[1] = (uint32_t)(-(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[17] + (5))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[17] + (2))), &t, 2); }
  goto L_44b3b8;
L_44b3b4:;
  x[0] = (uint32_t)((uint32_t)x[1] & 0xffffULL);
L_44b3b8:;
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[0] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_44b354;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[0]);
  goto L_44b354;
L_44b3d4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x3b800000ULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  v[1] = (u128)(uint64_t)((uint32_t)x[12]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  if ((uint32_t)x[10] == 0) goto L_44b40c;
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  goto L_44b41c;
L_44b40c:;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
L_44b41c:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-8));
  x[0] = sp + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44c1b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CheckRoofAttribEP11rectint_tag
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_44b46c;
  x[11] = (uint32_t)((uint32_t)x[11] | 0xffffff80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 1); }
L_44b46c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[19] = (uint64_t)t; }
L_44b470:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[11]);
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_44b4dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b4dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_44b4dc;
  x[8] = (uint32_t)((uint32_t)x[11] & 0x7fULL);
  x[1] = (uint32_t)(0x34ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[21] = x[19] + (280);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a7380UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field6SetSelEP8CHARDATAi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x35ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (34))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a7380UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field6SetSelEP8CHARDATAi
L_44b4dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac29a8UL)), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 28) & 1) == 0) goto L_44b510;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] & 0x8ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  if ((uint32_t)x[9] == 0) goto L_44b584;
L_44b510:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xefffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[20]), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (472))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_44b568;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = x[9] << (x[8] & 63);
  x[9] = 0x554000000000000ULL;
  { uint64_t r = (uint64_t)(x[8]) & (uint64_t)(x[9]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_44b568;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
L_44b568:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (236))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffff7ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (248))), &t, 4); }
L_44b584:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_44b5cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_44b5e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_44b5bc;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[20]), &t, 8); }
L_44b5bc:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323518UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase17setIsLockCampModeEb
  goto L_44b7b8;
L_44b5cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xefffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  goto L_44b7b8;
L_44b5e0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_44b600;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b600;
  x[8] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (176))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
L_44b600:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b69c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_44b69c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_44b69c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902fc8UL)), 8); v[1] = (u128)t; }
  x[9] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[20]), &t, 8); }
  v[0] = (v[0] | v[1]) & (u128)0xffffffffffffffffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xc42a0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (176))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (248))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x5ccULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1288))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x400ULL);
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (248))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (236))), &t, 4); }
L_44b69c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44b6bc;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (262))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (262))), &t, 1); }
L_44b6bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b6e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (244))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (197))), &t, 1); }
L_44b6e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_44b7b8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_44b7b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_44b7b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (208))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); v[0] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[9] = x[8] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + x[12];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (5))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  v[2] = lift_fbits(-(lift_f32(v[1])));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[1] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[2]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[2] >> (32 * 0)) << 32);
  v[0] = lift_vf(2, v[0], v[1], 2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_vf1(2, v[0], 2);
  if (fz) goto L_44b770;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b7a4;
L_44b770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (152))), 8); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_vf1(0, v[0], 2);
  x[0] = x[21];
  v[0] = lift_vf(3, v[0], v[1], 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffbULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (160))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43e8a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11AttribCheckEP8CHARDATA
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (244))), &t, 4); }
  goto L_44b7b8;
L_44b7a4:;
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[21] + (152))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[21] + (152))) + 4), &t, 4); }
L_44b7b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44b7e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[25] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_44b7e4:;
  abort();
  x[20] = x[0];
  x[0] = x[19];
  lift_delete((void *)x[0]);
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_44b204(0x44b204UL, (void *)&asm_44b204);
