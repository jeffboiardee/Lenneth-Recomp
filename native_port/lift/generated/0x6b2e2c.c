#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z24Draw_SplinePartycleEarlyPv @ 0x5b2e2c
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

static lift_x01 asm_5b2e2c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-256);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  x[29] = sp + (240);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[3] = x[29] + (-92);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[4] = x[29] + (-96);
  x[5] = x[29] + (-100);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (126))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (120))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (16))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (256))), 2); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (7))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (14))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (9))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (10))), 1); x[23] = (uint64_t)t; }
  x[8] = x[9] + (1216);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5b3558;
  x[9] = (uint32_t)((uint32_t)x[20] & 0x8000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[9] >> 15));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[20] + 1) : (uint64_t)(uint32_t)x[20]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 49));
  x[8] = (uint32_t)(0ULL);
  x[17] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (52))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((sp + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((sp + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (58))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_5b2f50;
  goto L_5b2f2c;
L_5b2f28:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (58))), &t, 1); }
L_5b2f2c:;
  x[20] = (uint32_t)((uint32_t)x[8]);
L_5b2f30:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (1));
  x[27] = x[27] + (60);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[20]);
  if ((fn == fv)) goto L_5b3560;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (58))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5b2f2c;
L_5b2f50:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (48))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_5b2f68;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (48))), &t, 2); }
  goto L_5b2f30;
L_5b2f68:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (59))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_5b2f80;
  if ((uint32_t)x[9] == 0) goto L_5b2fb0;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (59))), &t, 1); }
  goto L_5b2fb4;
L_5b2f80:;
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[9] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (59))), &t, 1); }
  if (fz) goto L_5b2f28;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[21]);
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  x[10] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[8] / (uint32_t)x[14]) : 0);
  x[9] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[12] / (uint32_t)x[14]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[13] / (uint32_t)x[14]) : 0);
  goto L_5b2ff0;
L_5b2fb0:;
  x[8] = (uint32_t)(0ULL);
L_5b2fb4:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[12] = (uint32_t)(0xcccdULL);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[21]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[23]);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[9] = x[9] >> 37;
  x[12] = x[10] >> 37;
  x[8] = x[8] >> 37;
  x[10] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[8]);
L_5b2ff0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (50))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5b2f30;
  x[13] = (uint32_t)(0x5556ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x55550000ULL);
  x[13] = x[12] * x[13];
  x[15] = x[13] >> 63;
  x[13] = x[13] >> 32;
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (68))), &t, 4); }
  x[13] = (uint32_t)(0x1000000ULL);
  x[13] = (uint32_t)(((uint32_t)x[14]) ? ((uint32_t)x[13] / (uint32_t)x[14]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((sp + (44))) + 4), &t, 4); }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_5b3048;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (32))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[12] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[11]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[12] << 32);
  goto L_5b313c;
L_5b3048:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (52))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (5))), 1); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[13] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5b309c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[12] = (uint32_t)(0xffffULL);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 16));
L_5b309c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[17] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[17]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[17]) : 0);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12] * (uint32_t)x[17]);
  x[12] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[12] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (16))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  x[11] = (uint32_t)(((uint32_t)x[17]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[17]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[13]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (18))), 2); x[14] = (uint32_t)(int32_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[15]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (24))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[17] = (uint64_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[16] << 32);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[13] << 32);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (26))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[17] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[13] = (uint32_t)(int32_t)t; }
  v[2] = (v[2] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[14] << 32);
  { uint64_t e = (uint32_t)((uint32_t)x[16]); v[3] = lift_vsplat(e, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  v[1] = lift_vi(2, v[3], v[1], 32, 2);
  { uint64_t e = (uint32_t)((uint32_t)x[13]); v[3] = lift_vsplat(e, 2); }
  { u128 a_ = v[3], b_ = v[0], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // mla
  v[0] = (u128)(uint64_t)((uint32_t)x[15]);
  { uint64_t e = (uint32_t)((uint32_t)x[16]); v[3] = lift_vsplat(e, 2); }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[12] << 32);
  { u128 a_ = v[3], b_ = v[2], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // mla
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[2] = lift_vsplat(e, 2); }
  { u128 a_ = v[2], b_ = v[0], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t x = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL, y = (uint64_t)(b_ >> (32 * i)) & 0xffffffffULL; int64_t sx = (int64_t)(int32_t)x, sy = (int64_t)(int32_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (32 * i)) + x * y); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // mla
  v[0] = lift_vshift(v[1], 2, 32, 2, 31);  // sshr
  { u128 a_ = v[0], d_ = v[1], r_ = 0; for (int i = 0; i < 2; ++i) { uint64_t e = (uint64_t)(a_ >> (32 * i)) & 0xffffffffULL; uint64_t dd = (uint64_t)(d_ >> (32 * i)) & 0xffffffffULL; uint64_t o = dd + (24 >= 64 ? 0 : e >> 24); r_ |= (u128)(o & 0xffffffffULL) << (32 * i); } v[1] = r_; }  // usra
  v[0] = lift_vshift(v[1], 2, 32, 2, 8);  // sshr
L_5b313c:;
  x[22] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[20] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[12] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (124))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[12] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  x[10] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)((sp + (84))), &t, 4); }
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[24] << 8) & 0xff00ULL));
  x[1] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] >> 10));
  x[8] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff0000ULL) | (((uint32_t)x[20] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[2] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 10));
  x[5] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (57))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[16] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (57))), &t, 1); }
  if (!fz) goto L_5b3200;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (56))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (56))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (22))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fc || fz)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (56))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (23))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (57))), &t, 1); }
