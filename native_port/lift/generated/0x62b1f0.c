#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z13Set_DamageVecP11CHAR_ACTIONS0_iiii @ 0x52b1f0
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

static lift_x01 asm_52b1f0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (72))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xffffffffffffffe0ULL);
  x[22] = (uint32_t)((uint32_t)x[5]);
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[19] = x[1];
  x[21] = x[0];
  x[10] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  if (x[8] == 0) goto L_52b244;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_52b244:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (428))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (12))), &t, 4); }
  x[8] = x[21] + x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (453))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_52b278;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (1994))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52b278;
  x[9] = (uint32_t)((uint32_t)x[25] << 8);
  x[10] = (uint32_t)((uint32_t)x[4] << 8);
  x[25] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[4] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[8]) : 0);
L_52b278:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[28] = (uint64_t)t; }
  if (fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)(0x4ULL);
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[4]));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[25] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[25]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x208ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6536))), &t, 4); }
  if ((fn == fv)) goto L_52b2d8;
  x[12] = (uint32_t)(0x208ULL);
  goto L_52b2e4;
L_52b2d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x349ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b2e8;
  x[12] = (uint32_t)(0x348ULL);
L_52b2e4:;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (6536))), &t, 4); }
L_52b2e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b380;
  x[9] = (uint32_t)(0xd8ULL);
  x[10] = (uint32_t)(0x1990ULL);
  x[11] = (uint32_t)(0x198cULL);
L_52b300:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 3))), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (420))), 1); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (244))), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 0))), 4); x[15] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (248))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[15] = (uint32_t)x[15];
  x[15] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[15]) : (uint64_t)(uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b33c;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (248))), &t, 2); }
  goto L_52b340;
L_52b33c:;
  x[12] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
L_52b340:;
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x134ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52b354;
  x[12] = (uint32_t)(0x134ULL);
  goto L_52b360;
L_52b354:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b364;
  x[12] = (uint32_t)(0x400ULL);
L_52b360:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (248))), &t, 2); }
L_52b364:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[12] = (uint64_t)(int64_t)t; }
  x[13] = x[9] + (-215);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52b380;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[12] = (uint64_t)t; }
  x[9] = x[9] + (1);
  goto L_52b300;
L_52b380:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b418;
  x[9] = 0ULL;
  x[10] = x[8] + (1760);
  x[11] = (uint32_t)(0x1990ULL);
  x[12] = (uint32_t)(0x198cULL);
  goto L_52b3b8;
L_52b3a0:;
  x[14] = (uint32_t)(0x134ULL);
L_52b3a4:;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (248))), &t, 2); }
L_52b3a8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[13] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52b418;
L_52b3b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (420))), 1); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (244))), 4); x[17] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (248))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 0))), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  x[16] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[16]) : (uint64_t)(uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b3f8;
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (248))), &t, 2); }
  goto L_52b3fc;
L_52b3f8:;
  x[14] = (uint32_t)((uint32_t)x[15] & 0xffffULL);
L_52b3fc:;
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x134ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b3a0;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b3a8;
  x[14] = (uint32_t)(0x400ULL);
  goto L_52b3a4;
L_52b418:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  x[24] = (uint32_t)(0x2dULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0x7fULL) | (((uint32_t)x[0] >> 0) & 0x7fULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (6536))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6548))), &t, 4); }
  x[8] = (uint32_t)(0x267ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[10] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)(0x8889ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x88880000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[10] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 31));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6876))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (229))), 1); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (413))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (590))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (429))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[22] : (uint64_t)(0ULL + 1));
  if ((uint32_t)x[9] == 0) goto L_52b4d8;
  if ((uint32_t)x[22] != 0) goto L_52b5fc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_52b5fc;
  x[9] = (uint32_t)(0x1a11ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xbULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  if (fc) goto L_52b50c;
  x[22] = 0ULL;
  goto L_52b518;
L_52b4d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (237))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52b5fc;
  x[1] = (uint32_t)(0x11ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  if ((uint32_t)x[22] != 0) goto L_52b5fc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6576))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_52b5fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2333))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_52b5bc;
  x[21] = (uint32_t)(0x1ULL);
  goto L_52b5d0;
L_52b50c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xdULL);
  x[22] = (!fc) ? (uint64_t)x[8] : (uint64_t)(x[9]);
L_52b518:;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913e7aUL) + (x[22] << 0))), 1); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x64ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x913e7aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52b5fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2333))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913e89UL) + (x[22] << 0))), 1); x[22] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x913e89UL);
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_52b55c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2330))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_52b578;
L_52b550:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52b594;
  goto L_52b5fc;
L_52b55c:;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[22] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[22]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2330))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_52b550;
L_52b578:;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  x[22] = (uint32_t)((uint32_t)x[22] << ((uint32_t)x[8] & 31));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52b5fc;
L_52b594:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[8] + (40));
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5197ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z8Set_JuelP11CHAR_ACTIONiiii
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[22] = (uint64_t)r; }
  x[22] = (uint32_t)x[22];
  if (!fz) goto L_52b594;
  goto L_52b5fc;
L_52b5bc:;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x4ULL);
  x[21] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
L_52b5d0:;
  x[22] = (uint32_t)(0ULL);
