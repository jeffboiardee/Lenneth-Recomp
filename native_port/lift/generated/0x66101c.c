#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Draw_ThrowSpearP10ThrowSpear @ 0x56101c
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

static lift_x01 asm_56101c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (792))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_561304;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (234))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_561304;
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (66))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_561070;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (66))), &t, 2); }
  goto L_561304;
L_561070:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[1] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[5] = sp + (52);
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[0] = x[19] + (24);
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (43))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (60))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)(0x1fULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x561334UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_EimyPartsP11CHAR_ACTIONiiiiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (70))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (70))), &t, 1); }
  if (!fz) goto L_561190;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (70))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_561110;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (71))), &t, 1); }
L_561110:;
  x[22] = (uint32_t)(0x6868ULL);
  x[25] = (uint32_t)(0xe7e8ULL);
  x[24] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | 0x680000ULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0xffe70000ULL);
L_561124:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[24] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[5] = sp + (52);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (43))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (60))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (56))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[7] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x1fULL);
  x[0] = x[20];
  x[6] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x561334UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_EimyPartsP11CHAR_ACTIONiiiiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_561124;
L_561190:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (69))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5612c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  x[8] = x[20] + x[8] * x[9];
  x[9] = (uint32_t)(0xffd8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (460))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 25) & 0x3fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[21] + (uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[3] = (uint32_t)((uint32_t)x[1]);
  x[4] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5612c8;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915310UL)), 16); v[0] = (u128)t; }
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x915310UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ba8UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[20] = sp + (64);
  x[20] = (x[20] & ~0x8ULL) | ((x[8] << 3) & 0x8ULL);
  x[24] = sp + (40);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[5] = (uint32_t)(0ULL);
  x[6] = x[21];
  x[7] = x[20];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x7ULL);
  x[0] = x[22];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (62))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0xeULL);
  x[0] = x[22];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (69))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (69))), &t, 1); }
L_5612c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x453fULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x10000ULL);
  x[11] = (uint32_t)(0xffffffffffffe6c1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_561304;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_561304:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_561330;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[25] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_561330:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_56101c(0x56101cUL, (void *)&asm_56101c);
