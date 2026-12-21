#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x473e40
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

static lift_x01 asm_473e40(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[10] = (uint64_t)t; }
  x[19] = x[0];
  x[21] = x[0] + (16);
  if ((uint32_t)x[8] == 0) goto L_473edc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (15)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (15);
  if ((uint32_t)x[9] == 0) goto L_473f2c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[27] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (109)), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (109);
  if ((uint32_t)x[9] == 0) goto L_473eb0;
  if ((uint32_t)x[10] != 0) goto L_473eb0;
  x[9] = x[27] + (265);
  x[10] = (uint32_t)(0x8080ULL);
  x[11] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (267))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
L_473eb0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_474044;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_474054;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_474068;
  x[23] = (uint32_t)(0xb0ULL);
  x[25] = (uint32_t)(0xc0ULL);
  x[24] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x3ULL);
  goto L_473f90;
L_473edc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (31))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (60))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (80))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (90))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (100))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (110))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (130))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (140))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (150))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (170))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (180))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (190))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[21] = x[21] + (15);
L_473f2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (109))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_473f78;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (60))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (70))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (80))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (90))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (100))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (110))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (120))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (130))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (140))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (150))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (170))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (180))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (190))), &t, 1); }
L_473f78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[27] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0ULL);
  x[8] = x[8] + (109);
L_473f90:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[26] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4741f4;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_474024;
  x[9] = (uint32_t)((uint32_t)x[10] & 0x3fULL);
  x[11] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[23] + (-128));
  x[9] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)((uint32_t)x[25] + (-128));
  x[11] = (uint32_t)((uint32_t)x[24] + (-128));
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[13] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[9] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 5);
  x[11] = (uint32_t)((uint32_t)x[11] ^ 0x80ULL);
  x[12] = (uint32_t)((uint32_t)x[12] >> 5);
  x[9] = (uint32_t)((uint32_t)x[9] >> 5);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (265))), &t, 1); }
  x[11] = (uint32_t)((uint32_t)x[12] ^ 0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[27] + (266))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (267))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4741f4;
L_474024:;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x1fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4741f4;
  x[28] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (40)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (40);
  x[20] = x[28] + (-8);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474078;
  x[22] = 0ULL;
  goto L_4741a0;
L_474044:;
  x[23] = (uint32_t)(0x80ULL);
  x[25] = (uint32_t)(0xa0ULL);
  x[24] = (uint32_t)(0xc0ULL);
  goto L_473f90;
L_474054:;
  x[23] = (uint32_t)(0xd0ULL);
  x[24] = (uint32_t)(0xa8ULL);
  x[9] = (uint32_t)(0x3ULL);
  x[25] = (uint32_t)(0xa8ULL);
  goto L_473f90;
L_474068:;
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0ULL);
  goto L_473f90;
L_474078:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (18)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (18);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47408c;
  x[22] = (uint32_t)(0x1ULL);
  goto L_4741a0;
L_47408c:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (28)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (28);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4740a0;
  x[22] = (uint32_t)(0x2ULL);
  goto L_4741a0;
L_4740a0:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (38)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (38);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4740b4;
  x[22] = (uint32_t)(0x3ULL);
  goto L_4741a0;
L_4740b4:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (48)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (48);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4740c8;
  x[22] = (uint32_t)(0x4ULL);
  goto L_4741a0;
L_4740c8:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (58)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (58);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4740dc;
  x[22] = (uint32_t)(0x5ULL);
  goto L_4741a0;
L_4740dc:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (68)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (68);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4740f0;
  x[22] = (uint32_t)(0x6ULL);
  goto L_4741a0;
L_4740f0:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (78)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (78);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474104;
  x[22] = (uint32_t)(0x7ULL);
  goto L_4741a0;
L_474104:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (88)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (88);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474118;
  x[22] = (uint32_t)(0x8ULL);
  goto L_4741a0;
L_474118:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (98)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (98);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47412c;
  x[22] = (uint32_t)(0x9ULL);
  goto L_4741a0;
L_47412c:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (108)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (108);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474140;
  x[22] = (uint32_t)(0xaULL);
  goto L_4741a0;
L_474140:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (118)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (118);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474154;
  x[22] = (uint32_t)(0xbULL);
  goto L_4741a0;
