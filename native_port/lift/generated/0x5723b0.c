#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field27VilnoaSmeltSuspensionBridgeEP10ACTIONDATA @ 0x4723b0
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

static lift_x01 asm_4723b0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_47241c;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (140))), &t, 1); }
  x[8] = (uint32_t)(0x10000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (44))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (68))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (92))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (88))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (116))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 4); }
L_47241c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4727d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[20] = x[19] + (24);
  x[9] = x[19] + (44);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[2] = (uint64_t)t; }
  x[10] = x[19] + (68);
  x[11] = x[19] + (92);
  x[12] = x[19] + (116);
  x[13] = x[19] + (48);
  x[14] = x[19] + (72);
  x[15] = x[19] + (96);
  x[16] = (uint32_t)(0x3b800000ULL);
  x[17] = (uint32_t)(0x18ULL);
  x[0] = (uint32_t)(0xffffffffc3ce0000ULL);
  x[1] = (uint32_t)(0x47800000ULL);
  x[3] = (uint32_t)(0x439a0000ULL);
  x[4] = (uint32_t)(0x10000ULL);
  x[5] = (uint32_t)(0x7fffULL);
  x[6] = (uint32_t)(0x1ULL);
  goto L_472498;
L_472488:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[2] + (280);
  if (fz) goto L_4727d8;
L_472498:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[7] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4724b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47251c;
L_4724b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4724d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 8); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_472524;
L_4724d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4724ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_47252c;
L_4724ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_472508;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_472534;
L_472508:;
  x[21] = 0ULL;
  x[7] = (uint32_t)(0x4ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (192))), 2); x[23] = (uint64_t)t; }
  if ((uint32_t)x[23] != 0) goto L_472544;
  goto L_472550;
L_47251c:;
  x[7] = (uint32_t)(0ULL);
  goto L_472538;
L_472524:;
  x[7] = (uint32_t)(0x1ULL);
  goto L_472538;
L_47252c:;
  x[7] = (uint32_t)(0x2ULL);
  goto L_472538;
L_472534:;
  x[7] = (uint32_t)(0x3ULL);
L_472538:;
  x[21] = x[2];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (192))), 2); x[23] = (uint64_t)t; }
  if ((uint32_t)x[23] == 0) goto L_472550;
L_472544:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (199))), 1); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_472578;
L_472550:;
  if (x[21] == 0) goto L_472488;
  x[7] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[7] * (uint64_t)(uint32_t)(uint32_t)x[17]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (20))), 1); x[21] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[21] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[7] + (20))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (248))), 4); x[7] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (172))), &t, 4); }
  x[7] = (uint32_t)((uint32_t)x[7] & 0xfffffffdULL);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[2] + (248))), &t, 4); }
  goto L_472488;
L_472578:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (152))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[16]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[23] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[23] = (uint32_t)((uint32_t)x[23] + (-412));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x133ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_472550;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (244))), 4); x[23] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] & 0xeULL);
  if ((uint32_t)x[23] != 0) goto L_472550;
  if (x[21] != 0) goto L_472618;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4725e4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4725f0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4725fc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[7] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_472608;
  x[7] = (uint32_t)(0x4ULL);
  goto L_472614;
L_4725e4:;
  x[7] = (uint32_t)(0ULL);
  x[21] = x[9];
  goto L_472610;
L_4725f0:;
  x[7] = (uint32_t)(0x1ULL);
  x[21] = x[10];
  goto L_472610;
L_4725fc:;
  x[7] = (uint32_t)(0x2ULL);
  x[21] = x[11];
  goto L_472610;
L_472608:;
  x[7] = (uint32_t)(0x3ULL);
  x[21] = x[12];
L_472610:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[21]), &t, 1); }
L_472614:;
  x[21] = x[2];
L_472618:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (152))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[16]);
  x[22] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[7] * (uint64_t)(uint32_t)(uint32_t)x[17]);
  v[2] = (u128)(uint64_t)((uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22] + (20)), 1); x[23] = (uint64_t)t; }
  x[22] = x[22] + (20);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[3] = (u128)(uint64_t)((uint32_t)x[1]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[4] = (u128)(uint64_t)((uint32_t)x[3]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  x[24] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t r = (uint32_t)((uint32_t)x[23]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[25] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[22] + (-12))), &t, 4); }
  if (fz) goto L_472668;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_47269c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (160))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_47269c;
