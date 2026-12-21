#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x581b8c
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

static lift_x01 asm_581b8c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-288);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  x[29] = sp + (272);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = 0xffffffffffff0001ULL;
  x[25] = x[0];
  x[9] = (x[9] & ~0xffff0000ULL) | 0x10000ULL;
  x[0] = x[29] + (-104);
  x[1] = x[29] + (-112);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f2e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z32vpPspBattleSetAdjustPoly_MultiUVRK8PS1_RECTRS_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[0] = x[25];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[25];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x528400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Jug_AttackHitP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (410))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (112))), &t, 8); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fc && !fz)) goto L_582750;
  x[10] = 0x581c50ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x916188UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x916188UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  switch (x[10]) { case 0x581c50ULL: goto L_581c50; case 0x581d24ULL: goto L_581d24; case 0x581d78ULL: goto L_581d78; case 0x581dbcULL: goto L_581dbc; case 0x581dd0ULL: goto L_581dd0; case 0x581f28ULL: goto L_581f28; case 0x58210cULL: goto L_58210c; case 0x582140ULL: goto L_582140; case 0x582160ULL: goto L_582160; case 0x582194ULL: goto L_582194; case 0x5821f8ULL: goto L_5821f8; case 0x582264ULL: goto L_582264; case 0x582288ULL: goto L_582288; case 0x582320ULL: goto L_582320; case 0x582358ULL: goto L_582358; case 0x58239cULL: goto L_58239c; case 0x5824b4ULL: goto L_5824b4; case 0x58250cULL: goto L_58250c; case 0x582750ULL: goto L_582750; default: abort(); }  // jump table
L_581c50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  if (!fz) goto L_582750;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  x[0] = (uint32_t)(0x44ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0x33ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x104ULL);
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (274))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[8] = (uint32_t)(0x380ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (284))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a20ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x3cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (14))), &t, 2); }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  x[8] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (2196))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BgBlackOutP11CHAR_ACTIONbi
  goto L_582750;
L_581d24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6698))), &t, 2); }
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0x32ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  goto L_582750;
L_581d78:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (3512))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (3512))), &t, 4); }
  if (!fz) goto L_582750;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2195))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2192))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x63ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1998))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b108UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MagicEndStatei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2577))), &t, 1); }
  goto L_582750;
L_581dbc:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x37ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  goto L_58255c;
L_581dd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  if (!fz) goto L_582750;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (3600))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52db0UL)), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_581e24;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8] * x[10];
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (166))), &t, 2); }
L_581e24:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (3508))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_581e50;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8] * x[10];
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (166))), &t, 2); }
L_581e50:;
  x[8] = (uint32_t)(0x3ULL);
  x[19] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0x1eULL);
  x[10] = (uint32_t)(0xcULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[27] + (3596))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (3512))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (410))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[20] = (uint32_t)(0x400ULL);
  x[25] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (258))), 2); x[21] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (256))), 2); x[22] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[23] = (uint64_t)t; }
  x[26] = (uint32_t)(0x50ULL);
  x[3] = (uint32_t)(0x46ULL);
  x[4] = (uint32_t)(0x5aULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 1); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  x[3] = (uint32_t)(0x46ULL);
  x[4] = (uint32_t)(0x5aULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0x12ULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  goto L_582750;
L_581f28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2196))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_581f48;
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x7fULL);
  x[0] = x[25];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12PlayVoiceBtlP11CHAR_ACTIONsss
