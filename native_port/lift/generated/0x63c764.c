#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16DrawValkyriePolyii @ 0x53c764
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

static lift_x01 asm_53c764(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  if (!fz) goto L_53c7c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53c7c4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_53c7d4;
  x[8] = 0ULL;
  goto L_53c808;
L_53c7c4:;
  x[8] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c830;
  goto L_53c8b4;
L_53c7d4:;
  x[8] = x[9] & 0xfffffffffffffffcULL;
  x[12] = sp + (128);
  x[11] = x[10] + (1744);
  x[12] = x[12] + (16);
  x[13] = x[8];
L_53c7e8:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (-16))) + 16), 16); v[1] = (u128)t; }
  x[11] = x[11] + (32);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[12] + (-16))) + 16), &t, 16); }
  x[12] = x[12] + (32);
  if (!fz) goto L_53c7e8;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c828;
L_53c808:;
  x[10] = x[10] + (1728);
  x[11] = sp + (128);
L_53c810:;
  x[12] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[13] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 8); }
  if ((fn != fv)) goto L_53c810;
L_53c828:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c8b4;
L_53c830:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53c8b4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[8]);
  if (fc) goto L_53c858;
  x[10] = 0ULL;
  x[8] = x[13];
  goto L_53c894;
L_53c858:;
  x[10] = x[9] & 0xfffffffffffffffcULL;
  x[14] = sp + (128);
  x[8] = x[10] + x[13];
  x[13] = x[14] + (x[13] << 3);
  x[12] = x[11] + (1776);
  x[13] = x[13] + (16);
  x[14] = x[10];
L_53c874:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 16), 16); v[1] = (u128)t; }
  x[12] = x[12] + (32);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[13] + (-16))) + 16), &t, 16); }
  x[13] = x[13] + (32);
  if (!fz) goto L_53c874;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c8b4;
L_53c894:;
  x[11] = x[11] + (1760);
  x[12] = sp + (128);
L_53c89c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[13] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (x[8] << 3))), &t, 8); }
  x[8] = x[8] + (1);
  if ((fn != fv)) goto L_53c89c;
L_53c8b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_53c924;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8]);
  if ((fc && !fz)) goto L_53c8d0;
  x[11] = 0ULL;
  goto L_53c910;
L_53c8d0:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[0] = (u128)t; }
  x[11] = x[9] & 0xfffffff8ULL;
  x[12] = sp + (96);
  x[12] = x[12] + (16);
  v[1] = ((u128)0x400000004ULL << 64) | 0x400000004ULL;
  v[2] = ((u128)0x800000008ULL << 64) | 0x800000008ULL;
  x[13] = x[11];
L_53c8f0:;
  v[3] = lift_vi(0, v[0], v[1], 32, 4);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[12] + (-16))) + 16), &t, 16); }
  v[0] = lift_vi(0, v[0], v[2], 32, 4);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[12] = x[12] + (32);
  if (!fz) goto L_53c8f0;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c924;
L_53c910:;
  x[12] = sp + (96);
L_53c914:;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (x[11] << 2))), &t, 4); }
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c914;
L_53c924:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53ca14;
  x[12] = sp + (96);
  x[13] = 0ULL;
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[10] = (uint32_t)((uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8]);
  x[14] = (uint32_t)(0x1ULL);
  x[15] = x[12] + (4);
  x[16] = sp + (128);
  goto L_53c964;
L_53c950:;
  x[14] = x[14] + (1);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = x[15] + (4);
  x[13] = x[17];
  if (fz) goto L_53ca14;
L_53c964:;
  x[17] = x[13] + (1);
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53c950;
  x[0] = x[11];
  x[1] = x[15];
  goto L_53c994;
L_53c97c:;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[12] + (x[13] << 2))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 4); }
L_53c984:;
  x[0] = x[0] + (-1);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[1] + (4);
  if (fz) goto L_53c950;
L_53c994:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 2))), 4); x[2] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[3] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[2] << 3))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[3] << 3))), 8); x[5] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (258))), 2); x[6] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (258))), 2); x[7] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[19] = (uint64_t)r; }
  x[19] = (uint32_t)x[19];
  x[19] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[19]) : (uint64_t)(uint32_t)x[19]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53ca08;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (6))), 2); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c9d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (420))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (420))), 1); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c97c;
