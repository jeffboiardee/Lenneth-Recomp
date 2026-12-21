#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Camera_Control2v @ 0x53b69c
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

static lift_x01 asm_53b69c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b30ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0fULL);
  x[9] = x[8] + x[9];
  if ((uint32_t)x[10] == 0) goto L_53b710;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (7984))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (7968))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x280ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6856))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6888))), &t, 4); }
  x[11] = (uint32_t)(0x64ULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)(0x8889ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 5));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (7988))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6868))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6892))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6852))), &t, 2); }
L_53b710:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_53b9c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (280))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_53b9c0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6736))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fz || fn != fv)) goto L_53b740;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b754;
  x[11] = (uint32_t)(0x200ULL);
  goto L_53b778;
L_53b740:;
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b7a0;
  x[11] = (uint32_t)(0x200ULL);
  goto L_53b7c4;
L_53b754:;
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] << 7);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 36);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53b778:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6904))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x14ULL);
  x[14] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[13]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  goto L_53b7ec;
L_53b7a0:;
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] << 7);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 36);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53b7c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6904))), 4); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0xffffffffffffffe8ULL);
  x[15] = (uint32_t)(0xffffffffffffffd0ULL);
  x[13] = (uint32_t)(-(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(-(uint32_t)x[11]));
L_53b7ec:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6904))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53b818;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6904))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4d8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b840;
L_53b804:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2cfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b854;
  x[9] = (uint32_t)(0xb400ULL);
  x[10] = (uint32_t)(0x2d0ULL);
  goto L_53b84c;
L_53b818:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6888))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6888))), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6856))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4d8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b804;
L_53b840:;
  x[9] = (uint32_t)(0x3600ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[10] = (uint32_t)(0x4d8ULL);
L_53b84c:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6856))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6888))), &t, 4); }
L_53b854:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6728))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x280ULL);
  x[11] = (uint32_t)(0x64ULL);
  x[12] = (uint32_t)(0x8889ULL);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x88880000ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[11] = x[9] >> 32;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6868))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 5));
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fz || fn != fv)) goto L_53b8a0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x12cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b8b4;
  x[11] = (uint32_t)(0x280ULL);
  goto L_53b8d4;
L_53b8a0:;
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x12cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b900;
  x[11] = (uint32_t)(0x280ULL);
  goto L_53b920;
L_53b8b4:;
  x[12] = (uint32_t)(0x81b5ULL);
  x[11] = (uint32_t)((uint32_t)x[10] << 9);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x1b4e0000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53b8d4:;
  x[12] = (uint32_t)(0xaaabULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6908))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[14] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 34);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  goto L_53b94c;
L_53b900:;
  x[12] = (uint32_t)(0x81b5ULL);
  x[11] = (uint32_t)((uint32_t)x[10] << 9);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x1b4e0000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53b920:;
  x[13] = (uint32_t)(0x5555ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0xd5550000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6908))), 4); x[14] = (uint64_t)t; }
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[15] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 34);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[12] = (uint32_t)(-(uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)(-(uint32_t)x[11]));
L_53b94c:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6908))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53b980;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6908))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b9a8;
L_53b96c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53b9b8;
  x[9] = (uint32_t)(0xffffffffffffc800ULL);
  x[10] = (uint32_t)(0xffffffffffffff20ULL);
  goto L_53b9b0;
L_53b980:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6892))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6892))), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6868))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53b96c;
L_53b9a8:;
  x[9] = (uint32_t)(0x3000ULL);
  x[10] = (uint32_t)(0xc0ULL);
L_53b9b0:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6868))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6892))), &t, 4); }
L_53b9b8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_53b9c4;
L_53b9c0:;
  return lift_x01{x[0], x[1]};
L_53b9c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53baf4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6730))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6852))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fz || fn != fv)) goto L_53b9f0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x50ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53ba04;
  x[11] = (uint32_t)(0x180ULL);
  goto L_53ba24;
L_53b9f0:;
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53ba4c;
  x[11] = (uint32_t)(0x180ULL);
  goto L_53ba6c;
L_53ba04:;
  x[12] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)((uint32_t)x[10] << 8);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 37);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53ba24:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6916))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x18ULL);
  x[14] = (uint32_t)(0x30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[13]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  goto L_53ba94;
L_53ba4c:;
  x[12] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)((uint32_t)x[10] << 8);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 36);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53ba6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6916))), 4); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0xfffffffffffffff0ULL);
  x[15] = (uint32_t)(0xffffffffffffffe0ULL);
  x[13] = (uint32_t)(-(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(-(uint32_t)x[11]));
L_53ba94:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6916))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53baa8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6916))), &t, 4); }
  goto L_53bac8;
L_53baa8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6900))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6900))), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6852))), &t, 2); }
L_53bac8:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1f5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53bae8;
  x[9] = (uint32_t)(0x1f4ULL);
  x[10] = (uint32_t)(0x7d00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6852))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6900))), &t, 4); }
  goto L_53baf4;
L_53bae8:;
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_53baf4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6852))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6900))), &t, 4); }
L_53baf4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6732))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  x[11] = (uint32_t)((uint32_t)x[10] + (-160));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fz || fn != fv)) goto L_53bb1c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53bb30;
  x[11] = (uint32_t)(0x140ULL);
  goto L_53bb54;
L_53bb1c:;
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53bb7c;
  x[11] = (uint32_t)(0xfffffffffffffec0ULL);
  goto L_53bba4;
L_53bb30:;
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 36);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (128));
L_53bb54:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6912))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xcULL);
  x[14] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[13]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  goto L_53bbc8;
L_53bb7c:;
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)(0x851fULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 39);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[12] = (uint32_t)(0xffffffffffffff80ULL);
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
L_53bba4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6912))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x5ULL);
  x[14] = (uint32_t)(0xaULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[13]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
L_53bbc8:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6912))), &t, 4); }
  if ((!fz && fn == fv)) goto L_53bbf8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6912))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53bc20;
L_53bbe8:;
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_53b9c0;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6880))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (6896))), &t, 4); }
  return lift_x01{x[0], x[1]};
L_53bbf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6896))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6896))), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6880))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53bbe8;
L_53bc20:;
  x[9] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x2000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6880))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6896))), &t, 4); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53b69c(0x53b69cUL, (void *)&asm_53b69c);
