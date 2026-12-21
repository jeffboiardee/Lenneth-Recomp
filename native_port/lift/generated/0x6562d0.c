#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5562d0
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

static lift_x01 asm_5562d0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[23] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914eacUL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914ea6UL)), 8); x[8] = (uint64_t)t; }
  x[10] = x[0] + (512);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (6))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (512))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5563f0;
  x[10] = 0x556350ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914e8dUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914e8dUL);
  switch (x[10]) { case 0x556350ULL: goto L_556350; case 0x55636cULL: goto L_55636c; case 0x556394ULL: goto L_556394; case 0x5563ccULL: goto L_5563cc; default: abort(); }  // jump table
L_556350:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5563e8;
  x[8] = (uint32_t)(0x70ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (32))), &t, 1); }
  goto L_5563e8;
L_55636c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2170))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (20));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5a0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2170))), &t, 2); }
  if ((fn != fv)) goto L_5563f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  goto L_5563f0;
L_556394:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2168))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (2170))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-12));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2168))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (20));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2170))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_5563f0;
  x[8] = (uint32_t)(0xffULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (2168))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (36))), &t, 2); }
  goto L_5563f0;
L_5563cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (421))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc528d8UL) + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc528d8UL);
  if ((uint32_t)x[8] == 0) goto L_5563e8;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
L_5563e8:;
  x[8] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2154))), &t, 2); }
L_5563f0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_556680;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(sp), &t, 8); }
  x[22] = (uint32_t)(0x101ULL);
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[20] = x[20] + (512);
  x[26] = x[21] + (20);
  x[28] = 0xffffffffffffffe8ULL;
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | 0x10000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_556444;
L_556424:;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
L_556428:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[26] = x[26] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_55664c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_556424;
L_556444:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_556458;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (10))), &t, 2); }
  goto L_556428;
L_556458:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (-8))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (-8))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (-16))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (-16))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (-20))), 4); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (14))), 2); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[14] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[12] + (48));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[14]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (-4))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (-12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[26] + (-20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (-20))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[10] >> 8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (798))), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint64_t)(uint32_t)((uint32_t)x[10] << 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = ((fz || fn != fv)) ? (uint64_t)(-x[28]) : (uint64_t)x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (5416))), 8); x[11] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[9] >> 8);
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[10] = x[11] + (x[12] << 3);
  x[8] = x[10] + x[8];
  x[5] = sp + (12);
  x[21] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x38ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[27]);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[1] = (uint64_t)t; }
  x[6] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[0] = x[21];
  x[4] = (uint32_t)(0ULL);
  x[5] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55653c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 2); }
  goto L_55656c;
L_55653c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x40ULL);
  x[1] = (uint32_t)(0xa8ULL);
  x[21] = (uint32_t)((uint32_t)x[8] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[26] + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[21] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_556568;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (12))), &t, 2); }
L_556568:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[8] = (uint64_t)t; }
L_55656c:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_556428;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_556588;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (8))), &t, 2); }
  goto L_556428;
L_556588:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (1997))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (2168))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1d0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[0] = (uint32_t)(-(uint32_t)x[1]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (-20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] << 8);
  x[0] = (uint32_t)(0xfffffffffffffffaULL);
  x[1] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (-16))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x500ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (-12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[26] + (-12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[26]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(0x90ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x8ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[0] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x20ULL);
  x[21] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (6))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (4))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (-4))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[26] + (10))), &t, 4); }
  goto L_556428;
L_55664c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x6fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_556680;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_556680;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (421))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc528d4UL) + (x[8] << 0))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc528d4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_556680:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5566b0;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_5566b0:;
  abort();
  sp = sp + (-368);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  x[29] = sp + (352);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = sp + (176);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[9] + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[9] + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-112))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (176))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (152))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (168))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (144))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (120))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (96))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[23] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5567e8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5567d8;
  x[8] = (uint32_t)(0x1020ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 2); }
  { uint64_t t = (uint64_t)(0x556f74ULL); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0xc8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (20))), &t, 2); }
  x[8] = (uint32_t)(0x630ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  x[8] = (uint32_t)(0x90a0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xff900000ULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[0] + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (14))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[21] = 0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)(0xe3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_556790:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)(((uint32_t)x[0] & 0xfULL) << 3);
  x[22] = x[20] + x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (32))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (48))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (1);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_556790;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x914eb4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
