#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field11FreezeLaserEP10ACTIONDATA @ 0x44f98c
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

static lift_x01 asm_44f98c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-304);
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[14] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_44fa8c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (77))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d20UL)), 8); x[9] = (uint64_t)t; }
  x[10] = x[22] + (40);
  x[11] = (uint32_t)(0x90ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3050UL)), 8); x[12] = (uint64_t)t; }
  goto L_44fa04;
L_44f9f8:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[9] = x[9] + (320);
  if (fz) goto L_44fa28;
L_44fa04:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44f9f8;
  x[8] = x[8] & 0xffULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[10] + (x[8] << 3))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (37))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (37))), &t, 1); }
  goto L_44f9f8;
L_44fa28:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (56))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (244))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffffffeULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (244))), &t, 4); }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (68))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (156))), 4); v[0] = (u128)t; }
  x[9] = (uint32_t)(0xf0ULL);
  x[10] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(0x1ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (72))), &t, 2); }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (78))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (76))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (70))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 1); }
L_44fa8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (56))), 8); x[27] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[28] = x[22] + (40);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0x200ULL);
  x[9] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[9]);
  if ((uint32_t)x[9] == 0) goto L_44fae0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44fae0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (76))), &t, 1); }
L_44fae0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44fbbc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44fb34;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_450bd0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_44fd40;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_450bcc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 7) & 1) != 0) goto L_450bcc;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (32))), &t, 2); }
  goto L_450bcc;
L_44fb34:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_44fb4c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[2] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0x3ULL) | (((uint32_t)x[0] >> 0) & 0x3ULL));
L_44fb4c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (28))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (30))), 2); x[1] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x450c78UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_450c78
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (32))), &t, 2); }
  if ((fn != fv)) goto L_44fc50;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0xf0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (64))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_44fd28;
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_450bcc;
L_44fbbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x2ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[21] = (uint64_t)t; }
  if ((fn == fv)) goto L_44fbe8;
  x[8] = (uint32_t)((uint32_t)x[8] + (32));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
L_44fbe8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (32))), &t, 2); }
  if ((fn != fv)) goto L_44fc90;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44fc14;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (34))), &t, 2); }
L_44fc14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_44fd9c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[3] = (uint32_t)(0x60ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[4] = (uint32_t)(0x2000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_44fdd4;
L_44fc50:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  if (fz) goto L_44fd28;
  x[9] = (uint32_t)(0xaULL);
  x[10] = (uint32_t)(0ULL | 0x2000ULL);
  x[4] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  x[3] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_450bcc;
L_44fc90:;
  x[10] = (uint32_t)(((uint32_t)x[9] >> 27) & 0xfULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 4);
  x[11] = (uint32_t)((uint32_t)x[9] + (3));
  x[10] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (34))), &t, 2); }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  if ((uint32_t)x[9] == 0) goto L_450034;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (80))), &t, 8); }
  x[27] = (uint32_t)((uint32_t)x[9] << 2);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 2));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (60))), &t, 4); }
  if (fz) goto L_450078;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[8] + (31));
  x[4] = (uint32_t)(0x2000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_44fde8;
L_44fd0c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (36))), 1); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450bcc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (36))), &t, 1); }
  goto L_450bcc;
L_44fd28:;
  x[0] = (uint32_t)(0x33ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
  goto L_450bcc;
L_44fd40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_450bcc;
  x[8] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[27];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (72))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (78))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (76))), &t, 1); }
  goto L_450bcc;
L_44fd9c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_44fdd4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0x33ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
L_44fdd4:;
  x[8] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  x[27] = (uint32_t)(0xffULL);
L_44fde0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_44fd0c;
L_44fde8:;
  x[8] = x[21] + (6);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xb4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (48))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x120ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[19] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  x[8] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  x[25] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0x5780ULL);
  x[26] = (uint32_t)(0x50ULL);
  x[27] = (uint32_t)(0x7fffULL);
  x[23] = sp + (144);
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[8] = lift_vsplat(e, 2); }
  v[9] = ((u128)0x0ULL << 64) | 0xc1800000c1800000ULL;
  v[10] = ((u128)0x0ULL << 64) | 0x2000000020ULL;
  x[10] = x[9];
  x[21] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (88))), &t, 8); }
L_44fe5c:;
  x[9] = x[9] + x[24];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (fz) ? (uint64_t)x[9] : (uint64_t)(x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 2); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44fe90;
  if ((uint32_t)x[20] == 0) goto L_44fe94;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (202))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44ff18;
  goto L_44fe94;
L_44fe90:;
  if ((uint32_t)x[20] != 0) goto L_44ff18;
L_44fe94:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (44))), &t, 1); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[21]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (144))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_44feac;
  { int8_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 1); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_44ff38;