L_52b5d4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (40));
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5197ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z8Set_JuelP11CHAR_ACTIONiiii
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_52b5d4;
L_52b5fc:;
  x[8] = (uint32_t)((uint32_t)x[23] | (uint32_t)x[25]);
  if ((uint32_t)x[8] == 0) goto L_52b6a8;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_52b6b8;
  if ((uint32_t)x[25] == 0) goto L_52b74c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (430))), &t, 1); }
  x[13] = (uint32_t)(0xffffffffffec0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(0xffffffffffffffffULL);
  x[21] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[25]) : (uint64_t)(uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (268))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (270))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (436))), &t, 2); }
  if (fz) goto L_52b7dc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 6));
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  goto L_52b7e4;
L_52b6a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_52bafc;
L_52b6b8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52b8cc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (430))), &t, 1); }
  x[12] = (uint32_t)(0xffffffffffec0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (268))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (270))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (436))), &t, 2); }
  if (fz) goto L_52b97c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 6));
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  goto L_52b984;
L_52b74c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (268))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (430))), &t, 1); }
  x[8] = (uint32_t)(0xffffffffffec0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (270))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (436))), &t, 2); }
  if (fz) goto L_52ba74;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 6));
  x[11] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[10]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  goto L_52ba7c;
L_52b7dc:;
  x[11] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
L_52b7e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (284))), &t, 2); }
  if (!fc) goto L_52b818;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_52b81c;
L_52b818:;
  x[8] = (uint32_t)(0ULL);
L_52b81c:;
  x[9] = (uint32_t)(0x6667ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[23] << 7);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[0] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xffecULL);
  x[8] = (uint32_t)((uint32_t)x[23] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (436))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[10]);
  x[13] = (uint32_t)(0xaaabULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (290))), &t, 2); }
  x[9] = (uint32_t)(0xaULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[10] = (uint32_t)(((uint32_t)x[23]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[23]) : 0);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1410UL)), 8); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[0]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0] * (uint32_t)x[9]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[25] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[8] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[11] = (uint32_t)(0x3ULL);
  x[12] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[0]) : 0);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (414))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_52b8ac:;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (314))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (590))), &t, 1); }
  goto L_52bafc;
L_52b8cc:;
  if ((uint32_t)x[25] == 0) goto L_52b950;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (430))), &t, 1); }
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[8] = x[19] + (290);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (268))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (270))), &t, 2); }
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[25]) : (uint64_t)(uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (436))), &t, 2); }
  x[9] = (uint32_t)(-((uint32_t)x[9] << 6));
  x[0] = (uint32_t)((uint32_t)x[10] << 2);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (284))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25] << 6);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[0]) : 0);
  x[9] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[9] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (288))), &t, 2); }
L_52b950:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (414))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (290))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (431))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (8))), &t, 8); }
  if ((((uint32_t)x[23] >> 31) & 1) != 0) goto L_52ba60;
  goto L_52bafc;
L_52b97c:;
  x[11] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
L_52b984:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (284))), &t, 2); }
  if (!fc) goto L_52b9b8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_52b9bc;
L_52b9b8:;
  x[8] = (uint32_t)(0ULL);
L_52b9bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[25] + 1) : (uint64_t)(uint32_t)x[25]);
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[20]) : (uint64_t)(uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[8] << 2);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(0xffecULL);
  x[9] = (uint32_t)((uint32_t)x[20] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (290))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[23] << 6);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[9] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[8]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[20] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] >> 1));
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (430))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  x[8] = (uint32_t)(0x400ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (312))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (414))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1410UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (590))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (8))), &t, 8); }
  if ((((uint32_t)x[23] >> 31) & 1) == 0) goto L_52bafc;
L_52ba60:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52bafc;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (284))), &t, 2); }
  goto L_52bafc;
L_52ba74:;
  x[11] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
L_52ba7c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (284))), &t, 2); }
  if (!fc) goto L_52bab0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_52bab4;
L_52bab0:;
  x[8] = (uint32_t)(0ULL);
L_52bab4:;
  x[9] = (uint32_t)(0xcccdULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[23] << 7);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[0] = x[8] >> 36;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  x[8] = (uint32_t)((uint32_t)x[23] << 6);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[0]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[8] = (uint32_t)(0xffffffffffec0000ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  if ((uint32_t)x[10] == 0) goto L_52bbe4;
L_52bafc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52bb0c;
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[19] + (229))), &t, 1); }
L_52bb0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_52bb34;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (228))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (229))), &t, 1); }
L_52bb34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  if ((uint32_t)x[8] == 0) goto L_52bb64;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2132))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52bbc4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52bbc4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e4c0UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e4c0UL);
  goto L_52bb9c;
L_52bb64:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52bb80;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
L_52bb80:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[8] = x[8] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_52bbc4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e3f0UL) + (x[8] << 3))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e3f0UL);
L_52bb9c:;
  x[0] = x[19];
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
  x[1] = (uint32_t)(0x9ULL);
  sp = sp + (112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  return lift_x01{x[0], x[1]};
L_52bbc4:;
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
L_52bbe4:;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1410UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (414))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_52b8ac;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52b1f0(0x52b1f0UL, (void *)&asm_52b1f0);
