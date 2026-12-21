#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17Draw_AnimeRingTexPv @ 0x506abc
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

static lift_x01 asm_506abc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  sp = sp + (-704);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (216))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (212))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (208))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (102))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_506b0c;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (102))), &t, 2); }
  goto L_5074a0;
L_506b0c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (164))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (166))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (168))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (164))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_506b5c;
L_506b34:;
  x[11] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_506c04;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_506b8c;
  if ((uint32_t)x[11] == 0) goto L_506c04;
  x[24] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (140))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (140))) + 4), &t, 4); }
  x[19] = (uint32_t)(0ULL);
  goto L_506cb0;
L_506b5c:;
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (168))), &t, 1); }
  if (fz) goto L_506c94;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_506bb4;
  x[12] = (uint32_t)((uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11]);
  if ((uint32_t)x[12] != 0) goto L_506b34;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (104))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (164))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (166))), &t, 2); }
L_506b8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0x1000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (14))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 1); x[24] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (15))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (140))), &t, 4); }
  goto L_506cb8;
L_506bb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (88))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_506c94;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (164))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (134))), &t, 2); }
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (166))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (136))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (14))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (140))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (138))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (22))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (20))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (143))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (141))), &t, 2); }
  x[10] = (uint32_t)(0x2ULL);
L_506c04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (134))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (138))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (139))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (140))), 1); x[24] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_506cac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (136))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (141))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[19]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[11] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[9]) : 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (142))), 1); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[19]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (143))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[24]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[11] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[11] / (int32_t)(uint32_t)x[9]) : 0);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[10]);
  x[24] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (140))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (140))) + 4), &t, 4); }
  if (!fz) goto L_506cb0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (122))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (124))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[10] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  goto L_506cb8;
L_506c94:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5074a0;
L_506cac:;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (140))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (140))) + 4), &t, 4); }
L_506cb0:;
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
L_506cb8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (96))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (98))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (100))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (228);
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[4] = sp + (224);
  x[5] = sp + (220);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (228))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (224))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5cd4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte10PushMatrixEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (184))), &t, 8); }
  x[9] = (uint32_t)(0x5556ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x55550000ULL);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (7952))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[0] = sp + (200);
  x[1] = sp + (368);
  x[8] = x[8] * x[9];
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (192))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (106))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (200))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (108))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (202))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (110))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (204))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e35a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos210RRotMatrixEPKN8xpLibgte7SVECTOREPNS0_6MATRIXE
  x[0] = sp + (368);
  x[1] = sp + (184);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11TransMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = sp + (368);
  x[1] = sp + (168);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (168))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (168))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (176))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5e54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte11ScaleMatrixEPNS_6MATRIXEPKNS_6VECTORE
  x[0] = sp + (368);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte17_gte_SetRotMatrixEPKNS_6MATRIXE
  x[0] = sp + (368);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f0238UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte19_gte_SetTransMatrixEPKNS_6MATRIXE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  if (x[10] == 0) goto L_506dc4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (40))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  if (x[8] == 0) goto L_506dd8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (798))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[12] = x[22];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((fz || fn != fv)) goto L_506e04;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12] + (88)), 8); x[8] = (uint64_t)t; }
  x[12] = x[12] + (88);
  x[9] = x[9] + (128);
  x[10] = x[9] + (x[10] << 3);
  x[23] = x[9] + (x[11] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (152))), &t, 8); }
  x[10] = x[10] + (x[20] << 3);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_506e2c;
  goto L_506eb4;
L_506dc4:;
  x[10] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (88)), 8); x[8] = (uint64_t)t; }
  x[10] = x[10] + (88);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (152))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  goto L_506de4;
L_506dd8:;
  x[11] = x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (88)), 8); x[8] = (uint64_t)t; }
  x[11] = x[11] + (88);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (152))), &t, 8); }
L_506de4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[20] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 3);
  x[23] = x[9] + (128);
  x[9] = x[23] + (x[20] << 3);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_506e2c;
  goto L_506eb4;
