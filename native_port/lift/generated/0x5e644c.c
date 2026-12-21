#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z24BattleMenu_HibridControlv @ 0x4e644c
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

static lift_x01 asm_4e644c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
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
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51f78UL)), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[20] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f78UL)), &t, 4); }
  x[9] = (uint32_t)(0x1b34ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e701c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e701c;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x19c8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e64d4;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e64dc;
  x[12] = 0ULL;
  x[9] = (uint32_t)(0ULL);
  goto L_4e6524;
L_4e64d4:;
  x[9] = (uint32_t)(0ULL);
  goto L_4e6544;
L_4e64dc:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[9] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1736);
  x[15] = x[12];
L_4e64f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[17] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (6))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_4e64f0;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  if (fz) goto L_4e6544;
L_4e6524:;
  x[13] = x[8] + (1728);
L_4e6528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 3))), 8); x[14] = (uint64_t)t; }
  x[12] = x[12] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e6528;
L_4e6544:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[10] = x[8] + x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e65c8;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e6564;
  x[12] = 0ULL;
  goto L_4e65a8;
L_4e6564:;
  x[12] = x[11] & 0xfffffffffffffffeULL;
  x[13] = (uint32_t)(0ULL);
  x[14] = x[8] + (1768);
  x[15] = x[12];
L_4e6574:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 0), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[14] + (-8))) + 8), 8); x[17] = (uint64_t)t; }
  x[14] = x[14] + (16);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (6))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[13] + 1) : (uint64_t)(uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  if (!fz) goto L_4e6574;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  if (fz) goto L_4e65c8;
L_4e65a8:;
  x[13] = x[8] + (1760);
L_4e65ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 3))), 8); x[14] = (uint64_t)t; }
  x[12] = x[12] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e65ac;
L_4e65c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ff8UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (fz) goto L_4e670c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e67c4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2602))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6920))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4e67c4;
  x[11] = (uint32_t)(0x19c6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 7) & 1) == 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] != 0) goto L_4e67c4;
  if ((uint32_t)x[9] != 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6594))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4e67c4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[19]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1040UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f7cUL)), &t, 4); }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (3972))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911ca0UL)), 16); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f80UL)), &t, 4); }
  x[11] = (uint32_t)(0x1eULL);
  x[19] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x4801ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[25] + (3976))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28] + (3984))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (6592))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[10] + (2588))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (2584))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (352))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6868))), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0xfULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  x[26] = x[13];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6876))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6872))), &t, 4); }
  x[27] = x[16];
  x[24] = x[17];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc520acUL)), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[17] = x[24];
  x[16] = x[27];
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = (uint32_t)(0x6c0ULL);
  x[11] = (uint32_t)(0x6cULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[24] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[24] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[24] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[24] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (96))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  if (x[12] != 0) goto L_4e7064;
  goto L_4e7050;
L_4e670c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2588))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e67c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2516))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4e67c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e67c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x3000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6592))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6952))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4e676c;
  x[0] = (uint32_t)(0ULL);
  x[19] = x[13];
  x[26] = x[16];
  x[24] = x[17];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10ItemUseEndi
  x[17] = x[24];
  x[16] = x[26];
  x[13] = x[19];
L_4e676c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[19] = (uint64_t)t; }
  x[24] = x[17];
  x[27] = x[16];
  x[26] = x[13];
  x[8] = (uint32_t)(0x1aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (3956))), &t, 2); }
  if (x[19] != 0) goto L_4e679c;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[21]), &t, 8); }
L_4e679c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327c18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager15CloseBattleMenuEv
  x[13] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  x[16] = x[27];
  x[17] = x[24];
L_4e67c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (fz) goto L_4e68a8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e6868;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e6b5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (3972))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e6800;
  x[9] = (uint32_t)((uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[13] + (3972))), &t, 4); }
