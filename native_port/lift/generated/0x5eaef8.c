#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Draw_ItemListBoxi @ 0x4eaef8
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

static lift_x01 asm_4eaef8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  x[10] = (uint32_t)(0x2040ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[28] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[19];
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fd9UL)), 1); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4eb080;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[12] = (uint32_t)(0x2040ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[20] = (uint64_t)t; }
  x[11] = x[8] + x[28] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[20]));
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (4057))), &t, 1); }
  if ((((uint32_t)x[10] >> 12) & 1) == 0) goto L_4eafac;
  x[9] = (uint32_t)(0x78ULL);
  x[9] = x[8] + x[28] * x[9];
  x[11] = (uint32_t)(0x2090ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4eb0bc;
L_4eafac:;
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  if ((((uint32_t)x[9] >> 14) & 1) == 0) goto L_4eafc8;
  x[10] = (uint32_t)(0x78ULL);
  x[10] = x[8] + x[28] * x[10];
  x[11] = (uint32_t)(0x2090ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4eb0e0;
L_4eafc8:;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4eb090;
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_4eb25c;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2084ULL);
  x[11] = (uint32_t)(0x2088ULL);
  x[9] = x[8] + x[28] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2089ULL);
  x[11] = x[9] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4eb170;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4eb170;
  x[8] = (uint32_t)((uint32_t)x[9] + (10));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x2084ULL);
  x[12] = (uint32_t)(0x2088ULL);
  x[13] = x[8] + x[28] * x[9];
  x[10] = (uint32_t)(0x2089ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[11] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[12] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4eb1b0;
  x[10] = (uint32_t)(0x78ULL);
  x[10] = x[28] * x[10];
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[11] = (uint32_t)(0x208aULL);
  x[8] = x[8] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2084ULL);
  x[11] = (uint32_t)(0x2088ULL);
  x[8] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[10] = (uint32_t)(0x2089ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  goto L_4eb1b0;
L_4eb080:;
  x[8] = (uint32_t)(0x1ULL);
  x[20] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4057))), &t, 1); }
  goto L_4eb25c;
L_4eb090:;
  x[9] = (uint32_t)(0x78ULL);
  x[9] = x[8] + x[28] * x[9];
  x[10] = (uint32_t)(0x2089ULL);
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4eb150;
  x[8] = (uint32_t)((uint32_t)x[10] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_4eb1b0;
L_4eb0bc:;
  x[9] = (uint32_t)(0x78ULL);
  x[9] = x[8] + x[28] * x[9];
  x[10] = (uint32_t)(0x208aULL);
  x[9] = x[9] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4eb1e8;
  x[8] = (uint32_t)((uint32_t)x[10] + (-1));
L_4eb0d8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  goto L_4eb220;
L_4eb0e0:;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x208aULL);
  x[11] = (uint32_t)(0x2088ULL);
  x[12] = x[8] + x[28] * x[9];
  x[9] = x[12] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4eb1c4;
  x[9] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x2089ULL);
  x[12] = (uint32_t)(0x2084ULL);
  x[9] = x[8] + x[28] * x[9];
  x[8] = x[9] + x[11];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4eb230;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2090ULL);
  x[8] = x[8] + x[28] * x[9];
  x[9] = (uint32_t)(0x4ULL);
  goto L_4eb21c;
L_4eb150:;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[28] * x[9];
  x[9] = (uint32_t)(0x208aULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4eb25c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  goto L_4eb1b0;
L_4eb170:;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[11] = (uint32_t)(0x78ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x9ULL);
  x[11] = x[28] * x[11];
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[12] = (uint32_t)(0x208aULL);
  x[8] = x[8] + x[11];
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4eb25c;
L_4eb1b0:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_4eb25c;
L_4eb1c4:;
  if ((fz || fn != fv)) goto L_4eb230;
  x[12] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[28] * x[12];
  x[12] = (uint32_t)(0x2084ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4eb9dc;
  x[8] = (uint32_t)((uint32_t)x[11] + (1));
  goto L_4eb0d8;
L_4eb1e8:;
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[28] * x[9];
  x[9] = (uint32_t)(0x2089ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4eb230;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2090ULL);
  x[8] = x[8] + x[28] * x[9];
  x[9] = (uint32_t)(0xfffcULL);
L_4eb21c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 2); }
L_4eb220:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_4eb230:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2089ULL);
  x[8] = x[8] + x[28] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f7cUL)), &t, 4); }
  x[9] = (uint32_t)(0x208aULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51f80UL)), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4eb25c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2089ULL);
  x[11] = (uint32_t)(0x208aULL);
  x[8] = x[8] + x[28] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2087ULL);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[20]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4eb2e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[28] * x[9];
  x[9] = (uint32_t)(0x2084ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4eb328;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[28] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8264))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_4eb338;
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_4eb338;
L_4eb2e4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1290))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[20]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4eb338;
  x[0] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e9470UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Delete_ChildWindowi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2053ULL);
  x[10] = (uint32_t)(0x204bULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc51fdcUL)), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  goto L_4eb9ac;
