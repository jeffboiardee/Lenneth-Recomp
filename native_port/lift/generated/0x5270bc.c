#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp20CampSkillSetupScrollEP10ACTIONDATA @ 0x4270bc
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

static lift_x01 asm_4270bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4270e0;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (18))), &t, 2); }
L_4270e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_427370;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + (-47));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_427110;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
  goto L_427370;
L_427110:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4271f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f80UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_427370;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1af8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfd30UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int16_t)(uint32_t)x[8];
  x[8] = x[8] - x[10];
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac01f8UL)), 8); x[20] = (uint64_t)t; }
  x[9] = x[9] + (1);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[20]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac31c0UL)), 8); x[19] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  if (x[0] == 0) goto L_427198;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[0]), &t, 8); }
L_427198:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4271e0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  x[10] = (uint32_t)(0x1d4ULL);
  x[8] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)(0x506ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x500000ULL);
  x[11] = (uint32_t)(0x90ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (22))), &t, 2); }
L_4271e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (26))), &t, 2); }
  goto L_427370;
L_4271f0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_427238;
  x[12] = (uint32_t)((uint32_t)x[11] + (-4));
  x[13] = (uint32_t)((uint32_t)x[11] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x4ULL);
  x[13] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[13]) : (uint64_t)(uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (22))), &t, 2); }
  if ((uint32_t)x[11] != 0) goto L_427370;
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffeffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
L_427238:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac01f8UL)), 8); x[19] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 12) & 1) != 0) goto L_4272b4;
L_427250:;
  if ((((uint32_t)x[12] >> 14) & 1) == 0) goto L_427360;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_427324;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_427360;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x33ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_4272f8;
L_4272b4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_427304;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x33ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_4272f8:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12))), &t, 2); }
  goto L_427370;
L_427304:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  x[13] = (uint32_t)x[13];
  if ((fn != fv)) goto L_427250;
  x[8] = (uint32_t)(0xfff0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (8))), &t, 2); }
  goto L_427350;
L_427324:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] + (-9));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_427360;
  x[8] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  x[11] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[10] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
L_427350:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  goto L_427400;
L_427360:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 3) & 1) != 0) goto L_42737c;
L_42736c:;
  if ((((uint32_t)x[12] >> 2) & 1) != 0) goto L_4273c0;
L_427370:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
L_42737c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 3) & 1) != 0) goto L_42738c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_42736c;
L_42738c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] + (9));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_427410;
  x[9] = (uint32_t)((uint32_t)x[13] + (-9));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[14] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[14]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (8))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[9] << 4));
  goto L_4273f4;
L_4273c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_4273d0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_427370;
L_4273d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_427480;
  x[10] = (uint32_t)((uint32_t)x[9] + (-9));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[12] >> 15));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] << 4));
L_4273f4:;
  x[0] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (26))), &t, 2); }
L_427400:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  return lift_x01{x[0], x[1]};
L_427410:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_42736c;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_42736c;
  x[10] = (uint32_t)(~(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_42736c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x33ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(~(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[9] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 2); }
  goto L_427370;
L_427480:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_427370;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x33ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  goto L_427370;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4270bc(0x4270bcUL, (void *)&asm_4270bc);
