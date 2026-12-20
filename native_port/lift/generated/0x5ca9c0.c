#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Staff13StaffrollDraw6updateEv @ 0x4ca9c0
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

static lift_x01 asm_4ca9c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 4); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4caad4;
  x[10] = 0x4ca9fcULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x910da0UL) + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x910da0UL);
  switch (x[10]) { case 0x4ca9fcULL: goto L_4ca9fc; case 0x4caa60ULL: goto L_4caa60; case 0x4caa70ULL: goto L_4caa70; case 0x4caa9cULL: goto L_4caa9c; case 0x4caab8ULL: goto L_4caab8; case 0x4caae0ULL: goto L_4caae0; default: abort(); }  // jump table
L_4ca9fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4cac14;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_4cac14;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[12] = (uint64_t)t; }
  x[13] = 0xaaaaaaaaaaaaaaaaULL;
  x[13] = (x[13] & ~0xffffULL) | 0xaaabULL;
  x[12] = x[12] - x[9];
  x[12] = (uint64_t)((int64_t)x[12] >> 5);
  x[12] = x[12] * x[13];
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4cabac;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4cab30;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[11] + (4))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[11] + (4))) + 4), 4); x[12] = (uint64_t)t; }
  x[13] = x[8] << 2;
  x[10] = x[11] + x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[13] << 0))), 4); x[10] = (uint64_t)t; }
  x[12] = x[11] + x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 0))), 4); x[2] = (uint64_t)t; }
  x[1] = x[11] + x[10];
  goto L_4cab38;
L_4caa60:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cc800UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Staff21IsStaffRoleSoundReadyEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4caad0;
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 4); }
L_4caa70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (88))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (88))) + 4), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (88))), &t, 4); }
  if ((fc && !fz)) goto L_4caad0;
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (96))), &t, 4); }
  goto L_4cab1c;
L_4caa9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1e0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (96))), &t, 4); }
  if (!fc) goto L_4caad0;
  x[8] = (uint32_t)(0x5ULL);
  goto L_4cab18;
L_4caab8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (100))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0xbf800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (100))), &t, 4); }
  if ((!fc || fz)) goto L_4cab10;
L_4caad0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
L_4caad4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4cab1c;
  goto L_4cac50;
L_4caae0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a90UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_4cab04;
  x[0] = (uint32_t)(0x1e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ca3f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Staff11StaffPicResC2Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_4cab04:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cbfc0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Staff15setFinishScrollEv
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (60))), &t, 4); }
  goto L_4cac50;
L_4cab10:;
  x[8] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (100))), &t, 4); }
L_4cab18:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 4); }
L_4cab1c:;
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cacf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Staff13StaffrollDraw4drawEv
  return lift_x01{x[0], x[1]};
L_4cab30:;
  x[1] = 0ULL;
  x[2] = 0ULL;
L_4cab38:;
  x[10] = (uint32_t)(0x60ULL);
  x[20] = x[9] + x[8] * x[10];
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8260UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10loadTgaSlzEPKvmbb
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (88))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[0] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(((uint32_t)x[8] & 0x7ULL) << 6);
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[1] = (uint32_t)((uint32_t)x[9] + (64));
  x[2] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8134UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10setTPageXYEjjj
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (85))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (x[8] << 2))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[10] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (72))), &t, 4); }
L_4cabac:;
  x[11] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (56))), &t, 4); }
  if (fc) goto L_4cac14;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_4cac14;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19]) + 8), 8); x[12] = (uint64_t)t; }
  x[13] = 0xaaaaaaaaaaaaaaaaULL;
  x[13] = (x[13] & ~0xffffULL) | 0xaaabULL;
  x[9] = (uint32_t)((uint32_t)x[11]);
  x[12] = x[12] - x[8];
  x[12] = (uint64_t)((int64_t)x[12] >> 5);
  x[12] = x[12] * x[13];
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4cacd8;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4cac60;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[10] + (4))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[10] + (4))) + 4), 4); x[12] = (uint64_t)t; }
  x[13] = x[9] << 2;
  x[11] = x[10] + x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[13] << 0))), 4); x[11] = (uint64_t)t; }
  x[12] = x[10] + x[12];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 0))), 4); x[2] = (uint64_t)t; }
  x[1] = x[10] + x[11];
  goto L_4cac68;
L_4cac14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (68))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x43f00000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[9] = (uint32_t)(0x43880000ULL);
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (80))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  x[10] = (uint32_t)(0x2ULL);
  v[0] = lift_fbits((lift_f32(v[3]) - lift_f32(v[0])));
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (60))), &t, 4); }
L_4cac50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_4cac60:;
  x[1] = 0ULL;
  x[2] = 0ULL;
L_4cac68:;
  x[10] = (uint32_t)(0x60ULL);
  x[20] = x[8] + x[9] * x[10];
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8260UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10loadTgaSlzEPKvmbb
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (88))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  x[0] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(((uint32_t)x[8] & 0x7ULL) << 6);
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[1] = (uint32_t)((uint32_t)x[9] + (64));
  x[2] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f8134UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPicture10setTPageXYEjjj
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (85))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(uint32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (x[8] << 2))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[11] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (72))), &t, 4); }
L_4cacd8:;
  x[8] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 4); }
  goto L_4caad0;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4ca9c0(0x4ca9c0UL, (void *)&asm_4ca9c0);
