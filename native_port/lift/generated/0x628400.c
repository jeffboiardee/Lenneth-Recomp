#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z13Jug_AttackHitP11CHAR_ACTION @ 0x528400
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

static lift_x01 asm_528400(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (200))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (216))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 2); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 1); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[23] + x[24];
  if (fz) goto L_5284a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (14))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5284a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (10))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (11))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (12))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (13))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if (fz) goto L_528478;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = x[24] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  x[8] = x[8] + x[23];
  x[8] = x[8] + (4);
  goto L_52847c;
L_528478:;
  x[8] = x[22];
L_52847c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  x[9] = x[19] + x[9] * x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (460))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (462))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1999))), &t, 1); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[19] + (216))), &t, 8); }
L_5284a8:;
  if ((uint32_t)x[21] == 0) goto L_5284c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1999))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5284c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6922))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5284e4;
L_5284c8:;
  x[0] = (uint32_t)(0x2ULL);
L_5284cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_5284e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (412))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5284c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_528518;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_528518;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (200))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (9))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_528528;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[10];
  goto L_528550;
L_528518:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1999))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (412))), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  goto L_5284cc;
L_528528:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (800))), 2); x[8] = (uint64_t)t; }
  x[9] = sp + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (802))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (10))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (804))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (806))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (13))), &t, 1); }
  x[8] = (uint32_t)(0x1ULL);
L_528550:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (308))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (306))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (312))), 2); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (310))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[17] = x[24] + x[23];
  x[10] = (uint32_t)(0ULL);
  x[17] = x[17] + (2);
  if ((uint32_t)x[14] != 0) goto L_528590;
  goto L_528648;
L_52857c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (6);
  if (fc) goto L_5284c8;
  if ((uint32_t)x[14] == 0) goto L_528648;
L_528590:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[4] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[11]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (306))), 2); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[2]);
  x[0] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[0]);
  x[6] = (uint32_t)((uint32_t)x[2] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[1]);
  x[5] = (uint32_t)((uint32_t)x[0] + (1023));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[2]));
  x[6] = (uint32_t)((uint32_t)x[0] + (2047));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[0]));
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[0]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (308))), 2); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] + (uint64_t)((int32_t)(uint32_t)x[0] >> 11));
  x[3] = (uint32_t)((uint32_t)x[1] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[1]));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[2] >> 10));
  x[2] = (uint32_t)((uint32_t)x[4] + (2047));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[4] + (1023));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[4]));
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[4]));
  x[2] = (uint32_t)((uint32_t)x[6] + (uint64_t)((int32_t)(uint32_t)x[2] >> 11));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[5] >> 10));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> 10));
  x[2] = (uint32_t)((uint32_t)x[2] + (uint64_t)((int32_t)(uint32_t)x[7] >> 10));
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_528624;
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[1]);
L_528624:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  x[3] = (uint32_t)((uint32_t)x[1] & 0x8000ULL);
  x[3] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[3] >> 15));
  x[3] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[3] << 48)) >> 49));
  x[4] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  x[2] = (uint32_t)((uint32_t)x[1]);
  goto L_5286c4;
L_528648:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (310))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 1); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[4] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (5))), 1); x[5] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (306))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[11]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[2]);
  x[3] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[2]);
  x[5] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[1] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[1]));
  x[0] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[1] >> 10));
  x[1] = (uint32_t)((uint32_t)x[3] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (308))), 2); x[6] = (uint64_t)t; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  x[2] = (uint32_t)((uint32_t)x[4] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[4]));
  x[4] = (uint32_t)((uint32_t)x[5] + (1023));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[5]));
  x[4] = (uint32_t)(-(uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[4] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[11] >> 15));
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[3] >> 10));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 10));
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[4]);
L_5286c4:;
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[1]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[4]);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  x[4] = x[17];
  x[5] = (uint32_t)((uint32_t)x[21]);
  goto L_5286f0;
L_5286e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[5] = (uint64_t)r; }
  x[5] = (uint32_t)x[5];
  x[4] = x[4] + (4);
  if (fz) goto L_52857c;
L_5286f0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[4] + (-2))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[6]);
  x[7] = (uint32_t)((uint32_t)x[6] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[6]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[6] >> 10));
  x[6] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[6] * (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5286e4;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5286e4;
  { int16_t t = 0; memcpy(&t, (const void *)(x[4]), 2); x[6] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)((uint32_t)x[6] * (uint32_t)x[15]);
  x[7] = (uint32_t)((uint32_t)x[6] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[7] : (uint64_t)((uint32_t)x[6]));
  x[6] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[6] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5286e4;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5286e4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (1999))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_528760;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (414))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_528850;