L_506e04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12] + (88)), 8); x[8] = (uint64_t)t; }
  x[12] = x[12] + (88);
  x[9] = x[9] + (128);
  x[11] = x[9] + (x[11] << 3);
  x[23] = x[9] + (x[10] << 3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (152))), &t, 8); }
  x[11] = x[11] + (x[20] << 3);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_506eb4;
L_506e2c:;
  x[9] = 0ULL;
  x[10] = x[22] + (144);
  x[11] = x[22] + (56);
  goto L_506e70;
L_506e3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-32))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[13] = (uint64_t)t; }
  x[8] = x[8] + x[13];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[11] + (-32))), &t, 8); }
L_506e4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (8))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_506e5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[12] = (uint64_t)t; }
  x[9] = x[9] + (1);
  x[11] = x[11] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_506eb4;
L_506e70:;
  x[12] = x[10] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 1); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (8))), &t, 1); }
  if (!fz) goto L_506e5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (4))), &t, 1); }
  if ((fc && !fz)) goto L_506e3c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[11] + (-32))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (4))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-32))), 8); x[8] = (uint64_t)t; }
  goto L_506e4c;
L_506eb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_506ecc;
  x[9] = (uint32_t)(0x1000ULL);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? ((uint32_t)x[9] / (uint32_t)x[10]) : 0);
  goto L_506ed0;
L_506ecc:;
  x[9] = (uint32_t)(0ULL);
L_506ed0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (29))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (130))), 2); x[25] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (84))), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (88))), &t, 8); }
  x[27] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 4); }
  if ((uint32_t)x[11] == 0) goto L_506efc;
  x[8] = (uint32_t)((uint32_t)x[27] >> 7);
  x[8] = (uint32_t)(((uint32_t)x[11]) ? ((uint32_t)x[8] / (uint32_t)x[11]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (148))), &t, 4); }
  goto L_506f00;
L_506efc:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (148))), &t, 4); }
L_506f00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (160))), 4); x[19] = (uint64_t)t; }
  x[0] = x[29] + (-112);
  x[1] = sp + (400);
  x[2] = sp + (164);
  x[3] = sp + (160);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-112))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-108))), &t, 2); }
  x[28] = x[29] + (-112);
  x[21] = sp + (400);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((sp + (64))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (140))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (140))) + 4), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[12] = x[22];
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[10] = (uint32_t)(0x2cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[11] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (88))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (16))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (31))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[10] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_50744c;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(sp), &t, 8); }
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[9] = (uint64_t)t; }
  x[10] = x[23] - (x[20] << 3);
  x[14] = x[21] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (48))), &t, 8); }
  x[10] = x[12] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((sp + (24))), &t, 8); }
  x[14] = (uint32_t)(0xffffffffffffffffULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((sp + (104))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[17] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[19] & 0x7ULL);
  x[11] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[27] >> 8));
  x[12] = sp + (232);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (12));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x7ULL) | (((uint32_t)x[19] >> 0) & 0x7ULL));
  x[22] = x[0];
  x[13] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[23] = x[28] + (8);
  x[10] = x[12] + (4);
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (60))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
L_50700c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (27))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (144))), &t, 4); }
  x[10] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[13] / (uint32_t)x[9]) : 0);
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 3))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (26))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (27))), 1); x[11] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((sp + (124))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (124))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (132))) + 4), &t, 4); }
  if ((uint32_t)x[17] == 0) goto L_507044;
  x[10] = (uint32_t)(((uint32_t)x[17]) ? ((uint32_t)x[10] / (uint32_t)x[17]) : 0);
L_507044:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[27] = (uint64_t)t; }
  x[9] = x[20] + (20);
  x[25] = sp + (400);
  x[19] = x[17];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (140))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (96))), &t, 8); }
L_50705c:;
  x[9] = (uint32_t)((uint32_t)x[28] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[28] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-112);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-112))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (30))), 1); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[24]);
  x[9] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[11] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  x[12] = (uint32_t)((uint32_t)x[12] >> 12);
  x[9] = (uint32_t)((uint32_t)x[9] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[29] + (-110))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[29] + (-108))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-104))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (33))), 1); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 12);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] >> 7));
  x[2] = sp + (164);
  x[3] = sp + (160);
  x[1] = x[25];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-102))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (-4))), &t, 4); }
  x[1] = x[25] + (8);
  x[2] = sp + (164);
  x[3] = sp + (160);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6110UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte12RotTransPersEPKNS_7SVECTOREPiS3_S3_
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(x[27]), &t, 4); }
  if (x[19] == 0) goto L_507154;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (148))), 4); x[8] = (uint64_t)t; }
  x[19] = x[19] + (-1);
  x[25] = x[25] + (16);
  x[27] = x[27] + (8);
  x[28] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  goto L_50705c;
