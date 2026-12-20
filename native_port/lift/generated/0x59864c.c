#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9EnemyProcEP10ACTIONDATAP8CHARDATA @ 0x49864c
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

static lift_x01 asm_49864c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (82))), 1); x[8] = (uint64_t)t; }
  x[19] = x[1];
  x[20] = x[0];
  x[22] = x[0] + (16);
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_4987e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (62))), &t, 2); }
  x[21] = (uint32_t)(0x2ULL);
  x[23] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[8] = x[19] + (265);
  x[9] = (uint32_t)(0x8080ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffe88fULL);
  x[10] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (267))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4986e8;
L_4986bc:;
  x[9] = (uint32_t)(0xffffffffffffe490ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4986fc;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[8] & 31));
  x[9] = (uint32_t)(0x201ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x18000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4986f8;
  goto L_4986fc;
L_4986e8:;
  x[9] = (uint32_t)((uint32_t)x[23] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(0x35ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4986bc;
L_4986f8:;
  x[21] = (uint32_t)(0x7ULL);
L_4986fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (244))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (244))) + 4), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xc0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfff7ffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffffbULL);
  x[11] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[9] | 0x400000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (202))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[19] + (244))) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (70))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_49877c;
  x[9] = (uint32_t)(0xfffaULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xfff70000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (66))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_498768;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (52))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (40))), &t, 4); }
L_498768:;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  x[9] = (uint32_t)(0x3cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (172))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (83))), &t, 1); }
L_49877c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (66))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (60))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (65))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff9fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (82))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (65))), &t, 1); }
  if ((fn != fv)) goto L_4987b8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (148));
  goto L_4987e0;
L_4987b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x41ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4987d0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (268));
  goto L_4987e0;
L_4987d0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[21] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (424));
L_4987e0:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (60))), &t, 2); }
L_4987e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (66))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_498880;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (69))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_498a70;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_498a34;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0480UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_498824;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (96))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (96))), &t, 1); }
L_498824:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_498834;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (96))), &t, 1); }
L_498834:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_498a24;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (96))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_498a34;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (65))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffff7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_498a34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (180))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (97))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (52))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (81))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[20] + (24))), &t, 8); }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_498a38;
  goto L_498a70;
L_498880:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_498894;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (60))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (60))), &t, 2); }
L_498894:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (70))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4988c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (83))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4988c4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (83))), &t, 1); }
  if (!fz) goto L_4988c4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
L_4988c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_498e4c;
  if ((uint32_t)x[8] == 0) goto L_498910;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)((uint32_t)x[8] << 7));
  v[0] = lift_fbits((float)((uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (168))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_498e4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (249))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_498e4c;
  x[8] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (60))), &t, 2); }
  goto L_498e4c;
L_498910:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (66))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffbfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x498500UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15ReverseHavedataEP8CHARDATA
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (244))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (244))) + 4), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2004ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (168))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff9fffffULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xc0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (244))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] | 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (202))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (62))), 1); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (70))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (82))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (65))), &t, 1); }
  if (!fz) goto L_4989a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfffffffffffff7f5ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (68))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4989a0;
  x[9] = (uint32_t)(0xfffffffffffff7f2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (244))), &t, 4); }
L_4989a0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (236))), &t, 4); }
L_4989a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1228ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[19] - x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xaf8bULL);
  x[8] = x[8] >> 3;
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x8af80000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4989f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) == 0) goto L_4989f8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x40000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
L_4989f8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_498a10;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0298UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (216))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
L_498a10:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_498a24:;
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (96))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (81))), &t, 1); }
L_498a34:;
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_498a70;
L_498a38:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (81))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[9] = (uint64_t)t; }
  x[10] = x[19] + (263);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (97))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (52))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_498b0c;
L_498a5c:;
  x[8] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 1); }
