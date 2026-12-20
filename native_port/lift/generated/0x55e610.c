#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field17SceSetBattlePartyEj @ 0x45e610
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

static lift_x01 asm_45e610(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (456))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  x[9] = x[9] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1480))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[13] + (456))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[9] = (uint64_t)t; }
  if (x[11] == 0) goto L_45e660;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xecULL);
  x[11] = x[12] + x[11] * x[13];
  x[12] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (-19))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1480))), 1); x[11] = (uint64_t)t; }
L_45e660:;
  x[14] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[13] + (1480))), &t, 1); }
  if ((uint32_t)x[14] == 0) goto L_45e6c0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)(0xecULL);
  x[16] = (uint32_t)(0xdULL);
  x[14] = x[13] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[14] * (uint64_t)(uint32_t)(uint32_t)x[15]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-22))), 2); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (-19))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_45e6c0;
  x[14] = x[14] + (-236);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (172))), 4); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0xfff2ULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (214))), &t, 2); }
  if ((uint32_t)x[15] != 0) goto L_45e6c0;
  x[13] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (172))), &t, 4); }
L_45e6c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1481))), 1); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_45e6e8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0xecULL);
  x[13] = x[14] + x[13] * x[15];
  x[14] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (-19))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1481))), 1); x[13] = (uint64_t)t; }
L_45e6e8:;
  x[17] = (uint32_t)((uint32_t)x[0] >> 8);
  x[16] = (uint32_t)(((uint32_t)x[0] >> 8) & 0xffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[15] = (uint32_t)(0x2ULL);
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[15]));
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[14] + (1481))), &t, 1); }
  if ((uint32_t)x[16] == 0) goto L_45e748;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)(0xecULL);
  x[16] = x[14] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[16] * (uint64_t)(uint32_t)(uint32_t)x[17]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (-22))), 2); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[16] + (-19))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[17]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_45e748;
  x[15] = x[16] + (-236);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (172))), 4); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)(0xfff2ULL);
  x[14] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[15] + (214))), &t, 2); }
  if ((uint32_t)x[16] != 0) goto L_45e748;
  x[14] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[15] + (172))), &t, 4); }
L_45e748:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1482))), 1); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_45e778;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0xecULL);
  x[12] = x[12] + x[15] * x[14];
  x[14] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (-19))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (1482))), 1); x[12] = (uint64_t)t; }
  goto L_45e77c;
L_45e778:;
  x[12] = (uint32_t)(0ULL);
L_45e77c:;
  x[11] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[15] = (uint32_t)(0x4ULL);
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[12] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[15]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (1482))), &t, 1); }
  if ((uint32_t)x[13] == 0) goto L_45e7e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  x[14] = x[8] & 0xffULL;
  x[15] = (uint32_t)(0xecULL);
  x[16] = (uint32_t)(0xdULL);
  x[14] = x[13] + x[14] * x[15];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-22))), 2); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (-19))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_45e7e4;
  x[14] = x[14] + (-236);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (172))), 4); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0xfff2ULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (214))), &t, 2); }
  if ((uint32_t)x[15] != 0) goto L_45e7e4;
  x[13] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (172))), &t, 4); }
L_45e7e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1483))), 1); x[14] = (uint64_t)t; }
  if (x[14] == 0) goto L_45e814;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0xecULL);
  x[12] = x[12] + x[14] * x[13];
  x[13] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-19))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (1483))), 1); x[10] = (uint64_t)t; }
  goto L_45e818;
L_45e814:;
  x[10] = (uint32_t)(0ULL);
L_45e818:;
  x[12] = (x[8] >> 8) & 0xffffffULL;
  x[15] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[16] = (uint32_t)(0x8ULL);
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[16]));
  x[14] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (1483))), &t, 1); }
  if ((uint32_t)x[14] == 0) goto L_45e888;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] >> 8) & 0xffULL;
  x[11] = (uint32_t)(0xecULL);
  x[12] = (uint32_t)(0xdULL);
  x[9] = x[9] + x[8] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-22))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (-19))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_45e888;
  x[9] = x[9] + (-236);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (172))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xfff2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (214))), &t, 2); }
  if ((uint32_t)x[11] != 0) goto L_45e888;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (172))), &t, 4); }
L_45e888:;
  if ((uint32_t)x[10] == 0) goto L_45e8e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac39d8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46bb6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SearchActionBufferEPFvP10ACTIONDATAE
  x[20] = x[0] + (82);
  x[19] = x[0];
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43a544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20CheckReadBattleVoiceEPs
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (102))), &t, 1); }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa82cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD15copy_voice_dataEPA2_s
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-5));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_45e8dc;
L_45e8c4:;
  x[8] = x[19] + (16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (85))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_45e8e4;
  x[8] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  goto L_45e8e4;
L_45e8dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45e8c4;
L_45e8e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_45e610(0x45e610UL, (void *)&asm_45e610);