L_5567d8:;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (2154))), &t, 2); }
L_5567e8:;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (64))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[4] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (47))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (4))), &t, 4); }
  x[10] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[9] + x[8] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2316))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2308))), 4); x[24] = (uint64_t)t; }
  if ((fc && !fz)) goto L_556948;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x29ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_556940;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_556940;
  x[27] = x[4];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_556938;
  x[8] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[20] = x[0];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 2); }
  { uint64_t t = (uint64_t)(0x557a94ULL); memcpy((void *)(x[0]), &t, 8); }
  x[21] = (uint32_t)((uint32_t)x[10] << 1);
  x[9] = 0x557a94ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[9] = (uint32_t)(0xccULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[25] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[9]);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[25] + (128));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (28))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (40))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (11))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[9] = (uint32_t)(0xffffffffffffff34ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[26] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[9]);
  x[10] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (37))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[26] + (1920));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (41))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[9] = (uint32_t)((uint32_t)x[26] + (2944));
  x[10] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (30))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (34))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (42))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (13))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[9] = (uint32_t)((uint32_t)x[25] + (3200));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (31))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (35))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (43))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (39))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[10] = x[25] + x[8];
  x[22] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[25] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (41))), &t, 1); }
  goto L_55693c;
L_556938:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[22] = (uint64_t)t; }
L_55693c:;
  x[4] = x[27];
L_556940:;
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_556a0c;
L_556948:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[14] = (uint64_t)t; }
  x[8] = 0ULL;
  x[9] = x[25] + (41);
  x[10] = x[22] & 0xffULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1480))), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)(0xb0ULL);
  x[12] = sp + (104);
  x[13] = x[29] + (-128);
  x[15] = sp + (176);
  x[16] = sp + (152);
  x[17] = sp + (128);
  x[0] = sp + (80);
L_556978:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[1] = (uint64_t)t; }
  x[3] = x[8] << 2;
  x[1] = x[14] + x[1] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (36))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[12] + (x[3] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (10))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[13] + (x[3] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (14))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[15] + (x[8] << 3))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (28))), 4); x[2] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[16] + (x[3] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[17] + (x[3] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (40))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (x[3] << 0))), &t, 4); }
  if (!fc) goto L_556978;
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_556a10;
  x[8] = x[22] & 0xffULL;
  x[9] = sp + (104);
  x[8] = x[8] << 2;
  x[9] = x[9] | 0x1ULL;
  goto L_5569e8;
L_5569dc:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[9] = x[9] + (2);
  if (fz) goto L_556a10;
L_5569e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-1))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5569fc;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (-1))), &t, 1); }
L_5569fc:;
  if ((uint32_t)x[10] == 0) goto L_5569dc;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 1); }
  goto L_5569dc;
L_556a0c:;
  x[22] = (uint32_t)(0ULL);
L_556a10:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ab6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556cfc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (76);
  x[4] = sp + (72);
  x[5] = sp + (68);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[5] = (uint64_t)t; }
  if ((uint32_t)x[22] == 0) goto L_556e60;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (56))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[24] << 3));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (60))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 8); x[1] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] + (8));
  x[8] = x[11] & 0xfffULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  x[8] = x[9] + (x[10] << 3);
  x[28] = 0ULL;
  x[21] = 0ULL;
  x[2] = (uint32_t)(0ULL);
  x[3] = sp + (104);
  x[9] = x[8] + (168);
  x[8] = x[8] + (88);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_556ac0;