L_581f48:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (40));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6700))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (284))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_582750;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[4] = (uint32_t)(0x14ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (430))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9162daUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  x[1] = (uint32_t)(0x34ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x410ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_581fcc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_581fcc:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (136))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = x[29] + (-116);
  x[2] = x[29] + (-120);
  x[3] = x[29] + (-124);
  x[4] = sp + (132);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (316))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[21] = (uint32_t)(0x24ULL);
  x[23] = (uint32_t)((uint32_t)x[8] << 2);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x916316UL) + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[23] * (uint64_t)(uint32_t)(uint32_t)x[21]);
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  x[22] = sp + (136);
  x[19] = (uint32_t)(0x6ULL);
  x[4] = (uint32_t)(0x6eULL);
  x[5] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = x[25];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 4); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0x916316UL);
  x[6] = (uint64_t)&LIFT_DATA_AT(0x916436UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_582088;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
L_582088:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[23] | 0x2ULL);
  x[10] = x[20] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[10] * (uint64_t)(uint32_t)(uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  x[4] = (uint32_t)(0x6eULL);
  x[5] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = x[25];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (48))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 4); }
  x[6] = (uint64_t)&LIFT_DATA_AT(0x916436UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(uint64_t *)(sp + 8), *(uint64_t *)(sp + 16), *(uint64_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48)); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_AnimeSplineTexP11CHAR_ACTIONiiiiiPK19tagAnimeSplineParamiiPK9POSRECT3DPKN8xpLibgte7SVECTORESA_iii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_582750;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
  goto L_582750;
L_58210c:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x7ULL);
  x[1] = (uint32_t)(0x36ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x12ULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x501924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_SpecialZanzoP11CHAR_ACTIONiii
  goto L_582750;
L_582140:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dbcUL)), 4); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dbcUL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_58251c;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[24] + (3520))), &t, 4); }
  goto L_58252c;
L_582160:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58256c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (410))), &t, 1); }
  if (x[8] == 0) goto L_582578;
  x[9] = (uint32_t)(0x28ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 4); }
  goto L_582578;
L_582194:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)(0x35ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x4ULL);
  x[4] = (uint32_t)(0x48ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x916458UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[25];
  x[6] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9164a8UL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x9164c0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x580d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z23Set_SplinePartycleVal_BP11CHAR_ACTIONiiiPK9tagSplinePK9STAND_TEXs
  goto L_582750;
L_5821f8:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x5eULL);
  x[1] = (uint32_t)(0x5dULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8cULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6698))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6700))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (3600))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  goto L_582750;
L_582264:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_582750;
  x[8] = (uint32_t)(0xbULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (256))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (430))), &t, 1); }
  x[1] = (uint32_t)(0x3bULL);
  goto L_58255c;
L_582288:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  if (!fz) goto L_582750;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (316))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (410))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x140ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x9ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (252))), 2); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0xc0ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[3] = 0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x334ULL);
  x[10] = (uint32_t)(0x32ULL);
  x[11] = (uint32_t)(0x1b35ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6700))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  goto L_582750;
L_582320:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x9ULL);
  x[1] = (uint32_t)(0x39ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_582750;
  x[9] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 4); }
  goto L_582750;
L_582358:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc4UL)), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  x[10] = (uint32_t)(0x168ULL);
  x[11] = (uint32_t)(0x63ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (3512))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  goto L_582750;
L_58239c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (3512))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x78ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5823c4;
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1eULL);
  x[0] = x[25];
  x[1] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5085f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_CharFadeP11CHAR_ACTIONbiii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (3512))), 4); x[8] = (uint64_t)t; }
L_5823c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (3512))), &t, 4); }
  if (!fz) goto L_582750;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0xdULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (410))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_582420;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[25];
  x[1] = x[20];
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9164ceUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
L_582420:;
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[8] = x[20] + (282);
  x[9] = (uint32_t)(0xffffffffffec0000ULL);
  x[19] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (288))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (430))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  x[8] = (uint32_t)(0x400ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (414))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (312))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (226))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1410UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1fULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xffe3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (590))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[2] = (uint32_t)(0x3cULL);
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0x3cULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BgBlackOutP11CHAR_ACTIONbi
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[23] + (3512))), &t, 4); }
  goto L_582750;
L_5824b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  if (!fz) goto L_582750;
  x[8] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0x3aULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (284))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (256))), &t, 2); }
  goto L_582750;
L_58250c:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x145fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 2); }
  goto L_582750;
L_58251c:;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_58252c;
  x[3] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[8] + (3516))), &t, 4); }
