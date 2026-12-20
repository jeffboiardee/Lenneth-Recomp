#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13MessageAccess17getCh_sub_getCtrlEjRPKh @ 0x3fbd14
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

static lift_x01 asm_3fbd14(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  x[0] = (uint32_t)(0x4006ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0xff000000ULL);
  if (fz) goto L_3fbd3c;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbd44;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fbdb4;
  x[0] = (uint32_t)((uint32_t)x[0] + (-5));
  return lift_x01{x[0], x[1]};
L_3fbd3c:;
  x[0] = (uint32_t)((uint32_t)x[0] + (-6));
  return lift_x01{x[0], x[1]};
L_3fbd44:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x6363ULL);
  x[9] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (1)), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + (1);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fbdbc;
  x[12] = (uint32_t)(0x5271ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fbe08;
  x[12] = (uint32_t)(0x4663ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fbf04;
  x[12] = (uint32_t)(0xffffffffffffb99cULL);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x13ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fc048;
  x[13] = 0x3fbda4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x901d09UL) + (x[12] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x901d09UL);
  switch (x[13]) { case 0x3fbda4ULL: goto L_3fbda4; case 0x3fbeb0ULL: goto L_3fbeb0; case 0x3fbf88ULL: goto L_3fbf88; case 0x3fbfd0ULL: goto L_3fbfd0; case 0x3fbfe0ULL: goto L_3fbfe0; case 0x3fc084ULL: goto L_3fc084; default: abort(); }  // jump table
L_3fbda4:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (15));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbdb4:;
  x[0] = (uint32_t)((uint32_t)x[1]);
  return lift_x01{x[0], x[1]};
L_3fbdbc:;
  x[12] = (uint32_t)(0x6b76ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fbe48;
  x[12] = (uint32_t)(0x766bULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fbe8c;
  x[12] = (uint32_t)(0x7671ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_3fbf60;
  x[12] = (uint32_t)(0x7672ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbf88;
  x[12] = (uint32_t)(0x7769ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc028;
  x[12] = (uint32_t)(0x7774ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbe38;
  goto L_3fc084;
L_3fbe08:;
  x[12] = (uint32_t)(0x566eULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fbec0;
  x[12] = (uint32_t)(0x5272ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbef4;
  x[12] = (uint32_t)(0x5365ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc000;
  x[12] = (uint32_t)(0x536dULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
L_3fbe38:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (11));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbe48:;
  x[12] = (uint32_t)(0x6564ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fbf38;
  x[12] = (uint32_t)(0xffffffffffff9c9cULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fc084;
  x[13] = 0x3fbe7cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x901d2aUL) + (x[11] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x901d2aUL);
  switch (x[13]) { case 0x3fbe7cULL: goto L_3fbe7c; case 0x3fbee8ULL: goto L_3fbee8; case 0x3fbef4ULL: goto L_3fbef4; case 0x3fbff0ULL: goto L_3fbff0; case 0x3fc084ULL: goto L_3fc084; default: abort(); }  // jump table
L_3fbe7c:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (-2));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbe8c:;
  x[12] = (uint32_t)(0x7266ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fbf98;
  x[12] = (uint32_t)(0x6b77ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc064;
  x[12] = (uint32_t)(0x706eULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
L_3fbeb0:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (7));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbec0:;
  x[12] = (uint32_t)(0xffffffffffffa89aULL);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fc010;
  x[13] = 0x3fbee8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x901d1dUL) + (x[12] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x901d1dUL);
  switch (x[13]) { case 0x3fbee8ULL: goto L_3fbee8; case 0x3fbef4ULL: goto L_3fbef4; case 0x3fbf78ULL: goto L_3fbf78; case 0x3fbff0ULL: goto L_3fbff0; case 0x3fc084ULL: goto L_3fc084; default: abort(); }  // jump table
L_3fbee8:;
  x[8] = x[8] + (2);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbef4:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (13));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbf04:;
  x[12] = (uint32_t)(0x4266ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbfc0;
  x[12] = (uint32_t)(0x426fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc074;
  x[12] = (uint32_t)(0x4272ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (3));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbf38:;
  x[12] = (uint32_t)(0x6565ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbfc0;
  x[12] = (uint32_t)(0x6573ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbfd0;
  x[12] = (uint32_t)(0x6865ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc038;
  goto L_3fc084;
L_3fbf60:;
  x[12] = (uint32_t)(0x766cULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbf88;
  x[12] = (uint32_t)(0x766fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
L_3fbf78:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (12));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbf88:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (6));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbf98:;
  x[12] = (uint32_t)(0x7267ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fbfe0;
  x[12] = (uint32_t)(0x7370ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (-3));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbfc0:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (5));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbfd0:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (9));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbfe0:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (8));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fbff0:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc000:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (14));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc010:;
  x[12] = (uint32_t)(0x566fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fc038;
  x[12] = (uint32_t)(0x5672ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
L_3fc028:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc038:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (2));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc048:;
  x[12] = (uint32_t)(0x4e70ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc084;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (10));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc064:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (-4));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc074:;
  x[8] = x[8] + (2);
  x[0] = (uint32_t)((uint32_t)x[0] + (4));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc084:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3fc098;
  x[0] = (uint32_t)((uint32_t)x[0] + (16));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[2]), &t, 8); }
  return lift_x01{x[0], x[1]};
L_3fc098:;
  x[0] = (uint32_t)(0xbULL);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
uint __thiscall MessageAccess_getCh_sub_getCtrl(MessageAccess *self,uint param_1,uchar **param_2)
{
  return (uint)asm_3fbd14((uint64_t)(uintptr_t)self, (uint64_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3fbd14(0x3fbd14UL, (void *)&asm_3fbd14);