L_472668:;
  x[26] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((0x8ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[26]));
  x[24] = (uint32_t)((uint32_t)x[24] + ((uint32_t)x[24] << 2));
  x[24] = (uint32_t)((uint32_t)x[24] << 8);
  x[26] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[24]));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[24] >> 15));
  x[25] = x[20] + x[7] * x[17];
  x[24] = (uint32_t)((uint32_t)x[24] + (256));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (21))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[25] + (12))), &t, 4); }
L_47269c:;
  if ((((uint32_t)x[23] >> 0) & 1) != 0) goto L_472488;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (248))), 4); x[23] = (uint64_t)t; }
  x[7] = x[20] + x[7] * x[17];
  x[23] = (uint32_t)((uint32_t)x[23] | 0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[2] + (248))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[7] + (21))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[22]), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[7] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[7]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[7] = (uint64_t)t; }
  if ((((uint32_t)x[7] >> 0) & 1) != 0) goto L_4726dc;
  goto L_472488;
L_4726d0:;
  if ((uint32_t)x[7] == 0) goto L_472488;
L_4726d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[7] = (uint64_t)t; }
  if ((((uint32_t)x[7] >> 0) & 1) == 0) goto L_472488;
L_4726dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47272c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((sp + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[13]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[20]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[13] + (16))), &t, 8); }
  x[7] = (uint32_t)(0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[13]), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4726d0;
  goto L_472738;
L_47272c:;
  x[7] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4726d0;
L_472738:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47277c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[13]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((sp + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[14]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[13] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[13]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[14] + (16))), &t, 8); }
  x[7] = (uint32_t)(0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[14]), &t, 16); }
L_47277c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[21] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_4726d0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4726d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[14]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((sp + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[15]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[14] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[14]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(sp), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[15] + (16))), &t, 8); }
  x[7] = (uint32_t)(0x1ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[15]), &t, 16); }
  if ((uint32_t)x[7] != 0) goto L_4726d4;
  goto L_472488;
L_4727d0:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_4736c4;
L_4727d8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4727ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_472828;
L_4727ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472800;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (36))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_472828;
L_472800:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472814;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (60))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_472828;
L_472814:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4736e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (84))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4736e4;
L_472828:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 4); }
L_472834:;
  x[21] = 0ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_472858;
  goto L_472908;
L_472844:;
  x[8] = x[19] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (24);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472908;
L_472858:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[8] = (uint64_t)t; }
  x[22] = x[19] + x[21];
  x[0] = (uint32_t)(((uint32_t)x[8] & 0x3fULL) << 6);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (36))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[0]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (40))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0x3fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4728a0;
L_472884:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (44))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_472908;
L_47288c:;
  x[9] = x[19] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (24))), 8); x[9] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[9] + (172))), &t, 4); }
  goto L_472908;
L_4728a0:;
  x[11] = x[19] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (45))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4728b8;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (45))), &t, 1); }
L_4728b8:;
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4728f0;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4728f0;
  x[10] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (44))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_47288c;
  goto L_472908;
L_4728f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (44))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (36))), &t, 4); }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_472884;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (44))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (44))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 1) & 1) == 0) goto L_47288c;
L_472908:;
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x48ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_472844;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)(0x48ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)(0x8080ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x64800000ULL);
  x[15] = (uint32_t)(0x7e00ULL);
  x[16] = x[19] + x[21] * x[22];
  x[14] = x[14] | 0x3ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[26] = (uint64_t)t; }
  x[13] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x180ULL);
  x[10] = (uint32_t)(0x134ULL);
  x[11] = (uint32_t)(0x18ULL);
  x[12] = (uint32_t)(0xa00ULL);
  x[24] = x[16] + (456);
  x[25] = x[16] + (460);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x903f18UL);
  goto L_4729ac;
L_4729a4:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  if (fz) goto L_472ba4;
L_4729ac:;
  x[14] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (-8))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (-4))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  x[17] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int32_t)(uint32_t)x[17] >> 16));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[17] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (254));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  x[14] = (uint32_t)((uint32_t)x[15] + (412));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[0] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_472a1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472a1c;
  x[1] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if (!fz) goto L_472ac8;
  goto L_472aec;