L_528760:;
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[3] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5293bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Attack_SuccessP11CHAR_ACTIONS0_ii
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (236))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (415))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (429))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] != 0) goto L_5284cc;
  x[8] = (uint32_t)((uint32_t)x[21] + (-1));
  x[9] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5287a8;
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  goto L_528814;
L_5287a8:;
  x[8] = x[9] & 0x1fffffff8ULL;
  x[10] = x[24] + x[23];
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[2] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[22] = x[22] + (x[8] << 2);
  x[10] = x[10] + (16);
  x[11] = x[8];
  v[3] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
L_5287cc:;
  x[12] = x[10] + (-16);
  { uint64_t a_ = (uint64_t)(x[10]); u128 r_[2] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[1] |= (u128)t << 48; }
    v[4] = r_[0]; v[5] = r_[1]; }
  { uint64_t a_ = (uint64_t)(x[12]); u128 r_[2] = {};
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 0), 2); r_[0] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 2), 2); r_[1] |= (u128)t << 0; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 4), 2); r_[0] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 6), 2); r_[1] |= (u128)t << 16; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 8), 2); r_[0] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 10), 2); r_[1] |= (u128)t << 32; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 12), 2); r_[0] |= (u128)t << 48; }
    { uint16_t t = 0; memcpy(&t, (const void *)(a_ + 14), 2); r_[1] |= (u128)t << 48; }
    v[6] = r_[0]; v[7] = r_[1]; }
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (32);
  { u128 a_ = v[1], b_ = v[4], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(b_ >> (16 * (i + 0))) & 0xffffULL; uint64_t w = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; r_ |= (u128)((w + (uint64_t)(int64_t)(int16_t)(uint16_t)e) & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // saddw
  { u128 a_ = v[3], b_ = v[5], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(b_ >> (16 * (i + 0))) & 0xffffULL; uint64_t w = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; r_ |= (u128)((w + (uint64_t)(int64_t)(int16_t)(uint16_t)e) & 0xffffffffULL) << (32 * i); } v[3] = r_; }  // saddw
  { u128 a_ = v[0], b_ = v[6], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(b_ >> (16 * (i + 0))) & 0xffffULL; uint64_t w = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; r_ |= (u128)((w + (uint64_t)(int64_t)(int16_t)(uint16_t)e) & 0xffffffffULL) << (32 * i); } v[0] = r_; }  // saddw
  { u128 a_ = v[2], b_ = v[7], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(b_ >> (16 * (i + 0))) & 0xffffULL; uint64_t w = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; r_ |= (u128)((w + (uint64_t)(int64_t)(int16_t)(uint16_t)e) & 0xffffffffULL) << (32 * i); } v[2] = r_; }  // saddw
  if (!fz) goto L_5287cc;
  v[2] = lift_vi(0, v[3], v[2], 32, 4);
  v[0] = lift_vi(0, v[1], v[0], 32, 4);
  { uint64_t t = 0; for (int i = 0; i < 4; ++i) t += (uint64_t)((v[2] >> (32 * i)) & 0xffffffffULL); v[1] = (u128)(t & 0xffffffffULL); }
  { uint64_t t = 0; for (int i = 0; i < 4; ++i) t += (uint64_t)((v[0] >> (32 * i)) & 0xffffffffULL); v[0] = (u128)(t & 0xffffffffULL); }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL));
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  if (fz) goto L_528834;
L_528814:;
  x[8] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[8]);
L_528818:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[22] = x[22] + (4);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  if (!fz) goto L_528818;
L_528834:;
  x[2] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[21]) : 0);
  x[3] = (uint32_t)(((uint32_t)x[21]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[21]) : 0);
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53300cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_SkillSplashP11CHAR_ACTIONS0_ii
  x[0] = (uint32_t)(0ULL);
  goto L_5284cc;
L_528850:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_528760;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (415))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_528760;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (237))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_528760;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5294f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18CompDeffense_JudgeP11CHAR_ACTIONS0_
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5288a0;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529694UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Attack_FailureP11CHAR_ACTIONS0_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_528890:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (236))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (415))), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  goto L_5284cc;
L_5288a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_528760;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (591))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_528760;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2088))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_528760;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5297ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13HitSway_JudgeP11CHAR_ACTIONS0_
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_528760;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5298e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Attack_SwayBackP11CHAR_ACTIONS0_
  goto L_528890;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_528400(0x528400UL, (void *)&asm_528400);
