#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x8a279c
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

static lift_x01 asm_8a279c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-208)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-208)) + 8), &t, 8); }
  sp = sp + (-208);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[29] + (112))), &t, 8); }
  x[23] = x[0];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (372))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (624))), 8); x[22] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_8a27d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (64))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_8a2c14;
L_8a27d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (60))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_8a2a50;
L_8a27dc:;
  x[0] = x[22] + (40);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (96))), &t, 8); }
  x[1] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (496))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (560))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1]) + 0), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1]) + 8), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[29] + (160))), &t, 4); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[29] + (200))), &t, 8); }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[29] + (168))), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[29] + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(((x[29] + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)(((x[29] + (144))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (568))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (24))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 4); x[2] = (uint64_t)t; }
  if ((fz || fn != fv)) goto L_8a2a2c;
  x[0] = x[22] + (176);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[29] + (128))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (136))), &t, 8); }
  x[0] = x[29] + (144);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (104))), &t, 8); }
  x[25] = (uint64_t)&LIFT_DATA_AT(0x96a000UL);
L_8a2844:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[3] << 3))), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[19] = (uint64_t)t; }
  if ((fz || fn != fv)) goto L_8a2be0;
L_8a2860:;
  x[0] = (uint32_t)((uint32_t)x[2] + (-8));
  x[0] = (uint64_t)((int64_t)x[1] >> (x[0] & 63));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[3] = x[0] + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[3] << 2))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_8a2bb8;
  x[0] = x[19] + x[0];
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1312))), 1); x[28] = (uint64_t)t; }
L_8a2884:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[0] = (uint64_t)t; }
  x[5] = x[0] << 2;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (80))), 8); x[19] = (uint64_t)t; }
  x[0] = x[22] + x[5];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (336))), 4); x[21] = (uint64_t)t; }
  if ((uint32_t)x[21] == 0) goto L_8a2ba0;
  if ((uint32_t)x[28] == 0) goto L_8a28d4;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8a2c84;
L_8a28ac:;
  x[3] = x[25] + (3920);
  x[7] = (uint32_t)((uint32_t)x[28] + (-1));
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[28]);
  x[0] = (uint64_t)((int64_t)x[1] >> (x[2] & 63));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 2))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 2))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[6] & (uint32_t)x[0]);
  x[4] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[6]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[0]));
L_8a28d4:;
  x[5] = x[23] + x[5];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[5] + (500))), 4); x[3] = (uint64_t)(int64_t)t; }
  x[3] = x[0] + (x[3] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 4); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[0]);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[3] + (4))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)(x[24]), &t, 2); }
  x[28] = (uint32_t)(0x1ULL);
  if ((!fz && fn == fv)) goto L_8a294c;
  goto L_8a299c;
L_8a2904:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[4]);
  if ((fn != fv)) goto L_8a2b7c;
L_8a2910:;
  x[5] = x[25] + (3920);
  x[8] = (uint32_t)((uint32_t)x[6] + (-1));
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[6]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[27] << 2))), 4); x[7] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)((int64_t)x[1] >> (x[2] & 63));
  x[28] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[6] << 2))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 2))), 4); x[5] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[3] & (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  x[0] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[0]));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (x[7] << 1))), &t, 2); }
  if ((fz || fn != fv)) goto L_8a299c;
L_8a294c:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a2b50;
L_8a2954:;
  x[0] = (uint32_t)((uint32_t)x[2] + (-8));
  x[0] = (uint64_t)((int64_t)x[1] >> (x[0] & 63));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[3] = x[0] + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[3] << 2))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_8a2ad4;
  x[0] = x[19] + x[0];
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1312))), 1); x[0] = (uint64_t)t; }
L_8a2978:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[6] = (uint64_t)r; }
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 4));
  if (!fz) goto L_8a2904;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a29f8;
  x[27] = (uint32_t)((uint32_t)x[28] + (15));
  x[28] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a294c;
L_8a299c:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8a29f8;
L_8a29a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a2af8;
L_8a29ac:;
  x[0] = (uint32_t)((uint32_t)x[2] + (-8));
  x[0] = (uint64_t)((int64_t)x[1] >> (x[0] & 63));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[3] = x[0] + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (x[3] << 2))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_8a2ab0;
  x[0] = x[19] + x[0];
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[3]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1312))), 1); x[0] = (uint64_t)t; }
L_8a29d0:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[24] = (uint64_t)r; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 4));
  if (fz) goto L_8a2a9c;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[0]);
  if ((fn != fv)) goto L_8a2a7c;
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[24]);
L_8a29ec:;
  x[28] = (uint32_t)((uint32_t)x[21] + (1));
