#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z13MoveTo_TargetP11CHAR_ACTION @ 0x520ec0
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

static lift_x01 asm_520ec0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2261))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_520ef0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_520f08;
L_520ef0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2196))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_520f18;
L_520ef8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  goto L_521b88;
L_520f08:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2196))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_520ef8;
L_520f18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (430))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_520f4c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (282))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  if ((fn != fv)) goto L_520f64;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_520f78;
  goto L_520f6c;
L_520f4c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_521b7c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (414))), &t, 1); }
  goto L_521b7c;
L_520f64:;
  if ((uint32_t)x[8] == 0) goto L_520f78;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_520f78;
L_520f6c:;
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
L_520f78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_520fcc;
  x[10] = (uint32_t)((uint32_t)x[23] + (55));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_520fa0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (290))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  goto L_520fb4;
L_520fa0:;
  x[10] = (uint32_t)(0xff88ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_520fcc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (290))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
L_520fb4:;
  x[10] = (uint32_t)((uint32_t)x[10] << 1);
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[10] >> 4));
  goto L_520fd4;
L_520fcc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (290))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[23]);
L_520fd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (292))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (286))), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[13] << 6));
  x[10] = (uint32_t)((uint32_t)x[13] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[22] << 6));
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (286))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[13] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  x[13] = (uint32_t)((uint32_t)x[12] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[14] << 6));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[11] & 0xffc0ULL);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (260))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[13] & 0xffc0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[14] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2003))), 1); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (262))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[12] >> 6);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffc0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (258))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 6));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 6));
  x[12] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (264))), &t, 2); }
  if ((uint32_t)x[15] == 0) goto L_52108c;
L_52107c:;
  x[21] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5210d4;
  goto L_5211c4;
L_52108c:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_5210ac;
  x[21] = (uint32_t)(0ULL);
  if ((uint32_t)x[9] == 0) goto L_5210cc;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5210cc;
  x[9] = (uint32_t)(0x400ULL);
  goto L_5210b8;
L_5210ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x134ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52107c;
  x[9] = (uint32_t)(0x134ULL);
L_5210b8:;
  x[21] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (272))), &t, 2); }
L_5210cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5211c4;
L_5210d4:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5211c4;
  x[8] = (uint32_t)(0x100ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5138dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_DownRippleObjectP11CHAR_ACTION
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (1994))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x180ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521150;
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x1eULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[9] + (2));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (1994))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = x[19];
  x[9] = (uint32_t)(((uint32_t)x[8] >> 27) & 0xfULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 52));
  x[1] = (uint32_t)((uint32_t)x[8] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b4d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_GlobalQuakeSeP11CHAR_ACTIONi
L_521150:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_521184;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (231))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (226))), &t, 1); }
L_521184:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5211a8;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (414))), &t, 1); }
  if (!fz) goto L_5211a8;
  x[8] = (uint32_t)(0xffffffffffec0000ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
L_5211a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (793))), &t, 1); }
  if (x[8] == 0) goto L_5211c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_5211c4;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5211c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (430))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_521b50;
  x[12] = 0x5211f4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913c1eUL) + (x[10] << 1))), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 2);
  x[20] = x[19] + (282);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x913c1eUL);
  switch (x[12]) { case 0x5211f4ULL: goto L_5211f4; case 0x5212d4ULL: goto L_5212d4; case 0x5213d8ULL: goto L_5213d8; case 0x521450ULL: goto L_521450; case 0x521468ULL: goto L_521468; case 0x521484ULL: goto L_521484; case 0x52152cULL: goto L_52152c; case 0x52166cULL: goto L_52166c; case 0x521768ULL: goto L_521768; case 0x521794ULL: goto L_521794; case 0x521b50ULL: goto L_521b50; default: abort(); }  // jump table
L_5211f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (282))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521228;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (286))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5217cc;
L_521228:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (286))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521244;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52191c;
L_521244:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521814;
L_521290:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint64_t)t; }
  x[10] = x[19] + (274);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 4); }
  if (!fz) goto L_521b44;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (2154))), &t, 2); }
  if (x[8] == 0) goto L_521b44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_521b44;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
  goto L_521b44;
L_5212d4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5212f0;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 2); }
L_5212f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_521340;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_521340;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (314))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x300ULL);
  x[12] = (uint32_t)(0x40ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (312))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (314))), &t, 2); }
L_521340:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_521354;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521360;
L_521354:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xc9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5213a8;
L_521360:;
  x[9] = (uint32_t)(0xfff0ULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (430))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_5213a8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[9]);
  if ((uint32_t)x[8] != 0) goto L_5213a8;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x500ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (312))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (226))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (590))), &t, 1); }
L_5213a8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_521b4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (793))), &t, 1); }
  if (x[9] == 0) goto L_521b4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (11))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) == 0) goto L_521b4c;
  x[10] = (uint32_t)((uint32_t)x[10] | 0x80ULL);
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (11))), &t, 1); }
  goto L_521b50;
L_5213d8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5213f4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 2); }
L_5213f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (414))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_521968;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0ULL);
  if ((fn != fv)) goto L_521b50;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521b50;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_521b4c;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (229))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (226))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (590))), &t, 1); }
  goto L_521b50;
L_521450:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5219e4;
  goto L_521b4c;
L_521468:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521b44;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_521b4c;
  goto L_5219e4;
