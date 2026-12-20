#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11LilyUpPetalEP10ACTIONDATA @ 0x4964e4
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

static lift_x01 asm_4964e4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_49653c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (104))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (144))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (164))), &t, 4); }
L_49653c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (60))), 4); x[21] = (uint64_t)t; }
  if ((uint32_t)x[21] == 0) goto L_49656c;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_496578;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[9] = (uint64_t)t; }
  x[20] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[20] + (16)), &t, 2); }
  x[20] = x[20] + (16);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (-8))), &t, 1); }
  goto L_496580;
L_49656c:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  goto L_496594;
L_496578:;
  x[20] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20] + (16)), 2); x[9] = (uint64_t)t; }
  x[20] = x[20] + (16);
L_496580:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4965f0;
  x[8] = (uint32_t)((uint32_t)x[9] + (-8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
L_496594:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4967c0;
  x[10] = 0x4965c0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904f80UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904f80UL);
  switch (x[10]) { case 0x4965c0ULL: goto L_4965c0; case 0x4967d0ULL: goto L_4967d0; case 0x496800ULL: goto L_496800; case 0x496848ULL: goto L_496848; case 0x496898ULL: goto L_496898; default: abort(); }  // jump table
L_4965c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6464ULL);
  x[9] = (uint32_t)(0x10001ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x606e0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[20] = 0ULL;
  x[21] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (16))), &t, 4); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (8))), &t, 4); }
  goto L_4968d0;
L_4965f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[21]) ? ((uint32_t)x[0] / (uint32_t)x[21]) : 0);
  x[21] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[21]);
  if ((uint32_t)x[22] == 0) goto L_496dac;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_496594;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[24] = (uint32_t)(0x851fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[19] + (24);
  x[23] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[25] = (uint32_t)(0x190ULL);
  x[26] = (uint32_t)(0xffffffffffff3800ULL);
  x[28] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
L_496638:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4967a4;
  x[21] = (uint32_t)((uint32_t)x[21] + (-1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_496798;
  x[9] = 0x496688ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904f7cUL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x904f7cUL);
  switch (x[9]) { case 0x496688ULL: goto L_496688; case 0x4966dcULL: goto L_4966dc; case 0x496718ULL: goto L_496718; case 0x496744ULL: goto L_496744; default: abort(); }  // jump table
L_496688:;
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 40;
  x[9] = (uint32_t)(0x180ULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[27] = (uint32_t)((uint32_t)x[8] + (80));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xbe83ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2fa00000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[8]);
  x[8] = x[8] >> 37;
  x[9] = (uint32_t)(0xacULL);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] >> 1));
  x[9] = (uint32_t)(0x58ULL);
  goto L_496704;
L_4966dc:;
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 4); }
  x[27] = (uint32_t)((uint32_t)x[8] >> 1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[27] + ((uint64_t)(uint8_t)(uint32_t)x[0] << 0));
  x[9] = (uint32_t)(0x80ULL);
L_496704:;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  x[8] = (uint32_t)(0xd200ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
  goto L_496798;
L_496718:;
  x[8] = (uint32_t)(0xfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (768));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] >> 1));
  x[9] = (uint32_t)(0x100ULL);
  goto L_49676c;
L_496744:;
  x[8] = (uint32_t)(0xfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (1500));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] >> 1));
  x[9] = (uint32_t)(0x400ULL);
L_49676c:;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  x[8] = (uint32_t)(0xf000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[24]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[25]);
  x[9] = (uint32_t)(0xffffffffffff0600ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
L_496798:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (18))), &t, 1); }
L_4967a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_496594;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[28]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (1);
  x[22] = x[22] + (20);
  if (!fc) goto L_496638;
  goto L_496594;
L_4967c0:;
  x[23] = 0ULL;
  x[20] = 0ULL;
  x[21] = 0ULL;
  goto L_4968d0;
L_4967d0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7e00ULL);
  x[12] = (uint32_t)(0x4040ULL);
  x[20] = x[0];
  x[23] = 0ULL;
  x[21] = 0ULL;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x40000ULL);
  x[10] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)(0x10ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x64500000ULL);
  goto L_49682c;
L_496800:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7e00ULL);
  x[12] = (uint32_t)(0x5050ULL);
  x[20] = x[0];
  x[23] = 0ULL;
  x[21] = 0ULL;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x80000ULL);
  x[10] = (uint32_t)(0x8ULL);
  x[11] = (uint32_t)(0x10ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x64600000ULL);
L_49682c:;
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (17))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (8))), &t, 4); }
  goto L_4968d0;
L_496848:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7e00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  x[9] = (uint32_t)(0x15ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (26))), &t, 2); }
  x[9] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (33))), &t, 1); }
  x[9] = (uint32_t)(0x6868ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2c780000ULL);
  x[8] = x[8] | 0x3ULL;
  x[21] = x[0];
  x[23] = 0ULL;
  x[20] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (17))), &t, 1); }
  goto L_4968d0;
L_496898:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8080ULL);
  x[21] = x[0];
  x[23] = 0ULL;
  x[20] = 0ULL;
  x[9] = (uint32_t)(0x7dc0ULL);
  x[10] = (uint32_t)(0x95ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2c800000ULL);
  x[8] = x[8] | 0x3ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (8))), &t, 4); }