L_556aac:;
  x[28] = x[28] + (1);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(((uint64_t)(uint8_t)(uint32_t)x[22] << 2)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_556cfc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_556aac;
L_556ac0:;
  x[8] = x[29] + (-128);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_556b8c;
  x[10] = 0x556aecULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914e91UL) + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = x[10] + (x[9] << 2);
  x[9] = x[28] << 1;
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914e91UL);
  switch (x[10]) { case 0x556aecULL: goto L_556aec; case 0x556b10ULL: goto L_556b10; case 0x556b34ULL: goto L_556b34; case 0x556b60ULL: goto L_556b60; default: abort(); }  // jump table
L_556aec:;
  x[11] = sp + (176);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 2); }
  goto L_556b94;
L_556b10:;
  x[11] = sp + (176);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  goto L_556b54;
L_556b34:;
  x[11] = sp + (176);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xfffULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
L_556b54:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[21] = (uint64_t)t; }
  goto L_556b94;
L_556b60:;
  x[11] = sp + (176);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[21] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 2); }
  goto L_556b94;
L_556b8c:;
  x[8] = sp + (176);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 1))), 2); x[8] = (uint64_t)t; }
L_556b94:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1024));
  x[11] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[13] = x[12];
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (x[10] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[14] = sp + (152);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (72))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (x[28] << 0))), 1); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  x[11] = (uint32_t)((0 - (uint32_t)x[11] * (uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[11] = x[1];
  if ((uint32_t)x[14] == 0) goto L_556c2c;
  x[15] = (uint32_t)(0ULL);
  x[11] = x[1];
L_556c18:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + x[16];
  if (!fc) goto L_556c18;
L_556c2c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0x400ULL);
  x[15] = (uint32_t)(0xc00ULL);
  x[16] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(0x401ULL);
  x[15] = (uint32_t)(0xc01ULL);
  x[17] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(0xfffffffffffffc00ULL);
  x[15] = (uint32_t)(0xfffffffffffff400ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[27] = (uint64_t)t; }
  x[0] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(0x20ULL);
  x[15] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[14] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0xc0ULL);
  x[14] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[14]));
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[0]));
  if ((uint32_t)x[27] == 0) goto L_556aac;
  x[22] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[8] = (uint32_t)(((uint32_t)x[15]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[15]) : 0);
  x[9] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[23] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[24] = x[11] + (20);
  x[25] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[19] = (uint32_t)((uint32_t)x[2]);
  x[26] = (uint32_t)((uint32_t)x[2] + (128));
L_556cac:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (68))), 2); x[3] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = x[24];
  x[6] = (uint32_t)((uint32_t)x[20]);
  x[7] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[8] = x[24] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[9] = (uint64_t)t; }
  x[24] = x[24] + (14);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[24] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[27] = (uint64_t)r; }
  x[27] = (uint32_t)x[27];
  if (!fz) goto L_556cac;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[25] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[19]);
  x[3] = sp + (104);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[22] = (uint64_t)t; }
  goto L_556aac;
L_556cfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[5] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_556e60;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[6] = (uint64_t)t; }
  x[0] = x[22] & 0xffULL;
  x[8] = 0ULL;
  x[9] = sp + (104);
  x[10] = sp + (128);
  x[11] = sp + (152);
  x[12] = (uint32_t)(0x3ULL);
  x[13] = x[29] + (-128);
  x[16] = sp + (80);
  x[17] = sp + (176);
  x[0] = x[0] << 2;
  x[1] = (uint32_t)(0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  x[14] = (uint64_t)&LIFT_DATA_AT(0x914e08UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0x914e10UL);
  if ((uint32_t)x[2] != 0) goto L_556d60;
  goto L_556d74;
L_556d58:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 1); }
L_556d60:;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_556dcc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_556d60;
L_556d74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_556d58;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[2] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[11] + (x[8] << 0))), &t, 1); }
  if ((fc && !fz)) goto L_556dbc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_556dc4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[8] << 0))), &t, 1); }
  x[2] = x[2] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (x[2] << 0))), 2); x[4] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[2] << 0))), 2); x[2] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[2] * (uint32_t)x[3]);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[17] + (x[8] << 1))), &t, 2); }
