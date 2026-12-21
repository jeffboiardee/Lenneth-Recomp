#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// png_do_read_transformations @ 0x863518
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

static lift_x01 asm_863518(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  x[29] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (608))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[19] = x[0];
  x[20] = x[1];
  if (x[2] == 0) goto L_8665e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (360))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4040ULL);
  x[1] = (uint32_t)((uint32_t)x[3] & (uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8665d4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 12) & 1) == 0) goto L_8635ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8646bc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (680))), 2); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_863568;
  if ((((uint32_t)x[0] >> 25) & 1) != 0) goto L_86458c;
L_863568:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[7] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8635ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8635d0;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[2] + (1);
  if (fz) goto L_865988;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864824;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865924;
  x[5] = (uint32_t)((uint32_t)x[7]);
L_86359c:;
  x[0] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
L_8635ac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x80ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x40000ULL);
  x[0] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x40000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8641c8;
L_8635c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0x600000ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_8637c8;
L_8635d0:;
  if ((((uint32_t)x[0] >> 14) & 1) != 0) goto L_86376c;
L_8635d4:;
  if ((((uint32_t)x[0] >> 7) & 1) != 0) goto L_8636d8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2000ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x600000ULL);
  x[1] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_863714;
L_8635f4:;
  x[0] = (uint32_t)(0x80ULL);
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x40000ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x40000ULL);
  x[0] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8641f4;
L_863610:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 23) & 1) == 0) goto L_863620;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[2] = (uint64_t)t; }
  if ((((uint32_t)x[2] >> 2) & 1) != 0) goto L_8642f8;
L_863620:;
  if ((((uint32_t)x[0] >> 26) & 1) != 0) goto L_8639e4;
L_863624:;
  if ((((uint32_t)x[0] >> 10) & 1) != 0) goto L_8638f0;
L_863628:;
  if ((((uint32_t)x[0] >> 6) & 1) != 0) goto L_8638c0;
L_86362c:;
  if ((((uint32_t)x[0] >> 9) & 1) != 0) goto L_863e04;
L_863630:;
  if ((((uint32_t)x[0] >> 14) & 1) == 0) goto L_86363c;
L_863634:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (356))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 11) & 1) != 0) goto L_8642dc;
L_86363c:;
  if ((((uint32_t)x[0] >> 5) & 1) != 0) goto L_863e78;
L_863640:;
  if ((((uint32_t)x[0] >> 19) & 1) != 0) goto L_863f7c;
L_863644:;
  if ((((uint32_t)x[0] >> 3) & 1) != 0) goto L_863e94;
L_863648:;
  if ((((uint32_t)x[0] >> 2) & 1) != 0) goto L_864178;
L_86364c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864160;
L_863658:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 0) & 1) != 0) goto L_864140;
  if ((((uint32_t)x[1] >> 16) & 1) != 0) goto L_864124;
L_863664:;
  if ((((uint32_t)x[1] >> 15) & 1) != 0) goto L_864070;
L_863668:;
  if ((((uint32_t)x[1] >> 17) & 1) != 0) goto L_863ff4;
L_86366c:;
  if ((((uint32_t)x[1] >> 4) & 1) != 0) goto L_863dec;
L_863670:;
  if ((((uint32_t)x[1] >> 20) & 1) == 0) goto L_8636cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (328))), 8); x[3] = (uint64_t)t; }
  if (x[3] == 0) goto L_863690;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = x[20];
  x[2] = x[2] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_863690:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (352))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_86378c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (353))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[1] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_863798;
L_8636a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8637b4;
L_8636c0:;
  x[0] = (uint32_t)((uint32_t)x[0] >> 3);
  x[0] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[1] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
L_8636cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_8636d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[3] = (uint64_t)t; }
  x[2] = x[20] + (17);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[0] = (uint64_t)t; }
  x[4] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  x[3] = x[3] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x860480UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_860480
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2000ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff0000ULL) | 0x600000ULL);
  x[1] = (uint32_t)((uint32_t)x[0] & (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635f4;
  if ((((uint32_t)x[0] >> 7) & 1) != 0) goto L_864334;
L_863714:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (687))), 1); x[1] = (uint64_t)t; }
L_863718:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8635f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 4); x[5] = (uint64_t)t; }
  if ((fc && !fz)) goto L_8647b4;
  if (x[6] == 0) goto L_8635f4;
L_863748:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[10] + (1);
  if ((fc && !fz)) goto L_8635f4;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966abcUL) + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint64_t)t; }
  x[9] = 0x86376cULL;
  x[8] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 2);
  switch (x[8]) { case 0x865194ULL: goto L_865194; case 0x865224ULL: goto L_865224; case 0x865274ULL: goto L_865274; case 0x865308ULL: goto L_865308; case 0x8a35f4ULL: goto L_8a35f4; default: abort(); }  // jump table
L_86376c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (356))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 11) & 1) != 0) goto L_8635d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x86026cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_86026c
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_8635d4;
L_86378c:;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (17))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (353))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_8636a4;
L_863798:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8636c0;
L_8637b4:;
  x[2] = 0x7ULL;
  x[0] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[1] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[0] = x[0] >> 3;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8636cc;
L_8637c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[14] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[3] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (1098))), 2); x[10] = (uint64_t)t; }
  x[1] = x[14] + (1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (1100))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[7] = (uint64_t)t; }
  x[12] = (x[3] >> 2) & 0x1ULL;
  x[5] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[5]);
  if (fz) goto L_86559c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_865890;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (784))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_865890;
  if ((uint32_t)x[7] == 0) goto L_865cb0;
  x[2] = x[1];
  x[8] = (uint32_t)(0x0ULL);
  x[5] = (uint32_t)(0x0ULL);
  goto L_863840;
L_86382c:;
  x[2] = x[2] + (6);
  x[1] = x[1] + (2);
L_863834:;
  x[5] = (uint32_t)((uint32_t)x[5] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864518;
L_863840:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (1))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (5))), 1); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[4] | (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (2))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[3] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (3))), 1); x[6] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[4] << 8));
  if (!fz) goto L_8643f8;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8643f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (760))), 8); x[4] = (uint64_t)t; }
  if (x[4] == 0) goto L_863894;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 4); x[6] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> ((uint32_t)x[6] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3))), 8); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[0] = (uint64_t)t; }
L_863894:;
  x[3] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 1); }
  if ((uint32_t)x[12] == 0) goto L_86382c;
  x[1] = x[1] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (6))), 1); x[0] = (uint64_t)t; }
  x[2] = x[2] + (8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  goto L_863834;
L_8638c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (960))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (968))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[5] = (uint64_t)t; }
  if (fz) goto L_8643a8;
L_8638dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[1] = (uint64_t)t; }
L_8638e0:;
  if (x[1] == 0) goto L_8665ec;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 9) & 1) == 0) goto L_863630;
  goto L_863e04;
L_8638f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863628;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[2] = (uint64_t)t; }
  x[0] = x[1] + (1);
  x[2] = x[0] + x[2];
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_8639b8;
  x[4] = x[2] - x[1];
  x[4] = x[4] + (-2);
  x[3] = x[4] >> 1;
  x[6] = x[3] + (1);
  x[5] = x[3] + (2);
  x[5] = x[1] + x[5];
  x[1] = x[1] + (x[6] << 1);
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[1] = (uint32_t)((uint32_t)x[7] | (uint32_t)x[1]);
  if ((uint32_t)x[1] == 0) goto L_865af0;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0xfULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_865af0;
  x[3] = x[3] + (-16);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0x1fULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[3] >> 4;
  x[3] = x[3] + (1);
  x[4] = x[3] << 4;
  if ((!fc || fz)) goto L_8656a8;
  x[7] = x[0];
  x[5] = x[0];
  x[1] = 0x0ULL;