L_472a1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[17] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472a44;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472a48;
  x[2] = (uint32_t)(0ULL);
  goto L_472ab4;
L_472a44:;
  x[2] = (uint32_t)(0ULL);
L_472a48:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[17] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472a68;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472a6c;
  goto L_472ab4;
L_472a68:;
  x[1] = (uint32_t)((uint32_t)x[2]);
L_472a6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[17] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472a94;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[17] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472a98;
  x[2] = (uint32_t)((uint32_t)x[1]);
  x[1] = (uint32_t)(0x3ULL);
  goto L_472ab4;
L_472a94:;
  x[2] = (uint32_t)((uint32_t)x[1]);
L_472a98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[17] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472aec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472aec;
  x[1] = (uint32_t)(0x4ULL);
L_472ab4:;
  x[2] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[2] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (16))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if (fz) goto L_472aec;
L_472ac8:;
  x[1] = x[20] + x[1] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 4); x[1] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[3]);
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[2]);
  x[16] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[16]);
  x[16] = (uint32_t)(((uint32_t)x[17]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[17]) : 0);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[2]);
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  goto L_472af0;
L_472aec:;
  x[16] = (uint32_t)(0ULL);
L_472af0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[17] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4729a4;
  x[16] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (-10))), 1); x[15] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[17] = (uint32_t)((uint32_t)x[17] | (uint32_t)x[27]);
  if ((((uint32_t)x[17] >> 31) & 1) != 0) goto L_4729a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (-9))), 1); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[1] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4729a4;
  x[13] = x[9] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (-12))), 2); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xff0000ULL) | (((uint32_t)x[16] << 16) & 0xff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[14] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[13]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (968))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (968))), 8); x[15] = (uint64_t)t; }
  x[16] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[22]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (968))), &t, 8); }
  x[13] = (uint32_t)(0x1ULL);
  goto L_4729a4;
L_472ba4:;
  if ((uint32_t)x[13] == 0) goto L_472c0c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x215ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint32_t)(0xa00ULL);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[26] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (968))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  x[9] = x[26] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (968))), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (968))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[22]), &t, 8); }
L_472c0c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2c800000ULL);
  x[10] = (uint32_t)(0x7e01ULL);
  x[11] = (uint32_t)(0x15ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[12] = x[12] | 0x3ULL;
  x[8] = 0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 2); }
  x[10] = (uint32_t)(0x144ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (26))), &t, 2); }
  x[11] = (uint32_t)(0x18ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[0]), &t, 8); }
  x[12] = (uint32_t)(0xa00ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904098UL);
  goto L_472d34;
L_472c54:;
  x[1] = (uint32_t)(0ULL);
L_472c58:;
  x[17] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  x[1] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[16]);
L_472c60:;
  x[3] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[16]);
  x[4] = (uint32_t)((uint32_t)x[13]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[2] << 16) & 0xffff0000ULL));
  x[2] = (uint32_t)((uint32_t)x[15]);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[17] = x[9] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (1))), 1); x[15] = (uint64_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | (((uint32_t)x[3] << 16) & 0xffff0000ULL));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 2); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | (((uint32_t)x[1] << 16) & 0xffff0000ULL));
  x[1] = (uint32_t)((uint32_t)x[13]);
  x[14] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[16] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
  x[17] = (uint32_t)((uint32_t)x[3] | 0x1000ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff00ULL) | (((uint32_t)x[15] << 8) & 0xff00ULL));
  x[15] = (uint32_t)((uint32_t)x[14] | (uint64_t)(uint32_t)((uint32_t)x[15] << 8));
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x1ff00ULL) | (((uint32_t)x[16] << 8) & 0x1ff00ULL));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0x1ff00ULL) | (((uint32_t)x[16] << 8) & 0x1ff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (960))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (960))), 8); x[15] = (uint64_t)t; }
  x[16] = x[14] + (48);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[22]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (960))), &t, 8); }
L_472d28:;
  x[8] = x[8] + (12);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x78ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_472fc4;
