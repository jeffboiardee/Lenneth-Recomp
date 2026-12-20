#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13FryAttackProcEP10ACTIONDATA @ 0x469f3c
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

static lift_x01 asm_469f3c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_469ffc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  v[0] = ((u128)0x0ULL << 64) | 0x20000000200ULL;
  x[2] = (uint32_t)((uint32_t)x[1] >> 16);
  x[10] = (uint32_t)(((uint32_t)x[9] & 0xffffULL) << 8);
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[8] = (uint32_t)(((uint32_t)x[1] & 0xffffULL) << 8);
  x[11] = (uint32_t)((uint32_t)x[2] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffff00ULL);
  x[12] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[19] + (40))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[0] = (uint32_t)(0x86ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (124))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (144))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (164))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (184))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (204))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (224))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (244))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (76))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (72))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (74))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[19] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[19] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (64))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x7dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (84))), &t, 1); }
L_469ffc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[23] = (uint64_t)t; }
  x[10] = x[9] & 0xffULL;
  x[11] = x[9] >> 8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[28] = (uint64_t)t; }
  x[9] = x[10] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 4);
  x[20] = x[0];
  x[24] = x[9] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 0);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_46a088;
  x[10] = 0x46a064ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903db5UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x903db5UL);
  switch (x[10]) { case 0x46a064ULL: goto L_46a064; case 0x46a094ULL: goto L_46a094; case 0x46a100ULL: goto L_46a100; case 0x46a158ULL: goto L_46a158; default: abort(); }  // jump table
L_46a064:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 4); x[8] = (uint64_t)t; }
  x[22] = x[19] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x3ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a160;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (128));
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[22] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[22] + (36))) + 4), &t, 4); }
  goto L_46a164;
L_46a088:;
  x[25] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_46a7a0;
L_46a094:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_46a1b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[0] = (uint64_t)t; }
  x[22] = x[19] + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x75ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffeULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_46a104;
  goto L_46a1b8;
L_46a100:;
  x[22] = x[19] + (40);
L_46a104:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1801ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46a150;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-128));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (28))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (1023));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (4))), &t, 4); }
L_46a150:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (36))), 4); x[9] = (uint64_t)t; }
  goto L_46a1e0;
L_46a158:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_46a9ac;
L_46a160:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 4); x[9] = (uint64_t)t; }
L_46a164:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> ((uint32_t)x[11] & 31)));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[11] & 31)));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  if (!fz) goto L_46a514;
  x[8] = x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (64)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (64);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (28))), &t, 4); }
  x[10] = x[8] + (-16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(sp), &t, 8); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a3d0;
  x[24] = 0ULL;
  goto L_46a458;
L_46a1b4:;
  x[22] = x[19] + (40);
L_46a1b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (36))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x4ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a1dc;
  x[9] = (uint32_t)((uint32_t)x[9] + (256));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
  goto L_46a1e0;
L_46a1dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); x[8] = (uint64_t)t; }
L_46a1e0:;
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x100000ULL);
  x[10] = (uint32_t)(0x4000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x32600000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0xa00ULL);
  x[11] = x[24] << 3;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (34))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-48));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[28] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[28] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[10] = (uint64_t)t; }
  x[12] = x[9];
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 2); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (48));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (32))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  x[9] = x[9] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[23]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a348;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46a390;
L_46a348:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a35c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46a390;
L_46a35c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (34))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a37c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46a390;
L_46a37c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a3a0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a3a0;
L_46a390:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (68))), &t, 4); }
  goto L_46a7a0;
L_46a3a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (24))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (24))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[10] + (31));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[9] >> 5));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[10] >> 5));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22]) + 4), &t, 4); }
  goto L_46a7a0;
L_46a3d0:;
  x[8] = x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (36)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (36);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a3e4;
  x[24] = (uint32_t)(0x1ULL);
  goto L_46a458;
L_46a3e4:;
  x[8] = x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (104)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (104);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a3f8;
  x[24] = (uint32_t)(0x2ULL);
  goto L_46a458;
L_46a3f8:;
  x[8] = x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (76)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (76);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a40c;
  x[24] = (uint32_t)(0x3ULL);
  goto L_46a458;
L_46a40c:;
  x[8] = x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (144)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (144);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a420;
  x[24] = (uint32_t)(0x4ULL);
  goto L_46a458;