L_58252c:;
  x[4] = (uint32_t)(0x8080ULL);
  x[1] = (uint32_t)(0x5aULL);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0x800000ULL);
  x[5] = (uint32_t)(0x400ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57e6a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_FadeParts_BP11CHAR_ACTIONiiiiii
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_582750;
  x[8] = (uint32_t)(0x55ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
  x[1] = (uint32_t)(0x38ULL);
L_58255c:;
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  goto L_582750;
L_58256c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (410))), &t, 1); }
L_582578:;
  x[8] = (uint32_t)(0xf0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[13] + (430))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (411))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2195))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (316))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (256))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (258))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[1] = sp + (136);
  x[2] = x[29] + (-116);
  x[3] = x[29] + (-120);
  x[4] = x[29] + (-124);
  x[20] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[23] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  x[8] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb1043aUL)), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-124))), 4); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[4] = (uint32_t)(0x7d0ULL);
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9162baUL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9162b2UL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb10438UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0x9162b2UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x9162baUL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x9162a2UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52db0UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_58265c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
L_58265c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-124))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[4] = (uint32_t)(0x7d0ULL);
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9162c2UL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 8), &t, 8); }
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb10438UL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x9162aaUL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x9162c2UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[26] + (3508))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5826dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[0] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
L_5826dc:;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9162caUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  x[20] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (254))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a20ULL);
  x[11] = (uint32_t)(0x6eULL);
  x[9] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (258))), 2); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x88ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 2); }
  x[9] = (uint32_t)(0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (254))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (3600))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_582750:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (3520))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_582848;
  x[22] = (uint32_t)(0x8889ULL);
  x[19] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x80ULL);
  x[21] = (uint32_t)(0x448ULL);
  x[22] = (uint32_t)(((uint32_t)x[22] & ~0xffff0000ULL) | 0x88880000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (3520))), &t, 4); }
  if ((((uint32_t)x[19] >> 0) & 1) != 0) goto L_582808;
L_582778:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (3520))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] + (64));
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[22]);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[22]);
  x[11] = x[11] >> 32;
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 5));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 5));
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] >> 31));
  x[11] = (uint32_t)((uint32_t)x[10]);
L_5827b4:;
  x[4] = (uint32_t)(((uint32_t)x[10] & 0xffULL) << 16);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffULL) | (((uint32_t)x[11] >> 0) & 0xffULL));
  x[5] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[8]);
  x[1] = (uint32_t)(0x5bULL);
  x[6] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57e6a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_FadeParts_BP11CHAR_ACTIONiiiiii
  x[20] = (uint32_t)((uint32_t)x[20] + (-20));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x44ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (40));
  if (fz) goto L_582848;
  if ((((uint32_t)x[19] >> 0) & 1) == 0) goto L_582778;
L_582808:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (3520))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] + (64));
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[22]);
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[11] = x[11] >> 32;
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[9]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[22]);
  x[11] = x[11] >> 32;
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 5));
  x[9] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[9] >> 31));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 5));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] >> 31));
  x[11] = (uint32_t)((uint32_t)x[9]);
  goto L_5827b4;
L_582848:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (3224))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fc && !fz)) goto L_5830fc;
  x[10] = 0x582888ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x916242UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x916242UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  switch (x[10]) { case 0x582888ULL: goto L_582888; case 0x5829dcULL: goto L_5829dc; case 0x583028ULL: goto L_583028; case 0x583040ULL: goto L_583040; case 0x5830ccULL: goto L_5830cc; default: abort(); }  // jump table
L_582888:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52d60UL)), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52d74UL)), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52d88UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52ca0UL)), &t, 8); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52d60UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52d74UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52d88UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = x[22];
  x[1] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (32)), &t, 8); }
  x[0] = x[0] + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = x[22];
  x[1] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (64)), &t, 8); }
  x[0] = x[0] + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = x[22];
  x[1] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (96)), &t, 8); }
  x[0] = x[0] + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22] + (128)), &t, 8); }
  x[22] = x[22] + (128);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0x12ULL);
  x[19] = (uint32_t)(0x2ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9164feUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[24] + (3492))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  goto L_5830fc;
