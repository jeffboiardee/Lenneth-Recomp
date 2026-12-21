#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z20WaitReaction_ControlP12WaitReaction @ 0x535c48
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

static lift_x01 asm_535c48(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (110))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_535ca8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_536258;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_536258;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (110))), &t, 2); }
L_535ca8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (120))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_535d20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac47f8UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_535cdc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_535d20;
L_535cdc:;
  x[9] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (120))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_535d00;
  x[0] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (20));
  goto L_535d04;
L_535d00:;
  x[8] = (uint32_t)(0x78ULL);
L_535d04:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (112))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xf0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (114))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (76))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (84))), &t, 4); }
L_535d20:;
  x[21] = x[20] + (32);
  x[0] = x[21];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (120))), 1); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[8] != 0) goto L_535d74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (100))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_535d70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (102))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_535d70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_535d70;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_535d70;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6584))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_535d70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_536284;
L_535d70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (120))), 1); x[8] = (uint64_t)t; }
L_535d74:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5361ac;
  x[10] = 0x535d94ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91439bUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91439bUL);
  switch (x[10]) { case 0x535d94ULL: goto L_535d94; case 0x535df4ULL: goto L_535df4; case 0x535ee4ULL: goto L_535ee4; case 0x535f0cULL: goto L_535f0c; default: abort(); }  // jump table
L_535d94:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2500))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5361ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (100))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[13] + (511));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] >> 9));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (100))), &t, 2); }
  if (!fz) goto L_535de4;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_535f64;
  x[12] = (uint32_t)(0x400ULL);
  goto L_535f80;
L_535de4:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x281ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_535f74;
  x[12] = (uint32_t)(0x280ULL);
  goto L_535f80;
L_535df4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (114))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[11] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (116))), &t, 2); }
  x[9] = x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 1);
  x[9] = x[9] << 4;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[11] = (uint32_t)((uint32_t)x[9] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (114))), &t, 2); }
  x[11] = x[11] & 0xff0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 48) << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (76))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (76))) + 4), 4); x[14] = (uint64_t)t; }
  x[9] = x[9] & 0xff0ULL;
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xfffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0xffffffffffffffffULL);
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (112))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (106))), &t, 2); }
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 43);
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[20] + (68))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (112))), &t, 2); }
  if (!fz) goto L_5361ac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x1900ULL);
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] << 6));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (88))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4b00ULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 5);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x1fc0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (92))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (252))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[20] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (76))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (120))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[10] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 4); }
  goto L_5361ac;
L_535ee4:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_5361ac;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (106))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc8ULL);
  x[1] = (uint32_t)(0xc8ULL);
  x[0] = x[21];
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (106))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (119))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  goto L_5361ac;
L_535f0c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[9] = (uint32_t)((uint32_t)x[8] + (-1920));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (88))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1fc0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1920));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (92))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (252))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (96))), &t, 4); }
  if ((fz || fn != fv)) goto L_535f50;
  x[11] = (uint32_t)(0xc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (100))), &t, 2); }
L_535f50:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  if ((fn == fv)) goto L_536040;
  x[11] = (uint32_t)(0xff40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (100))), &t, 2); }
  goto L_536044;
L_535f64:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x341ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_535f84;
  x[12] = (uint32_t)(0xfcc0ULL);
  goto L_535f80;
L_535f74:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x281ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_535f84;
  x[12] = (uint32_t)(0xfd80ULL);
L_535f80:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (100))), &t, 2); }
L_535f84:;
  x[13] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0));
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (76))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (76))) + 4), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (92))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (92))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[14]);
  x[17] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  x[1] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[15]);
  x[2] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[16]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[0]);
  x[2] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[17]));
  x[1] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[14]) : 0);
  x[14] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[0] / (int32_t)(uint32_t)x[14]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[20] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[20] + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (72))), &t, 4); }
  if (!fz) goto L_53614c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[20] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[20] + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (72))), &t, 4); }
  if (fz) goto L_53610c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_536120;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (120))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x4b00ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1920));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1fc0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (68))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (252))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (106))), &t, 2); }
  x[9] = (uint32_t)(0xc8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (72))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (119))), &t, 1); }
  goto L_536140;
L_536040:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (100))), 2); x[11] = (uint64_t)t; }
L_536044:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_536070;
  x[11] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (100))), &t, 2); }
L_536070:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (64))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_53608c;
  x[10] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (102))), &t, 2); }
L_53608c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if ((fn == fv)) goto L_5360a0;
  x[10] = (uint32_t)(0xff80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (102))), &t, 2); }
  goto L_5360a4;
L_5360a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (102))), 2); x[10] = (uint64_t)t; }
L_5360a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_536100;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (68))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (102))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5360f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5360f8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (102))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 4); x[9] = (uint64_t)t; }
  goto L_536100;
L_5360f8:;
  x[10] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[8]);
L_536100:;
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (68))), &t, 4); }
  goto L_5361ac;
L_53610c:;
  x[8] = (uint32_t)(0xc8ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (119))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (106))), &t, 2); }
  goto L_536140;
L_536120:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2016))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_536140;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_536140;
  x[8] = (uint32_t)(0xc8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (119))), &t, 2); }
L_536140:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (119))), 1); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
L_53614c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (122))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5361ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (118))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4020ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fee2UL)), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (64))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (64))) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[5] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb0fedeUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5361ac;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (122))), &t, 1); }
L_5361ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (64))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (64))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2500))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[11] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[12] + (-5));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_536258;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_536258;
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[5] = sp + (44);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (52))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (44))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (119))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (51))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (106))), 2); x[7] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2154))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(0x5ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a9ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_CharPartsP11CHAR_ACTIONiiiiiiiii
L_536258:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53637c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_536284:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2054))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_535d70;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5279c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Get_AttackEnemyMemberv
  if (x[0] == 0) goto L_535d70;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_535d70;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_5362c8;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[25]), &t, 8); }
L_5362c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (422))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327c3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager15IsAttackCommandEi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_535d70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_535d70;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6654))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_535d70;
  x[10] = (uint32_t)(0x1a0bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_535d70;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_535d70;
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x1c9ULL);
  x[1] = (uint32_t)(0xc9ULL);
  x[0] = x[21];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (119))), &t, 2); }
  x[25] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)(0x64ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (88))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (1996))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (100))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (76))), &t, 8); }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (84))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (96))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (122))), &t, 1); }
  goto L_535d70;
L_53637c:;
  abort();
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_535c48(0x535c48UL, (void *)&asm_535c48);