L_5b3200:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (54))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 31));
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_5b3238;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-92))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-96))), &t, 2); }
L_5b3238:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[14] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[15]);
  x[21] = (uint32_t)(0x6ULL);
  x[19] = (uint32_t)((uint32_t)x[20]);
  x[25] = (uint32_t)((uint32_t)x[24]);
  x[28] = (uint32_t)((uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (100))), &t, 4); }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_5b32a0;
L_5b3258:;
  x[11] = (uint32_t)(0x4925ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x24920000ULL);
  x[9] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[28] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[25] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[9] = x[9] >> 32;
  x[11] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[19] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  x[10] = x[10] >> 32;
  x[12] = (uint32_t)((uint32_t)x[28] - (uint32_t)x[9]);
  x[11] = x[11] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[12] >> 1));
  x[12] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[12] >> 1));
  x[12] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] >> 1));
  x[11] = (uint32_t)((uint32_t)x[14] - ((uint32_t)x[9] >> 2));
  x[10] = (uint32_t)((uint32_t)x[24] - ((uint32_t)x[10] >> 2));
  x[9] = (uint32_t)((uint32_t)x[20] - ((uint32_t)x[12] >> 2));
  goto L_5b32e8;
L_5b32a0:;
  x[9] = (uint32_t)((uint32_t)x[14] - ((uint32_t)x[28] >> 3));
  x[10] = (uint32_t)((uint32_t)x[24] - ((uint32_t)x[25] >> 3));
  x[11] = (uint32_t)((uint32_t)x[20] - ((uint32_t)x[19] >> 3));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[12] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint32_t)x[12] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 2));
L_5b32e8:;
  x[23] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (5))), 1); x[11] = (uint64_t)t; }
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff00ULL) | (((uint32_t)x[10] << 8) & 0xff00ULL));
  x[10] = (uint32_t)((uint32_t)x[26] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[26]));
  x[11] = (uint32_t)((uint32_t)x[11] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int32_t)(uint32_t)x[10] >> 3));
  if (!fz) goto L_5b3348;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (50))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)(0xffffULL);
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 16));
L_5b3348:;
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_5b344c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[13] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[15]);
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[23]);
  x[8] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[13]) : 0);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8] * (uint32_t)x[13]);
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[8] = x[27] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  x[10] = x[27] + (x[10] << 3);
  x[9] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[13]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = x[13] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[5] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[13]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11] * (uint32_t)x[16]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[16]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13] * (uint32_t)x[14]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[8] + (255));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 40)) >> 48));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[3]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[3]);
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] >> 10));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint32_t)((uint32_t)x[12] - ((uint32_t)x[8] >> 10));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[22]);
  if ((uint32_t)x[21] != 0) goto L_5b34dc;
  goto L_5b3504;
L_5b344c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (104))) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (52))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (104))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  x[11] = x[9] + (40);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[9] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (24))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[9] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (32))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  x[10] = x[12] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[9] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (16))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  if ((uint32_t)x[21] == 0) goto L_5b3504;
L_5b34dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 1); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] + (-1));
  x[28] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[14]);
  x[25] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[24]);
  x[19] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[20]);
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[9]);
  x[22] = (uint32_t)((uint32_t)x[23]);
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_5b3258;
  goto L_5b32a0;
L_5b3504:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (58))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_5b3520;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[17] = (uint64_t)t; }
  goto L_5b2f30;
L_5b3520:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (52))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (50))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 4), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 0), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (44))) + 4), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5b2f30;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (58))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (7))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (59))), &t, 1); }
  goto L_5b2f30;
L_5b3558:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[16] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
L_5b3560:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_5b35b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[21] = (uint64_t)t; }
  x[9] = x[21] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[10]), &t, 8); }
L_5b35b8:;
  if ((uint32_t)x[20] != 0) goto L_5b35e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5b35e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5b3618;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (256);
  return lift_x01{x[0], x[1]};
L_5b3618:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5b2e2c(0x5b2e2cUL, (void *)&asm_5b2e2c);