L_5829dc:;
  x[1] = 0ULL;
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  x[1] = 0ULL;
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52d40UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3444))), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 6)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((!fz && fn == fv)) goto L_582fe4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3488))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xfffffffffffffe00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(0ULL));
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[9] >> 6)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_582fe4;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dacUL)), 1); x[10] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((uint32_t)x[10] != 0) goto L_582fe4;
  x[11] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (3500))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (3496))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (200))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[26] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (316))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (316))), 2); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11] * (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[15] = (uint32_t)(0x1ULL);
  x[2] = (fz) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x916540UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x916550UL));
  x[21] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x1cULL);
  x[8] = (uint32_t)(0x6ULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0xcULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x916526UL);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0x916550UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0x916540UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x916526UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (316))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[21] = (uint64_t)t; }
  x[9] = x[19] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x1cULL);
  x[10] = x[20] + (8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)(0xeULL);
  x[6] = (uint32_t)(0x1eULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[21];
  x[1] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  x[19] = (uint32_t)(0x1cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[8] = (uint32_t)(0x37ULL);
  x[9] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)(0x8ULL);
  x[11] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x46ULL);
  x[5] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x40ULL);
  x[7] = (uint32_t)(0x40ULL);
  x[0] = x[26];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[1] = (uint32_t)(0x1eULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x916560UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[28] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[8] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x26ULL);
  x[7] = (uint32_t)(0x14ULL);
  x[0] = x[26];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91629aUL);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  x[19] = (uint32_t)(0xc80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0x91629aUL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x91624cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[6] = (uint32_t)(0x22ULL);
  x[7] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)(0xc8ULL);
  x[0] = x[26];
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (8))), &t, 4); }
  x[19] = (uint32_t)(0xc80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[28] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x916266UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0xaULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x916570UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  x[0] = x[26];
  x[1] = x[21];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9164e6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[8] = (uint32_t)(0x1cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[20] = (uint32_t)(0xc8ULL);
  x[0] = x[26];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x916280UL);
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0x916280UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[20] = (uint32_t)(0xc8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x38ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[20] = (uint32_t)(0xc8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[8] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x48ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x50ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x58ULL);
  x[9] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x60ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[8] = (uint32_t)(0xc80ULL);
  x[6] = (uint32_t)(0x36ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[26];
  x[1] = x[19];
  x[2] = x[28];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_582f40;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_582f08;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[21] + (40))), &t, 8); }
L_582f08:;
  x[4] = (uint32_t)(0x1eULL);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57fe6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_LightBall_BP11CHAR_ACTIONiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[26] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x1eULL);
  x[0] = x[26];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5085f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_CharFadeP11CHAR_ACTIONbiii
L_582f40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_582f54;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_582f54:;
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x5aULL);
  x[2] = (uint32_t)(0x1ULL);
  x[19] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52db0UL)), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_582fac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8] * x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (166))), &t, 2); }
L_582fac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (3508))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (fz) goto L_582fe4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8] * x[10];
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (166))), &t, 2); }
L_582fe4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (3484))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (3424))), 4); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3488))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (3444))), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0xfffffffffffffe00ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (3424))), &t, 4); }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[11] : (uint64_t)(0ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (3496))), 4); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (3444))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5830fc;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (3496))), &t, 4); }
  goto L_5830fc;
L_583028:;
  x[1] = 0ULL;
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  goto L_5830fc;
L_583040:;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x30ULL);
  x[10] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x52ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (3596))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52d40UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x53ULL);
  x[0] = x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (3424))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (3444))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[25] = x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52d88UL)), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (316))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xfffffffffffffdc0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (3488))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (3484))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  goto L_5830f8;
L_5830cc:;
  x[1] = 0ULL;
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5830fc;
  x[8] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x51ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (3224))), &t, 4); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