L_556dbc:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 1); }
  goto L_556d60;
L_556dc4:;
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[9] + (x[8] << 0))), &t, 1); }
  goto L_556d60;
L_556dcc:;
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_556e60;
  x[14] = sp + (104);
  x[8] = 0ULL;
  x[9] = x[25] + (41);
  x[10] = (uint32_t)(0xb0ULL);
  x[11] = x[29] + (-128);
  x[12] = sp + (176);
  x[13] = sp + (152);
  x[14] = x[14] | 0x3ULL;
  x[15] = sp + (128);
L_556df8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[17] = (uint64_t)t; }
  x[0] = x[8] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[0] << 0))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1480))), 8); x[16] = (uint64_t)t; }
  x[16] = x[16] + x[17] * x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[16] + (10))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 3))), 8); x[17] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[16] + (14))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[0] << 0))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[0] << 0))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-3))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (36))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (37))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-1))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (38))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[17] = (uint64_t)t; }
  x[14] = x[14] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (39))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[16] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_556df8;
L_556e60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (38))), &t, 2); }
  if (fz) goto L_556e9c;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_556f3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (421))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc528d8UL) + (x[8] << 0))), &t, 1); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc528d8UL);
  goto L_556f3c;
L_556e9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (41))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556eb8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556eb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (42))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556ed4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556ed4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (43))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556ef0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556ef0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556f0c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556f0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (45))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_556f28;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556f28:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_556f3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_556f70;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (368);
  return lift_x01{x[0], x[1]};
L_556f70:;
  abort();
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[27] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (64))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (80))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x38ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[9] = (uint32_t)(0x1ab6ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_557a30;
  x[20] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (18))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 2); x[30] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (12))), 1); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_557018;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (14))), 1); x[8] = (uint64_t)t; }
  goto L_557078;
L_557018:;
  x[8] = (uint32_t)((uint32_t)x[30] + (10));
  x[9] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[24]);
  x[11] = (uint32_t)(0x28ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x29ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[30]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (14))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[30]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[11] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 36);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[24] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (20));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
L_557078:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (10))), 1); x[23] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (36))), &t, 4); }
  if ((uint32_t)x[23] == 0) goto L_557978;
  x[9] = x[27];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (28))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[27] = (uint32_t)(0ULL);
  x[21] = x[9] + (48);
  x[19] = (uint32_t)(((uint32_t)x[23]) ? ((uint32_t)x[8] / (uint32_t)x[23]) : 0);
  x[22] = x[10] & 0xfffULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[30]); memcpy((void *)((sp + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (24))), &t, 8); }
  goto L_5570d4;
L_5570c8:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[21] = x[21] + (1);
  if (fz) goto L_5573c4;
L_5570d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (-16))), 1); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[19]);
  x[27] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[22] << 1))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (1024));
  x[13] = (uint32_t)((uint32_t)x[10] + (1152));
  x[11] = x[11] & 0xfffULL;
  x[13] = (uint32_t)((uint32_t)x[13] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (128));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[11] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[10]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[10] = (uint32_t)((0 - (uint32_t)x[10] * (uint32_t)x[14]));
  x[15] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[15] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[15]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[10] = (uint32_t)((0 - (uint32_t)x[10] * (uint32_t)x[14]));
  x[14] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_557194;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5573a8;