L_863978:;
  { uint64_t a_ = (uint64_t)(x[7]); u128 r_[2] = {};
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 0), 1); r_[0] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 1), 1); r_[1] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 2), 1); r_[0] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 3), 1); r_[1] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 4), 1); r_[0] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 5), 1); r_[1] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 6), 1); r_[0] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 7), 1); r_[1] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 8), 1); r_[0] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 9), 1); r_[1] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 10), 1); r_[0] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 11), 1); r_[1] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 12), 1); r_[0] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 13), 1); r_[1] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 14), 1); r_[0] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 15), 1); r_[1] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 16), 1); r_[0] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 17), 1); r_[1] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 18), 1); r_[0] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 19), 1); r_[1] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 20), 1); r_[0] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 21), 1); r_[1] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 22), 1); r_[0] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 23), 1); r_[1] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 24), 1); r_[0] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 25), 1); r_[1] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 26), 1); r_[0] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 27), 1); r_[1] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 28), 1); r_[0] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 29), 1); r_[1] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 30), 1); r_[0] |= (u128)t << 120; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 31), 1); r_[1] |= (u128)t << 120; }
    v[0] = r_[0]; v[1] = r_[1]; }
  x[7] = x[7] + (32);
  x[8] = x[29] + (32);
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(v[0] >> 0); memcpy((void *)((x[8]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 0); memcpy((void *)((x[8]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 8); memcpy((void *)((x[8]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 8); memcpy((void *)((x[8]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 16); memcpy((void *)((x[8]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 16); memcpy((void *)((x[8]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 24); memcpy((void *)((x[8]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 24); memcpy((void *)((x[8]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 32); memcpy((void *)((x[8]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 32); memcpy((void *)((x[8]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 40); memcpy((void *)((x[8]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 40); memcpy((void *)((x[8]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 48); memcpy((void *)((x[8]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 48); memcpy((void *)((x[8]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 56); memcpy((void *)((x[8]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 56); memcpy((void *)((x[8]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 64); memcpy((void *)((x[8]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 64); memcpy((void *)((x[8]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 72); memcpy((void *)((x[8]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 72); memcpy((void *)((x[8]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 80); memcpy((void *)((x[8]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 80); memcpy((void *)((x[8]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 88); memcpy((void *)((x[8]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 88); memcpy((void *)((x[8]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 96); memcpy((void *)((x[8]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 96); memcpy((void *)((x[8]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 104); memcpy((void *)((x[8]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 104); memcpy((void *)((x[8]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 112); memcpy((void *)((x[8]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 112); memcpy((void *)((x[8]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[0] >> 120); memcpy((void *)((x[8]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 120); memcpy((void *)((x[8]) + 31), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[5]), &t, 16); }
  x[5] = x[5] + (16);
  if ((fc && !fz)) goto L_863978;
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[0] + x[4];
  x[0] = x[1] + x[4];
  if (fz) goto L_8639b8;
L_8639a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (2);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_8639a8;
L_8639b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x8ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[0] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 6) & 1) == 0) goto L_86362c;
  goto L_8638c0;
L_8639e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863628;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = x[2] + (1);
  x[3] = x[1] + x[3];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_863dc0;
  x[4] = x[3] - x[2];
  x[4] = x[4] + (-2);
  x[0] = x[4] >> 1;
  x[6] = x[0] + (1);
  x[5] = x[0] + (2);
  x[5] = x[2] + x[5];
  x[2] = x[2] + (x[6] << 1);
  x[2] = x[2] + (1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((fc) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fc) ? 1ULL : 0ULL);
  x[2] = (uint32_t)((uint32_t)x[7] | (uint32_t)x[2]);
  if ((uint32_t)x[2] == 0) goto L_865ac0;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0xfULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_865ac0;
  x[0] = x[0] + (-15);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0x1dULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] >> 4;
  x[0] = x[0] + (1);
  x[2] = x[0] << 4;
  if ((!fc || fz)) goto L_8656b0;
  v[6] = ((u128)0x8000000080ULL << 64) | 0x8000000080ULL;
  x[7] = x[1];
  v[5] = ((u128)0xffff0000ffffULL << 64) | 0xffff0000ffffULL;
  x[5] = x[1];
  x[4] = 0x0ULL;
L_863a74:;
  { uint64_t a_ = (uint64_t)(x[7]); u128 r_[2] = {};
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 0), 1); r_[0] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 1), 1); r_[1] |= (u128)t << 0; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 2), 1); r_[0] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 3), 1); r_[1] |= (u128)t << 8; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 4), 1); r_[0] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 5), 1); r_[1] |= (u128)t << 16; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 6), 1); r_[0] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 7), 1); r_[1] |= (u128)t << 24; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 8), 1); r_[0] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 9), 1); r_[1] |= (u128)t << 32; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 10), 1); r_[0] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 11), 1); r_[1] |= (u128)t << 40; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 12), 1); r_[0] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 13), 1); r_[1] |= (u128)t << 48; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 14), 1); r_[0] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 15), 1); r_[1] |= (u128)t << 56; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 16), 1); r_[0] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 17), 1); r_[1] |= (u128)t << 64; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 18), 1); r_[0] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 19), 1); r_[1] |= (u128)t << 72; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 20), 1); r_[0] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 21), 1); r_[1] |= (u128)t << 80; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 22), 1); r_[0] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 23), 1); r_[1] |= (u128)t << 88; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 24), 1); r_[0] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 25), 1); r_[1] |= (u128)t << 96; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 26), 1); r_[0] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 27), 1); r_[1] |= (u128)t << 104; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 28), 1); r_[0] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 29), 1); r_[1] |= (u128)t << 112; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 30), 1); r_[0] |= (u128)t << 120; }
    { uint8_t t = 0; memcpy(&t, (const void *)(a_ + 31), 1); r_[1] |= (u128)t << 120; }
    v[3] = r_[0]; v[4] = r_[1]; }
  x[7] = x[7] + (32);
  x[8] = x[29] + (32);
  x[4] = x[4] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(v[3] >> 0); memcpy((void *)((x[8]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 0); memcpy((void *)((x[8]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 8); memcpy((void *)((x[8]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 8); memcpy((void *)((x[8]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 16); memcpy((void *)((x[8]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 16); memcpy((void *)((x[8]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 24); memcpy((void *)((x[8]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 24); memcpy((void *)((x[8]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 32); memcpy((void *)((x[8]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 32); memcpy((void *)((x[8]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 40); memcpy((void *)((x[8]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 40); memcpy((void *)((x[8]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 48); memcpy((void *)((x[8]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 48); memcpy((void *)((x[8]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 56); memcpy((void *)((x[8]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 56); memcpy((void *)((x[8]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 64); memcpy((void *)((x[8]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 64); memcpy((void *)((x[8]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 72); memcpy((void *)((x[8]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 72); memcpy((void *)((x[8]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 80); memcpy((void *)((x[8]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 80); memcpy((void *)((x[8]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 88); memcpy((void *)((x[8]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 88); memcpy((void *)((x[8]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 96); memcpy((void *)((x[8]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 96); memcpy((void *)((x[8]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 104); memcpy((void *)((x[8]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 104); memcpy((void *)((x[8]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 112); memcpy((void *)((x[8]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 112); memcpy((void *)((x[8]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 120); memcpy((void *)((x[8]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 120); memcpy((void *)((x[8]) + 31), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[3] = (u128)t; }
  x[8] = x[29] + (48);
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[4] >> (8 * (i + 8))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[2] = r; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[3] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[7] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[4] >> (8 * (i + 8))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[4] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[1] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((uint64_t)((uint16_t)(v[1] >> (16 * (i + 0)))) - (uint64_t)((uint16_t)(v[3] >> (16 * (i + 0))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[4] = r_; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((uint64_t)((uint16_t)(v[1] >> (16 * (i + 4)))) - (uint64_t)((uint16_t)(v[3] >> (16 * (i + 4))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[1] = r_; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((uint64_t)((uint16_t)(v[0] >> (16 * (i + 0)))) - (uint64_t)((uint16_t)(v[2] >> (16 * (i + 0))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[3] = r_; }
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t z = (uint64_t)((uint64_t)((uint16_t)(v[0] >> (16 * (i + 4)))) - (uint64_t)((uint16_t)(v[2] >> (16 * (i + 4))))); r_ |= (u128)(z & 0xffffffffULL) << (32 * i); } v[0] = r_; }
  v[4] = lift_vi(0, v[4], v[6], 32, 4);
  v[1] = lift_vi(0, v[1], v[6], 32, 4);
  v[3] = lift_vi(0, v[3], v[6], 32, 4);
  v[0] = lift_vi(0, v[0], v[6], 32, 4);
  v[4] = lift_vi(2, v[4], v[5], 32, 4);
  v[1] = lift_vi(2, v[1], v[5], 32, 4);
  v[3] = lift_vi(2, v[3], v[5], 32, 4);
  v[0] = lift_vi(2, v[0], v[5], 32, 4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[4] = lift_vshift(v[4], 2, 32, 4, 24);  // sshr
  v[1] = lift_vshift(v[1], 2, 32, 4, 24);  // sshr
  v[3] = lift_vshift(v[3], 2, 32, 4, 24);  // sshr
  v[0] = lift_vshift(v[0], 2, 32, 4, 24);  // sshr
  v[4] = lift_vi(0, v[17], v[4], 32, 4);
  v[1] = lift_vi(0, v[16], v[1], 32, 4);
  v[3] = lift_vi(0, v[7], v[3], 32, 4);
  v[0] = lift_vi(0, v[2], v[0], 32, 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[2] = r; }
  { u128 r = (v[2] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[1] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[2] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[1] = r; }
  { u128 r = (v[1] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[0] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[1] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[2] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[0] = r; }
  { u128 r = (v[0] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[1] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[5]), &t, 16); }
  x[5] = x[5] + (16);
  if ((fc && !fz)) goto L_863a74;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (x[2] << 1);
  x[1] = x[1] + x[2];
  if (fz) goto L_863dc0;
L_863b38:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (1))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (6);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (3))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (10);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (4))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (12);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (5))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (14);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (6))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (15))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (7))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (18);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (17))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (8))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (18))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (20);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (19))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (9))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (22);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (21))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (10))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (22))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (23))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (11))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (26);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (25))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[4] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[4] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (12))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (26))), 1); x[5] = (uint64_t)t; }
  x[4] = x[0] + (28);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (27))), 1); x[2] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[5]);
  x[2] = (uint32_t)((uint32_t)x[2] + (128));
  x[3] = (uint32_t)((uint32_t)x[2] << 16);
  x[2] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  x[2] = (uint32_t)((uint32_t)x[5] + (uint64_t)((int32_t)(uint32_t)x[2] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (13))), &t, 1); }
  if ((!fc || fz)) goto L_863dc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (28))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (29))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[3]);
  x[0] = (uint32_t)((uint32_t)x[0] + (128));
  x[2] = (uint32_t)((uint32_t)x[0] << 16);
  x[0] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[3] + (uint64_t)((int32_t)(uint32_t)x[0] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (14))), &t, 1); }
L_863dc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0x8ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[0] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 10) & 1) == 0) goto L_863628;
  goto L_8638f0;
L_863dec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86f42cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_swap
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  goto L_863670;
L_863e04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863630;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_863630;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[2] = (uint64_t)t; }
  x[1] = x[2] + (1);
  x[1] = x[3] + x[1];
  x[0] = x[1] + x[2];
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_863e50;
L_863e38:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1] + (-1)), 1); x[2] = (uint64_t)t; }
  x[1] = x[1] + (-1);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0] + (-2)), &t, 1); }
  x[0] = x[0] + (-2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_863e38;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[2] = (uint64_t)t; }
L_863e50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[2] = x[2] << 1;
  x[0] = (uint32_t)((uint32_t)x[0] << 4);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 14) & 1) == 0) goto L_86363c;
  goto L_863634;
L_863e78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86f024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_invert
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 19) & 1) == 0) goto L_863644;
  goto L_863f7c;
L_863e94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[1] + (1);
  if (fz) goto L_86415c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  if ((((uint32_t)x[4] >> 1) & 1) != 0) goto L_86434c;
L_863eb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (808))), 1); x[2] = (uint64_t)t; }
  x[7] = x[19] + (805);
  x[6] = (uint32_t)(0x2ULL);
  x[5] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (64))), &t, 4); }
  if ((((uint32_t)x[4] >> 2) & 1) == 0) goto L_864380;
L_863ecc:;
  x[5] = (uint64_t)(((int64_t)((uint64_t)x[5] << 32)) >> 32) << 2;
  x[4] = x[29] + (80);
  x[5] = x[4] + x[5];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (4))), 1); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[5] + (-16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (64))), 4); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8665fc;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_8665fc;
L_863ef8:;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(0x1ULL);
  if ((fz || fn != fv)) goto L_863f58;
L_863f04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (68))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864484;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864484;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(0x1ULL);
  if ((fz || fn != fv)) goto L_863f58;
L_863f24:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (72))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864470;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864470;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(0x1ULL);
  if (!fz) goto L_863f58;
L_863f44:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (76))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864498;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864498;
L_863f58:;
  x[3] = (uint32_t)((uint32_t)x[3] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_863648;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x966accUL) + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1))), 2); x[2] = (uint64_t)t; }
  x[3] = 0x863f7cULL;
  x[2] = x[3] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[2] << 2);
  switch (x[2]) { case 0x864918ULL: goto L_864918; case 0x864960ULL: goto L_864960; case 0x864ce8ULL: goto L_864ce8; case 0x86513cULL: goto L_86513c; case 0x8a3648ULL: goto L_8a3648; default: abort(); }  // jump table