L_5830f8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
L_5830fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (3224))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_58331c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (136);
  x[2] = x[29] + (-116);
  x[3] = x[29] + (-120);
  x[4] = x[29] + (-124);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (3492))), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x180ULL);
  x[20] = 0ULL;
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[8] = x[8] + (x[10] << 3);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[28] = (uint32_t)(0x18ULL);
  x[23] = x[8] + (168);
  x[26] = (uint32_t)(0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (3492))), &t, 4); }
  goto L_583180;
L_583174:;
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_583258;
L_583180:;
  x[8] = x[20] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52d60UL) + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52d74UL) + (x[8] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52d88UL) + (x[8] << 0))), 4); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[10] + (63));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[3] = sp + (132);
  x[4] = sp + (128);
  x[5] = sp + (124);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL) + (x[20] << 5);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21] + (8)), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (8);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_583174;
  x[24] = x[8] + (20);
  x[8] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(0xe7e8ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xffe70000ULL);
  x[19] = (uint32_t)(0ULL);
  x[25] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20] * (uint32_t)x[9]);
L_58320c:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (132))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (-124))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (310))), 2); x[3] = (uint64_t)t; }
  x[0] = x[23];
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = x[24];
  x[7] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (fz) ? (uint64_t)x[26] : (uint64_t)(x[28]);
  x[24] = x[24] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_58320c;
  goto L_583174;
L_583258:;
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52da4UL)), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  if ((uint32_t)x[8] != 0) goto L_583314;
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52ce0UL)) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52ce0UL)) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52d00UL)) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52d00UL)) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52cc0UL)) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52cc0UL)) + 16), 16); v[5] = (u128)t; }
  x[17] = (uint64_t)&LIFT_DATA_AT(0xc52ca0UL);
  { u128 t = (u128)(v[1]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52d10UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52d10UL)) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52ca0UL)) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52ca0UL)) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52d30UL)), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52cf0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52cf0UL)) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52cd0UL)) + 0), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52cd0UL)) + 16), &t, 16); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0xc52d60UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52d68UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (12))), 4); x[9] = (uint64_t)t; }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc52d74UL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0xc52d88UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52d7cUL)), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52d90UL)), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (12))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0]) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[15] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[15] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[16] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[16] + (12))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15]) + 4), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[0] + (4))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16]) + 4), 4); x[13] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[17] + (32))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[15] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[15] + (4))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[16] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[16] + (4))) + 4), &t, 4); }
L_583314:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[21] = (uint64_t)t; }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_58331c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52df0UL);
  if (fz) goto L_5835a0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_583544;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_58361c;
  x[19] = 0ULL;
  x[25] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)(0xc80ULL);
  x[20] = (uint32_t)(0xc8ULL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x91629aUL);
  goto L_583394;
L_583360:;
  x[0] = (uint32_t)(0xb3ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9165b0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
L_583380:;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52df0UL);
L_583388:;
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_583634;
L_583394:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[19] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5834fc;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (x[19] << 2))), &t, 4); }
  if (!fz) goto L_583388;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (200))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[3] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[1] = x[21];
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((sp + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (104))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)(((sp + (96))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)(((sp + (96))) + 4), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x916598UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[24] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0x5ULL);
L_583408:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 4), 4); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[19] + (-5));
  x[9] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0x30ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[21];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[28]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[27]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x91624cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[21];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[28]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[27]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x916266UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[19] = (uint32_t)((uint32_t)x[19] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_583408;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  x[21] = x[8];
  if (x[19] != 0) goto L_583360;
  x[0] = (uint32_t)(0xb4ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9165b0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x3cULL);
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  goto L_583380;
L_5834fc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52e00UL) + (x[19] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_583388;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[9] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[19]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52e00UL) + (x[19] << 2))), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52e00UL);
  if ((uint32_t)x[9] != 0) goto L_583388;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[10] = (uint32_t)(0x201ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  goto L_583388;
L_583544:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (3596))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (3596))), &t, 4); }
  if ((fn != fv)) goto L_583994;
  x[10] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)((uint32_t)x[8] << 7);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 35);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[9] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 35);
  x[13] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] & 0xffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfc0000ULL) | (((uint32_t)x[8] << 18) & 0xfc0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (108))), &t, 4); }
  goto L_58365c;