L_44feac:;
  x[1] = sp + (144);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4435a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18GetCharDefenceRectEP8CHARDATAP11rectint_tag
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); v[0] = (u128)t; }
L_44fec4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 4), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (10))), &t, 2); }
  x[10] = x[23] + (12);
  { uint64_t e = (uint64_t)(v[0] >> 32) & 0xffffffffULL; u128 r = 0; for (int k = 0; k < 4; ++k) r |= (u128)e << (32 * k); v[1] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[1] = (v[1] & ~((((u128)1 << 32) - 1) << 32)) | ((u128)t << 32); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  v[0] = lift_vshift(v[1], 0, 32, 2, 8);  // shl
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (8))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[8] = x[21] + (24);
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  v[1] = v[0];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 0); memcpy((void *)((x[8]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 0); memcpy((void *)((x[8]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 32); memcpy((void *)((x[8]) + 8), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)((x[8]) + 12), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (40))), &t, 2); }
  x[21] = x[21] + (48);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
L_44ff18:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44ff5c;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x5eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44ff5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  x[10] = x[22] + (280);
  x[8] = (uint32_t)((uint32_t)x[20] + (1));
  goto L_44fe5c;
L_44ff38:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_44feac;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (152))), 8); v[0] = (u128)t; }
  v[0] = lift_vf(1, v[0], v[8], 2);
  v[0] = lift_vf(2, v[0], v[9], 2);
  v[0] = lift_vf1(2, v[0], 2);
  v[1] = lift_vi(0, v[0], v[10], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  goto L_44fec4;
L_44ff5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4500c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (37))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[16] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4500c4;
  x[8] = (uint32_t)(0x5ULL);
  x[9] = (uint32_t)(0x1ULL);
L_44ff7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[8] << 3))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  if (x[12] == 0) goto L_450014;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (90))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_450014;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[21]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (90))), 1); x[10] = (uint64_t)t; }
  x[14] = x[21] + (24);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((fc) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (44))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (76))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (76))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 48) << 8);
  x[12] = (uint32_t)((uint32_t)x[12] + (48));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (78))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[12] << 48)) >> 48) << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[21] + (10))), &t, 2); }
  v[0] = (u128)(uint64_t)((uint32_t)x[13]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (78))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[21] + (16))) + 4), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[11]);
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[10] << 32);
  v[0] = lift_vshift(v[0], 0, 32, 2, 16);  // shl
  v[0] = lift_vshift(v[0], 2, 32, 2, 16);  // sshr
  v[0] = lift_vshift(v[0], 0, 32, 2, 8);  // shl
  v[1] = v[0];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)(v[0] >> 0); memcpy((void *)((x[14]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 0); memcpy((void *)((x[14]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(v[0] >> 32); memcpy((void *)((x[14]) + 8), &t, 4); }
  { uint32_t t = (uint32_t)(v[1] >> 32); memcpy((void *)((x[14]) + 12), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (40))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (37))), 1); x[10] = (uint64_t)t; }
  x[21] = x[21] + (48);
L_450014:;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4500c4;
  x[11] = x[8] + (-4);
  x[12] = x[10] & 0xffULL;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (1);
  if (!fc) goto L_44ff7c;
  goto L_4500c4;
L_450034:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (78))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x21cULL);
  x[9] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xf0ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[27];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (72))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10StopSELoopEc
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (76))), &t, 1); }
  goto L_450bcc;
L_450078:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_44fde0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[8] + (31));
  x[0] = (uint32_t)(0x33ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466960UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10PlaySELoopEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (36))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_44fde8;
  goto L_44fd0c;
L_4500c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[16] = (uint64_t)t; }
L_4500c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (28))), 2); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)(0x1ULL);
  x[10] = x[9] + (8);
  x[9] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x48ULL);
  v[8] = (u128)(uint64_t)(0x41800000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (30))), 2); x[8] = (uint64_t)t; }
  x[9] = x[10] + x[11] * x[9];
  x[21] = (uint32_t)(0xffffULL);
  x[10] = x[9] + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (262))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] + (12);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 1); }
  goto L_450138;
L_450130:;
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (20))), &t, 1); }
L_450134:;
  x[20] = x[8];
L_450138:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_450160;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (144))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (152))), &t, 4); }
  goto L_450170;
L_450160:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (152))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (144))), &t, 4); }
L_450170:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (132))) + 4), &t, 4); }
  if ((((uint32_t)x[12] >> 1) & 1) != 0) goto L_450198;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (148))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (156))), &t, 4); }
  goto L_4501a8;
L_450198:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (156))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (148))), &t, 4); }
L_4501a8:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (140))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (128))), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (96))), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (120))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_450260;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_450260;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_450260;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[2] = (uint64_t)t; }
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_450260;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_45022c;
  if ((fn == fv)) goto L_450230;
L_450220:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_450234;
L_45022c:;
  if ((!fz && fn == fv)) goto L_450220;
