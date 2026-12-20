#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN19CampDataBaseManager18SetBattleParamaterEibP9PARTYDATA @ 0x360730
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

static lift_x01 asm_360730(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[19] = (uint32_t)((uint32_t)x[1]);
  if (x[3] != 0) goto L_360774;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_360770;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[22]), &t, 8); }
L_360770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 8); x[3] = (uint64_t)t; }
L_360774:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xecULL);
  x[8] = x[3] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[19] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[8] = x[8] + (-236);
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_360838;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xffffULL);
  x[10] = x[9] + (x[12] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-4))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (159))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (157))), &t, 2); }
  if (x[12] == 0) goto L_3607ec;
  if ((((uint32_t)x[11] >> 5) & 1) != 0) goto L_3607bc;
  x[10] = (uint32_t)(0ULL);
  if ((((uint32_t)x[11] >> 6) & 1) != 0) goto L_3607c8;
  goto L_3607d8;
L_3607bc:;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (157))), &t, 1); }
  if ((((uint32_t)x[11] >> 6) & 1) == 0) goto L_3607d8;
L_3607c8:;
  x[12] = x[8] + x[10];
  x[13] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (157))), &t, 1); }
L_3607d8:;
  if ((((uint32_t)x[11] >> 7) & 1) == 0) goto L_3607e8;
  x[10] = x[8] + x[10];
  x[11] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (157))), &t, 1); }
L_3607e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (157))), 1); x[10] = (uint64_t)t; }
L_3607ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (155))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_360838;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (158))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_360838;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (159))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_360838;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (155))), &t, 1); }
  if (!fz) goto L_360834;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[12]);
  if (!fz) goto L_360834;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[11]);
  if (fz) goto L_360838;
L_360834:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (155))), &t, 1); }
L_360838:;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_360894;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  if (x[10] == 0) goto L_360868;
  x[10] = x[9] + (x[10] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (-7))), 1); x[13] = (uint64_t)t; }
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (156)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (156);
  if ((((uint32_t)x[13] >> 5) & 1) != 0) goto L_360d08;
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_360874;
  goto L_360880;
L_360868:;
  x[10] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10] + (156)), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (156);
  if ((((uint32_t)x[11] >> 2) & 1) == 0) goto L_360880;
L_360874:;
  x[13] = (uint32_t)(0xecULL);
  x[12] = x[3] + x[12] * x[13];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[12] + (-86))), &t, 4); }
L_360880:;
  x[12] = (uint32_t)(0x1ULL);
L_360884:;
  x[13] = (uint32_t)(0xfaULL);
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[12]);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 1); }
L_360894:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (132))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xc8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12] * (uint32_t)x[13]);
  if (fz) goto L_3608bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3608e0;
L_3608bc:;
  x[12] = (uint32_t)((uint32_t)x[11] << 4);
  x[13] = (uint32_t)(0x851fULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[13] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 37);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
L_3608e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3608f4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_360918;
L_3608f4:;
  x[12] = (uint32_t)(0x1eULL);
  x[13] = (uint32_t)(0x851fULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[12] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[13] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 37);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
L_360918:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (172))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x5f90ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x10000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (176))), &t, 4); }
  if ((fz || fn != fv)) goto L_36093c;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (172))), &t, 4); }
L_36093c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (135))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (139))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (129))), 1); x[17] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[15] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[0] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (130))), 1); x[1] = (uint64_t)t; }
  x[14] = (uint32_t)(0x1eULL);
  x[13] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13] * (uint32_t)x[14]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (142))), 1); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[17]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 1); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (141))), 1); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  x[2] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (137))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[17] << 1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (138))), 1); x[15] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] << 1));
  x[17] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[17]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 1); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[16] = (uint32_t)(0x270fULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[0] * (uint32_t)x[14]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[16]));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (180))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (182))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (184))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (186))), &t, 2); }
  if (x[11] == 0) goto L_360a00;
  x[13] = x[9] + (x[11] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (-28))), 2); x[16] = (uint32_t)(int32_t)t; }
  goto L_360a04;
L_360a00:;
  x[16] = (uint32_t)(0ULL);
L_360a04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 1); x[13] = (uint64_t)t; }
  x[17] = (uint32_t)(0xb6ULL);
  x[0] = (uint32_t)(0xb4ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[17] = (fz) ? (uint64_t)x[0] : (uint64_t)(x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[17] << 0))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  if (fz) goto L_360a44;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_360a44;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (-47));
  x[16] = (uint32_t)((uint32_t)x[16] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_360a68;
L_360a44:;
  x[16] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)(0x851fULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[16] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[16]);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[0]);
  x[0] = x[16] >> 63;
  x[16] = (uint64_t)((int64_t)x[16] >> 37);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