L_498a64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (66))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (66))), &t, 1); }
L_498a70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (70))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_498e4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (68))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_498e4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (65))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_498e4c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_498e4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_498e4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[9] = (uint64_t)(int64_t)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x10ULL);
  x[4] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] >> 2);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint32_t)x[8] >> 1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442cbcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15SearchAttribMapEiiiib
  if (x[0] != 0) goto L_498e4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (65))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_498e1c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_498e34;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_498e4c;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 8); }
  goto L_498e4c;
L_498b0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x3b800000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (69))), 1); x[12] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (208))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (152))) + 4), 4); v[2] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 2); x[10] = (uint64_t)(int64_t)t; }
  v[3] = lift_fbits((lift_f32(v[2]) * lift_f32(v[1])));
  x[10] = x[9] + x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (5))), 1); x[10] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  if (fz) goto L_498bdc;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_498c1c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_498c5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x3b800000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[4] = (u128)t; }
  v[6] = (u128)(uint64_t)((uint32_t)x[13]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (14))), 2); x[13] = (uint64_t)(int64_t)t; }
  x[15] = (uint32_t)(0xffffffffc3000000ULL);
  v[5] = (u128)(uint64_t)(0ULL);
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[6])));
  v[6] = (u128)(uint64_t)((uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[12] + x[13];
  v[5] = lift_fbits((fz) ? lift_f32(v[6]) : lift_f32(v[5]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); v[6] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (5))), 1); x[15] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[4]) + lift_f32(v[3])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[13] = (uint32_t)((uint32_t)x[12] + (128));
  x[15] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_498c74;
  goto L_498cbc;
L_498bdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[4] = (u128)t; }
  x[12] = (uint32_t)(0x3b800000ULL);
  x[13] = (uint32_t)(0xffffffffc3a00000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[12]);
  v[6] = (u128)(uint64_t)((uint32_t)x[13]);
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[6])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[13] = (uint32_t)((uint32_t)x[12] + (640));
  x[15] = (uint32_t)((uint32_t)x[14] + (640));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_498c74;
  goto L_498cbc;
L_498c1c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[4] = (u128)t; }
  x[12] = (uint32_t)(0x3b800000ULL);
  x[13] = (uint32_t)(0xffffffffc3000000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[12]);
  v[6] = (u128)(uint64_t)((uint32_t)x[13]);
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[6])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[13] = (uint32_t)((uint32_t)x[12] + (256));
  x[15] = (uint32_t)((uint32_t)x[14] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_498c74;
  goto L_498cbc;
L_498c5c:;
  x[15] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_498cbc;
L_498c74:;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_498cbc;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_498cbc;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_498cbc;
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (65))), &t, 1); }
  goto L_498cc8;
L_498cbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (65))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_498a5c;
L_498cc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (82))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (87))), 1); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (28))), &t, 4); }
  if ((fc && !fz)) goto L_498d6c;
  x[10] = 0x498d20ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904fb8UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904fb8UL);
  switch (x[10]) { case 0x498d20ULL: goto L_498d20; case 0x498d2cULL: goto L_498d2c; case 0x498d38ULL: goto L_498d38; case 0x498d50ULL: goto L_498d50; default: abort(); }  // jump table
L_498d20:;
  x[8] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 1); }
  goto L_498d6c;
L_498d2c:;
  x[8] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 1); }
  goto L_498d6c;
L_498d38:;
  x[8] = (uint32_t)(0x28ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
  goto L_498d64;
L_498d50:;
  x[8] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
L_498d64:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (180))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (263))), &t, 1); }
L_498d6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (70))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_498d90;
  if ((uint32_t)x[8] != 0) goto L_498a64;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 31);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (262))), &t, 1); }
  goto L_498a64;
L_498d90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 31);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (262))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 4), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  x[21] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[23] >> 12) & 0xffffULL));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (180))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_498e14;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (82))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
L_498e14:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (172))), &t, 4); }
  goto L_498a64;
L_498e1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (262))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  goto L_498e48;
L_498e34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (262))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
L_498e48:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
L_498e4c:;
  x[0] = x[20];
  x[1] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x497454UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12MoveBaseProcEP10ACTIONDATAP8CHARDATA
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_49864c(0x49864cUL, (void *)&asm_49864c);