L_53c9d8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[4] + (6))), 2); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53c984;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (420))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (420))), 1); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53c984;
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (252))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (252))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_53c97c;
  goto L_53c984;
L_53ca08:;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53c984;
  goto L_53c97c;
L_53ca14:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53d778;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if (!fz) goto L_53ca34;
  x[9] = (uint32_t)(0x22ULL);
  x[10] = x[11];
  goto L_53ca94;
L_53ca34:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[9] = (uint32_t)(0xcULL);
  x[14] = sp + (96);
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[14] = x[14] + (x[11] << 2);
  x[13] = (uint32_t)(0ULL);
  x[10] = x[11] - x[12];
  x[9] = (uint32_t)((uint32_t)x[9] + (34));
  x[14] = x[14] + (-4);
  x[15] = sp + (128);
  x[16] = x[12];
L_53ca60:;
  { int32_t t = 0; memcpy(&t, (const void *)(((x[14] + (-4))) + 0), 4); x[0] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[14] + (-4))) + 4), 4); x[17] = (uint64_t)(int64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[13] + (34));
  x[2] = (uint32_t)((uint32_t)x[13] + (46));
  x[13] = (uint32_t)((uint32_t)x[13] + (24));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[17] << 3))), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[0] << 3))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[14] = x[14] + (-8);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[17] + (798))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (798))), &t, 2); }
  if (!fz) goto L_53ca60;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cabc;
L_53ca94:;
  x[11] = sp + (96);
  x[11] = x[11] + (-4);
  x[12] = sp + (128);
L_53caa0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 2))), 4); x[13] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 3))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (798))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (12));
  if ((!fz && fn == fv)) goto L_53caa0;
L_53cabc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_53d778;
  x[23] = 0ULL;
  x[26] = (uint32_t)((uint32_t)x[8]);
  x[25] = sp + (96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (8))), &t, 8); }
  goto L_53cb2c;
L_53cad8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
L_53cadc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (600))), &t, 1); }
  x[11] = x[19] + (606);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (604))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (230))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (795))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (616))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (610))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (602))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (601))), &t, 1); }
L_53cb18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (208))), &t, 8); }
L_53cb20:;
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d778;
L_53cb2c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[25] + (x[23] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = sp + (128);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cb20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_53cb20;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (793))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cb78;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (600))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (624))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (648))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (672))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (696))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (720))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (744))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (768))), &t, 1); }
L_53cb78:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x180ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[21] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6856))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (90))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[8] + (-1920));
  x[8] = (uint32_t)((uint32_t)x[8] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (88))), &t, 2); }
  x[24] = (uint32_t)(0x1b2fULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (6880))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[24] << 0))), 1); x[9] = (uint64_t)t; }
  x[0] = sp + (88);
  x[1] = sp + (80);
  x[2] = sp + (76);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[3] = sp + (72);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (92))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[10] = (uint32_t)(0x851fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[21] << 8));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[9] = (uint32_t)((uint32_t)x[22] & 0xfffffff0ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[8] << 1));
  x[11] = (uint32_t)((uint32_t)x[9] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x400ULL);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xfffcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (310))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (306))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (82))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6854))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[24] << 0))), 1); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (308))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cc90;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cc98;
L_53cc90:;
  x[8] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (310))), &t, 2); }
L_53cc98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2005))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2200))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cb20;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2198))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cd38;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ccf0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cdb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2199))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2199))), &t, 1); }
  if (fz) goto L_53cd90;
  x[8] = x[8] & 0xffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_53cdb4;
  x[9] = (uint32_t)(0x15ULL);
  x[8] = x[9] - x[8];
  goto L_53cd28;
L_53ccf0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2199))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2199))), &t, 1); }
  if (fz) goto L_53cd84;
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53cdb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (430))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cd28;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12CharZanzoOffP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2199))), 1); x[8] = (uint64_t)t; }
L_53cd28:;
  x[9] = (uint32_t)(0x66dULL);
  x[8] = x[9] >> (x[8] & 63);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_53cdb4;
  goto L_53d4fc;