L_4e6800:;
  if ((uint32_t)x[9] != 0) goto L_4e6860;
  x[9] = (uint32_t)(0xffffULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (4000))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6592))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[16]), &t, 2); }
  x[25] = x[27];
  x[27] = x[28];
  x[28] = x[24];
  x[24] = x[13];
  x[21] = x[17];
  x[22] = x[11];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549698UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12ItemUseSetupv
  x[17] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[11] = x[22];
  x[13] = x[24];
  x[24] = x[28];
  x[28] = x[27];
  x[27] = x[25];
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4e6860:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (4004))), &t, 1); }
L_4e6868:;
  x[9] = (uint32_t)(0x23e4ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e6b5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e68ec;
  x[11] = 0x4e68a0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911ce0UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x911ce0UL);
  switch (x[11]) { case 0x4e68a0ULL: goto L_4e68a0; case 0x4e68ccULL: goto L_4e68cc; case 0x4e68d4ULL: goto L_4e68d4; case 0x4e68dcULL: goto L_4e68dc; case 0x4e68e4ULL: goto L_4e68e4; case 0x4e68e8ULL: goto L_4e68e8; default: abort(); }  // jump table
L_4e68a0:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4e68e8;
L_4e68a8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (3972))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4e68bc;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (3972))), &t, 4); }
L_4e68bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x18ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e6b5c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6592))), &t, 2); }
  goto L_4e6b5c;
L_4e68cc:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4e68e8;
L_4e68d4:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_4e68e8;
L_4e68dc:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_4e68e8;
L_4e68e4:;
  x[9] = (uint32_t)(0x5ULL);
L_4e68e8:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 2); }
L_4e68ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e6920;
  x[11] = 0x4e6918ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911ce6UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x911ce6UL);
  switch (x[11]) { case 0x4e6918ULL: goto L_4e6918; case 0x4e6928ULL: goto L_4e6928; case 0x4e6930ULL: goto L_4e6930; case 0x4e6938ULL: goto L_4e6938; case 0x4e6940ULL: goto L_4e6940; case 0x4e6944ULL: goto L_4e6944; default: abort(); }  // jump table
L_4e6918:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_4e6944;
L_4e6920:;
  x[9] = (uint32_t)(0ULL);
  goto L_4e694c;
L_4e6928:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_4e6944;
L_4e6930:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_4e6944;
L_4e6938:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_4e6944;
L_4e6940:;
  x[9] = (uint32_t)(0x5ULL);
L_4e6944:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
L_4e694c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e6b5c;
  if ((uint32_t)x[9] == 0) goto L_4e6b50;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e6974;
  if ((uint32_t)x[9] != 0) goto L_4e697c;
L_4e6974:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2516))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4e6b5c;
L_4e697c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_4e6a84;
L_4e6988:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f5860UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z30Exec_MainMenuCommandSmartPhonei
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4e6ab8;
  x[0] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[10] = (uint32_t)(0x3000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6592))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6952))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ff8UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4e69cc;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10ItemUseEndi
L_4e69cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[19] = (uint64_t)t; }
  x[8] = x[21];
  x[8] = (uint32_t)(0x1aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (3956))), &t, 2); }
  if (x[19] != 0) goto L_4e69f4;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[21]), &t, 8); }
L_4e69f4:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327c18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager15CloseBattleMenuEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (!fz) goto L_4e6b50;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x64ULL);
  x[0] = (uint32_t)(0x64ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x4ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x46ULL);
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4e70d8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa0ULL);
  x[10] = (uint32_t)(0x4bULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6856))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6880))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6852))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6592))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6872))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[10] >> 10));
  x[9] = (uint32_t)((uint32_t)x[9] + (-75));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6854))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6868))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54535cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BattleAwayv
  goto L_4e6b4c;