L_46a420:;
  x[8] = x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (116)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (116);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a434;
  x[24] = (uint32_t)(0x5ULL);
  goto L_46a458;
L_46a434:;
  x[8] = x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (184)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (184);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a448;
  x[24] = (uint32_t)(0x6ULL);
  goto L_46a458;
L_46a448:;
  x[8] = x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (156)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (156);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_46a514;
  x[24] = (uint32_t)(0x7ULL);
L_46a458:;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3fULL);
  x[25] = (uint32_t)((uint32_t)x[8] + (32));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[26] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 8));
  x[24] = x[10] + x[24] * x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[26] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[25]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 8));
  x[10] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (10))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (8))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[25] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 2);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xe00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (18))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 2);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
L_46a514:;
  x[8] = 0ULL;
  x[9] = (uint32_t)(0xe00ULL);
  goto L_46a530;
L_46a520:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (104))), &t, 1); }
L_46a524:;
  x[8] = x[8] + (20);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xa0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_46a620;
L_46a530:;
  x[10] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (104))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_46a524;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (106))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[12] == 0) goto L_46a580;
  x[13] = x[19] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (100))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (102))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[13] + (88))) + 0), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[13] + (88))) + 4), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x101ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[14] << 8);
  x[15] = (uint32_t)((uint32_t)x[15] << 8);
  x[14] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[12]) : 0);
  x[15] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[12]) : 0);
  x[14] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[13] + (88))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[13] + (88))) + 4), &t, 4); }
  if ((fn != fv)) goto L_46a580;
  x[12] = (uint32_t)((uint32_t)x[12] + (-128));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (106))), &t, 2); }
L_46a580:;
  x[15] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (96))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a5a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (88))), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46a5f8;
L_46a5a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a5bc;
  x[14] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (88))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_46a5f8;
L_46a5bc:;
  x[16] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (98))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a5e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (92))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_46a5f8;
L_46a5e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_46a524;
  x[14] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (92))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_46a524;
L_46a5f8:;
  if ((((uint32_t)x[11] >> 1) & 1) != 0) goto L_46a520;
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (106))), &t, 2); }
  x[13] = x[19] + x[8];
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (104))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (98))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] << 8);
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[13] + (88))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[13] + (88))) + 4), &t, 4); }
  goto L_46a524;
L_46a620:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x52ff0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[10] = x[11] | 0x3ULL;
  x[8] = 0ULL;
  x[9] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = x[24] << 3;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (16))), &t, 4); }
  goto L_46a728;
L_46a650:;
  x[11] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (88))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (92))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (96))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (98))), 2); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
L_46a6b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[12] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[11]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[12] = (uint64_t)t; }
  x[11] = x[28] + x[11] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[12] = (uint64_t)t; }
  x[11] = x[28] + x[11] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 0))), 8); x[13] = (uint64_t)t; }
  x[14] = x[12] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[23]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (x[10] << 0))), &t, 8); }
L_46a71c:;
  x[8] = x[8] + (20);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xa0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_46a7a0;
L_46a728:;
  x[11] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (104))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_46a71c;
  if ((((uint32_t)x[11] >> 1) & 1) == 0) goto L_46a650;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (14))), &t, 2); }
  x[11] = x[19] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (88))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (92))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  goto L_46a6b4;
L_46a7a0:;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (28))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = (uint32_t)(0xc0c0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x32ff0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[8] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[21] = x[0];
  x[26] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[22] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
  x[8] = x[24] << 3;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
L_46a83c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 4); x[8] = (uint64_t)t; }
  x[25] = x[28];
  x[22] = (uint32_t)((uint32_t)x[22] + (128));
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[28] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[19];
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[28] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[19] = x[23];
  x[23] = x[20];
  x[20] = x[27];
  x[27] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[27] = x[20];
  x[20] = x[23];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[28] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[23] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  x[19] = x[24];
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[12] = (uint64_t)t; }
  x[28] = x[25];
  x[8] = x[25] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = x[25] + x[9] * x[11];
  x[9] = x[9] + x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[12] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[23]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (64);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[23]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  if (!fz) goto L_46a83c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (64)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (64);
  x[11] = (uint32_t)(0x220ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (16);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[23]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
L_46a9ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_469f3c(0x469f3cUL, (void *)&asm_469f3c);
