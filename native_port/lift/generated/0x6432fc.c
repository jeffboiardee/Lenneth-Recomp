#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17EffectAction_DispPv @ 0x5432fc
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

static lift_x01 asm_5432fc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (44))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_54387c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_543360;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 2); }
  goto L_54387c;
L_543360:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_54337c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_543388;
L_54337c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (408))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  goto L_5433a8;
L_543388:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5433a8;
  x[1] = sp + (44);
  x[2] = sp + (40);
  x[3] = sp + (36);
  x[4] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
L_5433a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (59))), &t, 1); }
  if (!fc) goto L_5433f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_543470;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (55))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  if ((fc && !fz)) goto L_5434d4;
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
L_5433e4:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  goto L_5434d8;
L_5433f0:;
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_543528;
L_5433fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (63))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (61))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (67))), 1); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  x[10] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[14] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[9]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[15] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (67))), &t, 1); }
  if ((fc && !fz)) goto L_543550;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + x[12];
  x[12] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  goto L_543550;
L_543470:;
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_543498;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (55))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9] + 1));
  x[8] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  goto L_5434d8;
L_543498:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (55))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5434d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (69))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5438ac;
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  if (!fc) goto L_5434d4;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (69))), &t, 1); }
  goto L_5433e4;
L_5434d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[9] = (uint64_t)t; }
L_5434d4:;
  x[8] = (uint32_t)(0ULL);
L_5434d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[11] = (uint64_t)r; }
  x[10] = x[12] + (x[10] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 4); x[13] = (uint64_t)t; }
  x[10] = x[10] + (8);
  x[9] = x[12] + x[13];
  if (fz) goto L_543504;
L_5434f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[9] = x[9] + x[12];
  if (!fz) goto L_5434f4;
L_543504:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (55))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (57))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (59))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (58))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_5433fc;
L_543528:;
  if ((uint32_t)x[8] == 0) goto L_543544;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_54387c;
L_543544:;
  x[9] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(0x80ULL);
L_543550:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 48) << 8);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  x[13] = x[12] + (x[13] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (8))), 4); x[13] = (uint64_t)t; }
  x[10] = x[12] + x[13];
  if ((uint32_t)x[11] == 0) goto L_543584;
L_543574:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[10] = x[10] + x[12];
  if (!fz) goto L_543574;
L_543584:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[11] = (uint64_t)t; }
  x[12] = x[19];
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (52))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(0x180ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[28] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  x[13] = (uint32_t)((uint32_t)x[13] - ((uint32_t)x[25] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (6856))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (66))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[11] + (-1920));
  x[11] = (uint32_t)((uint32_t)x[11] + (-1919));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 1);
  x[26] = (uint32_t)(0x1b2fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (6880))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[26] << 0))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  x[0] = sp + (64);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[1] = sp + (56);
  x[2] = sp + (52);
  x[3] = sp + (48);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (24))), &t, 8); }
  x[21] = x[10] + (20);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  x[8] = (uint32_t)(0xffffffffffff9c00ULL);
  x[9] = (uint32_t)(0x851fULL);
  x[10] = (uint32_t)((uint32_t)x[27] & 0xfffffff0ULL);
  x[11] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[25] << 8));
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] | 0xfULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[11] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1ffeULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (-984));
  x[10] = (uint32_t)(0x400ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (58))), 2); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[13] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6854))), 2); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffcULL);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (68))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (40))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[26] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (5416))), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (16))), &t, 8); }
  if (x[24] == 0) goto L_5436e8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (798))), 2); x[13] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (46))), 2); x[14] = (uint64_t)(int64_t)t; }
  x[12] = x[12] + (x[13] << 3);
  x[12] = x[12] + (x[14] << 3);
  goto L_5436f0;
L_5436e8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (46))), 2); x[13] = (uint64_t)(int64_t)t; }
  x[12] = x[12] + (x[13] << 3);
L_5436f0:;
  x[24] = x[12] + (128);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[11] << 8);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[12]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_543794;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5437ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_543854;
  if ((uint32_t)x[28] == 0) goto L_543854;
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[26] = (uint32_t)((uint32_t)x[8] + (1024));
L_54373c:;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[27] = (uint64_t)t; }
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[8] = x[21] + (24);
  x[9] = x[21] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[20]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[21] + (3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(x[21]), &t, 1); }
  x[21] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  if (!fz) goto L_54373c;
  goto L_543854;
L_543794:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[20] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_543854;
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[26] = (uint32_t)((uint32_t)x[8] + (1024));
L_5437ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[6] = (uint64_t)t; }
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[8] = x[21] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[21] = (fz) ? (uint64_t)x[21] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  if (!fz) goto L_5437ac;
  goto L_543854;
L_5437ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[22] = (uint64_t)t; }
  if ((uint32_t)x[28] == 0) goto L_543854;
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_543800:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[27] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[20] = (uint64_t)t; }
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[8] = x[21] + (24);
  x[9] = x[21] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)(x[21]), &t, 1); }
  x[21] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  if (!fz) goto L_543800;
L_543854:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (11))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (38))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (42))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (38))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (40))), &t, 2); }
L_54387c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5438d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_5438ac:;
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  if ((fc && !fz)) goto L_5434d8;
  x[9] = (uint32_t)((uint32_t)x[10] + (-2));
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (69))), &t, 1); }
  goto L_5434d8;
L_5438d4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5432fc(0x5432fcUL, (void *)&asm_5432fc);