L_863f7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[5] = (uint64_t)t; }
  x[1] = x[1] + (1);
  if (fz) goto L_8645f0;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863644;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[1] + x[2];
  if (fz) goto L_865828;
  if ((uint32_t)x[5] == 0) goto L_865e34;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[3] = 0xfffffffffffffffcULL;
  x[5] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 2);
  x[5] = x[2] + x[5];
L_863fc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-1))), 1); x[1] = (uint64_t)t; }
  x[2] = x[2] + (-4);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (3))), &t, 1); }
  x[0] = (uint32_t)(~(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (2))), &t, 1); }
  if (!fz) goto L_863fc4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
L_863fec:;
  if ((((uint32_t)x[0] >> 3) & 1) == 0) goto L_863648;
  goto L_863e94;
L_863ff4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  x[3] = x[3] + (1);
  if (fz) goto L_864644;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86366c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  x[0] = x[3] + x[0];
  if (fz) goto L_86585c;
  if ((uint32_t)x[8] == 0) goto L_86366c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[4] = 0xfffffffffffffffcULL;
  x[8] = x[4] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  x[8] = x[0] + x[8];
L_86403c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-4)), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (-4);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  if (!fz) goto L_86403c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
L_864068:;
  if ((((uint32_t)x[1] >> 4) & 1) == 0) goto L_863670;
  goto L_863dec;
L_864070:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (696))), 2); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[2] >> 8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 4); x[6] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  x[0] = x[0] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[4] = (uint64_t)t; }
  if ((uint32_t)x[3] != 0) goto L_864220;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8654a8;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86366c;
  if ((((uint32_t)x[6] >> 7) & 1) == 0) goto L_865b38;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1);
  x[0] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 2);
  if ((!fc || fz)) goto L_8640f8;
  x[8] = (uint32_t)((uint32_t)x[4] + (-2));
  x[6] = 0xfffffffffffffffcULL;
  x[1] = x[0];
  x[7] = x[6] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  x[7] = x[0] + x[7];
L_8640d0:;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3] + (-2)), 1); x[6] = (uint64_t)t; }
  x[3] = x[3] + (-2);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[1] + (-4)), &t, 1); }
  x[1] = x[1] + (-4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8640d0;
  x[8] = ~x[8];
  x[0] = x[0] + (x[8] << 2);
L_8640f8:;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-2))), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
L_864104:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[4] = (x[4] & 0x3fffffffULL) << 2;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 17) & 1) == 0) goto L_86366c;
  goto L_863ff4;
L_864124:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86f668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_packswap
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 15) & 1) == 0) goto L_863668;
  goto L_864070;
L_864140:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86fbb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_bgr
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 16) & 1) == 0) goto L_863664;
  goto L_864124;
L_86415c:;
  if ((((uint32_t)x[0] >> 2) & 1) != 0) goto L_864180;
L_864160:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (676))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_863658;
  x[0] = x[19];
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86fce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_check_palette_indexes
  goto L_863658;
L_864178:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[1] = x[1] + (1);
L_864180:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_86364c;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[4] = (uint64_t)t; }
  if (fz) goto L_865444;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8653e0;
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86537c;
L_8641a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[0] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[4]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_86364c;
L_8641c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffffffdULL);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[2] = (uint32_t)(0x0ULL);
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86f6e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_strip_channel
  goto L_8635c4;
L_8641f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffffffdULL);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863610;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[2] = (uint32_t)(0x0ULL);
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x86f6e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_do_strip_channel
  goto L_863610;
L_864220:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_863668;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864894;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86366c;
  if ((((uint32_t)x[6] >> 7) & 1) == 0) goto L_865da4;
  x[3] = (uint32_t)((uint32_t)x[4]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (x[3] << 3);
  x[3] = x[0] - (x[3] << 1);
  if ((!fc || fz)) goto L_8642b0;
  x[8] = (uint32_t)((uint32_t)x[4] + (-2));
  x[6] = 0xfffffffffffffff8ULL;
  x[1] = x[0];
  x[7] = x[6] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  x[7] = x[0] + x[7];
L_864268:;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-3))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-4))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-5))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[1] + (-7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3] + (-6)), 1); x[6] = (uint64_t)t; }
  x[3] = x[3] + (-6);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)(x[1] + (-8)), &t, 1); }
  x[1] = x[1] + (-8);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_864268;
  x[8] = ~x[8];
  x[0] = x[0] + (x[8] << 3);
L_8642b0:;
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-2))), &t, 1); }
L_8642b8:;
  x[0] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)(0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[4] = (x[4] & 0x1fffffffULL) << 3;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 17) & 1) == 0) goto L_86366c;
  goto L_863ff4;
L_8642dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[1] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x86026cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_86026c
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 5) & 1) == 0) goto L_863640;
  goto L_863e78;
L_8642f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (608))), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[1] = (uint64_t)t; }
  x[4] = x[4] + (1);
  if (fz) goto L_865654;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865a00;
L_864318:;
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966e20UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_warning
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
L_86432c:;
  if ((((uint32_t)x[0] >> 26) & 1) == 0) goto L_863624;
  goto L_8639e4;
L_864334:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (680))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8635f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (687))), 1); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 2) & 1) != 0) goto L_8635f4;
  goto L_863718;
L_864348:;
  if ((((uint32_t)x[0] >> 3) & 1) == 0) goto L_863648;
L_86434c:;
  x[7] = x[19] + (805);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (805))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (1))), 1); x[9] = (uint64_t)t; }
  x[6] = (uint32_t)(0x4ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[7] + (2))), 1); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  x[9] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[29] + (64))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (72))), &t, 4); }
  x[5] = (uint32_t)(0x3ULL);
  if ((((uint32_t)x[4] >> 2) & 1) != 0) goto L_863ecc;
L_864380:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[5]);
  if ((fz || fn != fv)) goto L_864394;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_863ef8;
L_864394:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (64))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_863648;
  x[2] = (uint32_t)(0x0ULL);
  goto L_863f04;
L_8643a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[6] = (uint64_t)t; }
  x[0] = x[3] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865514;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8656b8;
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8638dc;
  if (x[2] == 0) goto L_8638dc;
  if ((uint32_t)x[5] == 0) goto L_8638dc;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[5] = x[5] + (2);
  x[3] = x[3] + x[5];
L_8643dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (x[4] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8643dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[1] = (uint64_t)t; }
  goto L_8638e0;
L_8643f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 4); x[6] = (uint64_t)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[4]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (792))), 8); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> ((uint32_t)x[6] & 31)));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[6] & 31)));
  x[4] = (uint32_t)((uint32_t)x[4] >> 8);
  x[13] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[3]);
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> ((uint32_t)x[6] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[14] << 3))), 8); x[17] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[16] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[13] << 3))), 8); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1))), 2); x[4] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1))), 2); x[3] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[0] * (uint32_t)x[10]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (784))), 8); x[14] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (16384));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3] * (uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[0] >> 15);
  x[3] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  x[0] = (x[0] >> 8) & 0xffULL;
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> ((uint32_t)x[6] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[6] << 3))), 8); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[0] = (uint64_t)t; }
  goto L_863894;
L_864470:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (72))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_863f44;
  if ((uint32_t)x[2] == 0) goto L_863648;
  goto L_863f58;
L_864484:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (68))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_863f24;
  if ((uint32_t)x[2] == 0) goto L_863648;
  goto L_863f58;
L_864498:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (76))), &t, 4); }
  if ((uint32_t)x[2] == 0) goto L_863648;
  goto L_863f58;
L_8644a4:;
  if ((uint32_t)x[7] == 0) goto L_865cb0;
  x[0] = (uint32_t)((uint32_t)x[7] + (-1));
  if ((uint32_t)x[12] != 0) goto L_866064;
  x[2] = 0x4ULL;
  x[13] = (uint32_t)(0x3ULL);
  x[12] = x[1];
  x[8] = (uint32_t)(0x0ULL);
  x[13] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[13]);
  x[14] = x[14] + x[13];
L_8644c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  x[1] = x[1] + (3);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[6] * (uint32_t)x[11]);
  x[5] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[5] = (uint32_t)((uint32_t)x[5] | (uint32_t)x[4]);
  x[0] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[0] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[0] = (uint32_t)((uint32_t)x[0] >> 15);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[2]));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[12]), &t, 1); }
  x[12] = x[12] + (1);
  if (!fz) goto L_8644c8;
L_864518:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
L_864520:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (18))), 1); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] & 0xfffffffdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[1] + (-2));
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8647a4;
  x[0] = (uint32_t)((uint32_t)x[0] >> 3);
  x[7] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[7] * (uint64_t)(uint32_t)(uint32_t)x[0]);
L_864554:;
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_8635d0;
  x[1] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (1096))), &t, 1); }
  x[1] = (uint32_t)((uint32_t)x[0] & 0x600000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x400000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865b1c;
L_864574:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x200000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635d0;
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966df8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_86458c:;
  x[2] = x[2] + (1);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[5] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_8647c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (832))), 2); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_8657a8;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[5]);
  if (fz) goto L_866608;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865cb8;
L_8645bc:;
  x[0] = (x[0] & 0x7fULL) << 1;
  x[1] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_865b08;
L_8645e0:;
  x[1] = (x[1] >> 3) & 0x1fULL;
  x[0] = x[1] * x[4];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8635ac;
L_8645f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[1] + x[2];
  if (fz) goto L_865730;
  if ((uint32_t)x[5] == 0) goto L_864348;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[3] = 0xfffffffffffffff8ULL;
  x[5] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 3);
  x[5] = x[2] + x[5];
L_864618:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-1))), 1); x[1] = (uint64_t)t; }
  x[2] = x[2] + (-8);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(~(uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (6))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (7))), &t, 1); }
  x[0] = (uint32_t)(~(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (6))), &t, 1); }
  if (!fz) goto L_864618;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863fec;
L_864644:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  x[0] = x[3] + x[0];
  if (fz) goto L_865764;
  if ((uint32_t)x[8] == 0) goto L_86366c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = 0xfffffffffffffff8ULL;
  x[8] = x[9] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  x[8] = x[0] + x[8];
L_86466c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-4))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-5))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-6))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-7))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (-2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (-3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (-4))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-8)), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (-8);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  if (!fz) goto L_86466c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  goto L_864068;
L_8646bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  x[2] = x[2] + (1);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (664))), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (816))), 8); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (680))), 2); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[7] = (uint64_t)t; }
  if ((fc && !fz)) goto L_864814;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8661a0;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86613c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8660d4;
  x[3] = (uint32_t)((uint32_t)x[7]);
L_8646f8:;
  x[0] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
