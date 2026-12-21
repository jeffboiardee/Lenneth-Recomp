#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// jinit_1pass_quantizer @ 0x88da3c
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

static lift_x01 asm_88da3c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[1] = (uint32_t)(0x1ULL);
  x[2] = 0x98ULL;
  x[29] = sp;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (64))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (656))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x88d18cULL); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0x88d164ULL); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(0x88d168ULL); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[1] = 0x88d168ULL;
  if ((fz || fn != fv)) goto L_88dacc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (44))), &t, 4); }
  x[2] = (uint32_t)(0x39ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_88dacc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (120))), 4); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88db00;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x100ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (44))), &t, 4); }
  x[2] = (uint32_t)(0x3bULL);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (120))), 4); x[23] = (uint64_t)t; }
L_88db00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (656))), 8); x[21] = (uint64_t)t; }
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[23];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[24] = (uint64_t)t; }
  x[9] = 0x2ULL;
  x[22] = x[21] + (60);
  x[25] = (uint32_t)(0x1ULL);
L_88db18:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[9];
  x[0] = (uint32_t)((uint32_t)x[25] + (1));
  if ((fz || fn != fv)) goto L_88db3c;
  x[4] = (uint32_t)(0x1ULL);
L_88db2c:;
  x[4] = (uint32_t)((uint32_t)x[4] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] * x[9];
  if (!fz) goto L_88db2c;
L_88db3c:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (1);
  if ((!fz && fn == fv)) goto L_88db50;
  x[25] = (uint32_t)((uint32_t)x[0]);
  goto L_88db18;
L_88db50:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88df34;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88df5c;
L_88db60:;
  x[6] = (x[22] >> 2) & 0x3ULL;
  x[6] = -x[6];
  x[6] = (uint32_t)((uint32_t)x[6] & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)(((!fc || fz)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[24]));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88df24;
  x[6] = (uint32_t)((uint32_t)x[24]);
L_88db80:;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88dfdc;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (68))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (76))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (80))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (84))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (88))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (fz) goto L_88dfd4;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (92))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if (!fz) goto L_88dfcc;
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[21] + (96))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[6]);
L_88dc18:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[6]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88dcd4;
L_88dc20:;
  x[4] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[6]);
  x[2] = (uint32_t)((uint32_t)x[24] + (-1));
  x[1] = (uint32_t)((uint32_t)x[4] + (-4));
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[6]);
  x[1] = (uint32_t)((uint32_t)x[1] >> 2);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[1] + (1));
  x[7] = (uint32_t)((uint32_t)x[6]);
  x[3] = (uint32_t)((uint32_t)x[1] << 2);
  if ((!fc || fz)) goto L_88dc9c;
  x[7] = x[7] + (15);
  { uint64_t e = (uint32_t)((uint32_t)x[25]); v[1] = lift_vsplat(e, 4); }
  v[0] = ((u128)0x100000001ULL << 64) | 0x100000001ULL;
  x[2] = (uint32_t)(0x0ULL);
  x[7] = x[21] + (x[7] << 2);
L_88dc5c:;
  { u128 t = (u128)(v[1]); memcpy((void *)(x[7]), &t, 16); }
  x[7] = x[7] + (16);
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_vi(2, v[0], v[1], 32, 4);
  if (!fc) goto L_88dc5c;
  x[6] = (uint32_t)((uint32_t)(v[0] >> (32 * 0)));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)(v[0] >> (32 * 2)));
  x[2] = (uint32_t)((uint32_t)(v[0] >> (32 * 3)));
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[6]);
  x[1] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[2] * (uint32_t)x[1]);
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[1]);
  if (fz) goto L_88dcd4;
L_88dc9c:;
  x[1] = (uint32_t)((uint32_t)x[0] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[22] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 2;
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  if ((fz || fn != fv)) goto L_88dcd4;
  x[1] = x[22] + x[1];
  x[0] = (uint32_t)((uint32_t)x[0] + (2));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[1] + (4))), &t, 4); }
  if ((fz || fn != fv)) goto L_88dcd4;
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[1] + (8))), &t, 4); }
L_88dcd4:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88dd28;
L_88dcdc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88de84;
  x[13] = 0x0ULL;
  x[1] = (uint32_t)(0x0ULL);
  goto L_88dd0c;
L_88dcf4:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (x[13] << 2))), &t, 4); }
  x[13] = x[13] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[10]);
  x[1] = (uint32_t)(0x1ULL);
  if ((fz || fn != fv)) goto L_88dcd4;
L_88dd0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (x[13] << 2))), 4); x[12] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[12] + (1));
  x[10] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[19] / (int32_t)(uint32_t)x[12]) : 0);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88dcf4;
  if ((uint32_t)x[1] != 0) goto L_88dcd4;