L_4e6a84:;
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e6988;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[8] & 31));
  x[9] = (uint32_t)(0x16ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4e6988;
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_4e6b5c;
L_4e6ab8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4e6b3c;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51facUL)), 2); x[8] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fb4UL)), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fc0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fb0UL)), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fa8UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fb8UL)), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (306))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (4012))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (308))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4040))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (4000))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (4020))), &t, 2); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e6b4c;
L_4e6b3c:;
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_4e6b4c:;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4e6b50:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[13] + (3972))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
L_4e6b5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2500))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e701c;
  x[9] = (uint32_t)(0x23e4ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xb0c000UL);
  if ((uint32_t)x[9] == 0) goto L_4e6ba8;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fcaUL)), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (3728))), 1); x[12] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_4e6bb8;
  x[12] = (uint32_t)((uint32_t)x[12] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (3728))), &t, 1); }
  if ((fc && !fz)) goto L_4e6bd4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (4042))), &t, 1); }
  goto L_4e6bd4;
L_4e6ba8:;
  x[10] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (3728))), &t, 1); }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e6bd4;
L_4e6bb8:;
  x[12] = (uint32_t)((uint32_t)x[12] + (2));
  x[13] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xc0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (3728))), &t, 1); }
  if (!fc) goto L_4e6bd4;
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (4042))), &t, 1); }
L_4e6bd4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (4008))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e6be4;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (4008))), &t, 2); }
L_4e6be4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4040))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e6bf4;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (4040))), &t, 2); }
L_4e6bf4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (3976))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e6c04;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (3976))), &t, 2); }
L_4e6c04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (3956))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_4e6c14;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (3956))), &t, 2); }
L_4e6c14:;
  { u128 t = 0; memcpy(&t, (const void *)((x[28] + (3984))), 16); v[0] = (u128)t; }
  v[1] = ((u128)0x1000100010001ULL << 64) | 0x1000100010001ULL;
  v[0] = lift_vi(0, v[0], v[1], 16, 8);
  v[1] = ((u128)0x14001400140014ULL << 64) | 0x14001400140014ULL;
  { u128 a_ = v[0], b_ = v[1], d_ = v[0], r_ = 0; for (int i = 0; i < 8; ++i) { uint64_t x = (uint64_t)(a_ >> (16 * i)) & 0xffffULL, y = (uint64_t)(b_ >> (16 * i)) & 0xffffULL; int64_t sx = (int64_t)(int16_t)x, sy = (int64_t)(int16_t)y; (void)sx; (void)sy; uint64_t z = (sx < sy ? x : y); r_ |= (u128)(z & 0xffffULL) << (16 * i); } v[0] = r_; }  // smin
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28] + (3984))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6592))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4e6e08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2dc0UL)), 8); x[10] = (uint64_t)t; }
  x[26] = 0ULL;
  x[27] = (uint32_t)(0x23e4ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[11] + (12));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[20] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[10] + (68));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0x911d72UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x911d80UL);
  if (!fz) goto L_4e6ca4;
  goto L_4e6cbc;
L_4e6c88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
L_4e6c90:;
  x[26] = x[26] + (1);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e6d50;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4e6cbc;
L_4e6ca4:;
  x[10] = x[26] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (x[10] << 0))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[10] << 0))), 2); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[11]);
  x[22] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[10]);
  goto L_4e6cc4;
L_4e6cbc:;
  x[21] = (uint32_t)(0xb9ULL);
  x[22] = (uint32_t)(0xd4ULL);
L_4e6cc4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(((uint64_t)(uint32_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e6c90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[26] + (64));
  x[2] = sp + (36);
  x[3] = sp + (36);
  x[4] = sp + (36);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1040UL)), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  x[2] = sp + (36);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[3] = sp + (36);
  x[4] = sp + (36);
  x[1] = (uint32_t)((uint32_t)x[9] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5137f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Get_AnimeControlDataPviPhS0_S0_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4e6c88;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51facUL)), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fb4UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fd0UL)), &t, 1); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e6c88;
L_4e6d50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x101ULL);
  x[0] = x[9] + (1216);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b28UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fa0UL)), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fc8UL)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x10000ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  x[9] = (uint32_t)(0xcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[8] + (2457));
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[12] = (uint32_t)(0xffffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51f88UL)), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 16));
  if ((uint32_t)x[10] == 0) goto L_4e6e1c;
  x[11] = (uint32_t)(0x8889ULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x88880000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 4));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  x[11] = (uint32_t)(0x40ULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e6e6c;
L_4e6e08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e7010;
L_4e6e1c:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51f74UL)), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((uint32_t)x[10] == 0) goto L_4e6e68;
  x[11] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 34);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  goto L_4e6e6c;