L_864708:;
  if ((uint32_t)x[5] == 0) goto L_8664f0;
  x[9] = (uint32_t)((uint32_t)x[7] << 2);
  x[3] = x[3] + (-1);
  x[8] = x[9];
  x[9] = x[9] + (-1);
  x[3] = x[2] + x[3];
  x[2] = x[2] + x[9];
  if ((uint32_t)x[7] == 0) goto L_865e0c;
  x[7] = (uint32_t)((uint32_t)x[7] + (-1));
  x[1] = x[2] + (-1);
  x[0] = 0xfffffffffffffffbULL;
  x[0] = x[0] - ((uint64_t)(uint32_t)(uint32_t)x[7] << 2);
  x[2] = x[2] + x[0];
  goto L_86478c;
L_864740:;
  x[0] = (uint32_t)(0xffULL);
L_864744:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (1))), &t, 1); }
  x[1] = x[1] + (-4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[0] = x[0] + (x[0] << 1);
  x[0] = x[4] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[0] = x[0] + (x[0] << 1);
  x[0] = x[4] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  x[0] = x[0] + (x[0] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if (fz) goto L_865e0c;
L_86478c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_864740;
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  goto L_864744;
L_8647a4:;
  x[1] = 0x7ULL;
  x[7] = x[1] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[7] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[7] = x[7] >> 3;
  goto L_864554;
L_8647b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635f4;
  if (x[4] != 0) goto L_863748;
  goto L_8635f4;
L_8647c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635ac;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865fc4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_86620c;
L_8647e0:;
  x[1] = (uint32_t)((uint32_t)x[8] << 2);
  x[0] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[2] = (uint32_t)(0x4ULL);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_865d90;
L_864804:;
  x[0] = (uint32_t)((uint32_t)x[0] >> 3);
  x[5] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8635ac;
L_864814:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8635ac;
  x[3] = (uint32_t)((uint32_t)x[7]);
  goto L_864708;
L_864824:;
  x[0] = (uint32_t)((uint32_t)x[7] + (1));
  x[1] = (uint32_t)((uint32_t)x[7] + (-1));
  x[0] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  x[5] = (uint32_t)((uint32_t)x[7]);
  x[6] = (x[1] >> 1) & 0x7fffffffULL;
  x[4] = x[5] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[2] + x[6];
  x[4] = x[2] + x[4];
  x[0] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[3] : (uint64_t)(0ULL));
  if ((uint32_t)x[7] == 0) goto L_86359c;
  x[8] = (uint32_t)((uint32_t)x[1]);
  x[8] = ~x[8];
  x[8] = x[4] + x[8];
L_86485c:;
  x[1] = x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[3]));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  x[1] = x[1] + (-1);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[0] & 31)));
  x[6] = (fz) ? (uint64_t)x[1] : (uint64_t)(x[6]);
  x[2] = (uint32_t)((uint32_t)x[2] & 0xfULL);
  x[0] = (uint32_t)((uint32_t)x[7]);
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[2] << 4));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[4]), &t, 1); }
  x[4] = x[4] + (-1);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86485c;
  goto L_86359c;
L_864894:;
  if ((((uint32_t)x[6] >> 7) & 1) == 0) goto L_865d3c;
  x[6] = (uint32_t)((uint32_t)x[4]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = x[6] + (x[6] << 1);
  x[0] = x[0] + x[1];
  x[6] = x[0] + x[6];
  if ((!fc || fz)) goto L_8648f0;
  x[7] = (uint32_t)((uint32_t)x[4] + (-2));
  x[3] = 0xfffffffffffffffcULL;
  x[1] = x[6];
  x[5] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[7] << 2);
  x[5] = x[6] + x[5];
L_8648c4:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-3)), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (-3);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[1] + (-4)), &t, 1); }
  x[1] = x[1] + (-4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8648c4;
  x[7] = ~x[7];
  x[6] = x[6] + (x[7] << 2);
L_8648f0:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[6] + (-1))), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[4] = (x[4] & 0x3fffffffULL) << 2;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 17) & 1) == 0) goto L_86366c;
  goto L_863ff4;
L_864918:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[4] = (uint64_t)t; }
  x[4] = x[1] + x[4];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_863648;
  x[0] = (uint32_t)(0x0ULL);
L_86492c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  x[3] = x[29] + (80);
  x[3] = x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (-16))), 4); x[3] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[3] & 31)));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86492c;
L_864958:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863648;
L_864960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[4] = (uint64_t)t; }
  x[4] = x[1] + x[4];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_863648;
  x[0] = x[1] + (1);
  x[3] = x[4] + (1);
  x[2] = -x[1];
  x[3] = x[3] - x[0];
  x[2] = x[2] & 0xfULL;
  x[6] = x[0];
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = ((!fc || fz)) ? (uint64_t)x[3] : (uint64_t)(x[2]);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = ((fc && !fz)) ? (uint64_t)x[2] : (uint64_t)(x[3]);
  if (x[2] == 0) goto L_865e44;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[7] = (uint64_t)t; }
  x[5] = (uint32_t)(0x55ULL);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)(x[1]), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (2);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (1))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (3);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (3))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (4);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (3))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (5);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (4))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (6);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (5))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (7);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (6))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (7))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (8);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (7))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (9);
  x[5] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (8))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (9))), 1); x[7] = (uint64_t)t; }
  x[5] = (uint32_t)(0x55ULL);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (10);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (9))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (10))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xbULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (11);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (10))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (11))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (12);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (11))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (12))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xdULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (13);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (12))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (13))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (14);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (13))), &t, 1); }
  if (fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (14))), 1); x[7] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (15);
  x[7] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[1] + (14))), &t, 1); }
  if (!fz) goto L_864b18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (15))), 1); x[7] = (uint64_t)t; }
  x[0] = x[1] + (16);
  x[5] = (uint32_t)((uint32_t)x[5] & (uint64_t)(uint32_t)((uint32_t)x[7] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (15))), &t, 1); }
L_864b18:;
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864958;
L_864b20:;
  x[3] = x[3] - x[2];
  x[6] = x[4] - x[6];
  x[6] = x[6] - x[2];
  x[5] = x[3] + (-16);
  x[5] = x[5] >> 4;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = x[5] + (1);
  x[6] = x[5] << 4;
  if ((!fc || fz)) goto L_864b7c;
  v[1] = ((u128)0x5555555555555555ULL << 64) | 0x5555555555555555ULL;
  x[2] = x[1] + x[2];
  x[7] = x[2];
  x[1] = 0x0ULL;
L_864b54:;
  { u128 t = 0; memcpy(&t, (const void *)(x[2]), 16); v[0] = (u128)t; }
  x[2] = x[2] + (16);
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 a_ = v[0], r_ = 0; for (int i = 0; i < 16; ++i) { uint64_t e = (uint64_t)(a_ >> (8 * i)) & 0xffULL; uint64_t o = e >> 1; r_ |= (u128)(o & 0xffULL) << (8 * i); } v[0] = r_; }  // ushr
  v[0] = (v[0] & v[1]);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[7]), &t, 16); }
  x[7] = x[7] + (16);
  if (!fc) goto L_864b54;
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + x[6];
  if (fz) goto L_864958;
L_864b7c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  x[2] = x[0];
  x[1] = (uint32_t)(0x55ULL);
  x[3] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[3] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[2]), &t, 1); }
  x[2] = x[2] + (1);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (2);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (3);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (2))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (4);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (3))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (5);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (4))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (6);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (5))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (7);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (6))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (8);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (7))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (9);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (8))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (10);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (9))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x55ULL);
  x[3] = x[0] + (11);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (10))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (12);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (11))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (13);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (12))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[2] = (uint64_t)t; }
  x[3] = x[0] + (14);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (13))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] & (uint64_t)(uint32_t)((uint32_t)x[2] >> 1));
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (14))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863648;
L_864ce8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[6] = (uint64_t)t; }
  x[2] = (uint32_t)(0xfULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (64))), 4); x[5] = (uint64_t)t; }
  x[6] = x[1] + x[6];
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[2] << 4));
  if ((!fc || fz)) goto L_863648;
  x[0] = x[1] + (1);
  x[4] = x[6] + (1);
  x[3] = -x[1];
  x[4] = x[4] - x[0];
  x[3] = x[3] & 0xfULL;
  x[7] = x[0];
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = ((!fc || fz)) ? (uint64_t)x[4] : (uint64_t)(x[3]);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = ((fc && !fz)) ? (uint64_t)x[3] : (uint64_t)(x[4]);
  if (x[3] == 0) goto L_865e3c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[1]), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (2);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (1))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (3);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (3))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (4);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (3))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (5);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (4))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (5))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x6ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (6);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (5))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (7);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (6))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (7))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (8);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (7))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x9ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (9);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (8))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (9))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (10);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (9))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (10))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0xbULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (11);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (10))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (12);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (11))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (12))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0xdULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (13);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (12))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (13))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (14);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (13))), &t, 1); }
  if (fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (14))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[1] + (15);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (14))), &t, 1); }
  if (!fz) goto L_864ee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (15))), 1); x[8] = (uint64_t)t; }
  x[0] = x[1] + (16);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> ((uint32_t)x[5] & 31)));
  x[8] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (15))), &t, 1); }
L_864ee8:;
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_864958;
L_864ef0:;
  x[4] = x[4] - x[3];
  x[7] = x[6] - x[7];
  x[8] = x[4] + (-16);
  x[7] = x[7] - x[3];
  x[8] = x[8] >> 4;
  { uint64_t a = (uint64_t)(x[7]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (1);
  x[9] = x[8] << 4;
  if ((!fc || fz)) goto L_864f9c;
  x[7] = (uint32_t)(-(uint32_t)x[5]);
  { uint64_t e = (uint32_t)((uint32_t)x[2]); v[5] = lift_vsplat(e, 4); }
  x[3] = x[1] + x[3];
  x[1] = 0x0ULL;
  { uint64_t e = (uint32_t)((uint32_t)x[7]); v[1] = lift_vsplat(e, 4); }
  x[7] = x[3];
L_864f2c:;
  { u128 t = 0; memcpy(&t, (const void *)(x[3]), 16); v[0] = (u128)t; }
  x[3] = x[3] + (16);
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[0] >> (8 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 8; ++i) { uint8_t e = (uint8_t)(v[0] >> (8 * (i + 8))); r |= ((u128)(((uint64_t)e << 0) & 0xffffULL)) << (16 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 4))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[4] = lift_vi(9, v[4], v[1], 32, 4);
  v[3] = lift_vi(9, v[3], v[1], 32, 4);
  v[2] = lift_vi(9, v[2], v[1], 32, 4);
  v[0] = lift_vi(9, v[0], v[1], 32, 4);
  v[4] = (v[4] & v[5]);
  v[3] = (v[3] & v[5]);
  v[2] = (v[2] & v[5]);
  v[0] = (v[0] & v[5]);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[4] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[6] = r; }
  { u128 r = (v[6] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[2] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[6] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[3] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[2] = r; }
  { u128 r = (v[2] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[0] >> (32 * i)) & 0xffffULL) << (64 + 16 * i); v[2] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[6] >> (16 * i)) & 0xffULL) << (0 + 8 * i); v[0] = r; }
  { u128 r = (v[0] & (u128)0xffffffffffffffffULL); for (int i = 0; i < 8; ++i) r |= (u128)((uint64_t)(v[2] >> (16 * i)) & 0xffULL) << (64 + 8 * i); v[0] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[7]), &t, 16); }
  x[7] = x[7] + (16);
  if (!fc) goto L_864f2c;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + x[9];
  if (fz) goto L_864958;