L_360a68:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[16] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x7d00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[0]));
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[8] + (188))), &t, 4); }
  if (x[16] == 0) goto L_360c54;
  x[17] = x[9] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (-28))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[17] = (uint64_t)(int64_t)t; }
  if (x[17] == 0) goto L_360a9c;
L_360a90:;
  x[0] = x[9] + (x[17] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (-28))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
L_360a9c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[0] = (uint64_t)(int64_t)t; }
  if (x[0] == 0) goto L_360ab0;
  x[2] = x[9] + (x[0] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (-28))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360ab0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360ac4;
  x[2] = x[9] + (x[2] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (-28))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360ac4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360ad8;
  x[2] = x[9] + (x[2] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (-28))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360ad8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360aec;
  x[2] = x[9] + (x[2] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (-28))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360aec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (143))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (140))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(0x14ULL);
  x[5] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2] * (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[4] * (uint32_t)x[5]);
  if (fz) goto L_360b18;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_360b3c;
L_360b18:;
  x[2] = (uint32_t)(0x1eULL);
  x[3] = (uint32_t)(0x851fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[2] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[2]);
  x[2] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[3]);
  x[3] = x[2] >> 63;
  x[2] = (uint64_t)((int64_t)x[2] >> 37);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[3]);
  x[1] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[1]);
L_360b3c:;
  x[2] = (uint32_t)(0x7d00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[2]));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (192))), &t, 4); }
  if ((uint32_t)x[16] == 0) goto L_360c64;
  x[1] = x[9] + (x[16] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-23))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_360b68;
L_360b5c:;
  x[2] = x[9] + (x[17] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-23))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360b68:;
  if ((uint32_t)x[0] == 0) goto L_360b78;
  x[2] = x[9] + (x[0] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-23))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360b78:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360b8c;
  x[2] = x[9] + (x[2] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-23))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360b8c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360ba0;
  x[2] = x[9] + (x[2] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-23))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360ba0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[2] = (uint64_t)(int64_t)t; }
  if (x[2] == 0) goto L_360bb4;
  x[2] = x[9] + (x[2] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-23))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
L_360bb4:;
  x[2] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[2]));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (196))), &t, 2); }
  if ((uint32_t)x[16] == 0) goto L_360bd8;
  x[16] = x[9] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360bd8:;
  if ((uint32_t)x[17] == 0) goto L_360be8;
  x[16] = x[9] + (x[17] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360be8:;
  if ((uint32_t)x[0] == 0) goto L_360bf8;
  x[16] = x[9] + (x[0] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360bf8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_360c0c;
  x[16] = x[9] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360c0c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_360c20;
  x[16] = x[9] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360c20:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[16] = (uint64_t)(int64_t)t; }
  if (x[16] == 0) goto L_360c34;
  x[16] = x[9] + (x[16] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (-26))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
L_360c34:;
  x[16] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (198))), &t, 2); }
  if ((uint32_t)x[11] == 0) goto L_360c70;
  x[15] = x[9] + (x[11] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (-26))), 2); x[15] = (uint32_t)(int32_t)t; }
  goto L_360c74;
L_360c54:;
  x[1] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[17] = (uint64_t)(int64_t)t; }
  if (x[17] != 0) goto L_360a90;
  goto L_360a9c;
L_360c64:;
  x[1] = (uint32_t)(0ULL);
  if ((uint32_t)x[17] != 0) goto L_360b5c;
  goto L_360b68;
L_360c70:;
  x[15] = (uint32_t)(0ULL);
L_360c74:;
  x[17] = (uint32_t)((uint32_t)x[12] & 0x8000ULL);
  x[14] = (uint32_t)((uint32_t)x[15] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[14] << 0));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[17] >> 15));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[16]));
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[12] << 48)) >> 49));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (200))), &t, 2); }
  if ((uint32_t)x[11] == 0) goto L_360ca4;
  if ((((uint32_t)x[13] >> 1) & 1) == 0) goto L_360ca4;
  x[9] = x[9] + (x[11] << 5);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-28))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
L_360ca4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (145))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  if (fz) goto L_360cc4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_360ce8;
L_360cc4:;
  x[10] = (uint32_t)(0x1eULL);
  x[11] = (uint32_t)(0x851fULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
L_360ce8:;
  x[10] = (uint32_t)(0x270fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (202))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_360d08:;
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_360d14;
  x[12] = (uint32_t)(0x4ULL);
  goto L_360884;
L_360d14:;
  x[13] = (uint32_t)(0xecULL);
  x[12] = x[3] + x[12] * x[13];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[12] + (-86))), &t, 4); }
  x[12] = (uint32_t)(0x4ULL);
  goto L_360884;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_360730(0x360730UL, (void *)&asm_360730);