L_5835a0:;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), &t, 4); }
  v[0] = ((u128)0x0ULL << 64) | 0x6400000064ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52de0UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x916178UL)), 8); v[0] = (u128)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52de0UL);
  x[8] = (uint32_t)(0x64ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dd8UL)), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dd0UL)), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x916180UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x96ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (8))), &t, 4); }
  x[8] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[12]), &t, 8); }
  v[0] = ((u128)0x0ULL << 64) | 0x800000008ULL;
  x[13] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (108))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52e08UL)), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52e00UL)), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52e00UL);
  goto L_58365c;
L_58361c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (108))), &t, 4); }
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_583954;
  goto L_58365c;
L_583634:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x800000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x400000ULL);
  x[13] = (uint32_t)(0xffULL);
  x[11] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_583954;
L_58365c:;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (100))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((sp + (100))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (200))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (310))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[19] = 0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (306))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (308))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 10));
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] >> 10));
  x[25] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  goto L_5836cc;
L_5836b8:;
  x[19] = x[19] + (1);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52df0UL);
  if (fz) goto L_58386c;
L_5836cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[19] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5836b8;
  x[28] = x[19] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52e00UL) + (x[28] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52dd0UL) + (x[28] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52de0UL) + (x[28] << 0))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[8] >> 31));
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (310))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[5]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[5]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[11] = x[19] << 1;
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9165c6UL) + (x[11] << 0))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9165c0UL) + (x[11] << 0))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[7] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  x[3] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  x[4] = (uint32_t)((uint32_t)x[24] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[1] = (uint32_t)(0x65ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[27]);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9165c0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57e83cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Draw_ValParts_BP11CHAR_ACTIONiiiiiii
  x[20] = (uint32_t)(0x1ULL);
  x[22] = (uint32_t)(0x80ULL);
  x[23] = (uint32_t)(0xc00000ULL);
  goto L_5837b8;
L_5837a4:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[22] = (uint32_t)((uint32_t)x[22] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (-2621440));
  if (fz) goto L_5836b8;
L_5837b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52e00UL) + (x[19] << 2))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fn) goto L_5837a4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52dd0UL) + (x[28] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc52de0UL) + (x[28] << 0))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (310))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] + (7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 3));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[5]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[5]);
  x[11] = (uint32_t)((uint32_t)x[22] & 0xe0ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[11] >> 5);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xe000ULL) | (((uint32_t)x[12] << 13) & 0xe000ULL));
  x[9] = (uint32_t)((uint32_t)x[9] >> 10);
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  x[7] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[25] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0));
  x[4] = (uint32_t)((uint32_t)x[24] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  x[1] = (uint32_t)(0x65ULL);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x57e83cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Draw_ValParts_BP11CHAR_ACTIONiiiiiii
  goto L_5837a4;
L_58386c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (310))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x46ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 0), 4); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (100))) + 4), 4); x[26] = (uint64_t)t; }
  x[23] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[8] = x[9] + (x[11] << 3);
  x[9] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[20] = x[8] + (144);
  x[8] = (uint32_t)((uint32_t)x[9] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[19] = (uint32_t)(((uint32_t)x[26] >> 1) & 0x7fULL);
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[21] = (uint32_t)(((uint32_t)x[27] >> 1) & 0x7fULL);
  x[22] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)((uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (310))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x78ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[8] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 2));
  x[9] = (uint32_t)((uint32_t)x[8] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[26]);
  x[7] = (uint32_t)((uint32_t)x[27]);
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_583954:;
  x[0] = x[29] + (-112);
  x[1] = x[29] + (-104);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f2e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z32vpPspBattleSetAdjustPoly_MultiUVRK8PS1_RECTRS_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5839a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (288);
  return lift_x01{x[0], x[1]};
L_583994:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52dc8UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_583954;
L_5839a0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_581b8c(0x581b8cUL, (void *)&asm_581b8c);
