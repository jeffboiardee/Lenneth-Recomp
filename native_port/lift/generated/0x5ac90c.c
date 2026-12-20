#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11SamayoiSnowEP10ACTIONDATA @ 0x4ac90c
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

static lift_x01 asm_4ac90c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xcccc0000ULL);
  x[10] = (uint32_t)(0x999aULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x19990000ULL);
  x[8] = (uint32_t)(({ uint32_t v_ = (uint32_t)(uint32_t)x[8]; unsigned r_ = (1); r_ ? (uint32_t)((v_ >> r_) | (v_ << (32 - r_))) : v_; }));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (-30));
  x[11] = (uint32_t)(0x5bULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffULL);
  if (!fc) {
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 0; fc = 1; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1eULL);
  x[19] = x[0];
  x[21] = x[0] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (7));
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[20] = x[10] + (28);
L_4ac984:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ac9a0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[20] = x[20] + (72);
  if (!fz) goto L_4ac984;
  goto L_4ad1b0;
L_4ac9a0:;
  if ((uint32_t)x[8] == 0) goto L_4ad1b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4aca60;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[22] = 0ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (25))), &t, 1); }
  goto L_4ac9d0;
L_4ac9c4:;
  x[22] = x[22] + (8);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4aca60;
L_4ac9d0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4ac9fc;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[23]));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[24]) ? ((uint32_t)x[0] / (uint32_t)x[24]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[24]);
  goto L_4aca00;
L_4ac9fc:;
  x[8] = (uint32_t)(0ULL);
L_4aca00:;
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[23] = x[19] + x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (34))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-20))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4aca30;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-20))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (32))), &t, 2); }
L_4aca30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-16))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4ac9c4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-16))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = x[19] + x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (28))), &t, 4); }
  goto L_4ac9c4;
L_4aca60:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (9))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (9))), &t, 1); }
  if (!fz) goto L_4accb8;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (18)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (18);
  if ((uint32_t)x[8] == 0) goto L_4acb9c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (26)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (26);
  if ((uint32_t)x[8] == 0) goto L_4acba4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (34)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (34);
  if ((uint32_t)x[8] == 0) goto L_4acbac;
  x[22] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (58)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (58);
  if ((uint32_t)x[8] == 0) goto L_4acbb4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (50)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (50);
  if ((uint32_t)x[8] == 0) goto L_4acbbc;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (58)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (58);
  if ((uint32_t)x[8] == 0) goto L_4acbc4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (66)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (66);
  if ((uint32_t)x[8] == 0) goto L_4acbcc;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (74)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (74);
  if ((uint32_t)x[8] == 0) goto L_4acbd4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (82)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (82);
  if ((uint32_t)x[8] == 0) goto L_4acbdc;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (90)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (90);
  if ((uint32_t)x[8] == 0) goto L_4acbe4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (98)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (98);
  if ((uint32_t)x[8] == 0) goto L_4acbec;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (106)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (106);
  if ((uint32_t)x[8] == 0) goto L_4acbf4;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (114)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (114);
  if ((uint32_t)x[8] == 0) goto L_4acbfc;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (122)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (122);
  if ((uint32_t)x[8] == 0) goto L_4acc04;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (130)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (130);
  if ((uint32_t)x[8] == 0) goto L_4acc0c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (138)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (138);
  if ((uint32_t)x[8] == 0) goto L_4acc14;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (146)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (146);
  if ((uint32_t)x[8] == 0) goto L_4acc1c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (154)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (154);
  if ((uint32_t)x[8] == 0) goto L_4acc24;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (162)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (162);
  if ((uint32_t)x[8] == 0) goto L_4acc2c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (170)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (170);
  if ((uint32_t)x[8] == 0) goto L_4acc34;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (178)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (178);
  if ((uint32_t)x[8] == 0) goto L_4acc3c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (186)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (186);
  if ((uint32_t)x[8] == 0) goto L_4acc44;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (194)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (194);
  if ((uint32_t)x[8] == 0) goto L_4acc4c;
  x[22] = x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22] + (202)), 2); x[8] = (uint64_t)t; }
  x[22] = x[22] + (202);
  if ((uint32_t)x[8] != 0) goto L_4accb8;
  x[23] = (uint32_t)(0x17ULL);
  goto L_4acc50;
L_4acb9c:;
  x[23] = 0ULL;
  goto L_4acc50;
L_4acba4:;
  x[23] = (uint32_t)(0x1ULL);
  goto L_4acc50;
L_4acbac:;
  x[23] = (uint32_t)(0x2ULL);
  goto L_4acc50;
L_4acbb4:;
  x[23] = (uint32_t)(0x3ULL);
  goto L_4acc50;
L_4acbbc:;
  x[23] = (uint32_t)(0x4ULL);
  goto L_4acc50;
L_4acbc4:;
  x[23] = (uint32_t)(0x5ULL);
  goto L_4acc50;
L_4acbcc:;
  x[23] = (uint32_t)(0x6ULL);
  goto L_4acc50;
L_4acbd4:;
  x[23] = (uint32_t)(0x7ULL);
  goto L_4acc50;
L_4acbdc:;
  x[23] = (uint32_t)(0x8ULL);
  goto L_4acc50;
L_4acbe4:;
  x[23] = (uint32_t)(0x9ULL);
  goto L_4acc50;
L_4acbec:;
  x[23] = (uint32_t)(0xaULL);
  goto L_4acc50;
L_4acbf4:;
  x[23] = (uint32_t)(0xbULL);
  goto L_4acc50;
L_4acbfc:;
  x[23] = (uint32_t)(0xcULL);
  goto L_4acc50;
L_4acc04:;
  x[23] = (uint32_t)(0xdULL);
  goto L_4acc50;