L_4eb328:;
  x[0] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
L_4eb338:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[20] = x[28] * x[9];
  x[10] = (uint32_t)(0x2023ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[0] = (uint64_t)t; }
  x[17] = x[8] + x[20];
  x[12] = (uint32_t)(0x2038ULL);
  x[13] = (uint32_t)(0x203aULL);
  x[14] = (uint32_t)(0x203cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  x[19] = (uint32_t)(0x2088ULL);
  x[15] = (uint32_t)(0x2086ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (x[12] << 0))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (x[13] << 0))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (x[14] << 0))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (x[19] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (x[15] << 0))), 1); x[15] = (uint64_t)t; }
  x[17] = x[0] + (24);
  x[11] = (uint32_t)(0x18ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  x[22] = x[9] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[13] << 16);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  x[9] = (uint32_t)((uint32_t)x[12] + (6));
  x[8] = (uint32_t)((uint32_t)x[8] + (1245184));
  x[10] = (uint32_t)((uint32_t)x[10] + (-15));
  x[16] = (uint32_t)(0x2020ULL);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0x42200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[8] = x[11] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[0] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[0] + (8))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15] * (uint32_t)x[1]);
  x[12] = (uint32_t)((uint32_t)x[12] << 16);
  x[12] = (uint32_t)((uint32_t)x[12] + (1441792));
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x42ffffffULL);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = (x[0] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (1232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[13] = (uint64_t)t; }
  x[25] = x[22] + (1232);
  x[14] = x[13] + (24);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[13] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[13] + (8))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[13] + (16))), &t, 4); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  x[9] = x[22] + (1216);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[22] + (1232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[21] = (uint64_t)t; }
  x[9] = x[21] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (1232))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2084ULL);
  x[21] = (x[21] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[22] + (1232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[19] << 0))), 1); x[4] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4eb4f8;
  x[6] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2038ULL);
  x[11] = (uint32_t)(0x203cULL);
  x[13] = (uint32_t)(0x2086ULL);
  x[8] = x[8] + x[28] * x[9];
  x[12] = (uint32_t)(0x203aULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 2); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 1); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2089ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[5] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL | 0x4ULL);
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13] * (uint32_t)x[4]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[2] = (uint32_t)((uint32_t)x[12] + (19));
  x[1] = (uint32_t)((uint32_t)x[8] + (-17));
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ea00cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10VScrollBarPmssssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
L_4eb4f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911d9aUL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)(0x65ULL);
  x[20] = x[28] * x[11];
  x[19] = (uint32_t)(0x2038ULL);
  x[12] = (uint32_t)(0x203aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[8] = x[8] + x[20];
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[21]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[4] = (uint32_t)(0x7ULL);
  x[1] = (uint32_t)((uint32_t)x[9] + (9));
  x[22] = (uint32_t)((uint32_t)x[8] + (4));
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[25];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = x[21];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54a0ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12BtlAscii8OutPmiiPKciii
  x[8] = (uint32_t)(0x754eULL);
  x[9] = (uint32_t)(0x6562ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x626d0000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x720000ULL);
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (3))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54a058UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Get_Ascii8WidthPci
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x203cULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[4] = (uint32_t)(0x7ULL);
  x[8] = x[8] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[19] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[8] + (-16));
  x[0] = x[25];
  x[3] = x[21];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54a0ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12BtlAscii8OutPmiiPKciii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2090ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (24))), &t, 8); }
  x[9] = x[8] + x[20];
  x[9] = x[9] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  if ((uint32_t)x[10] == 0) goto L_4eb65c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[8] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2086ULL);
  x[11] = (uint32_t)(0x2090ULL);
  x[9] = x[8] + x[28] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)((uint32_t)x[10] + (19));
  if ((fn != fv)) goto L_4eb664;
  x[9] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)(0x2089ULL);
  x[9] = x[8] + x[28] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2088ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 1); x[27] = (uint64_t)t; }
  x[20] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[10] + (x[11] << 1);
  x[25] = x[9] + (-2);
  goto L_4eb6d0;