L_53cd38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2199))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2199))), &t, 1); }
  if (!fz) goto L_53d4fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (416))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1601ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2198))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x16ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  if (!fz) goto L_53d4fc;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515c10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_CharZanzoHP11CHAR_ACTIONiii
  goto L_53d4fc;
L_53cd84:;
  x[8] = (uint32_t)(0x1603ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2198))), &t, 2); }
  goto L_53d4fc;
L_53cd90:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (430))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2198))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cdb4;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5157a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_CharZanzoP11CHAR_ACTIONiii
L_53cdb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (594))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_53cdec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (595))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (594))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (24))), &t, 8); }
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_53ce00;
L_53cdd0:;
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_53ce20;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0xeULL);
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_53ce44;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (16))), &t, 8); }
  goto L_53ce58;
L_53cdec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (595))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (595))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (24))), &t, 8); }
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_53cdd0;
L_53ce00:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b26ULL);
  x[24] = (uint32_t)(0xeULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x4ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  goto L_53ce58;
L_53ce20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b26ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & 0x1ULL) << 1);
  x[24] = (uint32_t)(0xeULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] & 0x2ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  goto L_53ce54;
L_53ce44:;
  x[9] = (uint32_t)(0x1b26ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
  x[9] = (uint32_t)(((uint32_t)x[9] >> 1) & 0x1ULL);
L_53ce54:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
L_53ce58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2200))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (306))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (308))), 2); x[26] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (310))), 2); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 1); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 2); x[10] = (uint64_t)t; }
  x[13] = x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[12]), &t, 8); }
  x[13] = x[12];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2168))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2170))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2252))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53cee4;
  x[12] = (uint32_t)(0x3ULL);
  goto L_53cee8;
L_53cee4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2156))), 2); x[12] = (uint64_t)t; }
L_53cee8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[13] = (uint64_t)t; }
  x[20] = x[8] + (x[9] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x208ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2154))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0x204ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (18))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (68);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[8] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[2] = sp + (64);
  x[3] = sp + (60);
  x[4] = sp + (56);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (52))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1b37ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a0fULL);
  x[8] = x[9] + x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_53cf78;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (6816))), 8); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cfb4;
L_53cf78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2212))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53cfa8;
  x[12] = (uint32_t)((uint32_t)x[10] + (-1));
  x[11] = x[12] & 0xffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91472aUL) + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91472dUL) + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2212))), &t, 1); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0x91472dUL);
  goto L_53cfe4;
L_53cfa8:;
  x[10] = (uint32_t)(0x80ULL);
  x[11] = (uint32_t)(0x80ULL);
  goto L_53cfe4;
L_53cfb4:;
  x[11] = (uint32_t)((uint32_t)x[10] << 7);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)(0xffffffffffffeb2aULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[11] = (uint32_t)(0xc31ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x30c30000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 35);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0xffffff80ULL);
  x[11] = (uint32_t)((uint32_t)x[10]);
L_53cfe4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 2); x[12] = (uint64_t)t; }
  x[13] = x[20] + (128);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2185))), &t, 1); }
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_53d04c;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_53d054;
  if ((((uint32_t)x[12] >> 1) & 1) != 0) goto L_53d6a8;
  if ((((uint32_t)x[12] >> 4) & 1) != 0) goto L_53d6e0;
  if ((((uint32_t)x[12] >> 5) & 1) != 0) goto L_53d054;
  if ((((uint32_t)x[12] >> 6) & 1) != 0) goto L_53d6f0;
  x[13] = (uint32_t)((uint32_t)x[12] & 0x180ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d060;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2207))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d6fc;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d040;
  if ((uint32_t)x[13] != 0) goto L_53d730;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2206))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_53d724;
  x[10] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2185))), &t, 1); }
L_53d040:;
  x[10] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)(0x40ULL);
  goto L_53d730;
L_53d04c:;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (2185))), &t, 1); }
  goto L_53d060;
L_53d054:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (279))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] >> 1) & 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
L_53d060:;
  x[12] = (uint32_t)((uint32_t)x[11]);