L_450230:;
  x[9] = (uint32_t)(0ULL);
L_450234:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_450250;
  if ((fn != fv)) goto L_450254;
L_450248:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_450258;
  goto L_450260;
L_450250:;
  if ((fz || fn != fv)) goto L_450248;
L_450254:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_450258:;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450260:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)(0ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  if ((fn != fv)) goto L_4503b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[23] = (uint64_t)t; }
  x[27] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_4502b4;
  goto L_45029c;
L_450288:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_45028c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (128))), 4); x[24] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450294:;
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (10))), &t, 1); }
  x[27] = (uint32_t)((uint32_t)x[25]);
L_45029c:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (48);
  if ((fn == fv)) goto L_4503b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_45029c;
L_4502b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (44))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4502cc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450308;
  if ((uint32_t)x[8] != 0) goto L_45029c;
L_4502cc:;
  x[2] = x[23] + (8);
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_45029c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_450348;
  if ((fn != fv)) goto L_45034c;
L_450300:;
  x[9] = (uint32_t)(0ULL);
  goto L_450354;
L_450308:;
  x[2] = x[23] + (8);
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_45029c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_450378;
  if ((fn == fv)) goto L_45037c;
L_45033c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_450380;
L_450348:;
  if ((fz || fn != fv)) goto L_450300;
L_45034c:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
L_450354:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_450370;
  if ((fn != fv)) goto L_450288;
L_450368:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_45028c;
  goto L_45029c;
L_450370:;
  if ((fz || fn != fv)) goto L_450368;
  goto L_450288;
L_450378:;
  if ((!fz && fn == fv)) goto L_45033c;
L_45037c:;
  x[9] = (uint32_t)(0ULL);
L_450380:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_45039c;
  if ((fn != fv)) goto L_4503a0;
L_450394:;
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_45029c;
  goto L_4503a4;
L_45039c:;
  if ((fz || fn != fv)) goto L_450394;
L_4503a0:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_4503a4:;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (9))), &t, 1); }
  goto L_450294;
L_4503b0:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45055c;
L_4503d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 4), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (152))) + 4), 4); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] << 1);
  goto L_450410;
L_4503fc:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[14] = (uint64_t)(int64_t)t; }
  x[23] = x[23] + x[14];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_45055c;
L_450410:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[14] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4503fc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4503fc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4503fc;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4503fc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4504e8;
  x[27] = x[23] + (44);
L_450450:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (-32))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4504a4;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4504a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (148))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (-30))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4504a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (-34))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4504a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (-4))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4504c0;
  x[8] = (uint32_t)((uint32_t)x[22] << ((uint32_t)x[8] & 31));
  x[9] = (uint32_t)(0x170ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4504c0;
L_4504a4:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4504e8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); x[9] = (uint64_t)t; }
  x[27] = x[27] + (36);
  goto L_450450;
L_4504c0:;
  x[2] = x[27] + (-36);
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] == 0) goto L_4504a4;
  x[8] = (uint32_t)(0ULL);
  if ((uint32_t)x[8] != 0) goto L_4504f0;
  goto L_450504;
L_4504e8:;
  x[8] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[8] == 0) goto L_450504;
L_4504f0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[23] = x[23] + x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4503d0;
L_450504:;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_45055c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_45052c;
  if ((fn == fv)) goto L_450530;
L_450520:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_450534;
L_45052c:;
  if ((!fz && fn == fv)) goto L_450520;
L_450530:;
  x[9] = (uint32_t)(0ULL);
L_450534:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_450550;
  if ((fn != fv)) goto L_450554;
L_450548:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_450558;
  goto L_45055c;
L_450550:;
  if ((fz || fn != fv)) goto L_450548;
L_450554:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_450558:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_45055c:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (96))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (128))), &t, 16); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_450620;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[23] = x[9] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_4505a8;
L_45058c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  x[23] = x[23] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_450620;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_45058c;
L_4505a8:;
  x[0] = sp + (128);
  x[1] = sp + (144);
  x[3] = sp + (120);
  x[2] = x[23];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44335cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field21CrystalAttribCheckSubEP11rectint_tagS1_P7ATRDATAPS3_i
  if ((uint32_t)x[0] != 0) goto L_4505cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  goto L_45058c;
L_4505cc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (136))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4505f0;
  if ((fn == fv)) goto L_4505f4;
L_4505e4:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (4))), &t, 2); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_4505f8;
L_4505f0:;
  if ((!fz && fn == fv)) goto L_4505e4;
L_4505f4:;
  x[9] = (uint32_t)(0ULL);
L_4505f8:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (140))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_450614;
  if ((fn != fv)) goto L_450618;
L_45060c:;
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_45061c;
  goto L_450620;
L_450614:;
  if ((fz || fn != fv)) goto L_45060c;
