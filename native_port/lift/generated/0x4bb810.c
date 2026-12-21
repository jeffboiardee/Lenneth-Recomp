#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN19CommonDialogButtons9padUpdateEv @ 0x3bb810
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

static lift_x01 asm_3bb810(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3bba38;
L_3bb834:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (176))), &t, 1); }
  if ((((uint32_t)x[8] >> 12) & 1) != 0) goto L_3bb884;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (40))), &t, 4); }
  if ((((uint32_t)x[8] >> 13) & 1) != 0) goto L_3bb8ac;
L_3bb848:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (44))), &t, 4); }
  if ((((uint32_t)x[8] >> 14) & 1) != 0) goto L_3bb8f0;
L_3bb850:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (48))), &t, 4); }
  if ((((uint32_t)x[8] >> 15) & 1) != 0) goto L_3bb918;
L_3bb858:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (52))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_3bb964;
L_3bb860:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (56))), &t, 4); }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_3bb98c;
L_3bb868:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (177))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (60))), &t, 4); }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_3bb9c8;
L_3bb874:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (64))), &t, 4); }
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_3bb9f0;
L_3bb87c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (68))), &t, 4); }
  goto L_3bba1c;
L_3bb884:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bb89c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb89c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (40))), &t, 4); }
  if ((((uint32_t)x[8] >> 13) & 1) == 0) goto L_3bb848;
L_3bb8ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_3bb8c4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb8c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 4); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_3bb8e4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[9] = (uint64_t)((int64_t)x[9] >> 5);
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(0ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (172))), &t, 4); }
L_3bb8e4:;
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 4); }
  if ((((uint32_t)x[8] >> 14) & 1) == 0) goto L_3bb850;
L_3bb8f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bb908;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb908:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 4); }
  if ((((uint32_t)x[8] >> 15) & 1) == 0) goto L_3bb858;
L_3bb918:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  if (fz) goto L_3bb930;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb930:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 4); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_3bb958;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (172))), &t, 4); }
  if ((!fz && fn == fv)) goto L_3bb958;
  x[9] = x[9] >> 5;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (172))), &t, 4); }
L_3bb958:;
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 4); }
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_3bb860;
L_3bb964:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bb97c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb97c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (56))), &t, 4); }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_3bb868;
L_3bb98c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bb9a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba28;
L_3bb9a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_3bb9bc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (177))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_3bb9bc;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (176))), &t, 1); }
L_3bb9bc:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (60))), &t, 4); }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_3bb874;
L_3bb9c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bb9e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bb9e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (64))), &t, 4); }
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_3bb87c;
L_3bb9f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba08;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (172))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3bba18;
L_3bba08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (68))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (68))), &t, 4); }
  goto L_3bba1c;
L_3bba18:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (172))), &t, 4); }
L_3bba1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_3bba28:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (172))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (177))), &t, 1); }
  goto L_3bba1c;
L_3bba38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (8))), &t, 8); }
  x[0] = x[8];
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3bb834;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (26))), &t, 4); }
  x[10] = x[9];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (144))), &t, 4); }
  x[11] = x[9] + (340);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (227))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9]) + 8), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[8] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[11]), &t, 8); }
  x[8] = x[9] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[9] + (356);
  x[9] = x[9] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  goto L_3bb834;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CommonDialogButtons_padUpdate(CommonDialogButtons *self)
{
  asm_3bb810((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3bb810(0x3bb810UL, (void *)&asm_3bb810);