L_474154:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (128)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (128);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474168;
  x[22] = (uint32_t)(0xcULL);
  goto L_4741a0;
L_474168:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (138)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (138);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47417c;
  x[22] = (uint32_t)(0xdULL);
  goto L_4741a0;
L_47417c:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (148)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (148);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_474190;
  x[22] = (uint32_t)(0xeULL);
  goto L_4741a0;
L_474190:;
  x[28] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28] + (158)), 1); x[8] = (uint64_t)t; }
  x[28] = x[28] + (158);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4741f4;
  x[22] = (uint32_t)(0xfULL);
L_4741a0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)((uint32_t)x[0] & 0xcULL);
  x[8] = x[20] + x[22] * x[8];
  x[10] = (uint32_t)(0x700ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (152))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (156))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0xffffffffc2000000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 2); }
L_4741f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (198))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (198))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (197))), 1); x[9] = (uint64_t)t; }
  x[20] = x[0];
  x[8] = x[8] + (x[8] << 4);
  x[8] = x[9] + x[8];
  x[22] = x[8] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2eULL);
  x[9] = x[9] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[2] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1990ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[1] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x7fc90000ULL);
  x[14] = (uint32_t)(0x199fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[13] = (uint32_t)((uint32_t)x[2] >> 4);
  x[15] = (uint32_t)(0x2890ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[13] & 0x10ULL);
  x[16] = (uint32_t)(0x289fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (32))), &t, 2); }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xfULL) | (((uint32_t)x[1] >> 6) & 0xfULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[14] | 0x20ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[14] = (uint64_t)t; }
  x[8] = 0ULL;
  x[17] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x1dffULL);
  x[13] = (uint32_t)(0xa00ULL);
  x[15] = x[22] << 3;
  goto L_474384;
L_4742b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[17]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (34))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
L_4742d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[17] = (uint32_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (38))), 2); x[1] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (38))), 2); x[1] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (38))), 2); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[16] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[16] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[16] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[16] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[16]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[16] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[1] = (uint64_t)t; }
  x[16] = x[14] + x[16] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[15] << 0))), 8); x[16] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[1]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[16] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[1] = (uint64_t)t; }
  x[16] = x[14] + x[16] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[15] << 0))), 8); x[2] = (uint64_t)t; }
  x[3] = x[1] + (48);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[11]), &t, 8); }
  x[1] = (x[1] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[16] + (x[15] << 0))), &t, 8); }
L_474378:;
  x[8] = x[8] + (10);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xa0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4744b0;
L_474384:;
  x[16] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 1); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 0) & 1) == 0) goto L_474378;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (38))), 2); x[2] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 1) & 1) != 0) goto L_4743bc;
  x[17] = (uint32_t)((uint32_t)x[2] + (4));
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (38))), &t, 2); }
  if ((fn != fv)) goto L_4743d0;
  x[1] = (uint32_t)((uint32_t)x[1] | 0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[16] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[16] + (40))), &t, 1); }
  goto L_4743d0;
L_4743bc:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-2));
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (38))), &t, 2); }
  if ((fz || fn != fv)) goto L_4744a8;
L_4743d0:;
  x[2] = x[19] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (36))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4743e8;
  x[17] = (uint32_t)((uint32_t)x[17] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[2] + (36))), &t, 2); }
L_4743e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_474404;
  x[2] = x[19] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (34))), 2); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (34))), &t, 2); }
L_474404:;
  x[2] = x[19] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[17] << 48)) >> 56));
  if ((((uint32_t)x[1] >> 2) & 1) != 0) goto L_474438;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[17]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
  goto L_474458;
L_474438:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[17]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[17]);
L_474458:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (28))), &t, 2); }
  x[2] = x[19] + x[8];
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (40))), 1); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (34))), 2); x[1] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[3] >> 3) & 1) == 0) goto L_4742b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[1]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + (34))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[17]);
  goto L_4742d0;
L_4744a8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[16] + (40))), &t, 1); }
  goto L_474378;
L_4744b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (109))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & ~(uint32_t)x[17]);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4744d4;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
L_4744d4:;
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_473e40(0x473e40UL, (void *)&asm_473e40);