L_557194:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1384))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[15] = (uint64_t)t; }
  x[16] = x[22] + (40);
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)((x[10] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[10] = x[15] + (x[10] << 3);
  x[15] = 0xfffffffffffffffcULL;
  x[17] = (fc) ? (uint64_t)(-x[15]) : (uint64_t)x[15];
  if (!fc) goto L_5571f8;
  x[15] = (uint32_t)((uint32_t)x[27] + (-3072));
  x[16] = (uint32_t)(0xc00ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[16] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)((uint32_t)x[16] - (uint64_t)((int32_t)(uint32_t)x[15] >> 7));
  goto L_557220;
L_5571f8:;
  x[15] = (uint32_t)((uint32_t)x[27] + (-1024));
  x[16] = (uint32_t)(0x400ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  x[15] = (uint32_t)((uint32_t)x[15] + (4));
L_557220:;
  x[28] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[11] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[0] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[14] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[14] >> 12));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (15))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (17))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[11] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[13] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)((uint32_t)x[12] + (32));
  x[11] = (uint32_t)(((uint32_t)x[11] >> 4) & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 4) & 0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 4) & 0xffULL);
  x[25] = x[10] + (128);
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((sp + (48))), &t, 4); }
  if ((!fz && fn == fv)) goto L_5572f4;
  x[10] = (uint32_t)(((uint32_t)x[10] >> 6) & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 6) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[30]);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 6) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[30]);
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[30]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 4));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  goto L_557300;
L_5572f4:;
  x[26] = (uint32_t)((uint32_t)x[10] >> 6);
  x[24] = (uint32_t)((uint32_t)x[9] >> 6);
  x[19] = (uint32_t)((uint32_t)x[8] >> 6);
L_557300:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 4), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[26] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (33));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[24] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[15] << 16));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[19] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  x[12] = (uint32_t)(0x3a000000ULL);
  x[12] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[20] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[14] << 16));
  x[9] = (uint32_t)((uint32_t)x[28] + ((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[20] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[20] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[22]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[22]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (32))), &t, 8); }
  x[9] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[30] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[24] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[22] = (x[22] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[25] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[22] = (uint64_t)t; }
L_5573a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fc && !fz)) goto L_5570c8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[30] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  goto L_5570c8;
L_5573c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_557978;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[10] = (uint64_t)t; }
  x[9] = x[8];
  x[8] = (uint32_t)(0x1000ULL);
  x[22] = (uint32_t)(0xc0ULL);
  x[23] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[17] = (uint32_t)(((uint32_t)x[9]) ? ((uint32_t)x[8] / (uint32_t)x[9]) : 0);
  x[27] = (uint32_t)((uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((sp + (32))), &t, 4); }
  goto L_5574a4;
L_5573f8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 4), 4); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (33));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[19] << 8) & 0xff00ULL));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[26] << 16));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[25] << 16) & 0xff0000ULL));
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  x[12] = (uint32_t)(0x3a000000ULL);
  x[12] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[20] + (16))) + 4), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[21] << 16));
  x[9] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[9] << 16));
  x[8] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[20] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[20] + (8))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[20] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[28]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[28]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[28] + (32))), &t, 8); }
  x[9] = x[9] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (88))), 4); x[30] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[24] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[28]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[9] << 0))), 8); x[8] = (uint64_t)t; }
  x[28] = (x[28] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[23] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[17] = (uint64_t)t; }
L_55749c:;
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[27] = (uint64_t)r; }
  x[27] = (uint32_t)x[27];
  if (fz) goto L_5576b8;
L_5574a4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[23] << 1))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[22]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1024));
  x[22] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (64));
  x[10] = (uint32_t)((uint32_t)x[10] + (1088));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[22] << 1))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[15]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[15] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[15]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[12] = (uint32_t)((0 - (uint32_t)x[12] * (uint32_t)x[13]));
  x[16] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[16]);
  x[15] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  x[15] = (uint32_t)((uint32_t)x[16] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1384))), 8); x[28] = (uint64_t)t; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 12));
  x[13] = (uint32_t)((0 - (uint32_t)x[15] * (uint32_t)x[13]));
  x[15] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[15] = x[28] + (40);
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (1384))), &t, 8); }
  if ((fn != fv)) goto L_557570;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_55749c;
