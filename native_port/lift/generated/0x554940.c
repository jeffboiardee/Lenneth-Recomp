#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13CFieldMessage10MessageOutEv @ 0x454940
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

static lift_x01 asm_454940(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2871))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4551d8;
  x[10] = 0x45498cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9039e6UL) + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[19] = x[0];
  x[8] = (uint64_t)&LIFT_DATA_AT(0x903b18UL);
  switch (x[10]) { case 0x45498cULL: goto L_45498c; case 0x4549a0ULL: goto L_4549a0; case 0x454ad4ULL: goto L_454ad4; default: abort(); }  // jump table
L_45498c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2856))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_454b00;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2856))), &t, 2); }
  goto L_4551cc;
L_4549a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_455208;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffbfffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  if ((!fz && fn == fv)) goto L_4549d0;
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2848))), &t, 2); }
L_4549d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (15))), 1); x[10] = (uint64_t)t; }
  v[9] = (u128)(uint64_t)(0x41400000ULL);
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[0] = lift_fbits((fz) ? lift_f32(v[0]) : lift_f32(v[2]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[20] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  v[1] = (u128)(uint64_t)(0x41200000ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] >> 26) & 0x1fULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x2ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[16] = (uint64_t)t; }
  v[8] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[9]));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = (u128)(uint64_t)(0x41000000ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[12] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 53));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[8])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[8] = (uint32_t)(0x808ULL);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x62080000ULL);
  x[14] = (uint32_t)(0xa00ULL);
  x[15] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (18))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[12] = x[23] + x[12] * x[14];
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[16]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[16] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[16] + (16))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[16] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (2192))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[16]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (2192))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[9] + (24);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[12] + (2192))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[20]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (15))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[0] = (u128)t; }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_454c74;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); v[1] = (u128)t; }
  x[12] = (uint32_t)(((uint32_t)x[11] >> 26) & 0x1fULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 53));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  goto L_454c88;
L_454ad4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_455208;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2873))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_454d3c;
  x[9] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[0] = (uint64_t)t; }
  goto L_454d40;
L_454b00:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2873))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_454b1c;
  x[9] = (uint64_t)(int64_t)(int8_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[0] = (uint64_t)t; }
  goto L_454b20;
L_454b1c:;
  x[0] = (uint32_t)(0ULL);
L_454b20:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2876))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_454b34;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2840))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa2dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager19setScrollAreaHeightEi
L_454b34:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffbfffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 4); }
  if ((((uint32_t)x[8] >> 17) & 1) == 0) goto L_455024;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2704))), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[2] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[4] = (uint32_t)((uint32_t)x[9] & 0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[2] & 0xffffULL);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_454f08;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2888))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[8] = (uint64_t)t; }
  x[9] = x[19] + (2884);
  x[12] = x[21];
  x[11] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (2884))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[17] = (uint64_t)t; }
  x[12] = x[12] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455000;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (-2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[16] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[16]);
  x[15] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[3]);
  goto L_454be4;
L_454bd4:;
  x[12] = x[12] + (4);
L_454bd8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455008;
L_454be4:;
  x[0] = (uint32_t)((uint32_t)x[17] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_454c10;
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_454bd4;
  if ((uint32_t)x[17] != 0) goto L_454bd8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (4);
  x[13] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[13]);
  goto L_454bd8;
L_454c10:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = x[12] + (4);
  if ((fn != fv)) goto L_454c6c;
  x[0] = (uint32_t)(0ULL);
  x[1] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  goto L_454c40;
L_454c2c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  x[17] = x[17] + (6);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_454c6c;
L_454c40:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[3] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[3]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_454c58;
  x[10] = (uint32_t)((uint32_t)x[3]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (2884))), &t, 2); }
L_454c58:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_454c2c;
  x[9] = (uint32_t)((uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (2886))), &t, 2); }
  goto L_454c2c;
L_454c6c:;
  x[12] = x[17];
  goto L_454bd8;
L_454c74:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  x[12] = (uint32_t)(((uint32_t)x[11] >> 26) & 0x1fULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 53));
L_454c88:;
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[0] = (u128)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[14] = (uint64_t)(int64_t)t; }
  x[13] = (uint32_t)(0x8ULL);
  x[15] = (uint32_t)(0xa00ULL);
  v[0] = lift_fbits((lift_f32(v[8]) + lift_f32(v[0])));
  x[16] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (40))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (44))), &t, 4); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[9] + (24))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (42))), &t, 2); }
  x[8] = x[23] + x[14] * x[15];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2192))), 8); x[11] = (uint64_t)t; }
  x[0] = x[8] + (2192);
  x[3] = (uint32_t)(0x1ULL);
  x[1] = x[20];
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2192))), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] + (48);
  x[2] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (2192))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[20]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (15))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] >> 15));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 49));
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_454d98;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 26) & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 53));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  goto L_454db4;
L_454d3c:;
  x[0] = (uint32_t)(0ULL);