L_864f9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[1] = (uint64_t)t; }
  x[3] = x[0];
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[3]), &t, 1); }
  x[3] = x[3] + (1);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (2);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (1))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (3);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (2))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (4);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (3))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (5);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (6);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (5))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (7);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (6))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (7))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (8);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (7))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (9);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (8))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (9))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (10);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (9))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (11);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (10))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (12);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (11))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (13);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (12))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (13))), 1); x[1] = (uint64_t)t; }
  x[3] = x[0] + (14);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[1] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (13))), &t, 1); }
  if ((!fc || fz)) goto L_864958;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (14))), 1); x[1] = (uint64_t)t; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[5] & 31)));
  x[2] = (uint32_t)((uint32_t)x[5] & (uint32_t)x[2]);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (14))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863648;
L_86513c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[5] = (uint64_t)t; }
  x[5] = x[1] + x[5];
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_863648;
  x[2] = (uint32_t)(0x0ULL);
L_865150:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[3] = x[29] + (80);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[4] = (uint64_t)t; }
  x[3] = x[3] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (-16))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  x[0] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[0] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[3] & 31)));
  x[2] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)(0ULL));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 8));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (2);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint64_t a = (uint64_t)(x[5]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_865150;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863648;
L_865194:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866424;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[9] = 0x9ULL;
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 3);
  x[10] = x[10] + x[9];
L_8651b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (8);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-8))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-5))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-6))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-3))), 1); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-7))), &t, 1); }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-4))), 1); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[6] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-5))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-6))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(uint32_t)(uint32_t)x[7] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  if (!fz) goto L_8651b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_865224:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866470;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[6] = 0x5ULL;
  x[6] = x[6] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 2);
  x[10] = x[10] + x[6];
L_865240:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-4))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3))), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  if (!fz) goto L_865240;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_865274:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8664a0;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[0] = (uint32_t)((uint32_t)x[3] + (-1));
  x[2] = 0x7ULL;
  x[9] = (uint32_t)(0x6ULL);
  x[9] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[10] = x[10] + x[9];
L_865294:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (6);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-6))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-3))), 1); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3))), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[3] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-4))), 1); x[6] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-5))), &t, 1); }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[3] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[6] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(uint32_t)(uint32_t)x[7] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  if (!fz) goto L_865294;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_865308:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866348;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866304;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866584;
L_865320:;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865334;
L_865328:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0]);
  goto L_8635f4;
L_865334:;
  if ((uint32_t)x[3] == 0) goto L_865328;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[7] = 0x3ULL;
  x[7] = x[7] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1);
  x[10] = x[10] + x[7];
L_865348:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[2] = (uint64_t)t; }
  x[1] = x[1] + (2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> ((uint32_t)x[5] & 31)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 3))), 8); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + ((uint64_t)(uint32_t)(uint32_t)x[6] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  if (!fz) goto L_865348;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_86537c:;
  x[2] = (uint32_t)((uint32_t)x[4] + (7));
  x[7] = (uint32_t)((uint32_t)x[4] + (-1));
  x[3] = (uint32_t)((uint32_t)x[4]);
  x[6] = (x[7] >> 3) & 0x1fffffffULL;
  x[3] = x[3] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[2]);
  x[6] = x[1] + x[6];
  x[2] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[1] = x[1] + x[3];
  if ((uint32_t)x[4] == 0) goto L_8641a8;
  x[5] = (uint32_t)((uint32_t)x[7]);
  x[5] = ~x[5];
  x[5] = x[1] + x[5];
L_8653b0:;
  x[3] = x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[2] & 31)));
  x[6] = (fz) ? (uint64_t)x[3] : (uint64_t)(x[6]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[2] + 1));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8653b0;
  goto L_8641a8;
L_8653e0:;
  x[2] = (uint32_t)((uint32_t)x[4] + (1));
  x[7] = (uint32_t)((uint32_t)x[4] + (-1));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x1ULL);
  x[3] = (uint32_t)((uint32_t)x[4]);
  x[6] = (x[7] >> 1) & 0x7fffffffULL;
  x[0] = x[3] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = x[1] + x[6];
  x[2] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[5] : (uint64_t)(0ULL));
  x[1] = x[1] + x[0];
  if ((uint32_t)x[4] == 0) goto L_8641a8;
  x[7] = ~x[7];
  x[7] = x[1] + x[7];
L_865414:;
  x[3] = x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[2] & 31)));
  x[6] = (fz) ? (uint64_t)x[3] : (uint64_t)(x[6]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[5]));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865414;
  goto L_8641a8;
L_865444:;
  x[2] = (uint32_t)((uint32_t)x[4] + (3));
  x[7] = (uint32_t)((uint32_t)x[4] + (-1));
  x[3] = (uint32_t)((uint32_t)x[4]);
  x[6] = (x[7] >> 2) & 0x3fffffffULL;
  x[3] = x[3] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[2]);
  x[6] = x[1] + x[6];
  x[2] = (uint32_t)(((uint32_t)x[0] & 0x3ULL) << 1);
  x[1] = x[1] + x[3];
  if ((uint32_t)x[4] == 0) goto L_8641a8;
  x[7] = ~x[7];
  x[7] = x[1] + x[7];
L_865474:;
  x[3] = x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[2] + (2));
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[2] & 31)));
  x[6] = (fz) ? (uint64_t)x[3] : (uint64_t)(x[6]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (-1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[5] : (uint64_t)(0ULL));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865474;
  goto L_8641a8;
L_8654a8:;
  if ((((uint32_t)x[6] >> 7) & 1) == 0) goto L_865a70;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 0);
  x[0] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1);
  if ((!fc || fz)) goto L_8654ec;
  x[7] = (uint32_t)((uint32_t)x[4] + (-2));
  x[6] = 0xfffffffffffffffeULL;
  x[1] = x[0];
  x[6] = x[6] - ((uint64_t)(uint32_t)(uint32_t)x[7] << 1);
  x[6] = x[0] + x[6];
L_8654d0:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3] + (-1)), 1); x[5] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)(x[1] + (-2)), &t, 1); }
  x[1] = x[1] + (-2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8654d0;
  x[7] = ~x[7];
  x[0] = x[0] + (x[7] << 1);
L_8654ec:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[4] = (x[4] & 0x7fffffffULL) << 1;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 17) & 1) == 0) goto L_86366c;
  goto L_863ff4;
L_865514:;
  if (x[4] == 0) goto L_8638dc;
  if ((uint32_t)x[5] == 0) goto L_86570c;
  x[1] = (uint32_t)((uint32_t)x[5] + (-1));
  x[2] = 0x4ULL;
  x[7] = (uint32_t)(0x3ULL);
  x[6] = x[0];
  x[7] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[1] * (uint64_t)(uint32_t)(uint32_t)x[7]);
  x[7] = x[3] + x[7];
L_865534:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[1] = (uint64_t)t; }
  x[0] = x[0] + (3);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 3));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 10);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 3));
  x[1] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[2] << 5));
  x[1] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[3] >> 3));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[6]), &t, 1); }
  x[6] = x[6] + (1);
  if (!fz) goto L_865534;
L_865568:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  if ((fc && !fz)) goto L_865720;
  x[0] = 0x7ULL;
  x[1] = x[0] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[1]);
  x[1] = x[1] >> 3;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8638e0;
L_86559c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_8644a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (776))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_8644a4;
  if ((uint32_t)x[7] == 0) goto L_865cb0;
  x[0] = (uint32_t)((uint32_t)x[7] + (-1));
  if ((uint32_t)x[12] != 0) goto L_865b7c;
  x[2] = 0x4ULL;
  x[6] = (uint32_t)(0x3ULL);
  x[13] = x[14] + (2);
  x[8] = (uint32_t)(0x0ULL);
  x[6] = x[2] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[6]);
  x[12] = x[14] + x[6];
  goto L_865600;
L_8655d4:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865614;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 8); x[2] = (uint64_t)t; }
  if (x[2] == 0) goto L_8655ec;
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
L_8655ec:;
  x[1] = x[1] + (3);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[13] + (-1))), &t, 1); }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[13] + (1);
  if (fz) goto L_864518;
L_865600:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8655d4;
L_865614:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (776))), 8); x[5] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[3]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[6] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[3] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] * (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[0] * (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] + (16384));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2] * (uint32_t)x[9]);
  x[0] = (x[0] >> 15) & 0x1ffffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  goto L_8655ec;
L_865654:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[5] = (uint64_t)t; }
  if (x[5] == 0) goto L_864318;
  x[2] = (uint32_t)((uint32_t)x[2] & 0x2ULL);
  x[3] = 0x3ULL;
  x[6] = 0x2ULL;
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (!fz) ? (uint64_t)x[3] : (uint64_t)(0ULL + 1);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = 0x4ULL;
  x[3] = x[4] + x[3];
  x[2] = (!fz) ? (uint64_t)x[2] : (uint64_t)(x[6]);
  if ((uint32_t)x[1] == 0) goto L_863620;
L_865688:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[5] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  x[3] = x[3] + x[2];
  if (!fz) goto L_865688;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_86432c;
L_8656a8:;
  x[1] = x[0];
  goto L_8639a8;
L_8656b0:;
  x[0] = x[1];
  goto L_863b38;
L_8656b8:;
  if (x[4] == 0) goto L_8638dc;
  if ((uint32_t)x[5] == 0) goto L_86570c;
  x[1] = (uint32_t)((uint32_t)x[5] + (-1));
  x[7] = 0x5ULL;
  x[6] = x[0];
  x[7] = x[7] + ((uint64_t)(uint32_t)(uint32_t)x[1] << 2);
  x[7] = x[3] + x[7];
L_8656d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  x[0] = x[0] + (4);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 3));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 3));
  x[1] = (uint32_t)((uint32_t)x[1] << 5);
  x[1] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[2] << 10));
  x[1] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[3] >> 3));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[1] << 0))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[6]), &t, 1); }
  x[6] = x[6] + (1);
  if (!fz) goto L_8656d4;
  goto L_865568;
L_86570c:;
  x[0] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
