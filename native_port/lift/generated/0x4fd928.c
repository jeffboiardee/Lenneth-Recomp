#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18GetExperiencePartyiiP9PARTYDATAPK12ITEMINITDATAb @ 0x3fd928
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

static lift_x01 asm_3fd928(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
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
  x[8] = (uint32_t)(0xecULL);
  x[24] = x[2] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[8]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24] + (-236)), 1); x[8] = (uint64_t)t; }
  x[24] = x[24] + (-236);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x62ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3fd964;
  x[23] = (uint32_t)(0ULL);
  goto L_3fdde8;
L_3fd964:;
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[12] = (uint32_t)(0xaULL);
  x[25] = (uint32_t)(0x5f90ULL);
  x[11] = (uint32_t)(0x13cULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x901db0UL) + x[9] * x[12];
  x[23] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x10000ULL);
  x[26] = (uint32_t)(0x270fULL);
  { uint64_t q = (uint64_t)((uint32_t)x[11] & 0xffffULL) * 0x1000100010001ULL; v[0] = ((u128)q << 64) | q; }
  x[9] = x[9] + (-8);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (40))), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x901db0UL);
  goto L_3fd9d8;
L_3fd9ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3e7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x3e7ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
L_3fd9bc:;
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fde0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18SetBattleParamateriP9PARTYDATAPK12ITEMINITDATAb
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[1] = (uint32_t)((uint32_t)x[19]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3fdde8;
L_3fd9d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (204))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (204))), &t, 4); }
  if ((!fz && fn == fv)) goto L_3fdde8;
  x[10] = (uint32_t)((uint32_t)x[8] + (1));
  x[11] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x62ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[24]), &t, 1); }
  if ((fc && !fz)) goto L_3fda30;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ad0UL)), 8); x[11] = (uint64_t)t; }
  x[10] = x[8] & 0xffULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 2))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  goto L_3fda34;
L_3fda30:;
  x[9] = (uint32_t)(0ULL);
L_3fda34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (204))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fda88;
  x[9] = 0x3fda60ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x901da6UL) + (x[10] << 0))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x901da6UL);
  switch (x[9]) { case 0x3fda60ULL: goto L_3fda60; case 0x3fdaa0ULL: goto L_3fdaa0; case 0x3fdac4ULL: goto L_3fdac4; case 0x3fdaf0ULL: goto L_3fdaf0; case 0x3fdb18ULL: goto L_3fdb18; default: abort(); }  // jump table
L_3fda60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5bc8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffULL;
  x[27] = (uint32_t)(0xaULL);
  x[20] = (uint32_t)(0x1ULL);
  x[8] = x[9] + x[8] * x[27];
  x[21] = (uint32_t)(0x2ULL);
  x[8] = x[8] + (-10);
  x[22] = (uint32_t)(0x6ULL);
  goto L_3fdb40;
L_3fda88:;
  x[28] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  goto L_3fdb44;
L_3fdaa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5bc8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffULL;
  x[22] = (uint32_t)(0xaULL);
  x[21] = (uint32_t)(0x1ULL);
  x[8] = x[9] + x[8] * x[22];
  x[27] = (uint32_t)(0x3ULL);
  x[8] = x[8] + (-8);
  goto L_3fdb3c;
L_3fdac4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5bc8UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] & 0xffULL;
  x[9] = (uint32_t)(0xaULL);
  x[20] = (uint32_t)(0x1ULL);
  x[8] = x[10] + x[8] * x[9];
  x[21] = (uint32_t)(0x2ULL);
  x[27] = (uint32_t)(0x8ULL);
  x[8] = x[8] + (-6);
  x[22] = (uint32_t)(0x4ULL);
  goto L_3fdb40;
L_3fdaf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5bc8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffULL;
  x[27] = (uint32_t)(0xaULL);
  x[21] = (uint32_t)(0x3ULL);
  x[8] = x[9] + x[8] * x[27];
  x[22] = (uint32_t)(0x2ULL);
  x[8] = x[8] + (-4);
  x[20] = (uint32_t)(0x3ULL);
  goto L_3fdb40;
