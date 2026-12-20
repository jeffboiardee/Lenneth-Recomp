#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field15AttribCheckSub2EP8CHARDATAP11DEFENCEDATA @ 0x440934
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

static lift_x01 asm_440934(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48dd4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((fn != fv)) goto L_441214;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[3] = (uint64_t)t; }
  x[20] = x[0];
  x[23] = 0ULL;
  x[7] = (uint32_t)(0xaULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48ea0UL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xc48de0UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xc48e20UL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  goto L_440a04;
L_4409b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 4); }
L_4409f0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[22] + (3540))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[23] = x[23] + (1);
  x[24] = x[24] + (8);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_441214;
L_440a04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (80))) + 16), &t, 16); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (84))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (112))), &t, 4); }
  x[26] = (uint32_t)((uint32_t)x[11] << 8);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4409f0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[11] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[9] << 8);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4409f0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (82))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (113))), 1); x[21] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (86))), 2); x[19] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[21] == 0) goto L_440ac0;
L_440a54:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4409f0;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (96))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_440b28;
  if ((uint32_t)x[21] == 0) goto L_440ee0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (244))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440a90;
  if ((((uint32_t)x[9] >> 8) & 1) == 0) goto L_440a90;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_440e6c;
L_440a90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_4409f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 42)) >> 63));
  x[12] = (uint32_t)((uint32_t)x[12] & 0x600ULL);
  x[10] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4409f0;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 14) & 1) != 0) goto L_440e7c;
  goto L_440ee0;
L_440ac0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (104))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (104))) + 4), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (244))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[14] = (uint64_t)r; }
  x[14] = (uint32_t)x[14];
  if (!fz) goto L_440b5c;
  if ((((uint32_t)x[13] >> 3) & 1) != 0) goto L_440cfc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_440a54;
  if ((((uint32_t)x[13] >> 21) & 1) == 0) goto L_440d38;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (248))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (176))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x20000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (248))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  goto L_440d38;
L_440b28:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[4] + (3536))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4409f0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[27] << 8);
  x[10] = (uint32_t)((uint32_t)x[19] << 8);
  x[12] = x[6] + (x[8] << 4);
  x[13] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[12]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[12]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[12] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[12] + (8))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[5] + (x[8] << 3))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[4] + (3536))), &t, 4); }
  goto L_4409f0;
L_440b5c:;
  { uint32_t r = (uint32_t)((uint32_t)x[13]) & (uint32_t)((uint32_t)x[7]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_440d60;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (88))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (88))) + 4), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[15] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (28))), &t, 4); }
  if ((fz || fn != fv)) goto L_440de0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440f9c;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(sp), &t, 8); }
  x[0] = sp + (32);
  x[1] = sp + (16);
  x[2] = sp + (12);
  x[3] = sp + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442634UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetIntersectionEP11rectint_tagS1_RiS2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_440e34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440e34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[3] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-64));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(0xaULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xc48de0UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xc48e20UL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((!fz && fn == fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (64));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (92))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440c60;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (108))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (256));
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
L_440c60:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
  if ((fz || fn != fv)) goto L_440cb0;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
L_440cb0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440cd4;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
L_440cd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (68))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_440cec;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
L_440cec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (236))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_44120c;
  goto L_440ff4;
L_440cfc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (4096));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_440a54;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
L_440d38:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (68))), &t, 4); }
  goto L_4409f0;
L_440d60:;
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 8));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (88))) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (88))) + 4), 4); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)(0ULL + 1));
  x[14] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[14]);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  x[13] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[13]) : 0);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  x[13] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14] * (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_440a54;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440a54;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_441050;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  if ((fz || fn != fv)) goto L_441090;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  goto L_441094;
L_440de0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_440fb4;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(sp), &t, 8); }
  x[0] = sp + (32);
  x[1] = sp + (16);
  x[2] = sp + (12);
  x[3] = sp + (8);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x442634UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetIntersectionEP11rectint_tagS1_RiS2_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_440e34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_441104;
L_440e34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[3] = (uint64_t)t; }
  x[7] = (uint32_t)(0xaULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xc48de0UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xc48e20UL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  goto L_440a54;
L_440e6c:;
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffeffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (244))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[17]), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 14) & 1) == 0) goto L_440ee0;
L_440e7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (1290))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_440ee0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_440ee0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_440ee0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 7) & 1) != 0) goto L_440ee0;
  x[8] = (uint32_t)(0xfffffffffffffd0fULL);
  x[8] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (244))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfbffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (272))), &t, 1); }
  goto L_4409f0;
L_440ee0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[0] + (1536));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4409f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4409f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_4409f0;
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[19] = x[1];
  x[26] = x[17];
  x[28] = x[20];
  x[20] = x[5];
  x[27] = x[6];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44279cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11SetFallDataEiP11DEFENCEDATAP8CHARDATAib
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[2] = (uint64_t)t; }
  x[7] = (uint32_t)(0xaULL);
  x[6] = x[27];
  x[5] = x[20];
  x[20] = x[28];
  x[17] = x[26];
  x[1] = x[19];
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((uint32_t)x[21] == 0) goto L_4409f0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48dc8UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4409f0;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc48dc8UL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  goto L_4409f0;
L_440f9c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440a54;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440a54;
  x[9] = (uint32_t)((uint32_t)x[9] + (256));
  goto L_440fc8;
L_440fb4:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_440a54;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440a54;
  x[9] = (uint32_t)((uint32_t)x[12] + (256));
L_440fc8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (68))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_440ff4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
L_440ff4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (32))), &t, 4); }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (246))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  if ((((uint32_t)x[10] >> 5) & 1) == 0) goto L_4409b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x118ULL);
  x[10] = x[10] + x[11] * x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (176))), 4); v[0] = (u128)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  goto L_4409b0;
L_441050:;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4410c0;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 4); }
  goto L_4410c4;
L_441090:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[9] = (uint64_t)t; }
L_441094:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4410b4;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_4410b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (64))), &t, 4); }
  goto L_4410ec;
L_4410c0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[9] = (uint64_t)t; }
L_4410c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4410e4;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
L_4410e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (72))), &t, 4); }
L_4410ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4409f0;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (68))), &t, 4); }
  goto L_4409f0;
L_441104:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[3] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-64));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)(0xaULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0xc48de0UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xc48e20UL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  if ((!fz && fn == fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (64));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_440a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_441178;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] + (-256));
  x[10] = (uint32_t)((uint32_t)x[10] + (256));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
L_441178:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (4))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
  if ((fz || fn != fv)) goto L_4411c8;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
L_4411c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (76))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4411ec;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
L_4411ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[8] + (68))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (68))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (176))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_441204;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
L_441204:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (236))), 4); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_440ff4;
L_44120c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (236))), &t, 4); }
  goto L_440ff4;
L_441214:;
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_440934(0x440934UL, (void *)&asm_440934);