L_865720:;
  x[1] = (uint32_t)((uint32_t)x[1] >> 3);
  x[1] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[1]);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8638e0;
L_865730:;
  if ((uint32_t)x[5] == 0) goto L_864348;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[1] = 0xfffffffffffffffcULL;
  x[5] = x[1] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 2);
  x[5] = x[2] + x[5];
L_865744:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-1))), 1); x[0] = (uint64_t)t; }
  x[2] = x[2] + (-4);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(~(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (3))), &t, 1); }
  if (!fz) goto L_865744;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863fec;
L_865764:;
  if ((uint32_t)x[8] == 0) goto L_86366c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[4] = 0xfffffffffffffffcULL;
  x[8] = x[4] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  x[8] = x[0] + x[8];
L_865778:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-4)), 1); x[2] = (uint64_t)t; }
  x[0] = x[0] + (-4);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865778;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  goto L_864068;
L_8657a8:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865e4c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865f48;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865ed4;
  x[4] = (uint32_t)((uint32_t)x[5]);
  x[3] = x[4] + (-1);
L_8657c8:;
  x[0] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
L_8657d8:;
  x[1] = (x[5] & 0x7fffffffULL) << 1;
  x[7] = (uint32_t)((uint32_t)x[7] & 0xffULL);
  x[1] = x[1] + (-1);
  x[3] = x[2] + x[3];
  x[0] = x[2] + x[1];
  if ((uint32_t)x[5] == 0) goto L_866590;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[1] = 0xfffffffffffffffeULL;
  x[2] = x[1] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 1);
  x[2] = x[0] + x[2];
L_865800:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? ~0ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  x[0] = x[0] + (-2);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[6] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1))), &t, 1); }
  if (!fz) goto L_865800;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  goto L_8645bc;
L_865828:;
  if ((uint32_t)x[5] == 0) goto L_865e34;
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[1] = 0xfffffffffffffffeULL;
  x[5] = x[1] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 1);
  x[5] = x[2] + x[5];
L_86583c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (-1))), 1); x[0] = (uint64_t)t; }
  x[2] = x[2] + (-2);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(~(uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (1))), &t, 1); }
  if (!fz) goto L_86583c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_863fec;
L_86585c:;
  if ((uint32_t)x[8] == 0) goto L_86366c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[3] = 0xfffffffffffffffeULL;
  x[8] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  x[8] = x[0] + x[8];
L_865870:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-2)), 1); x[2] = (uint64_t)t; }
  x[0] = x[0] + (-2);
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[0]), &t, 1); }
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865870;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  goto L_864068;
L_865890:;
  if ((uint32_t)x[7] == 0) goto L_865cb0;
  x[0] = (uint32_t)((uint32_t)x[7] + (-1));
  x[3] = x[1];
  if ((uint32_t)x[12] != 0) goto L_865c1c;
  x[12] = 0x3ULL;
  x[8] = (uint32_t)(0x0ULL);
  x[12] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1);
  x[12] = x[14] + x[12];
L_8658b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (6);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-4))), 1); x[2] = (uint64_t)t; }
  x[1] = x[1] + (2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-3))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-5))), 1); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] | (uint64_t)(uint32_t)((uint32_t)x[2] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] | (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[4] * (uint32_t)x[10]);
  x[2] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[2] << 8));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] + (16384));
  x[6] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2] * (uint32_t)x[9]);
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[2] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[2]);
  x[0] = (uint32_t)((uint32_t)x[0] >> 15);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[0] = (x[0] >> 8) & 0xffULL;
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  if (!fz) goto L_8658b0;
  goto L_864518;
L_865924:;
  x[6] = (uint32_t)((uint32_t)x[7] + (-1));
  x[5] = (uint32_t)((uint32_t)x[7]);
  x[0] = (uint32_t)((uint32_t)x[7] + (7));
  x[4] = (x[6] >> 3) & 0x1fffffffULL;
  x[3] = x[5] + (-1);
  x[1] = (uint32_t)(~(uint32_t)x[0]);
  x[4] = x[2] + x[4];
  x[1] = (uint32_t)((uint32_t)x[1] & 0x7ULL);
  x[2] = x[2] + x[3];
  if ((uint32_t)x[7] == 0) goto L_86359c;
  x[7] = ~x[6];
  x[7] = x[2] + x[7];
L_865954:;
  x[3] = x[4];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[1] + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[0] = (uint64_t)t; }
  x[3] = x[3] + (-1);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[4] = (fz) ? (uint64_t)x[3] : (uint64_t)(x[4]);
  x[1] = (uint64_t)(((int64_t)((uint64_t)x[1] << 63)) >> 63);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[2]), &t, 1); }
  x[2] = x[2] + (-1);
  x[1] = (uint32_t)((uint32_t)x[6]);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865954;
  goto L_86359c;
L_865988:;
  x[4] = (uint32_t)((uint32_t)x[7] + (-1));
  x[5] = (uint32_t)((uint32_t)x[7]);
  x[0] = (uint32_t)((uint32_t)x[7] + (3));
  x[3] = x[5] + (-1);
  x[6] = (x[4] >> 2) & 0x3fffffffULL;
  x[1] = (uint32_t)(~(uint32_t)x[0]);
  x[6] = x[2] + x[6];
  x[2] = x[2] + x[3];
  x[3] = (uint32_t)(((uint32_t)x[1] & 0x3ULL) << 1);
  if ((uint32_t)x[7] == 0) goto L_86359c;
  x[7] = ~x[4];
  x[7] = x[2] + x[7];
L_8659b8:;
  x[4] = x[6];
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[3] + (2));
  x[0] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[4]), 1); x[1] = (uint64_t)t; }
  x[4] = x[4] + (-1);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> ((uint32_t)x[3] & 31)));
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[1] & 0x3ULL);
  x[6] = (fz) ? (uint64_t)x[4] : (uint64_t)(x[6]);
  x[0] = (uint32_t)((uint32_t)x[1] << 4);
  x[0] = (uint32_t)((uint32_t)x[0] | (uint64_t)(uint32_t)((uint32_t)x[1] << 2));
  x[0] = (uint32_t)((uint32_t)x[0] | (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[0] | (uint64_t)(uint32_t)((uint32_t)x[1] << 6));
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[2]), &t, 1); }
  x[2] = x[2] + (-1);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[7]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8659b8;
  goto L_86359c;
L_865a00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (784))), 8); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (744))), 4); x[7] = (uint64_t)t; }
  if (x[6] == 0) goto L_864318;
  x[2] = (uint32_t)((uint32_t)x[2] & 0x2ULL);
  x[5] = 0x2ULL;
  x[3] = 0x6ULL;
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (!fz) ? (uint64_t)x[3] : (uint64_t)(x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = 0x4ULL;
  x[2] = 0x8ULL;
  x[5] = (!fz) ? (uint64_t)x[2] : (uint64_t)(x[5]);
  x[3] = x[4] + x[3];
  if ((uint32_t)x[1] == 0) goto L_863620;
L_865a3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[1] = (uint64_t)r; }
  x[1] = (uint32_t)x[1];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[7] & 31)));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 3))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(uint32_t)(uint32_t)x[2] << 1))), 2); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (1))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[0] >> 8);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[3]), &t, 1); }
  x[3] = x[3] + x[5];
  if (!fz) goto L_865a3c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  goto L_86432c;
L_865a70:;
  x[1] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 0);
  x[0] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1);
  if ((uint32_t)x[4] == 0) goto L_865a9c;
  x[5] = (uint32_t)((uint32_t)x[4] + (-1));
  x[5] = ~x[5];
  x[5] = x[1] + x[5];
L_865a88:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1] + (-1)), 1); x[3] = (uint64_t)t; }
  x[1] = x[1] + (-1);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0] + (-2)), &t, 1); }
  x[0] = x[0] + (-2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865a88;
L_865a9c:;
  x[0] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[4] = (x[4] & 0x7fffffffULL) << 1;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[1] >> 17) & 1) == 0) goto L_86366c;
  goto L_863ff4;
L_865ac0:;
  x[5] = x[1];
L_865ac4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[4] = (uint64_t)t; }
  x[1] = x[1] + (2);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[4]);
  x[0] = (uint32_t)((uint32_t)x[0] + (128));
  x[2] = (uint32_t)((uint32_t)x[0] << 16);
  x[0] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[4] + (uint64_t)((int32_t)(uint32_t)x[0] >> 24));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[5]), &t, 1); }
  x[5] = x[5] + (1);
  if ((fc && !fz)) goto L_865ac4;
  goto L_863dc0;
L_865af0:;
  x[1] = x[0];
L_865af4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (2);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_865af4;
  goto L_8639b8;
L_865b08:;
  x[0] = x[0] * x[4];
  x[0] = x[0] + (7);
  x[0] = x[0] >> 3;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8635ac;
L_865b1c:;
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966df8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_warning
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0] & 0x600000ULL);
  goto L_864574;
L_865b38:;
  x[1] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 1);
  x[0] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[4] << 2);
  if ((uint32_t)x[4] == 0) goto L_865b74;
  x[6] = (uint32_t)((uint32_t)x[4] + (-1));
  x[3] = 0xfffffffffffffffeULL;
  x[6] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[6] << 1);
  x[6] = x[1] + x[6];
L_865b54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1] + (-2)), 1); x[3] = (uint64_t)t; }
  x[1] = x[1] + (-2);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-2))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (-3))), &t, 1); }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0] + (-4)), &t, 1); }
  x[0] = x[0] + (-4);
  if (!fz) goto L_865b54;
L_865b74:;
  x[0] = (uint32_t)(0x2ULL);
  goto L_864104;
L_865b7c:;
  x[5] = x[14] + (2);
  x[12] = 0x5ULL;
  x[8] = (uint32_t)(0x0ULL);
  x[12] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 2);
  x[14] = x[14] + x[12];
L_865b90:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (1))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865bd8;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865bd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (752))), 8); x[6] = (uint64_t)t; }
  if (x[6] == 0) goto L_865bbc;
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
L_865bbc:;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[5] + (-1))), &t, 1); }
L_865bc0:;
  x[1] = x[1] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)(x[5]), &t, 1); }
  x[5] = x[5] + (2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865b90;
  goto L_864518;
L_865bd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (776))), 8); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[3]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[2]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (768))), 8); x[6] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[3] << 0))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[2] << 0))), 1); x[2] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[0] * (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] + (16384));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2] * (uint32_t)x[9]);
  x[0] = (x[0] >> 15) & 0x1ffffULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[5] + (-1))), &t, 1); }
  goto L_865bc0;
L_865c1c:;
  x[12] = 0x5ULL;
  x[8] = (uint32_t)(0x0ULL);
  x[12] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 2);
  x[12] = x[14] + x[12];