L_8a29f0:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_8a29a4;
L_8a29f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 8); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (496))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[4] + (1));
  x[5] = x[5] + (8);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (136))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[4] + (1);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (128))), &t, 8); }
  if ((!fz && fn == fv)) goto L_8a2844;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (168))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (176))), 8); x[3] = (uint64_t)t; }
L_8a2a2c:;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[22] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (96))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[22] + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (160))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (144))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[29] + (144))) + 8), 8); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[2]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2]) + 8), &t, 8); }
L_8a2a50:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (64))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[22] + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_8a2a7c:;
  x[0] = x[29] + (168);
  x[3] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[24]);
  goto L_8a29ec;
L_8a2a9c:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8a29f8;
  x[21] = (uint32_t)((uint32_t)x[28] + (15));
  x[28] = (uint32_t)((uint32_t)x[21] + (1));
  goto L_8a29f0;
L_8a2ab0:;
  x[27] = x[29] + (168);
  x[4] = (uint32_t)(0x9ULL);
  x[0] = x[27];
  x[3] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_8a2b30;
L_8a2ac8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_8a29d0;
L_8a2ad4:;
  x[4] = (uint32_t)(0x9ULL);
  x[27] = x[29] + (168);
L_8a2adc:;
  x[0] = x[27];
  x[3] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_8a2b30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_8a2978;
L_8a2af8:;
  x[27] = x[29] + (168);
  x[3] = (uint32_t)(0x0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a29ac;
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[27];
  x[3] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  if ((((uint32_t)x[0] >> 31) & 1) == 0) goto L_8a2ac8;
L_8a2b30:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_8a2b50:;
  x[27] = x[29] + (168);
  x[3] = (uint32_t)(0x0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a2954;
  x[4] = (uint32_t)(0x1ULL);
  goto L_8a2adc;
L_8a2b7c:;
  x[0] = x[29] + (168);
  x[3] = (uint32_t)((uint32_t)x[6]);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[29] + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[6] = (uint64_t)t; }
  goto L_8a2910;
L_8a2ba0:;
  if ((uint32_t)x[28] == 0) goto L_8a2c0c;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[28]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_8a2ca8;
L_8a2bac:;
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[28]);
  x[28] = (uint32_t)(0x1ULL);
  goto L_8a299c;
L_8a2bb8:;
  x[4] = (uint32_t)(0x9ULL);
  x[27] = x[29] + (168);
L_8a2bc0:;
  x[0] = x[27];
  x[3] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  x[28] = (uint32_t)((uint32_t)x[0]);
  if ((((uint32_t)x[28] >> 31) & 1) != 0) goto L_8a2b30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_8a2884;
L_8a2be0:;
  x[27] = x[29] + (168);
  x[3] = (uint32_t)(0x0ULL);
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_8a2860;
  x[4] = (uint32_t)(0x1ULL);
  goto L_8a2bc0;
L_8a2c0c:;
  x[28] = (uint32_t)(0x1ULL);
  goto L_8a299c;
L_8a2c14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 4); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (616))), 8); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[3] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (36))), 4); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (16))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[4] + (uint64_t)((int32_t)(uint32_t)x[1] >> 3));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8a2c68;
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  x[1] = (uint32_t)(0x0ULL);
  x[2] = x[2] + (1);
  x[0] = x[22] + (44);
  x[2] = x[2] << 2;
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_8a2c68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (372))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (572))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[22] + (64))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_8a27d4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (60))), &t, 4); }
  goto L_8a27dc;
L_8a2c84:;
  x[0] = x[29] + (168);
  x[3] = (uint32_t)((uint32_t)x[28]);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[29] + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[5] = (uint64_t)t; }
  goto L_8a28ac;
L_8a2ca8:;
  x[0] = x[29] + (168);
  x[3] = (uint32_t)((uint32_t)x[28]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_8a2b30;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (192))), 4); x[2] = (uint64_t)t; }
  goto L_8a2bac;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 FUN_009a279c(long param_1,long param_2) LIFT_C_LABEL("FUN_009a279c");
undefined8 FUN_009a279c(long param_1,long param_2)
{
  return (undefined8)asm_8a279c((uint64_t)param_1, (uint64_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_8a279c(0x8a279cUL, (void *)&asm_8a279c);