L_472d34:;
  x[14] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 4); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  x[15] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[15] >> 16));
  x[13] = (uint32_t)((uint32_t)x[13] + (408));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[15] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472d28;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 1); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (242));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[15] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[17]);
  if ((((uint32_t)x[16] >> 31) & 1) != 0) goto L_472d28;
  x[16] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (3))), 1); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_472d28;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] & 0x3ULL);
  if (x[8] == 0) goto L_472e04;
  if ((uint32_t)x[3] == 0) goto L_472ddc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472ddc;
  x[5] = 0ULL;
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  x[4] = (uint32_t)x[4];
  if (!fz) goto L_472e90;
  goto L_472eb4;
L_472ddc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[4] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472e0c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)(0x1ULL);
  x[6] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472e10;
  x[6] = (uint32_t)(0ULL);
  goto L_472e7c;
L_472e04:;
  x[2] = (uint32_t)((uint32_t)x[17]);
  goto L_472ec4;
L_472e0c:;
  x[6] = (uint32_t)(0ULL);
L_472e10:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[4] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472e30;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472e34;
  goto L_472e7c;
L_472e30:;
  x[5] = (uint32_t)((uint32_t)x[6]);
L_472e34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[4] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472e5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[4] = (uint64_t)t; }
  x[6] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472e60;
  x[6] = (uint32_t)((uint32_t)x[5]);
  x[5] = (uint32_t)(0x3ULL);
  goto L_472e7c;
L_472e5c:;
  x[6] = (uint32_t)((uint32_t)x[5]);
L_472e60:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[4] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472eb4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472eb4;
  x[5] = (uint32_t)(0x4ULL);
L_472e7c:;
  x[6] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[6] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6] + (8))), 4); x[7] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6] + (16))), 4); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  x[4] = (uint32_t)x[4];
  if (fz) goto L_472eb4;
L_472e90:;
  x[5] = x[20] + x[5] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[7]);
  x[5] = (uint32_t)((uint32_t)x[5] - (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[2]);
  x[2] = (uint32_t)(((uint32_t)x[4]) ? (uint64_t)((int32_t)(uint32_t)x[2] / (int32_t)(uint32_t)x[4]) : 0);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[6]);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
  goto L_472eb8;
L_472eb4:;
  x[2] = (uint32_t)(0ULL);
L_472eb8:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x6cULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
  if (fz) goto L_472c60;
L_472ec4:;
  x[1] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (16))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_472ef4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472ef4;
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (!fz) goto L_472fa0;
  goto L_472c54;
L_472ef4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472f1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472f20;
  x[5] = (uint32_t)(0ULL);
  goto L_472f8c;
L_472f1c:;
  x[5] = (uint32_t)(0ULL);
L_472f20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472f40;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472f44;
  goto L_472f8c;
L_472f40:;
  x[4] = (uint32_t)((uint32_t)x[5]);
L_472f44:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472f6c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472f70;
  x[5] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)(0x3ULL);
  goto L_472f8c;
L_472f6c:;
  x[5] = (uint32_t)((uint32_t)x[4]);
L_472f70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_472c54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_472c54;
  x[4] = (uint32_t)(0x4ULL);
L_472f8c:;
  x[5] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (fz) goto L_472c54;
L_472fa0:;
  x[4] = x[20] + x[4] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[1]);
  x[1] = (uint32_t)(((uint32_t)x[3]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[3]) : 0);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5]);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  goto L_472c58;
L_472fc4:;
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x164ULL);
  x[11] = (uint32_t)(0x18ULL);
  x[12] = (uint32_t)(0xa00ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904110UL);
  goto L_4730e4;
L_472fe0:;
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  if (fz) goto L_473014;
L_472ff4:;
  x[4] = x[20] + x[4] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 4); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[5]);
  x[3] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[3]);
  x[2] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[3] / (int32_t)(uint32_t)x[2]) : 0);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[5]);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
L_473014:;
  x[17] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
