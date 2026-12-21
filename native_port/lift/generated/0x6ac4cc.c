#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5ac4cc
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

static lift_x01 asm_5ac4cc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-56))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5ac744;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5ac564;
  if ((uint32_t)x[8] != 0) goto L_5ac7bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1eULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x562ULL);
  x[3] = (uint32_t)(0x4bULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x5ad0f4ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[9] = 0x5ad0f4ULL;
  goto L_5ac78c;
L_5ac564:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5ac794;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x918ba4UL)), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  x[9] = (uint32_t)(0x50ULL);
  x[1] = (uint32_t)(0x4ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[10] = (uint32_t)(0x5556ULL);
  x[8] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 3));
  x[9] = (uint32_t)(-((uint32_t)x[23] << 6));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x55550000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[8] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[1] = (uint32_t)(0x29ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x12ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x501924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_SpecialZanzoP11CHAR_ACTIONiii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1bd8UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = sp + (48);
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[20] = (x[20] & ~0x8ULL) | ((x[8] << 3) & 0x8ULL);
  x[1] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[23] << 7));
  x[24] = sp + (40);
  x[2] = (uint32_t)(0x1eULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[5] = (uint32_t)(0ULL);
  x[6] = x[21];
  x[7] = x[20];
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x9cULL);
  x[2] = (uint32_t)(0x1eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x7ULL);
  x[0] = x[19];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xb8ULL);
  x[2] = (uint32_t)(0x1eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0xeULL);
  x[0] = x[19];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xd4ULL);
  x[2] = (uint32_t)(0x1eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x15ULL);
  x[0] = x[19];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xf0ULL);
  x[2] = (uint32_t)(0x1eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[23] * (uint32_t)x[9]);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1cULL);
  x[0] = x[19];
  x[6] = x[21];
  x[7] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  goto L_5ac788;
L_5ac744:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x528400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Jug_AttackHitP11CHAR_ACTION
  if ((uint32_t)x[0] != 0) goto L_5ac760;
  x[1] = (uint32_t)(0x6ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
L_5ac760:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_5ac794;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5ac778;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5ac778:;
  x[1] = (uint32_t)(0x2aULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
L_5ac788:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
L_5ac78c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5ac794:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5ac7e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_5ac7bc:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5ac794;
  x[8] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5ac794;
L_5ac7e4:;
  abort();
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc531a8UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc531b8UL);
  if ((fc && !fz)) goto L_5ac9bc;
  x[10] = 0x5ac86cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x918b9cUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918b9cUL);
  switch (x[10]) { case 0x5ac86cULL: goto L_5ac86c; case 0x5ac8bcULL: goto L_5ac8bc; case 0x5ac948ULL: goto L_5ac948; case 0x5ac9dcULL: goto L_5ac9dc; case 0x5acac0ULL: goto L_5acac0; case 0x5acbbcULL: goto L_5acbbc; case 0x5acc14ULL: goto L_5acc14; default: abort(); }  // jump table
L_5ac86c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x563ULL);
  x[3] = (uint32_t)(0x4bULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acc68;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5acc74;
  x[9] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  goto L_5acd68;
L_5ac8bc:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5acf74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xb4ULL);
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[20] * (uint32_t)x[9]);
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[8] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[20] << 3));
  x[9] = (uint32_t)(0xffffffffffffffa0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = (uint32_t)((uint32_t)x[20] * (uint32_t)x[9]);
  x[1] = (uint32_t)(0x29ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (288))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = x[25] << 2;
  x[9] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x900ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x918bccUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5ace4c;
L_5ac948:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5acf74;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5ac974;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5ac974:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  x[11] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x1a20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x154ULL);
  x[9] = x[8] + x[9];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11] * (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x424ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  goto L_5acab4;
L_5ac9bc:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5ace64;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5acf74;
L_5ac9dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5acf74;
  x[1] = (uint32_t)(0x28ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_5aca38;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5aca24;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_5aca24:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5aca38:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5acab4;
  x[9] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(0x5ad10cULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x80ULL);
  x[21] = (uint32_t)(0x1ULL);
  x[8] = 0x5ad10cULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1004ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[8] = (uint32_t)(0x410ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 2); }
  x[8] = (uint32_t)(0x3050ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x1f880000ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (35))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (64))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (88))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (96))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (120))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_5acab4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  goto L_5ace50;