L_454d40:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa498UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager13setWindowTypeEi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_454eb4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2850))), &t, 2); }
  if ((uint32_t)x[9] != 0) goto L_454d74;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2842))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x455928UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage16MessageStartInitEib
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
L_454d74:;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  x[11] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2848))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  goto L_454ed0;
L_454d98:;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 26) & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 53));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[9])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
L_454db4:;
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[13] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffff00ULL) | (((uint32_t)x[8] << 8) & 0xffffff00ULL));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[11] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[15] << 16) & 0xff0000ULL));
  x[15] = (uint32_t)(0x62000000ULL);
  v[1] = lift_fbits((lift_f32(v[8]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[15]);
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[12] = (uint32_t)(0xa00ULL);
  x[14] = (uint32_t)(0x3ULL);
  x[15] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (8))), &t, 4); }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[11] = x[23] + x[11] * x[12];
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (18))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[13] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[13] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2192))), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0x120ULL);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (2192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[13] = (x[13] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[9] + (24);
  x[9] = x[23] + x[10] * x[12];
  x[0] = x[9] + (2192);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (2192))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2844))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2844))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4551cc;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2f00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager13setStringLockEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2874))), 1); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4408UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[22] << 3))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_454ea0;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x459b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessageD2Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_454ea0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[23] + (x[22] << 3))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffdfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  goto L_4551cc;
L_454eb4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_455138;
  x[9] = (uint32_t)((uint32_t)x[9] + (-8));
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2848))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2850))), &t, 2); }
L_454ed0:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_45517c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2875))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x40ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffbfffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2848))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  if (fz) goto L_455170;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_45517c;
  x[1] = (uint32_t)(0x1e0ULL);
  goto L_455174;
L_454f08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = x[21];
  x[10] = (uint32_t)(0xffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2888))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[8] = (uint64_t)t; }
  x[9] = x[19] + (2884);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (2884))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[14] = (uint64_t)t; }
  x[12] = x[12] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455000;
  x[9] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[11] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[11]);
  goto L_454f60;
L_454f50:;
  x[12] = x[12] + (4);
L_454f54:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455004;
L_454f60:;
  x[15] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_454f90;
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_454f50;
  if ((uint32_t)x[14] != 0) goto L_454f54;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  goto L_454f50;
L_454f90:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[12] + (4);
  if ((fn != fv)) goto L_454ff8;
  x[15] = (uint32_t)(0ULL);
  goto L_454fbc;
L_454fa8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  x[14] = x[14] + (6);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_454ff8;
L_454fbc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  if (fn) goto L_454fdc;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_454fa8;
  goto L_454fec;
L_454fdc:;
  x[9] = (uint32_t)((uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (2886))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_454fa8;
L_454fec:;
  x[9] = (uint32_t)((uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (2886))), &t, 2); }
  goto L_454fa8;
L_454ff8:;
  x[12] = x[14];
  goto L_454f54;
L_455000:;
  x[9] = (uint32_t)(0ULL);
L_455004:;
  x[10] = (uint32_t)(0ULL);
L_455008:;
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[5] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa3a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager8showFaceEiiiiii
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43205cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field24vppspFieldSetScreenWidthEi
L_455024:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_45506c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 21) & 1) != 0) goto L_45506c;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45504c;
  if ((((uint32_t)x[9] >> 16) & 1) != 0) goto L_45506c;
L_45504c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_45506c;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x458f30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage11WaitCharSetEv
  x[20] = (uint32_t)(0x1ULL);
  goto L_455070;
L_45506c:;
  x[20] = (uint32_t)(0ULL);
L_455070:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[1] = (u128)t; }
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_455130;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_455130;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2846))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2868))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2838))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); v[3] = (u128)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 1); x[10] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[2])));
  v[6] = lift_fbits((lift_f32(v[6]) - lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)(0x3f000000ULL);
  v[4] = (u128)(uint64_t)(0x40800000ULL);
  v[3] = lift_fbits((lift_f32(v[6]) * lift_f32(v[3])));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  v[5] = (u128)(uint64_t)(0xc0000000ULL);
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  x[5] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[10]);
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[4] = (uint32_t)(0xffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa194UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager8drawRectEiiiiib
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2877))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_45512c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2876))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_45512c;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa350UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager12setScrollBarEb
L_45512c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2877))), &t, 1); }
L_455130:;
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_455208;
  goto L_4551cc;
L_455138:;
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (2848))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2f00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager13setStringLockEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2874))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4408UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (x[21] << 3))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_455168;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x459b7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessageD2Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_455168:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (x[21] << 3))), &t, 8); }
  goto L_4551cc;
L_455170:;
  x[1] = (uint32_t)(0x9e0ULL);
L_455174:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x459040UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13CFieldMessage12ArrowCharSetEi
L_45517c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2848))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2828))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2824))), 4); v[1] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2838))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2836))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa194UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager8drawRectEiiiiib
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2840))), 2); x[0] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa2dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager19setScrollAreaHeightEi
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b395cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12GFontManager19setFontsUpdateAlphaEi
L_4551cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2871))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455208;
L_4551d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_455208;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc49078UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc49000UL);
  if (x[0] == 0) goto L_455208;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[23] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[8] = (u128)t; }
  sp = sp + (80);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f954cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton10setVisibleEb
  return lift_x01{x[0], x[1]};
L_455208:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[8] = (u128)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_454940(0x454940UL, (void *)&asm_454940);