L_4eb65c:;
  x[26] = (uint32_t)(0x13ULL);
  goto L_4eb668;
L_4eb664:;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_4eb6a8;
L_4eb668:;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2084ULL);
  x[11] = (uint32_t)(0x2088ULL);
  x[9] = x[8] + x[28] * x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4eb7f0;
  x[11] = (uint32_t)(0x2089ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[11] << 0))), 1); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  x[25] = x[10] + (x[9] << 1);
  goto L_4eb6d0;
L_4eb6a8:;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2088ULL);
  x[12] = (uint32_t)(0x2089ULL);
  x[9] = x[8] + x[28] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[12] << 0))), 1); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint32_t)x[10] + (1));
  x[25] = x[11] + (x[9] << 1);
L_4eb6d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[28] = x[28] * x[9];
L_4eb6e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[10] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + x[28];
  x[13] = (uint32_t)(0x203aULL);
  x[22] = x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2082ULL);
  x[24] = (uint32_t)(0x2038ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (x[10] << 1);
  x[10] = (uint32_t)(0x2086ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[13]);
  x[1] = (uint32_t)((uint32_t)x[12] + (9));
  x[23] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[20] * (uint32_t)x[8]);
  x[8] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[3] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0x18aULL);
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[25] = x[25] + (2);
  x[1] = (uint32_t)(0x40ULL);
  x[0] = x[21];
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2746))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e8554UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4e8554
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54a058UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Get_Ascii8WidthPci
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[10] = (uint32_t)(0x203cULL);
  x[6] = (uint32_t)(0x8080ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = x[21];
  x[4] = (uint32_t)(0ULL);
  x[8] = x[8] + x[28];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[24] << 0))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[8] + (-20));
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54a0ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12BtlAscii8OutPmiiPKciii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4eb6e4;
L_4eb7f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2084ULL);
  x[9] = x[8] + x[21] * x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4eb868;
  x[9] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x2038ULL);
  x[11] = (uint32_t)(0x203aULL);
  x[12] = (uint32_t)(0x203cULL);
  x[13] = (uint32_t)(0x2086ULL);
  x[8] = x[8] + x[21] * x[9];
  x[9] = (uint32_t)(0x208aULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 0))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[13] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[22] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[10] + (6));
  x[3] = (uint32_t)((uint32_t)x[12] + (-46));
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8] * (uint32_t)x[4]);
  x[2] = (uint32_t)((uint32_t)x[8] + (20));
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e9b60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12CursorBoxOutPmiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  goto L_4eb874;
L_4eb868:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
L_4eb874:;
  x[9] = (uint32_t)(0x78ULL);
  x[19] = x[21] * x[9];
  x[10] = (uint32_t)(0x2038ULL);
  x[8] = x[8] + x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x203aULL);
  x[11] = (uint32_t)(0x203eULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x203cULL);
  x[24] = (uint32_t)(0x8080ULL);
  x[1] = sp + (64);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (66))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 2); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0xffff0000ULL) | 0x800000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (70))), &t, 2); }
  x[9] = (uint32_t)(0x5ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x130000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-12));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (60))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 0))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-31));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (62))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51cc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutPmPK8PS1_RECTbiS2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2084ULL);
  x[9] = x[8] + x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4eb9ac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911cf8UL)), 8); v[0] = (u128)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[9] = (uint32_t)(0x2089ULL);
  x[10] = x[8] + x[21] * x[10];
  x[11] = (uint32_t)(0x208aULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (64))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[10] + x[9];
  x[0] = x[22] + (48);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  x[1] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(0xb2ULL);
  x[4] = (uint32_t)(0ULL);
  x[8] = x[11] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[8] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[8] + (3000));
  x[8] = (uint32_t)(0x16aULL);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (64))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 31) & 1) == 0) goto L_4eb998;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (64))), &t, 2); }
L_4eb998:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (66))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (70))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[3] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34c824UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z27ExplanationBoxOutSmartPhoneiiii
L_4eb9ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4eb9f0;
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
L_4eb9dc:;
  x[10] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4eb230;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  goto L_4eb220;
L_4eb9f0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4eaef8(0x4eaef8UL, (void *)&asm_4eaef8);