L_557570:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (5416))), 8); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (798))), 2); x[15] = (uint64_t)(int64_t)t; }
  x[14] = x[14] + (x[15] << 3);
  x[15] = 0xfffffffffffffffcULL;
  x[15] = (fc) ? (uint64_t)(-x[15]) : (uint64_t)x[15];
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((sp + (64))), &t, 8); }
  if (!fc) goto L_5575c0;
  x[15] = (uint32_t)((uint32_t)x[22] + (-3072));
  x[16] = (uint32_t)(0xc00ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[16] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)((uint32_t)x[16] - (uint64_t)((int32_t)(uint32_t)x[15] >> 7));
  goto L_5575e8;
L_5575c0:;
  x[15] = (uint32_t)((uint32_t)x[22] + (-1024));
  x[16] = (uint32_t)(0x400ULL);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[15] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  x[15] = (uint32_t)((uint32_t)x[15] + (4));
L_5575e8:;
  x[10] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (56))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[26] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[23] = x[14] + (128);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (15))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (17))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] + (15));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[8] + (15));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[10] >> 4);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 4) & 0xffULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[8]));
  x[12] = (uint32_t)((uint32_t)x[9] >> 4);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 4) & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 1));
  x[11] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 4) & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(uint8_t)(uint32_t)x[12] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[9] >> 2);
  x[24] = (uint32_t)((uint32_t)x[8] >> 2);
  x[25] = (uint32_t)((uint32_t)x[10] >> 2);
  if ((!fz && fn == fv)) goto L_5573f8;
  x[8] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[30]);
  x[9] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[30]);
  x[11] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[30]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)((uint32_t)x[10] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  goto L_5573f8;
L_5576b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[27] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_557978;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (128))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[2] = x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[23] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[16] = (uint32_t)(0x1000ULL);
  x[17] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (2176))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[2] + (-1));
  x[16] = (uint32_t)(((uint32_t)x[2]) ? ((uint32_t)x[16] / (uint32_t)x[2]) : 0);
  x[2] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[17]));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)((0 - (uint32_t)x[17] * (uint32_t)x[0]));
  x[5] = (uint32_t)((uint32_t)x[0] & 0xffffULL);
  x[1] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[1]);
  x[0] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[17]));
  x[0] = (uint32_t)((uint32_t)x[1] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[1]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x40ULL);
  x[12] = 0xfffffffffffffffcULL;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[17] >> 12));
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[0] + 1) : (uint64_t)(uint32_t)x[0]);
  x[13] = (uint32_t)(0xc00ULL);
  x[14] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)(0x3a000000ULL);
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 1));
  x[0] = (uint32_t)(0x400ULL);
L_557750:;
  x[1] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[1] & 0xfffULL);
  x[1] = (uint32_t)((uint32_t)x[1] + (1024));
  x[1] = (uint32_t)((uint32_t)x[1] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[1] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[5]);
  x[1] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[2]);
  x[6] = (uint32_t)((uint32_t)x[1] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[1]));
  x[6] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[6] : (uint64_t)((uint32_t)x[2]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 12));
  x[2] = (uint32_t)((0 - (uint32_t)x[2] * (uint32_t)x[5]));
  x[5] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[2]));
  x[1] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[1] >> 12));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0x33ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[2] >> 12));
  if ((fn != fv)) goto L_5577b8;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_557960;
L_5577b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (1384))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (5416))), 8); x[7] = (uint64_t)t; }
  x[19] = x[5] + (40);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[6] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[6] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[6] + (798))), 2); x[6] = (uint64_t)(int64_t)t; }
  x[7] = x[7] + (x[6] << 3);
  x[6] = (fc) ? (uint64_t)(-x[12]) : (uint64_t)x[12];
  if (!fc) goto L_557810;
  x[19] = (uint32_t)((uint32_t)x[11] + (-3072));
  x[21] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[21]));
  x[21] = (uint32_t)((uint32_t)x[19] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[19]));
  x[19] = (uint32_t)((uint32_t)x[14] - (uint64_t)((int32_t)(uint32_t)x[19] >> 7));
  goto L_557834;