L_3fdb18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5bc8UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] & 0xffULL;
  x[9] = (uint32_t)(0xaULL);
  x[27] = (uint32_t)(0xfULL);
  x[8] = x[10] + x[8] * x[9];
  x[22] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x1ULL);
  x[8] = x[8] + (-2);
L_3fdb3c:;
  x[20] = (uint32_t)(0x1ULL);
L_3fdb40:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[28] = (uint32_t)(int32_t)t; }
L_3fdb44:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { u128 t = 0; memcpy(&t, (const void *)((x[24] + (20))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[1] = (u128)t; }
  x[11] = (uint32_t)(0xa0ebULL);
  x[8] = (uint32_t)((uint32_t)x[0] >> 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (36))), 2); x[9] = (uint64_t)t; }
  v[0] = lift_vi(3, v[0], v[1], 16, 8);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xea0e0000ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[2] = ((u128)0x100000001ULL << 64) | 0x100000001ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (38))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  v[1] = (v[1] & v[2]);
  v[0] = (v[0] & v[2]);
  x[8] = x[8] >> 37;
  x[11] = (uint32_t)(0x46ULL);
  v[0] = lift_vi(0, v[0], v[1], 32, 4);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[11]);
  { uint64_t t = 0; for (int i = 0; i < 4; ++i) t += (uint64_t)((v[0] >> (32 * i)) & 0xffffffffULL); v[0] = (u128)(t & 0xffffffffULL); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x13cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x13cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (172))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (172))) + 4), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  x[13] = (uint32_t)(0x12cULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] + (30));
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[25]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[25]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (176))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_3fdbf4;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[25]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (172))), &t, 4); }
L_3fdbf4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[28] = (uint32_t)(0xcccdULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[28]);
  x[8] = x[8] >> 34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[26]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[28]);
  x[8] = x[8] >> 34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[26]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (10))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[28]);
  x[8] = x[8] >> 34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (12))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[26]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[28]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (14))), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] >> 34;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (208))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[26]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (60));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3fdd0c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (20))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-149));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_3fdd18;
  x[9] = 0x3fdcfcULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x901dacUL) + (x[10] << 0))), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x901dacUL);
  switch (x[9]) { case 0x3fdcfcULL: goto L_3fdcfc; case 0x3fddb8ULL: goto L_3fddb8; case 0x3fddc8ULL: goto L_3fddc8; case 0x3fddd8ULL: goto L_3fddd8; default: abort(); }  // jump table
L_3fdcfc:;
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
  x[9] = (uint32_t)(0x95ULL);
  goto L_3fdd18;
L_3fdd0c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (20))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[0] = (uint64_t)t; }
L_3fdd18:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (22))), 2); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (26))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (30))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (34))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (36))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (38))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? ~0ULL : 0ULL);
  x[11] = (uint32_t)((uint32_t)x[8] + (100));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3e7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_3fd9ac;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3fd9bc;
  goto L_3fd9ac;
L_3fddb8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
  x[9] = (uint32_t)(0x96ULL);
  goto L_3fdd18;
L_3fddc8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
  x[9] = (uint32_t)(0x97ULL);
  goto L_3fdd18;
L_3fddd8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  x[9] = (uint32_t)(0x98ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (208))), &t, 2); }
  goto L_3fdd18;
L_3fdde8:;
  x[0] = (uint32_t)((uint32_t)x[23]);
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
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
int GetExperienceParty(int param_1,int param_2,PARTYDATA *param_3,ITEMINITDATA *param_4,bool param_5 )
{
  return (int)asm_3fd928((uint64_t)param_1, (uint64_t)param_2, (uint64_t)(uintptr_t)param_3, (uint64_t)(uintptr_t)param_4, (uint64_t)param_5, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3fd928(0x3fd928UL, (void *)&asm_3fd928);
