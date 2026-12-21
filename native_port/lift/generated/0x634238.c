#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z17LastTrial_ControlP9LastTrial @ 0x534238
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

static lift_x01 asm_534238(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_534280;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_534280:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2653))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5343f0;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (66))), &t, 2); }
  if (!fz) goto L_534438;
  x[2] = (uint32_t)(0x40ULL);
  x[3] = (uint32_t)(0xc0ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8ce4b9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x502d80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_RecoverStringsP11CHAR_ACTIONPKchhh
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x3ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x914498UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1db0UL)), 8); x[25] = (uint64_t)t; }
  x[27] = (uint32_t)(0x8ULL);
  x[28] = (uint32_t)(0x14ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  x[6] = x[25];
  x[7] = (uint64_t)&LIFT_DATA_AT(0x914488UL);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914490UL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914490UL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x914488UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x914490UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[6] = x[25] + (34);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[6] = x[25] + (68);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x8ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06f0UL)), 8); x[6] = (uint64_t)t; }
  x[4] = (uint32_t)(0xaULL);
  x[5] = (uint32_t)(0x5ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[7] = x[24];
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[8] = (uint32_t)(0x5aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  goto L_534438;
L_5343f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 2); }
  if (fz) goto L_534458;
L_534404:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_534438;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  x[1] = (uint32_t)(0x400ULL);
  sp = sp + (144);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545504UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CloseUpChr2PK11CHAR_ACTIONi
  return lift_x01{x[0], x[1]};
L_534438:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_534458:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914474UL) + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  if (fz) goto L_534670;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5346b4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_534404;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x6bULL);
  x[3] = (uint32_t)(0x64ULL);
  x[4] = (uint32_t)(0x8ULL);
  x[28] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x64ULL);
  x[4] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (256))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (258))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1db0UL)), 8); x[25] = (uint64_t)t; }
  x[26] = (uint32_t)(0x14ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)(0ULL);
  x[6] = x[25];
  x[7] = (uint64_t)&LIFT_DATA_AT(0x914488UL);
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914490UL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914490UL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0x914488UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x914490UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[6] = x[25] + (34);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[6] = x[25] + (68);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06f0UL)), 8); x[6] = (uint64_t)t; }
  x[4] = (uint32_t)(0xaULL);
  x[5] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[24];
  x[25] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  x[9] = (uint32_t)(0x40ULL);
  x[2] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[8] >> 1));
  x[8] = (uint32_t)(0x37ULL);
  x[4] = (uint32_t)(0x22ULL);
  x[5] = (uint32_t)(0x18ULL);
  x[6] = (uint32_t)(0x70ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914466UL) + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91446aUL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91446eUL) + (x[8] << 0))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fea8UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fea9UL)), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0feaaUL)), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[3] = (uint64_t)t; }
  x[5] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0x30ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[3] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(sp), &t, 4); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x91446eUL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0xb0fea8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
  goto L_534404;
L_534670:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffdffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (2101))), &t, 1); }
  x[9] = (uint32_t)(0x1a1bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_534404;
L_5346b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (71))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_534794;
  x[10] = 0x5346d8ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914393UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914393UL);
  switch (x[10]) { case 0x5346d8ULL: goto L_5346d8; case 0x534710ULL: goto L_534710; case 0x53471cULL: goto L_53471c; case 0x534728ULL: goto L_534728; default: abort(); }  // jump table
L_5346d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (420))), 1); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[11] = x[9] * x[11];
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 34);
  x[1] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  if ((uint32_t)x[10] == 0) goto L_53473c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_534758;
  x[10] = (uint32_t)(0x2ULL);
  goto L_534740;
L_534710:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x4ULL);
  goto L_534730;
L_53471c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x8ULL);
  goto L_534730;
L_534728:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x40ULL);
L_534730:;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
  goto L_534794;
L_53473c:;
  x[10] = (uint32_t)(0x1ULL);
L_534740:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2520))), 2); x[11] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)(0ULL));
L_534758:;
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2016))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_534774;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (2016))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
L_534774:;
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x515fb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_UpDownDmeP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 8), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52b1f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_DamageVecP11CHAR_ACTIONS0_iiii
L_534794:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x504fa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewStatusP11CHAR_ACTION
  goto L_534404;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_534238(0x534238UL, (void *)&asm_534238);