L_473018:;
  x[2] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[15]);
  x[3] = (uint32_t)((uint32_t)x[14]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[1] << 16) & 0xffff0000ULL));
  x[1] = (uint32_t)((uint32_t)x[16]);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | (((uint32_t)x[2] << 16) & 0xffff0000ULL));
  x[2] = x[9] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (1))), 1); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[17] = (uint32_t)((uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff00ULL) | (((uint32_t)x[16] << 8) & 0xff00ULL));
  x[16] = (uint32_t)((uint32_t)x[13] | (uint64_t)(uint32_t)((uint32_t)x[16] << 8));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0x1ff00ULL) | (((uint32_t)x[15] << 8) & 0x1ff00ULL));
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x1ff00ULL) | (((uint32_t)x[15] << 8) & 0x1ff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1024))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1024))), 8); x[15] = (uint64_t)t; }
  x[16] = x[14] + (48);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[22]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (1024))), &t, 8); }
L_4730d8:;
  x[8] = x[8] + (12);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x84ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_473344;
L_4730e4:;
  x[17] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 4); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[14] >> 16));
  x[13] = (uint32_t)((uint32_t)x[13] + (392));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4730d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 1); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[27]);
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_4730d8;
  x[15] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4730d8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (10))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[2] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (256));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x3ULL);
  if (x[8] == 0) goto L_4731b4;
  if ((uint32_t)x[2] == 0) goto L_47318c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47318c;
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (!fz) goto L_473240;
  goto L_473264;
L_47318c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4731bc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4731c0;
  x[5] = (uint32_t)(0ULL);
  goto L_47322c;
L_4731b4:;
  x[1] = (uint32_t)((uint32_t)x[17]);
  goto L_473274;
L_4731bc:;
  x[5] = (uint32_t)(0ULL);
L_4731c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4731e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4731e4;
  goto L_47322c;
L_4731e0:;
  x[4] = (uint32_t)((uint32_t)x[5]);
L_4731e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47320c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473210;
  x[5] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)(0x3ULL);
  goto L_47322c;
L_47320c:;
  x[5] = (uint32_t)((uint32_t)x[4]);
L_473210:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473264;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473264;
  x[4] = (uint32_t)(0x4ULL);
L_47322c:;
  x[5] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (fz) goto L_473264;
L_473240:;
  x[4] = x[20] + x[4] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[1]);
  x[1] = (uint32_t)(((uint32_t)x[3]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[3]) : 0);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5]);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  goto L_473268;
L_473264:;
  x[1] = (uint32_t)(0ULL);
L_473268:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x6cULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  if (fz) goto L_473018;
L_473274:;
  x[3] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (16))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[2] == 0) goto L_47328c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_472fe0;
L_47328c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4732b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4732b8;
  x[5] = (uint32_t)(0ULL);
  goto L_473324;
L_4732b4:;
  x[5] = (uint32_t)(0ULL);
L_4732b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4732d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4732dc;
  goto L_473324;
L_4732d8:;
  x[4] = (uint32_t)((uint32_t)x[5]);
L_4732dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473304;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[2] = (uint64_t)t; }
  x[5] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473308;
  x[5] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)(0x3ULL);
  goto L_473324;
L_473304:;
  x[5] = (uint32_t)((uint32_t)x[4]);
L_473308:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47333c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47333c;
  x[4] = (uint32_t)(0x4ULL);
L_473324:;
  x[5] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  if (!fz) goto L_472ff4;
  goto L_473014;
L_47333c:;
  x[2] = (uint32_t)(0ULL);
  goto L_473014;
L_473344:;
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x148ULL);
  x[11] = (uint32_t)(0x18ULL);
  x[12] = (uint32_t)(0xa00ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904194UL);
  goto L_473464;
L_473360:;
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  if (fz) goto L_473394;
L_473374:;
  x[4] = x[20] + x[4] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 4); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[5]);
  x[3] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[3]);
  x[2] = (uint32_t)(((uint32_t)x[2]) ? (uint64_t)((int32_t)(uint32_t)x[3] / (int32_t)(uint32_t)x[2]) : 0);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[5]);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 8));
L_473394:;
  x[17] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[17]);