L_557810:;
  x[19] = (uint32_t)((uint32_t)x[11] + (-1024));
  x[21] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[21]));
  x[21] = (uint32_t)((uint32_t)x[19] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[19]));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 8));
  x[19] = (uint32_t)((uint32_t)x[19] + (4));
L_557834:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (15))), 1); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (17))), 1); x[23] = (uint64_t)t; }
  x[7] = x[7] + (128);
  x[21] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[21]);
  x[22] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[22]);
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[19] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[22] + (15));
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[19]));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[21] + (15));
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[22]));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[19] >> 4);
  x[19] = (uint32_t)(((uint32_t)x[19] >> 4) & 0xffULL);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[21]));
  x[24] = (uint32_t)((uint32_t)x[22] >> 4);
  x[22] = (uint32_t)(((uint32_t)x[22] >> 4) & 0xffULL);
  x[19] = (uint32_t)((uint32_t)x[19] + ((uint64_t)(uint8_t)(uint32_t)x[23] << 1));
  x[23] = (uint32_t)((uint32_t)x[21] >> 4);
  x[21] = (uint32_t)(((uint32_t)x[21] >> 4) & 0xffULL);
  x[22] = (uint32_t)((uint32_t)x[22] + ((uint64_t)(uint8_t)(uint32_t)x[24] << 1));
  x[23] = (uint32_t)((uint32_t)x[21] + ((uint64_t)(uint8_t)(uint32_t)x[23] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[30]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[22] >> 2);
  x[22] = (uint32_t)((uint32_t)x[23] >> 2);
  x[19] = (uint32_t)((uint32_t)x[19] >> 2);
  if ((!fz && fn == fv)) goto L_5578e8;
  x[22] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[30]);
  x[21] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[30]);
  x[23] = (uint32_t)((uint32_t)x[22] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[30]);
  x[22] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[22]));
  x[23] = (uint32_t)((uint32_t)x[21] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[21]));
  x[23] = (uint32_t)((uint32_t)x[19] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[19]));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[22] >> 4));
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[21] >> 4));
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[19] >> 4));
L_5578e8:;
  x[22] = (uint32_t)((uint32_t)x[22] & 0xffULL);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff00ULL) | (((uint32_t)x[21] << 8) & 0xff00ULL));
  x[21] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[3] << 16));
  x[3] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[17]);
  x[3] = (uint32_t)((uint32_t)x[4] + ((uint32_t)x[3] << 16));
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xff0000ULL) | (((uint32_t)x[19] << 16) & 0xff0000ULL));
  x[19] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[17]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[2] << 16));
  x[19] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[19] << 16));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[20] + (24))) + 4), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[22] | (uint32_t)x[15]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[20] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[20] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((x[20] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[20] + (8))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[4] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  x[3] = x[6] << 3;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[5] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[5]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[5]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (x[3] << 0))), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[6] = (uint64_t)t; }
  x[4] = (x[4] & ~0x3ULL) | ((x[6] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[7] + (x[3] << 0))), 8); x[4] = (uint64_t)t; }
  x[5] = (x[5] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[7] + (x[3] << 0))), &t, 8); }
L_557960:;
  if ((uint32_t)x[10] == 0) goto L_557978;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (x[23] << 1))), 2); x[5] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[3] = (uint32_t)((uint32_t)x[2]);
  x[4] = (uint32_t)((uint32_t)x[1]);
  goto L_557750;
L_557978:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  x[19] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  x[9] = x[20] + (16);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[10] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[3] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[9] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  x[9] = x[20] + (16);
  x[0] = x[20];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 8); x[9] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (160))), &t, 8); }
L_557a30:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (20))), &t, 2); }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_557a60;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_557a60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_557a90;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_557a90:;
  abort();
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5562d0(0x5562d0UL, (void *)&asm_5562d0);