L_4acc0c:;
  x[23] = (uint32_t)(0xeULL);
  goto L_4acc50;
L_4acc14:;
  x[23] = (uint32_t)(0xfULL);
  goto L_4acc50;
L_4acc1c:;
  x[23] = (uint32_t)(0x10ULL);
  goto L_4acc50;
L_4acc24:;
  x[23] = (uint32_t)(0x11ULL);
  goto L_4acc50;
L_4acc2c:;
  x[23] = (uint32_t)(0x12ULL);
  goto L_4acc50;
L_4acc34:;
  x[23] = (uint32_t)(0x13ULL);
  goto L_4acc50;
L_4acc3c:;
  x[23] = (uint32_t)(0x14ULL);
  goto L_4acc50;
L_4acc44:;
  x[23] = (uint32_t)(0x15ULL);
  goto L_4acc50;
L_4acc4c:;
  x[23] = (uint32_t)(0x16ULL);
L_4acc50:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4acc7c;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[24]));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[25]) ? ((uint32_t)x[0] / (uint32_t)x[25]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[25]);
  goto L_4acc80;
L_4acc7c:;
  x[8] = (uint32_t)(0ULL);
L_4acc80:;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-20))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4accb0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-20))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = x[21] + (x[23] << 3);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (16))), &t, 2); }
L_4accb0:;
  x[8] = x[21] + (x[23] << 3);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 4); }
L_4accb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcccdULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcccc0000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = x[9] * x[10];
  x[11] = (uint32_t)(0xaULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[24] = (uint64_t)t; }
  x[10] = x[10] >> 35;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 4));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[12] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 0));
  if (fz) goto L_4acd10;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ace58;
  if ((uint32_t)x[8] != 0) goto L_4acf94;
L_4acd10:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x10001ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6060ULL);
  x[11] = (uint32_t)(0x8080ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x600000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = x[12] | 0x3ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x62ULL);
  x[8] = (uint32_t)((uint32_t)x[25]);
  x[9] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[12] = (uint32_t)(0xa00ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[13] = x[8] << 3;
  goto L_4acd84;
L_4acd74:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (34))), &t, 2); }
L_4acd78:;
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ad124;
L_4acd84:;
  x[14] = x[19] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (34))), 2); x[15] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4acd78;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (32))), 2); v[0] = (u128)t; }
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acd74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint64_t)((int64_t)(uint32_t)x[16] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acd74;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4acd78;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acd78;
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[16] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  x[14] = x[23] + x[14] * x[12];
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[15] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[15]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[17] = (uint64_t)t; }
  x[16] = (x[16] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[15]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[17] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  x[16] = x[17] + (24);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (x[13] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[22]), &t, 8); }
  goto L_4acd78;
L_4ace58:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[14] = (uint64_t)t; }
  x[13] = (uint32_t)(0xc0c0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x62c00000ULL);
  x[8] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[13] = x[14] | 0x3ULL;
  x[9] = 0ULL;
  x[15] = (uint32_t)(0x20002ULL);
  x[12] = (uint32_t)(0xa00ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[0]), &t, 8); }
  x[13] = x[8] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (16))), &t, 4); }
  goto L_4aceb0;
L_4acea0:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (34))), &t, 2); }
L_4acea4:;
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ad124;
L_4aceb0:;
  x[14] = x[19] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (34))), 2); x[15] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4acea4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (32))), 2); v[0] = (u128)t; }
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (128));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acea0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint64_t)((int64_t)(uint32_t)x[16] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acea0;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4acea4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4acea4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[14]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[15] = (uint64_t)t; }
  x[14] = x[23] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[15]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[15] = (uint64_t)t; }
  x[14] = x[23] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[16] = (uint64_t)t; }
  x[17] = x[15] + (24);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[22]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (x[13] << 0))), &t, 8); }
  goto L_4acea4;
L_4acf94:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66800000ULL);
  x[10] = (uint32_t)(0x7fc9ULL);
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4acfe4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4acff0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ad008;
  x[9] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)(0x3a38ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x60000ULL);
  goto L_4ad000;
L_4acfe4:;
  x[8] = (uint32_t)(0x3a40ULL);
  x[9] = (uint32_t)(0x40004ULL);
  goto L_4ad000;
L_4acff0:;
  x[8] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x60000ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (131072));
  x[8] = (uint32_t)(0x746cULL);
L_4ad000:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
L_4ad008:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[25]);
  x[9] = 0ULL;
  x[12] = (uint32_t)(0xa00ULL);
  x[13] = x[8] << 3;
  goto L_4ad03c;
L_4ad02c:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (34))), &t, 2); }
L_4ad030:;
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ad124;
L_4ad03c:;
  x[14] = x[19] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (34))), 2); x[15] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[15] == 0) goto L_4ad030;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (32))), 2); v[0] = (u128)t; }
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (-4))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4ad02c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (28))), 4); x[16] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint64_t)((int64_t)(uint32_t)x[16] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4ad02c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x10ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4ad030;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4ad030;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[14]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[15] = (uint64_t)t; }
  x[14] = x[23] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[15]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[15] = (uint64_t)t; }
  x[14] = x[23] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[16] = (uint64_t)t; }
  x[17] = x[15] + (24);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[22]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (x[13] << 0))), &t, 8); }
  goto L_4ad030;
L_4ad124:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[11] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  x[11] = (uint32_t)(0x220ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (8))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[10] = x[23] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[10] = (uint64_t)t; }
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[12] = (uint64_t)t; }
  x[10] = x[23] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 8); x[11] = (uint64_t)t; }
  x[12] = x[12] + (16);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[22]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 8); }
L_4ad1b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4ac90c(0x4ac90cUL, (void *)&asm_4ac90c);