L_507154:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 0), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (136))) + 4), 4); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5072d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (21))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_507198;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (208))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (25))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (216))), &t, 2); }
  goto L_5071b0;
L_507198:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[1] = (uint64_t)t; }
  x[2] = sp + (208);
  x[3] = sp + (216);
  x[4] = sp + (212);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[17] = (uint64_t)t; }
L_5071b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_50721c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if (fz) goto L_5071f8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_507238;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (21))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_507258;
  x[9] = (uint32_t)((uint32_t)x[10] & 0x3ULL);
  x[9] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1);
  x[11] = (uint32_t)(0x1970ULL);
  goto L_507264;
L_5071f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (212))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0x3ULL);
  x[11] = (uint32_t)(0x1940ULL);
  x[10] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6528))), 2); x[10] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 1);
  x[9] = x[9] + x[11];
  goto L_50728c;
L_50721c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (212))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x1940ULL);
  x[9] = x[8] + (x[9] << 1);
  x[9] = x[9] + x[10];
  x[10] = (uint32_t)(0x1ULL);
  goto L_50728c;
L_507238:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (21))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_507278;
  x[9] = x[8] + (x[10] << 1);
  x[11] = (uint32_t)(0x1930ULL);
  x[9] = x[9] + x[11];
  goto L_50728c;
L_507258:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (212))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0x1940ULL);
  x[9] = x[8] + (x[9] << 1);
L_507264:;
  x[10] = x[10] & 0x3ULL;
  x[10] = x[8] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6512))), 2); x[10] = (uint64_t)t; }
  x[9] = x[9] + x[11];
  goto L_50728c;
L_507278:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (212))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x1940ULL);
  x[9] = x[8] + (x[9] << 1);
  x[9] = x[9] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[10] = (uint64_t)t; }
L_50728c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (23))), 1); x[11] = (uint64_t)t; }
  x[8] = x[8] + (x[10] << 5);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (x[11] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (5424))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (108))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_5072d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  x[8] = (x[8] >> 1) & 0x3ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x912a40UL) + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[8]);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x912a40UL);
L_5072d4:;
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (104))), &t, 4); }
L_5072d8:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (216))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (208))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] << 8);
  x[12] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[11] << 16));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[1] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (16))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[2] << 16));
  x[9] = (uint32_t)((uint32_t)x[9] + (-256));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (40))), &t, 4); }
  if ((uint32_t)x[17] == 0) goto L_507414;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[11] = x[17];
  goto L_50735c;
L_50734c:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (16);
  x[9] = x[9] + (8);
  if (fz) goto L_507414;
L_50735c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-16))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (-14))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (20))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (-8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (-6))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (28))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1384))), 8); x[13] = (uint64_t)t; }
  x[14] = x[13] + (48);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[12] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[22] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[22]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (-4))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (-4))) + 4), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[12] >> 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = ((!fz && fn == fv)) ? (uint64_t)x[16] : (uint64_t)(x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[12]), &t, 8); }
  if (!fc) goto L_50734c;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  x[12] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (40))), &t, 1); }
  goto L_50734c;
L_507414:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_507440;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (124))), 4); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[9]);
  goto L_50700c;
L_507440:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_50744c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xc5ULL);
  x[1] = (uint32_t)(0x70ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (130))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (114))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (106))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (116))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (108))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (118))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (110))), 2); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[16] + (130))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (106))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[16] + (108))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (110))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f61c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte13SetGeomOffsetEii
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f5d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgte9PopMatrixEv
L_5074a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5074d0;
  sp = sp + (704);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_5074d0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_506abc(0x506abcUL, (void *)&asm_506abc);