L_53d064:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2204))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d0a8;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d0b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x5ULL);
  x[12] = (uint32_t)(0x60ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (20))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (2185))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0x60ULL);
  x[9] = x[9] + (1208);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  goto L_53d0b4;
L_53d0a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2201))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2202))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2203))), 1); x[11] = (uint64_t)t; }
L_53d0b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2252))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x40ULL);
  x[13] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[14] == 0) goto L_53d114;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53d10c;
L_53d0dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (283))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[11] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[9] = (uint32_t)((uint32_t)x[8] >> 7);
  if ((uint32_t)x[28] != 0) goto L_53d118;
  goto L_53d234;
L_53d10c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2007))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_53d0dc;
L_53d114:;
  if ((uint32_t)x[28] == 0) goto L_53d234;
L_53d118:;
  x[8] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[25] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[10] = (uint64_t)t; }
  x[23] = x[23] + (20);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[26] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[26]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xf00ULL);
  x[27] = (uint32_t)((uint32_t)x[10] | 0x80ULL);
  goto L_53d1c4;
L_53d150:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[20] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = x[8] + (1384);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[4] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[5] = x[23];
  x[7] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[1] = x[8] + (1384);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
L_53d1ac:;
  x[8] = x[23] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  x[23] = x[23] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (fz) ? (uint64_t)x[23] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  if (fz) goto L_53d234;
L_53d1c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53d1f8;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d150;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  goto L_53d224;
L_53d1f8:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_53d1ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d1ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (56))), 4); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[27]);
L_53d224:;
  x[5] = x[23];
  x[7] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_53d1ac;
L_53d234:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (793))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = sp + (96);
  if (!fz) goto L_53d500;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (794))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  if ((uint32_t)x[8] == 0) goto L_53d4fc;
  x[20] = 0ULL;
  goto L_53d28c;
L_53d268:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
L_53d278:;
  x[25] = sp + (96);
L_53d27c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (794))), 1); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_53d4fc;
L_53d28c:;
  x[8] = x[19] + x[20] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (600))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d27c;
  x[24] = x[19] + x[20] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (604))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (608))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x180ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (606))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[21] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (90))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] + (-1920));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (88))), &t, 2); }
  x[28] = (uint32_t)(0x1b2fULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6880))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[0] = sp + (88);
  x[1] = sp + (80);
  x[2] = sp + (76);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[3] = sp + (72);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (92))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[13] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[21] << 8));
  x[10] = (uint32_t)((uint32_t)x[22] & 0xfffffff0ULL);
  x[22] = (uint32_t)(0xeULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (616))), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[22]);
  x[13] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 37);
  x[14] = (uint32_t)((uint32_t)x[10] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)(0x800ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (82))), 2); x[8] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 1));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6854))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[28] << 0))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] >> 4);
  x[14] = (uint32_t)((uint32_t)x[14] & 0x1ffeULL);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint64_t)((int32_t)(uint32_t)x[13] >> 4));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (-984));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (610))), 2); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0xfbffULL);
  x[17] = x[15];
  x[15] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[12]);
  x[12] = (uint32_t)(0x400ULL);
  x[16] = (uint32_t)((uint32_t)x[16] | 0x400ULL);
  x[12] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[17] + (4))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (52))), &t, 4); }
  if ((uint32_t)x[21] == 0) goto L_53d4f4;
  x[23] = (uint32_t)((uint32_t)x[12] & 0xfffffffcULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (601))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (602))), 1); x[14] = (uint64_t)t; }
  x[24] = x[11] + (20);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[25]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[0]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (36))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[11] + (1023));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[11] >> 10));
  x[11] = (uint32_t)((uint32_t)x[13] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[10] / (uint32_t)x[14]) : 0);
  x[27] = (uint32_t)(((uint32_t)x[9] >> 1) & 0x7fULL);
  x[26] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0x7f00ULL) | (((uint32_t)x[27] << 8) & 0x7f00ULL));
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  { int8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_53d464;
  goto L_53d484;
L_53d43c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[28]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  x[7] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_53d460:;
  x[9] = (uint32_t)(0x18ULL);
L_53d464:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[22] : (uint64_t)(x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[21] = (uint64_t)r; }
  x[21] = (uint32_t)x[21];
  x[24] = x[24] + x[8];
  if (fz) goto L_53d268;
  { int8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_53d464;
L_53d484:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d43c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[25] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[19] = (uint64_t)t; }
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = x[8] + (1384);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 4), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (52))), 4); x[4] = (uint64_t)t; }
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  x[7] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0xeULL);
  x[1] = x[8] + (1384);
  x[19] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebb0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19xpSetPrimDrawFilterPmRPhi
  goto L_53d460;