L_865c2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (2))), 1); x[2] = (uint64_t)t; }
  x[3] = x[3] + (8);
  x[1] = x[1] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-8))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-5))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-7))), 1); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)((uint32_t)x[5] | (uint64_t)(uint32_t)((uint32_t)x[2] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-4))), 1); x[2] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] | (uint64_t)(uint32_t)((uint32_t)x[0] << 8));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-3))), 1); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[5] * (uint32_t)x[11]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[4] * (uint32_t)x[10]);
  x[2] = (uint32_t)((uint32_t)x[6] | (uint64_t)(uint32_t)((uint32_t)x[2] << 8));
  x[0] = (uint32_t)((uint32_t)x[0] + (16384));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[2] * (uint32_t)x[9]);
  x[2] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[0] = (uint32_t)((uint32_t)x[0] >> 15);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  x[0] = (x[0] >> 8) & 0xffULL;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  x[0] = (uint32_t)((uint32_t)x[6] | (uint32_t)x[2]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-2))), 1); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  if (!fz) goto L_865c2c;
  goto L_864518;
L_865cb0:;
  x[8] = (uint32_t)(0x0ULL);
  goto L_864520;
L_865cb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[7] >> 8);
  x[7] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[7]);
  x[3] = x[1] + (-1);
  x[1] = x[1] << 1;
  x[3] = x[2] + x[3];
  if ((uint32_t)x[5] == 0) goto L_866594;
  x[1] = x[1] + (-3);
  x[5] = (uint32_t)((uint32_t)x[5] + (-1));
  x[0] = x[2] + x[1];
  x[2] = 0xfffffffffffffffeULL;
  x[2] = x[2] - ((uint64_t)(uint32_t)(uint32_t)x[5] << 1);
  x[2] = x[3] + x[2];
L_865cec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (-1))), 1); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_865d28;
L_865cf8:;
  x[6] = (uint32_t)(0xffULL);
L_865cfc:;
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (1))), &t, 1); }
  x[0] = x[0] + (-4);
  { uint8_t t = (uint8_t)((uint32_t)x[6]); memcpy((void *)((x[0] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[1] = (uint64_t)t; }
  x[3] = x[3] + (-2);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (4))), &t, 1); }
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (1))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (3))), &t, 1); }
  if (!fz) goto L_865cec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[0] = (uint64_t)t; }
  goto L_8645bc;
L_865d28:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[3]), 1); x[1] = (uint64_t)t; }
  x[6] = (uint32_t)(0x0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865cf8;
  goto L_865cfc;
L_865d3c:;
  x[1] = (uint32_t)((uint32_t)x[4]);
  x[3] = x[1] + (x[1] << 1);
  x[0] = x[0] + x[3];
  x[1] = x[0] + x[1];
  if ((uint32_t)x[4] == 0) goto L_865d88;
  x[3] = (uint32_t)((uint32_t)x[4] + (-1));
  x[6] = 0xfffffffffffffffdULL;
  x[5] = (uint32_t)(0x3ULL);
  x[5] = x[6] - (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[5]);
  x[5] = x[0] + x[5];
L_865d64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0] + (-3)), 1); x[3] = (uint64_t)t; }
  x[0] = x[0] + (-3);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1] + (-4)), &t, 1); }
  x[1] = x[1] + (-4);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865d64;
L_865d88:;
  x[0] = (uint32_t)(0x4ULL);
  goto L_864104;
L_865d90:;
  x[1] = 0x7ULL;
  x[5] = x[1] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[0]);
  x[5] = x[5] >> 3;
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[20] + (8))), &t, 8); }
  goto L_8635ac;
L_865da4:;
  x[1] = (uint32_t)((uint32_t)x[4]);
  x[0] = x[0] + (x[1] << 3);
  x[1] = x[0] - (x[1] << 1);
  if ((uint32_t)x[4] == 0) goto L_8642b8;
  x[3] = (uint32_t)((uint32_t)x[4] + (-1));
  x[7] = 0xfffffffffffffffaULL;
  x[6] = (uint32_t)(0x6ULL);
  x[6] = x[7] - (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[6]);
  x[6] = x[1] + x[6];
L_865dc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-3))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-4))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-5))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1] + (-6)), 1); x[3] = (uint64_t)t; }
  x[1] = x[1] + (-6);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (-6))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[0] + (-7))), &t, 1); }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[6]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[0] + (-8)), &t, 1); }
  x[0] = x[0] + (-8);
  if (!fz) goto L_865dc8;
  goto L_8642b8;
L_865e0c:;
  x[0] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[0] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[0] = (uint32_t)(0x6ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  goto L_8635ac;
L_865e34:;
  if ((((uint32_t)x[0] >> 3) & 1) == 0) goto L_863648;
  goto L_863eb0;
L_865e3c:;
  x[0] = x[1];
  goto L_864ef0;
L_865e44:;
  x[0] = x[1];
  goto L_864b20;
L_865e4c:;
  x[7] = (uint32_t)((uint32_t)x[7] & 0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[5] + (-1));
  x[4] = (uint32_t)((uint32_t)x[5]);
  x[0] = (uint32_t)((uint32_t)x[5] + (3));
  x[7] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 2));
  x[6] = (x[8] >> 2) & 0x3fffffffULL;
  x[3] = x[4] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[0]);
  x[9] = x[2] + x[6];
  x[7] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 4));
  x[10] = x[2] + x[3];
  x[6] = (uint32_t)(((uint32_t)x[0] & 0x3ULL) << 1);
  if ((uint32_t)x[5] == 0) goto L_8657c8;
  x[11] = (uint32_t)((uint32_t)x[8]);
  x[11] = ~x[11];
  x[11] = x[10] + x[11];
L_865e8c:;
  x[8] = x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[6] + (2));
  x[1] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[0] = (uint64_t)t; }
  x[8] = x[8] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[6] & 31)));
  x[6] = (uint32_t)((uint32_t)x[1]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[9] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)((uint32_t)x[0] << 4);
  x[1] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[0] << 2));
  x[1] = (uint32_t)((uint32_t)x[1] | (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[1] | (uint64_t)(uint32_t)((uint32_t)x[0] << 6));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[10]), &t, 1); }
  x[10] = x[10] + (-1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865e8c;
  goto L_8657c8;
L_865ed4:;
  x[7] = (uint32_t)((uint32_t)x[7] & 0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[5] + (7));
  x[10] = (uint32_t)((uint32_t)x[5] + (-1));
  x[4] = (uint32_t)((uint32_t)x[5]);
  x[8] = (uint32_t)((uint32_t)x[7] << 8);
  x[6] = (x[10] >> 3) & 0x1fffffffULL;
  x[3] = x[4] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[1]);
  x[7] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[7]);
  x[9] = x[2] + x[3];
  x[8] = x[2] + x[6];
  x[1] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  if ((uint32_t)x[5] == 0) goto L_8657c8;
  x[11] = (uint32_t)((uint32_t)x[10]);
  x[11] = ~x[11];
  x[11] = x[9] + x[11];
L_865f14:;
  x[6] = x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[1] + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[0] = (uint64_t)t; }
  x[6] = x[6] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[8] = (fz) ? (uint64_t)x[6] : (uint64_t)(x[8]);
  x[0] = (uint64_t)(((int64_t)((uint64_t)x[0] << 63)) >> 63);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[9] + (-1);
  x[1] = (uint32_t)((uint32_t)x[10]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865f14;
  goto L_8657c8;
L_865f48:;
  x[1] = (uint32_t)((uint32_t)x[5] + (1));
  x[7] = (uint32_t)((uint32_t)x[7] & 0xfULL);
  x[1] = (uint32_t)((uint32_t)x[1] & 0x1ULL);
  x[6] = (uint32_t)((uint32_t)x[5] + (-1));
  x[4] = (uint32_t)((uint32_t)x[5]);
  x[0] = (x[6] >> 1) & 0x7fffffffULL;
  x[3] = x[4] + (-1);
  x[12] = (uint32_t)(0x4ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 4));
  x[8] = x[2] + x[0];
  x[9] = x[2] + x[3];
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL));
  if ((uint32_t)x[5] == 0) goto L_8657c8;
  x[11] = (uint32_t)((uint32_t)x[6]);
  x[11] = ~x[11];
  x[11] = x[9] + x[11];
L_865f8c:;
  x[6] = x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[6]), 1); x[0] = (uint64_t)t; }
  x[6] = x[6] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[8] = (fz) ? (uint64_t)x[6] : (uint64_t)(x[8]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[1] = (uint32_t)((uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] | (uint64_t)(uint32_t)((uint32_t)x[0] << 4));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[9] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865f8c;
  goto L_8657c8;
L_865fc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  x[6] = (x[5] & 0x3fffffffULL) << 2;
  x[6] = x[6] + (-1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (826))), 1); x[4] = (uint64_t)t; }
  x[0] = x[0] + (-1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (828))), 1); x[7] = (uint64_t)t; }
  x[0] = x[2] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (830))), 1); x[9] = (uint64_t)t; }
  x[2] = x[2] + x[6];
  if ((uint32_t)x[5] == 0) goto L_8665b4;
  x[6] = (uint32_t)((uint32_t)x[5] + (-1));
  x[1] = x[2] + (-1);
  x[3] = 0xfffffffffffffffbULL;
  x[3] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[6] << 2);
  x[2] = x[2] + x[3];
L_866000:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866044;
L_86600c:;
  x[3] = (uint32_t)(0xffULL);
L_866010:;
  x[0] = x[0] + (-3);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (1))), &t, 1); }
  x[1] = x[1] + (-4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (2))), &t, 1); }
  if (!fz) goto L_866000;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[8] = (uint64_t)t; }
  goto L_8647e0;
L_866044:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86600c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86600c;
  x[3] = (uint32_t)(0x0ULL);
  goto L_866010;
L_866064:;
  x[12] = 0x3ULL;
  x[4] = x[1];
  x[12] = x[12] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1);
  x[8] = (uint32_t)(0x0ULL);
  x[14] = x[14] + x[12];
L_866078:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[4]), 1); x[2] = (uint64_t)t; }
  x[4] = x[4] + (4);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (-3))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (-2))), 1); x[0] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[3] * (uint32_t)x[11]);
  x[5] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[3]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[5] = (uint32_t)((uint32_t)x[5] | (uint32_t)x[3]);
  x[0] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[0] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] >> 15);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[2]));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (-1))), 1); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  if (!fz) goto L_866078;
  goto L_864518;
L_8660d4:;
  x[1] = (uint32_t)((uint32_t)x[7] + (7));
  x[8] = (uint32_t)((uint32_t)x[7] + (-1));
  x[3] = (uint32_t)((uint32_t)x[7]);
  x[10] = (x[8] >> 3) & 0x1fffffffULL;
  x[9] = x[3] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[1]);
  x[10] = x[2] + x[10];
  x[9] = x[2] + x[9];
  x[1] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  if ((uint32_t)x[7] == 0) goto L_8646f8;
  x[12] = (uint32_t)((uint32_t)x[8]);
  x[12] = ~x[12];
  x[12] = x[9] + x[12];