L_473398:;
  x[2] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[15]);
  x[3] = (uint32_t)((uint32_t)x[14]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | (((uint32_t)x[1] << 16) & 0xffff0000ULL));
  x[1] = (uint32_t)((uint32_t)x[16]);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | (((uint32_t)x[2] << 16) & 0xffff0000ULL));
  x[2] = x[9] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (28))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (1))), 1); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | (((uint32_t)x[17] << 16) & 0xffff0000ULL));
  x[17] = (uint32_t)((uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff00ULL) | (((uint32_t)x[16] << 8) & 0xff00ULL));
  x[16] = (uint32_t)((uint32_t)x[13] | (uint64_t)(uint32_t)((uint32_t)x[16] << 8));
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0x1ff00ULL) | (((uint32_t)x[15] << 8) & 0x1ff00ULL));
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x1ff00ULL) | (((uint32_t)x[15] << 8) & 0x1ff00ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (936))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  x[13] = x[26] + x[13] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (936))), 8); x[15] = (uint64_t)t; }
  x[16] = x[14] + (48);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[22]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (936))), &t, 8); }
L_473458:;
  x[8] = x[8] + (12);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x84ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4736c4;
L_473464:;
  x[17] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 4); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[14] >> 16));
  x[13] = (uint32_t)((uint32_t)x[13] + (396));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473458;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (2))), 1); x[13] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[16] | (uint32_t)x[27]);
  if ((((uint32_t)x[15] >> 31) & 1) != 0) goto L_473458;
  x[15] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (3))), 1); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[27] - (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_473458;
  { int16_t t = 0; memcpy(&t, (const void *)((x[17] + (10))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 1); x[2] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (257));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x3ULL);
  if (x[8] == 0) goto L_473534;
  if ((uint32_t)x[2] == 0) goto L_47350c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47350c;
  x[4] = 0ULL;
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (!fz) goto L_4735c0;
  goto L_4735e4;
L_47350c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47353c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473540;
  x[5] = (uint32_t)(0ULL);
  goto L_4735ac;
L_473534:;
  x[1] = (uint32_t)((uint32_t)x[17]);
  goto L_4735f4;
L_47353c:;
  x[5] = (uint32_t)(0ULL);
L_473540:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473560;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473564;
  goto L_4735ac;
L_473560:;
  x[4] = (uint32_t)((uint32_t)x[5]);
L_473564:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_47358c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473590;
  x[5] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)(0x3ULL);
  goto L_4735ac;
L_47358c:;
  x[5] = (uint32_t)((uint32_t)x[4]);
L_473590:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[3] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[3]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4735e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4735e4;
  x[4] = (uint32_t)(0x4ULL);
L_4735ac:;
  x[5] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[3] = (uint64_t)r; }
  x[3] = (uint32_t)x[3];
  if (fz) goto L_4735e4;
L_4735c0:;
  x[4] = x[20] + x[4] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[6]);
  x[4] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[1]);
  x[1] = (uint32_t)(((uint32_t)x[3]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[3]) : 0);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[5]);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 8));
  goto L_4735e8;
L_4735e4:;
  x[1] = (uint32_t)(0ULL);
L_4735e8:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x78ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  if (fz) goto L_473398;
L_4735f4:;
  x[3] = x[9] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (16))), 4); x[3] = (uint64_t)t; }
  if ((uint32_t)x[2] == 0) goto L_47360c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_473360;
L_47360c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473634;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 4); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473638;
  x[5] = (uint32_t)(0ULL);
  goto L_4736a4;
L_473634:;
  x[5] = (uint32_t)(0ULL);
L_473638:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473658;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_47365c;
  goto L_4736a4;
L_473658:;
  x[4] = (uint32_t)((uint32_t)x[5]);
L_47365c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_473684;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); x[2] = (uint64_t)t; }
  x[5] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_473688;
  x[5] = (uint32_t)((uint32_t)x[4]);
  x[4] = (uint32_t)(0x3ULL);
  goto L_4736a4;
L_473684:;
  x[5] = (uint32_t)((uint32_t)x[4]);
L_473688:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (116))), 1); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4736bc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4736bc;
  x[4] = (uint32_t)(0x4ULL);
L_4736a4:;
  x[5] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (8))), 4); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[2] = (uint32_t)x[2];
  if (!fz) goto L_473374;
  goto L_473394;
L_4736bc:;
  x[2] = (uint32_t)(0ULL);
  goto L_473394;
L_4736c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_4736e4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 4); }
  goto L_472834;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4723b0(0x4723b0UL, (void *)&asm_4723b0);