L_53d4f4:;
  x[9] = (uint32_t)(0x18ULL);
  goto L_53d278;
L_53d4fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (793))), 1); x[8] = (uint64_t)t; }
L_53d500:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53cb18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (601))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d52c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (601))), &t, 1); }
  if (fz) goto L_53d52c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (625))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d538;
  goto L_53d554;
L_53d52c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (600))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (625))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d554;
L_53d538:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (625))), &t, 1); }
  if (fz) goto L_53d554;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (649))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d560;
  goto L_53d57c;
L_53d554:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (624))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (649))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d57c;
L_53d560:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (649))), &t, 1); }
  if (fz) goto L_53d57c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (673))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d588;
  goto L_53d5a4;
L_53d57c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (648))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (673))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d5a4;
L_53d588:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (673))), &t, 1); }
  if (fz) goto L_53d5a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (697))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d5b0;
  goto L_53d5cc;
L_53d5a4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (672))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (697))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d5cc;
L_53d5b0:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (697))), &t, 1); }
  if (fz) goto L_53d5cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (721))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d5d8;
  goto L_53d5f4;
L_53d5cc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (696))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (721))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d5f4;
L_53d5d8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (721))), &t, 1); }
  if (fz) goto L_53d5f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (745))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d600;
  goto L_53d61c;
L_53d5f4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (720))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (745))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d61c;
L_53d600:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (745))), &t, 1); }
  if (fz) goto L_53d61c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (769))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_53d628;
  goto L_53d638;
L_53d61c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (744))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (769))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_53d638;
L_53d628:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (769))), &t, 1); }
  if (!fz) goto L_53d63c;
L_53d638:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (768))), &t, 1); }
L_53d63c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (200))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (200))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53cb18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (794))), 1); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_53cadc;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[9] + (-1);
  x[9] = x[19] + x[9] * x[10];
  x[9] = x[9] + (552);
  goto L_53d678;
L_53d668:;
  x[8] = x[8] + (-1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (-24);
  if ((fz || fn != fv)) goto L_53cad8;
L_53d678:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d668;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (24))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (28))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (40))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (25))), &t, 2); }
  goto L_53d668;
L_53d6a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (279))), 1); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 6);
  x[12] = x[12] & 0xfc0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[12] << 1));
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[12] >> 12);
  x[12] = (uint32_t)((uint32_t)x[12] + (48));
  goto L_53d064;
L_53d6e0:;
  x[10] = (uint32_t)(0x30ULL);
  x[12] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0x30ULL);
  goto L_53d064;
L_53d6f0:;
  x[12] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2185))), &t, 1); }
  goto L_53d060;
L_53d6fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2206))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xcccdULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = x[10] >> 35;
  x[11] = (uint32_t)(0xffffffffffffff80ULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10]);
  goto L_53d730;
L_53d724:;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (2185))), &t, 1); }
  x[10] = (uint32_t)(0xffULL);
  x[11] = (uint32_t)(0xffULL);
L_53d730:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2206))), 1); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (2206))), &t, 1); }
  if (!fz) goto L_53d060;
  x[14] = (uint32_t)((uint32_t)x[13] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (2207))), &t, 1); }
  if (fz) goto L_53d76c;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53d760;
  if ((uint32_t)x[13] != 0) goto L_53d060;
L_53d760:;
  x[12] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2206))), &t, 1); }
  goto L_53d060;
L_53d76c:;
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffffeffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2058))), &t, 2); }
  goto L_53d060;
L_53d778:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53d7ac;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_53d7ac:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53c764(0x53c764UL, (void *)&asm_53c764);