L_521484:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_5217c4;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[12] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  if ((((uint32_t)x[12] >> 31) & 1) != 0) goto L_5217c4;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5217c4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (266))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[9] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] << 3);
  x[9] = (uint32_t)(((uint32_t)x[11]) ? ((uint32_t)x[9] / (uint32_t)x[11]) : 0);
  x[10] = (uint32_t)((uint32_t)x[9] & 0x7ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913d5aUL) + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 3);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x913d5aUL);
  if ((uint32_t)x[11] == 0) goto L_521518;
  x[13] = (uint32_t)((uint32_t)x[10] + (1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[11]) : 0);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_521518:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (258))), &t, 2); }
  goto L_521b50;
L_52152c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (388))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (386))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (388))), &t, 2); }
  if ((fn == fv)) goto L_5218bc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2718UL)), 8); x[13] = (uint64_t)t; }
  x[12] = x[19] + (320);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[10] / (int32_t)(uint32_t)x[11]) : 0);
  x[15] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[15] * (uint32_t)x[10]);
  x[16] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[15] + (2));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  x[14] = (uint32_t)((uint32_t)x[11] + (-1));
  x[16] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[16]));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[14]));
  x[14] = x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[16] << 3);
  x[9] = x[13] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  x[15] = x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[15] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[16] = (uint32_t)(int32_t)t; }
  x[10] = x[12] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[16]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17] * (uint32_t)x[0]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2] * (uint32_t)x[1]);
  x[12] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[16] * (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[0] * (uint32_t)x[17]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[2] * (uint32_t)x[1]);
  x[12] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (256))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[14] * (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[16] * (uint32_t)x[15]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 8);
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (258))), &t, 2); }
  goto L_521b50;
L_52166c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (282))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5216b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5216b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (286))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_521b9c;
L_5216b0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (294))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (296))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (298))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[11] = (uint32_t)(-(uint32_t)x[10]);
  x[13] = (uint32_t)(-(uint32_t)x[9]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (292))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (286))), &t, 2); }
L_5216dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((fn != fv)) goto L_521708;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_521a44;
L_521708:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521720;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_521a90;
L_521720:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  x[10] = x[19] + (270);
  goto L_521ae0;
L_521768:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5219f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2132))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_521a34;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_521a34;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e4c0UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e4c0UL);
  goto L_521a28;
L_521794:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5218dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2132))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_521a34;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_521a34;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e4c0UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x23ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e4c0UL);
  goto L_521a2c;
L_5217c4:;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  goto L_521b2c;
L_5217cc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_521290;
L_521814:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521b4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (391))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (266))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (392))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[22]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_52187c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52187c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (390))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_52187c;
  x[10] = x[11] + (392);
  x[11] = (uint32_t)(0x1602ULL);
  x[12] = (uint32_t)(0x20ULL);
  x[13] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (2198))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (391))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint32_t)(int32_t)t; }
L_52187c:;
  x[12] = x[19] + (x[8] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (394))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (400))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  if ((uint32_t)x[8] == 0) goto L_5218a0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (390))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
L_5218a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (258))), &t, 2); }
  goto L_521b50;
L_5218bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 2); }
  x[9] = x[19] + (274);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 4); }
  goto L_521b44;
L_5218dc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5218f8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
L_5218f8:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[8] = x[8] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_521a34;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e3f0UL) + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x23ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e3f0UL);
  goto L_521a2c;
L_52191c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_521290;
  goto L_521814;
L_521968:;
  if ((uint32_t)x[9] == 0) goto L_5219e4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521b4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6cULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (414))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_5219c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (590))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5219bc;
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (229))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (226))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (590))), &t, 1); }
L_5219bc:;
  x[8] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (231))), &t, 1); }
L_5219c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (793))), &t, 1); }
  if (x[8] == 0) goto L_5219e4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 2) & 1) == 0) goto L_5219e4;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5219e4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  goto L_521b44;
L_5219f0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521a0c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1aULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
L_521a0c:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[8] = x[8] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_521a34;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e3f0UL) + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e3f0UL);
L_521a28:;
  x[1] = (uint32_t)(0x22ULL);
L_521a2c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_521a34:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (430))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  goto L_521b50;
L_521a44:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_521ad8;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_521ad8;
  if ((uint32_t)x[12] != 0) goto L_521a88;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_521ad8;
L_521a88:;
  x[9] = (uint32_t)(0ULL);
  goto L_521adc;
L_521a90:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  x[10] = x[19] + (268);
  goto L_521ae0;
L_521ad8:;
  x[9] = (uint32_t)(0x1ULL);
L_521adc:;
  x[10] = x[19] + (266);
L_521ae0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 2));
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[8] << 1)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_521b1c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (300))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (302))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[10] = (uint32_t)(-(uint32_t)x[10]);
  x[11] = (uint32_t)(-(uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (290))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (292))), &t, 2); }
L_521b1c:;
  x[8] = (uint32_t)((uint32_t)x[21] | (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_521b4c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint64_t)t; }
L_521b2c:;
  x[9] = x[19] + (274);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (254))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 4); }
L_521b44:;
  x[8] = (uint32_t)(0x1ULL);
  goto L_521b50;
L_521b4c:;
  x[8] = (uint32_t)(0ULL);
L_521b50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2058))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_521b64;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (312))), &t, 4); }
L_521b64:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (1994))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x180ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_521b74;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (312))), &t, 4); }
L_521b74:;
  if ((uint32_t)x[8] == 0) goto L_521b84;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2003))), &t, 1); }
L_521b7c:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_521b88;
L_521b84:;
  x[0] = (uint32_t)(0ULL);
L_521b88:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_521b9c:;
  x[12] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[11] = (uint32_t)(-(uint32_t)x[10]);
  x[13] = (uint32_t)(-(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  goto L_5216dc;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_520ec0(0x520ec0UL, (void *)&asm_520ec0);