L_4e6e68:;
  x[10] = (uint32_t)(0x40ULL);
L_4e6e6c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  x[6] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[4] = (uint32_t)(0x1eULL);
  x[1] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[11] = (uint64_t)t; }
  x[5] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)((uint32_t)x[11] + (46));
  x[11] = (uint32_t)(0xc8ULL);
  x[3] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5409bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawMildWindowPmiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9121c8UL) + (x[8] << 2))), 4); x[0] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9121c8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549f5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12MessageWidthis
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2018ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4e6f08;
  x[19] = 0ULL;
  x[21] = (uint32_t)(0x2028ULL);
  x[22] = (uint32_t)(0x2018ULL);
  goto L_4e6ee8;
L_4e6ed4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[19] = x[19] + (1);
  x[21] = x[21] + (120);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4e6f08;
L_4e6ee8:;
  x[9] = x[8] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-8))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_4e6ed4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  goto L_4e6ed4;
L_4e6f08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4e6fe0;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fd0UL)), 1); x[8] = (uint64_t)t; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4e700c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fa8UL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51facUL)), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fb0UL)), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(0x1b26ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fb4UL)), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4024))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1c7ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[16] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[13] = (uint32_t)(0xffffULL);
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] & 0xfc0ULL;
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[16] + (x[8] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (3956))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] >> 16));
  x[11] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[15] << 1));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[14] + (uint64_t)((int32_t)(uint32_t)x[9] >> 16));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  if ((uint32_t)x[10] == 0) goto L_4e6ff4;
  x[11] = (uint32_t)(0xaaabULL);
  x[10] = (uint32_t)((uint32_t)x[10] << 7);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 34);
  x[6] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  goto L_4e6ff8;
L_4e6fe0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fd0UL)), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e7010;
L_4e6ff4:;
  x[6] = (uint32_t)(0x80ULL);
L_4e6ff8:;
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[3] = (uint32_t)(0x3fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e83b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_SystemIcon2Pmiiiiii
L_4e700c:;
  x[8] = (uint32_t)(0x1ULL);
L_4e7010:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (4004))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (73))), &t, 1); }
L_4e701c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e7188;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_4e704c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[12]), &t, 1); }
L_4e7050:;
  x[10] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x6e0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4e7148;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[12] = (uint64_t)t; }
  if (x[12] == 0) goto L_4e7050;
L_4e7064:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (423))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (422))), 1); x[13] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_4e708c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_4e708c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (48))), 4); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_4e708c;
  x[12] = x[17] + x[13];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (36))), &t, 1); }
  goto L_4e7050;
L_4e708c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2058))), 1); x[15] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4e70ac;
L_4e7098:;
  x[12] = x[17] + x[13];
  x[12] = x[12] + (36);
  if ((uint32_t)x[9] == 0) goto L_4e704c;
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(x[12]), &t, 1); }
  goto L_4e7050;
L_4e70ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4e7098;
  if ((uint32_t)x[14] != 0) goto L_4e7098;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2094))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4e70cc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (2054))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_4e7098;
L_4e70cc:;
  x[12] = x[17] + x[13];
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[12] + (36))), &t, 1); }
  goto L_4e7050;
L_4e70d8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if (x[0] == 0) goto L_4e6b50;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3028UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1e0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (28))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3cULL);
  x[2] = (uint32_t)(0xcaULL);
  x[3] = (uint32_t)(0x270fULL);
  x[4] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  goto L_4e6b50;
L_4e7148:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (36))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (37))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (38))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (39))), 1); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[17] + (9))), &t, 1); }
  x[13] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0420UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  goto L_4e67c4;
L_4e7188:;
  abort();
  goto L_4e7190;
L_4e7190:;
  x[20] = x[0];
  x[0] = x[19];
  lift_delete((void *)x[0]);
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4e644c(0x4e644cUL, (void *)&asm_4e644c);