L_450618:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (6))), &t, 2); }
L_45061c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450620:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_450638;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450638:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fc && !fz)) goto L_450660;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450660:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_450678;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
L_450678:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d8UL)), 8); x[27] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_45077c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_45078c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x30ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[11] + (x[8] << 0))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[9] = (uint64_t)t; }
  x[8] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8] + (12)), &t, 4); }
  x[8] = x[8] + (12);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-4))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_450134;
  x[10] = 0x450708ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90330dUL) + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x90330dUL);
  switch (x[10]) { case 0x450708ULL: goto L_450708; case 0x45071cULL: goto L_45071c; case 0x450738ULL: goto L_450738; case 0x450754ULL: goto L_450754; default: abort(); }  // jump table
L_450708:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450130;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450744;
  goto L_450134;
L_45071c:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450760;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_450134;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_450138;
L_450738:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450130;
  if ((uint32_t)x[24] != 0) goto L_450134;
L_450744:;
  x[9] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_450138;
L_450754:;
  if ((uint32_t)x[24] == 0) goto L_450770;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_450134;
L_450760:;
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_450138;
L_450770:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (20))), &t, 1); }
  x[20] = x[8];
  goto L_450138;
L_45077c:;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (9))), &t, 1); }
  goto L_4507f0;
L_45078c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4507f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x30ULL);
  x[8] = x[8] * x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (90))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4507f0;
  x[21] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x78ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (90))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (88))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_4507f0;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x82ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (52))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 4); }
L_4507f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[28] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xff00ULL);
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[12] << 7);
  x[10] = (uint32_t)(0x48ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff0000ULL);
  x[10] = x[11] + x[13] * x[10];
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffffULL) | (((uint32_t)x[9] >> 0) & 0xffffULL));
  x[9] = x[10] + (28);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffULL) | (((uint32_t)x[12] >> 2) & 0xffULL));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[21] = (uint64_t)t; }
  x[20] = 0ULL;
  v[8] = (u128)(uint64_t)(0xc1000000ULL);
  v[9] = (u128)(uint64_t)(0x41000000ULL);
  x[26] = x[10] + (24);
L_450844:;
  x[24] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x450c78UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_450c78
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (24))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[15] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_450ae0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_450ae0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_450ae0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[12] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[1] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_450ae0;
  x[0] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[1] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[12] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[21] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[25] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21]);
  x[22] = (uint32_t)((uint32_t)x[0] + (-1024));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | (((uint32_t)x[25] << 16) & 0xffff0000ULL));
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (72))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xffff0000ULL) | (((uint32_t)x[14] << 16) & 0xffff0000ULL));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[13] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[13] + (24))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (72))), 4); x[4] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x3a000000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (20))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[13]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[13] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[13] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[13] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[13] + (32))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[14] = (uint64_t)t; }
  x[3] = (uint32_t)(0xa00ULL);
  x[17] = x[13];
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[19]);
  x[13] = x[15] + x[13] * x[3];
  x[16] = x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[19]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[19] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[17]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[14] = (uint64_t)t; }
  x[13] = x[16] + x[13] * x[3];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[15] = (uint64_t)t; }
  x[12] = x[14];
  x[12] = (x[12] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[13] + (1032))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[14] + (40)), &t, 8); }
  x[14] = x[14] + (40);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[14] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (22))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((x[14] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[4]); memcpy((void *)(((x[14] + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[8] = (uint64_t)t; }
  x[9] = x[14] + (40);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1032))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[25]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (1032))), &t, 8); }
L_450ae0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450b60;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_450b08;
  if ((uint32_t)x[8] == 0) goto L_450b80;
  x[20] = x[20] + (12);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xb4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_450844;
  goto L_450ba4;
L_450b08:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x450c78UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_450c78
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (38))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_450ba4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x46b994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15GetActionBufferEv
  if (x[0] == 0) goto L_450b40;
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(x[0]), &t, 8); }
L_450b40:;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (38))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4930f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13SetupActuaterEchhi
  goto L_450ba4;
L_450b60:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[19] + (uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[8] + (8));
  goto L_450b98;
L_450b80:;
  x[8] = x[21] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
L_450b98:;
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x450c78UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_450c78
L_450ba4:;
  x[0] = x[21];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[24] = (uint64_t)t; }
L_450bcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[8] = (uint64_t)t; }
L_450bd0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_450c3c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x220ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[10] = (uint32_t)(0xa00ULL);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[9] = x[23] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1032))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[11] = (uint64_t)t; }
  x[9] = x[23] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1032))), 8); x[10] = (uint64_t)t; }
  x[11] = x[11] + (16);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[25]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (1032))), &t, 8); }
L_450c3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-128))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_450c74;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); v[10] = (u128)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_450c74:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_44f98c(0x44f98cUL, (void *)&asm_44f98c);