L_88dd28:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[2] + (44))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = x[20];
  if (fz) goto L_88def8;
  x[3] = (uint32_t)(0x61ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[2]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_88dd58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[3] = (uint64_t)t; }
  x[0] = x[20];
  x[2] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (16))), 8); x[4] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[4]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88de50;
  x[9] = (uint32_t)((uint32_t)x[19]);
  x[5] = 0x0ULL;
L_88dd88:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[15]) : 0);
  if ((fz || fn != fv)) goto L_88de38;
  x[17] = (uint32_t)((uint32_t)x[15] + (-1));
  x[4] = (uint32_t)((uint32_t)x[8] + (-1));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 1));
  x[18] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[15] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[17];
  x[17] = x[17] + (1);
  x[1] = x[17] << 8;
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[11];
  x[14] = 0x0ULL;
  x[13] = (uint32_t)(0x0ULL);
  x[17] = x[1] - x[17];
  x[12] = 0x0ULL;
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  x[11] = x[4] + (1);
L_88ddd0:;
  x[4] = x[12] + x[16];
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[7] = (uint32_t)((uint32_t)x[13]);
  x[4] = (x[15]) ? (uint64_t)((int64_t)x[4] / (int64_t)x[15]) : 0;
  if ((fn == fv)) goto L_88de20;
  x[6] = x[14];
  x[4] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[4]);
L_88ddec:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_88de10;
  x[3] = x[11] + x[6];
  x[1] = x[6];
L_88ddfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (x[5] << 3))), 8); x[2] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (x[1] << 0))), &t, 1); }
  x[1] = x[1] + (1);
  { uint64_t a = (uint64_t)(x[3]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_88ddfc;
L_88de10:;
  x[7] = (uint32_t)((uint32_t)x[7] + (uint32_t)x[9]);
  x[6] = x[6] + x[10];
  { uint32_t a = (uint32_t)((uint32_t)x[7]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_88ddec;
L_88de20:;
  x[12] = x[12] + (255);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[17]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = x[14] + x[18];
  if (!fz) goto L_88ddd0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[1] = (uint64_t)t; }
L_88de38:;
  x[2] = (uint32_t)((uint32_t)x[5] + (1));
  x[22] = x[22] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = x[5] + (1);
  x[9] = (uint32_t)((uint32_t)x[8]);
  if ((!fz && fn == fv)) goto L_88dd88;
L_88de50:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (32))), &t, 8); }
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[21] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x88c934UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_88c934
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (112))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_88df64;
L_88de6c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_88de84:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 4); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[6] + (1));
  x[6] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[19] / (int32_t)(uint32_t)x[6]) : 0);
  x[6] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[6] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88dd28;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (64))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[6]);
  if (fz) goto L_88dcdc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (60))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (1));
  x[6] = (uint32_t)(((uint32_t)x[1]) ? (uint64_t)((int32_t)(uint32_t)x[6] / (int32_t)(uint32_t)x[1]) : 0);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[6] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_88dcd4;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (60))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[14]);
  if (fz) goto L_88dcdc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (68))), 4); x[6] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[6] + (1));
  x[6] = (uint32_t)(((uint32_t)x[6]) ? (uint64_t)((int32_t)(uint32_t)x[14] / (int32_t)(uint32_t)x[6]) : 0);
  x[6] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[6] * (int64_t)(int32_t)(uint32_t)x[0]);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88dcd4;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (68))), &t, 4); }
  x[19] = (uint32_t)((uint32_t)x[6]);
  goto L_88dcd4;
L_88def8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (60))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (8))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (68))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (56))), &t, 4); }
  x[4] = (uint32_t)(0x60ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)((x[2] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_88dd58;
L_88df24:;
  if ((uint32_t)x[6] != 0) goto L_88db80;
  x[19] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x0ULL);
  goto L_88dc20;
L_88df34:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x3aULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[1]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_88db60;
L_88df5c:;
  x[19] = (uint32_t)(0x1ULL);
  goto L_88dcd4;
L_88df64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (136))), 4); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (656))), 8); x[21] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (2));
  x[19] = x[19] << 1;
  if ((fz || fn != fv)) goto L_88de6c;
  x[21] = x[21] + (112);
  x[22] = (uint32_t)(0x0ULL);
L_88df88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[2] = x[19];
  x[22] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (8))), 8); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (144))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[21]), &t, 8); }
  x[21] = x[21] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_88df88;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_88dfcc:;
  x[0] = (uint32_t)(0x9ULL);
  goto L_88dc18;
L_88dfd4:;
  x[0] = (uint32_t)((uint32_t)x[6]);
  goto L_88dc18;
L_88dfdc:;
  x[19] = (uint32_t)((uint32_t)x[25]);
  x[0] = (uint32_t)((uint32_t)x[6]);
  goto L_88dc18;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void lift_c_jinit_1pass_quantizer(long *param_1) LIFT_C_LABEL("jinit_1pass_quantizer");
void lift_c_jinit_1pass_quantizer(long *param_1)
{
  asm_88da3c((uint64_t)(uintptr_t)param_1, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_88da3c(0x88da3cUL, (void *)&asm_88da3c);