L_4968d0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[28] = (uint64_t)t; }
  x[26] = 0ULL;
  x[8] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0xa00ULL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x904f85UL);
  goto L_496908;
L_4968f4:;
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (24))), &t, 4); }
L_4968fc:;
  x[26] = x[26] + (20);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0xa0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_496d04;
L_496908:;
  x[24] = x[19] + x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (28))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (28))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (36))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[24] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[24] + (24))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_496954;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_496948;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (32))), &t, 4); }
L_496948:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (36))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (36))), &t, 4); }
L_496954:;
  x[8] = x[19] + x[26];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (22))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (x[8] << 4);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (1);
  if ((fc && !fz)) goto L_4968fc;
  x[10] = 0x496980ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  switch (x[10]) { case 0x496980ULL: goto L_496980; case 0x496a10ULL: goto L_496a10; case 0x496a58ULL: goto L_496a58; case 0x496b34ULL: goto L_496b34; case 0x496bb4ULL: goto L_496bb4; default: abort(); }  // jump table
L_496980:;
  if (x[23] == 0) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (14))), &t, 2); }
  if ((((uint32_t)x[10] >> 23) & 1) != 0) goto L_4968f4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 40)) >> 48));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4968f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[11] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[23]), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[12] = x[8] << 3;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  x[9] = x[13] + x[9] * x[25];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[13] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[13] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  x[11] = x[13] + (24);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (x[12] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[22]), &t, 8); }
  goto L_4968fc;
L_496a10:;
  if (x[20] == 0) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4968f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_4968f4;
  x[9] = x[19] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 2);
  x[10] = (uint32_t)((uint32_t)x[10] ^ 0x80ULL);
  goto L_496a98;
L_496a58:;
  if (x[20] == 0) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4968f4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (22))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_4968f4;
  x[9] = x[19] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 3);
L_496a98:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[0] = (u128)t; }
  x[15] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 3;
  x[25] = (uint32_t)(0xa00ULL);
  x[16] = x[10];
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[10] = x[13] + x[10] * x[15];
  x[14] = x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[16]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  x[10] = x[14] + x[10] * x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[13] = (uint64_t)t; }
  x[14] = x[11] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[22]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (42))), &t, 1); }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_4968fc;
L_496b34:;
  if (x[21] == 0) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0xfffffffffffffff0ULL);
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 8);
  x[11] = (uint32_t)((uint32_t)x[10] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (30))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4968f4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 40)) >> 48));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4968f4;
  x[9] = x[19] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xfULL);
  x[12] = (uint32_t)((uint32_t)x[10] << 4);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xfffffff0ULL) | (((uint32_t)x[10] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (24))), &t, 1); }
  goto L_496c74;
L_496bb4:;
  if (x[21] == 0) goto L_4968fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (24))), 4); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffffffffffffffe8ULL);
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 8);
  x[11] = (uint32_t)((uint32_t)x[10] + (24));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (30))), &t, 2); }
  if ((!fz && fn == fv)) goto L_4968f4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 40)) >> 48));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4968f4;
  x[9] = x[19] + x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xcccdULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[11] = x[11] >> 34;
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (16))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] + (24));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[10] = x[10] * x[12];
  x[10] = x[10] >> 37;
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] << 3);
  x[11] = (uint32_t)((uint32_t)x[10] + (24));
  x[10] = (uint32_t)((uint32_t)x[10] + (48));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (33))), &t, 1); }
L_496c74:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[21]), 16); v[1] = (u128)t; }
  x[15] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 3;
  x[25] = (uint32_t)(0xa00ULL);
  x[16] = x[10];
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[10] = x[13] + x[10] * x[15];
  x[14] = x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[16]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  x[10] = x[14] + x[10] * x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[12] << 0))), 8); x[13] = (uint64_t)t; }
  x[14] = x[11] + (48);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[22]), &t, 8); }
  x[11] = (x[11] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (42))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (42))), &t, 1); }
  goto L_4968fc;
L_496d04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_496d8c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x215ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (8))), &t, 4); }
  x[11] = (uint32_t)(0xa00ULL);
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 3;
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  x[14] = x[10];
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[10] = x[12] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[13] = x[12];
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[12] = (uint64_t)t; }
  x[10] = x[13] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[22]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
L_496d8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_496dac:;
  if ((uint32_t)x[21] == 0) goto L_496594;
  x[23] = 0ULL;
  x[22] = x[19] + (24);
  x[24] = (uint32_t)(0x5ULL);
  x[25] = (uint32_t)(0x40ULL);
  x[26] = (uint32_t)(0xa600ULL);
L_496dc4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_496e20;
  x[21] = (uint32_t)((uint32_t)x[21] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (64));
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[22] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[27] >> 1));
  x[8] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[27] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-36864));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[22]) + 4), &t, 4); }
L_496e20:;
  if ((uint32_t)x[21] == 0) goto L_496594;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (1);
  x[22] = x[22] + (20);
  if ((!fc || fz)) goto L_496dc4;
  goto L_496594;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4964e4(0x4964e4UL, (void *)&asm_4964e4);