L_866108:;
  x[8] = x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[1] + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[0] = (uint64_t)t; }
  x[8] = x[8] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[10] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[9]), &t, 1); }
  x[9] = x[9] + (-1);
  x[1] = (uint32_t)((uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_866108;
  goto L_8646f8;
L_86613c:;
  x[0] = (uint32_t)((uint32_t)x[7] + (-1));
  x[3] = (uint32_t)((uint32_t)x[7]);
  x[11] = (x[0] >> 1) & 0x7fffffffULL;
  x[10] = x[3] + (-1);
  x[11] = x[2] + x[11];
  x[10] = x[2] + x[10];
  x[1] = (uint32_t)(((uint32_t)x[7] & 0x1ULL) << 2);
  if ((uint32_t)x[7] == 0) goto L_8646f8;
  x[12] = (uint32_t)((uint32_t)x[0]);
  x[12] = ~x[12];
  x[12] = x[10] + x[12];
L_866168:;
  x[9] = x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[1] + (4));
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[0] = (uint64_t)t; }
  x[9] = x[9] + (-1);
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[11] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[11]);
  x[1] = (uint32_t)((uint32_t)x[1] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)(x[10]), &t, 1); }
  x[10] = x[10] + (-1);
  x[1] = (uint32_t)((uint32_t)x[8]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_866168;
  goto L_8646f8;
L_8661a0:;
  x[1] = (uint32_t)((uint32_t)x[7] + (3));
  x[8] = (uint32_t)((uint32_t)x[7] + (-1));
  x[3] = (uint32_t)((uint32_t)x[7]);
  x[11] = (x[8] >> 2) & 0x3fffffffULL;
  x[10] = x[3] + (-1);
  x[0] = (uint32_t)(~(uint32_t)x[1]);
  x[11] = x[2] + x[11];
  x[10] = x[2] + x[10];
  x[1] = (uint32_t)(((uint32_t)x[0] & 0x3ULL) << 1);
  if ((uint32_t)x[7] == 0) goto L_8646f8;
  x[12] = (uint32_t)((uint32_t)x[8]);
  x[12] = ~x[12];
  x[12] = x[10] + x[12];
L_8661d4:;
  x[9] = x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[1] + (2));
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[0] = (uint64_t)t; }
  x[9] = x[9] + (-1);
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> ((uint32_t)x[1] & 31)));
  x[11] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[11]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[10]), &t, 1); }
  x[10] = x[10] + (-1);
  x[1] = (uint32_t)((uint32_t)x[8]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_8661d4;
  goto L_8646f8;
L_86620c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (826))), 2); x[6] = (uint64_t)t; }
  x[1] = (x[5] & 0x1fffffffULL) << 3;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (828))), 2); x[9] = (uint64_t)t; }
  x[3] = x[1] + (-1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (830))), 2); x[7] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[6] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[0] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] >> 8);
  x[11] = (uint32_t)((uint32_t)x[7] >> 8);
  x[6] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[6]);
  x[0] = x[0] + (-1);
  x[9] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[9]);
  x[0] = x[2] + x[0];
  x[7] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[7]);
  x[2] = x[2] + x[3];
  if ((uint32_t)x[5] == 0) goto L_8665b4;
  x[8] = (uint32_t)((uint32_t)x[5] + (-1));
  x[1] = x[2] + (-2);
  x[3] = 0xfffffffffffffff6ULL;
  x[3] = x[3] - ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  x[2] = x[2] + x[3];
L_866260:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-5))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_8662c0;
L_86626c:;
  x[3] = (uint32_t)(0xffULL);
L_866270:;
  x[0] = x[0] + (-6);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (1))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (2))), &t, 1); }
  x[1] = x[1] + (-8);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[2]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (5))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (7))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (6))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (3))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (5))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (3))), &t, 1); }
  if (!fz) goto L_866260;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[8] = (uint64_t)t; }
  goto L_8647e0;
L_8662c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-4))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86626c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-3))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86626c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-2))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86626c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (-1))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86626c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_86626c;
  x[3] = (uint32_t)(0x0ULL);
  goto L_866270;
L_866304:;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
L_866308:;
  x[4] = (uint32_t)(0x0ULL);
L_86630c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[4] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[0] & 0xf0ULL);
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfULL);
  x[2] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[2] >> 4));
  x[0] = (uint32_t)((uint32_t)x[0] | (uint64_t)(uint32_t)((uint32_t)x[0] << 4));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] & 0xfffffff0ULL);
  x[0] = (uint32_t)((uint32_t)x[2] | (uint64_t)(uint32_t)((uint32_t)x[0] >> 4));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  if ((fc && !fz)) goto L_86630c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_866348:;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[12] = x[1];
  x[11] = (uint32_t)(0x0ULL);
L_866354:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[0] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[0] & 0xc0ULL);
  x[2] = (uint32_t)((uint32_t)x[0] & 0x30ULL);
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[7] >> 4));
  x[0] = (uint32_t)((uint32_t)x[0] & 0xcULL);
  x[15] = (uint32_t)((uint32_t)x[8] << 4);
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 2));
  x[15] = (uint32_t)((uint32_t)x[15] | (uint64_t)(uint32_t)((uint32_t)x[8] << 6));
  x[14] = (uint32_t)((uint32_t)x[14] | (uint64_t)(uint32_t)((uint32_t)x[7] >> 2));
  x[13] = (uint32_t)((uint32_t)x[13] | (uint64_t)(uint32_t)((uint32_t)x[2] << 2));
  x[9] = (uint32_t)((uint32_t)x[0] << 2);
  x[15] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[0] << 4));
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[7]);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[15] | (uint64_t)(uint32_t)((uint32_t)x[8] << 2));
  x[7] = (uint32_t)((uint32_t)x[14] | (uint64_t)(uint32_t)((uint32_t)x[7] >> 6));
  x[2] = (uint32_t)((uint32_t)x[13] | (uint64_t)(uint32_t)((uint32_t)x[2] >> 4));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[9] | (uint64_t)(uint32_t)((uint32_t)x[0] >> 2));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[7] << 0))), 1); x[7] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[2] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 0))), 1); x[0] = (uint64_t)t; }
  x[7] = (uint32_t)((uint32_t)x[7] & 0xffffffc0ULL);
  x[2] = (uint32_t)((uint32_t)x[2] >> 2);
  x[7] = (uint32_t)((uint32_t)x[7] | (uint64_t)(uint32_t)((uint32_t)x[8] >> 6));
  x[2] = (uint32_t)((uint32_t)x[2] & 0x30ULL);
  x[0] = (uint32_t)((uint32_t)x[0] >> 4);
  x[2] = (uint32_t)((uint32_t)x[7] | (uint32_t)x[2]);
  x[0] = (uint32_t)((uint32_t)x[0] & 0xcULL);
  x[0] = (uint32_t)((uint32_t)x[2] | (uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[12]), &t, 1); }
  x[12] = x[12] + (1);
  if ((fc && !fz)) goto L_866354;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (17))), 1); x[7] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_866308;
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_865320;
L_8663fc:;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[3] = x[3] + (2);
  x[10] = x[10] + x[3];
L_866408:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_866408;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_866424:;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[7] = 0x5ULL;
  x[7] = x[7] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 2);
  x[10] = x[10] + x[7];
L_866438:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (4);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-3))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (-4))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[4] << 0))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  if (!fz) goto L_866438;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_866470:;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[4] = 0x3ULL;
  x[3] = x[4] + ((uint64_t)(uint32_t)(uint32_t)x[3] << 1);
  x[10] = x[10] + x[3];
L_866484:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[1]), &t, 1); }
  x[1] = x[1] + (2);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_866484;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_8664a0:;
  if ((uint32_t)x[3] == 0) goto L_8635f4;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  x[0] = 0x4ULL;
  x[7] = (uint32_t)(0x3ULL);
  x[7] = x[0] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[3] * (uint64_t)(uint32_t)(uint32_t)x[7]);
  x[10] = x[10] + x[7];
L_8664b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (3);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[0] << 0))), 1); x[5] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-2))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[1] + (-3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (-1))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[4] << 0))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[1] + (-2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (x[2] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[1] + (-1))), &t, 1); }
  if (!fz) goto L_8664b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[2] = (uint64_t)t; }
  goto L_8635f4;
L_8664f0:;
  x[6] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[3] = x[3] + (-1);
  x[1] = x[2] + x[3];
  x[6] = (uint32_t)((uint32_t)x[6]);
  x[5] = x[6] + (-1);
  x[2] = x[2] + x[5];
  if ((uint32_t)x[7] == 0) goto L_86655c;
  x[7] = (uint32_t)((uint32_t)x[7] + (-1));
  x[3] = ~x[7];
  x[3] = x[1] + x[3];
L_866518:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[2] = x[2] + (-3);
  x[0] = x[0] + (x[0] << 1);
  x[0] = x[4] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (3))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[0] = x[0] + (x[0] << 1);
  x[0] = x[4] + x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[1]), 1); x[0] = (uint64_t)t; }
  x[1] = x[1] + (-1);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[3]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[0] + (x[0] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[0] << 0))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (1))), &t, 1); }
  if (!fz) goto L_866518;
L_86655c:;
  x[0] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[0] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[0] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  goto L_8635ac;
L_866584:;
  if ((uint32_t)x[3] != 0) goto L_8663fc;
  x[2] = (uint32_t)((uint32_t)x[0]);
  goto L_8635f4;
L_866590:;
  x[0] = (uint32_t)(0x8ULL);
L_866594:;
  x[0] = (uint32_t)((uint32_t)x[0] << 1);
  x[1] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[1] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[1] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  goto L_8645e0;
L_8665b4:;
  x[1] = (uint32_t)((uint32_t)x[8] << 2);
  x[0] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (16))), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (19))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (18))), &t, 1); }
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[1]);
  goto L_864804;
L_8665d4:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966de0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_8665e0:;
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966dd0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_8665ec:;
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x966e48UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x858798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // png_error
L_8665fc:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (64))), &t, 4); }
  x[2] = (uint32_t)(0x0ULL);
  goto L_863f04;
L_866608:;
  x[3] = x[4] + (-1);
  goto L_8657d8;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_png_do_read_transformations(long param_1,uint *param_2) LIFT_C_LABEL("png_do_read_transformations");
void lift_c_png_do_read_transformations(long param_1,uint *param_2)
{
  asm_863518((uint64_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_863518(0x863518UL, (void *)&asm_863518);