L_5acac0:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5acf74;
  x[1] = (uint32_t)(0x32ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_5acb08;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5acaf4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
L_5acaf4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5acb08:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5acb78;
  x[9] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(0x5ad10cULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x60ULL);
  x[8] = 0x5ad10cULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1003ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[8] = (uint32_t)(0x50fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1818ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x1f880000ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (35))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (32))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (64))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_5acb78:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xcULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0xfff8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53198UL) + (x[25] << 2))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53198UL);
  goto L_5ace4c;
L_5acbbc:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5ace64;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5acbd4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5acbd4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53198UL) + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[0] = x[19];
  x[1] = x[20];
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x918bb4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  goto L_5ace4c;
L_5acc14:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5ace64;
  x[1] = (uint32_t)(0x2aULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x424ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5ace58;
L_5acc68:;
  x[13] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0ULL);
  goto L_5acda8;
L_5acc74:;
  x[9] = x[8] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[15] = x[10] + (1736);
  x[16] = x[9];
  goto L_5accf8;
L_5acc94:;
  x[2] = (uint32_t)((uint32_t)x[4] & 0xffffULL);
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[5]);
  { uint32_t r = (uint32_t)((uint32_t)x[1]) & (uint32_t)((uint32_t)x[17]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  x[17] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[17]);
  x[1] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[4] : (uint64_t)(0ULL));
  { uint32_t r = (uint32_t)((uint32_t)x[2]) & (uint32_t)((uint32_t)x[0]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[5] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[0]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[17]);
  x[17] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[3] : (uint64_t)(0ULL));
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[5]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[1]);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[17]);
  x[15] = x[15] + (16);
  if (fz) goto L_5acd58;
L_5accf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[15] + (-8))) + 8), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (2016))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2016))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acd10;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (4))), 2); x[1] = (uint64_t)t; }
L_5acd10:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acd1c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 2); x[4] = (uint64_t)t; }
L_5acd1c:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[4] & 0xffffULL);
  x[7] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[1] & 0xffffULL);
  x[6] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[6] & (uint32_t)x[7]);
  if (!fz) goto L_5acd4c;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acd4c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[3] + (258))), 2); x[5] = (uint64_t)t; }
L_5acd4c:;
  if ((uint32_t)x[6] == 0) goto L_5acc94;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (258))), 2); x[3] = (uint64_t)t; }
  goto L_5acc94;
L_5acd58:;
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_5acda8;
L_5acd68:;
  x[10] = x[10] + (1728);
  goto L_5acd7c;
L_5acd70:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5acda8;
L_5acd7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acd70;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5acd70;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (258))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  goto L_5acd70;
L_5acda8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffa0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  if ((fz || fn != fv)) goto L_5acdd4;
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[11]) : 0);
  goto L_5acdd8;
L_5acdd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint64_t)t; }
L_5acdd8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (432))), &t, 2); }
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (432))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1a20ULL);
  x[11] = (uint32_t)(0x424ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint64_t)t; }
  x[10] = x[8] + x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6704))), &t, 4); }
L_5ace4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
L_5ace50:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5ace58:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5acf74;
L_5ace64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acf74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[25] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5acf74;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[10] + (32));
  x[3] = sp + (52);
  x[8] = x[8] + (x[9] << 3);
  x[4] = sp + (48);
  x[5] = sp + (44);
  x[19] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[20] = x[25] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xe0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[20] << 0))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 3));
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[8] << 8);
  x[15] = (uint32_t)((uint32_t)x[12] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  x[15] = (uint32_t)((uint32_t)x[9] + (127));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[9]));
  x[15] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[15] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  x[15] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[8]));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[12] = (uint32_t)((uint32_t)x[13] >> 7);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 7));
  x[2] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[8] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0xc5ULL);
  x[3] = (uint32_t)(0x18aULL);
  x[6] = (uint32_t)(0x400ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((sp + (8))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51c294UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_MildBoxPmiiiiiihhhhs
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[20] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (x[20] << 0))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-96));
  x[9] = (uint32_t)((uint32_t)x[9] + (-4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (x[20] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (x[20] << 0))), &t, 4); }
L_5acf74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5acfa0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_5acfa0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5ac4cc(0x5ac4ccUL, (void *)&asm_5ac4cc);
