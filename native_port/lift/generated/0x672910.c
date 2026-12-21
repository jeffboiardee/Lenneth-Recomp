#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Act_KacielAttackSpP11CHAR_ACTION @ 0x572910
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

static lift_x01 asm_572910(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2004))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x528400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Jug_AttackHitP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c10UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3338UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fc && !fz)) goto L_5733ec;
  x[10] = 0x5729a8ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915af0UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915af0UL);
  switch (x[10]) { case 0x5729a8ULL: goto L_5729a8; case 0x572a14ULL: goto L_572a14; case 0x572a94ULL: goto L_572a94; case 0x572b18ULL: goto L_572b18; case 0x572b50ULL: goto L_572b50; case 0x572c3cULL: goto L_572c3c; case 0x572c5cULL: goto L_572c5c; case 0x572c80ULL: goto L_572c80; case 0x572c94ULL: goto L_572c94; case 0x572cf0ULL: goto L_572cf0; case 0x572db0ULL: goto L_572db0; case 0x572f68ULL: goto L_572f68; case 0x573098ULL: goto L_573098; case 0x5733ecULL: goto L_5733ec; default: abort(); }  // jump table
L_5729a8:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_5733ec;
  x[8] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x1fULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffff6ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (432))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (432))), &t, 2); }
  goto L_5733ec;
L_572a14:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_5733ec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xdULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[10] = (uint32_t)(0x96ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52b68UL)), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[8] != 0) goto L_573420;
  goto L_573480;
L_572a94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_5733ec;
  x[8] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[21] = (uint64_t)t; }
  x[10] = (uint32_t)(0x96ULL);
  x[11] = (uint32_t)(0xa0ULL);
  x[20] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (274))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (432))), &t, 2); }
  x[22] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (432))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52b68UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[24] + (2924))), &t, 4); }
  x[1] = (uint32_t)(0x28ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_5733e0;
L_572b18:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_5733ec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2195))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  x[8] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Release_CloseUpChrPK11CHAR_ACTION
  goto L_5733ec;
L_572b50:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5733ec;
  x[8] = (uint32_t)(0x3c04ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0xc8ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac25f0UL)), 8); x[22] = (uint64_t)t; }
  x[23] = (uint32_t)(0x8ULL);
  x[24] = (uint32_t)(0x14ULL);
  x[25] = sp + (72);
  x[7] = sp + (80);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x8ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[6] = x[22];
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[6] = x[22] + (34);
  x[7] = sp + (80);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3338UL)), 8); x[23] = (uint64_t)t; }
  x[6] = x[22] + (68);
  x[7] = sp + (80);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x18ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  goto L_5733ec;
L_572c3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  if (!fz) goto L_5733ec;
  x[8] = (uint32_t)(0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  goto L_5733ec;
L_572c5c:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5733ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5733cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_5733d0;
L_572c80:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5733ec;
  x[8] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  goto L_5733e0;
L_572c94:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_5733ec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[10] = (uint32_t)(0x96ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xe0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0xaULL);
  goto L_5733e0;
L_572cf0:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5733ec;
  x[8] = (uint32_t)(0x9ULL);
  x[1] = (uint32_t)(0x29ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[20] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(x[28]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x28ULL);
  x[1] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9] * (uint32_t)x[12]);
  x[2] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[8] = (uint32_t)(0x37ULL);
  x[9] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(0x8ULL);
  x[11] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x80ULL);
  x[7] = (uint32_t)(0x60ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  x[21] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x4d8ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  goto L_5733ec;
L_572db0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  if (!fz) goto L_5733ec;
  x[8] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x2bULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffff6ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (432))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x2ULL);
  x[3] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (432))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x501924UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_SpecialZanzoP11CHAR_ACTIONiii
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (268))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (266))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] << 1);
  x[27] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[28]);
  x[26] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[20] << 1));
  x[21] = (uint32_t)((uint32_t)x[8] - ((uint32_t)x[28] << 1));
  x[23] = (uint32_t)(0x1ULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x915b1eUL);
L_572e7c:;
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[21] * (int64_t)(int32_t)(uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[28]);
  x[11] = (uint32_t)(0xffffffffffffffdeULL);
  x[24] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[11]);
  x[8] = (uint32_t)(0x8ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  x[8] = sp + (80);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[26] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp) + 8), &t, 8); }
  x[12] = x[10] >> 32;
  x[10] = x[10] >> 63;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac18e0UL)), 8); x[6] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[12] >> 1));
  x[25] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[20]);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  x[7] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[8] = (uint32_t)(0x3e8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[6] = (uint32_t)(0x1cULL);
  x[7] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)(0xc8ULL);
  x[0] = x[19];
  x[2] = x[22];
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915b26UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  x[23] = (uint32_t)((uint32_t)x[23] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[27]);
  x[26] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  if (!fz) goto L_572e7c;
  goto L_5733a8;
L_572f68:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_5733ec;
  x[8] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x2cULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915b40UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint64_t)t; }
  x[28] = (uint32_t)(0ULL);
  goto L_572fc4;
L_572fb4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint64_t)t; }
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5730c4;
L_572fc4:;
  x[0] = (uint32_t)(0xa0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[27] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x200ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)(0x64ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_572fb4;
  x[26] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_572fb4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfec0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[21] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[8] + (80));
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[28] << 3);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (54))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[21] = (uint64_t)t; }
  x[24] = x[0];
  x[3] = x[0] + (55);
  x[4] = x[0] + (57);
  x[5] = x[0] + (58);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[26]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5438d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_EffectMotionPK17MOTION_FILEHEADERssPhS2_S2_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (57))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[22] + (1400));
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[24] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (69))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[24] + (66))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (59))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[24] + (40))), &t, 4); }
  goto L_572fb4;
L_573098:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_5733ec;
  x[8] = (uint32_t)(0x1e0bULL);
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x14ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x7fULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b4d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_GlobalQuakeSeP11CHAR_ACTIONi
  goto L_5733ec;
L_5730c4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[1] = (uint32_t)(0x1ULL);
  x[27] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[4] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xb1ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0xeULL);
  x[1] = (uint32_t)(0x14ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[26] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ef0UL)), 8); x[24] = (uint64_t)t; }
  x[25] = (uint32_t)(0x8ULL);
  x[28] = sp + (80);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x6ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[6] = x[24];
  x[7] = (uint64_t)&LIFT_DATA_AT(0x915b50UL);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0x915b50UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[6] = x[24] + (34);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[23];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[6] = x[24] + (68);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x12ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[23];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[6] = x[24] + (102);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x18ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[23];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[6] = x[24] + (136);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1eULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = x[23];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)(0x1cULL);
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x384ULL);
  x[10] = (uint32_t)(0x190ULL);
  x[6] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915b58UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x915b72UL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 4); }
  x[25] = (uint32_t)(0x10ULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x915b58UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x915b72UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x320ULL);
  x[9] = (uint32_t)(0x12cULL);
  x[6] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x16ULL);
  x[9] = (uint32_t)(0x2bcULL);
  x[10] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x258ULL);
  x[9] = (uint32_t)(0x64ULL);
  x[6] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x22ULL);
  x[9] = (uint32_t)(0x1f4ULL);
  x[6] = (uint32_t)(0x32ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
L_5733a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c10UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3338UL)), 8); x[23] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_5733ec;
L_5733cc:;
  x[8] = (uint32_t)(0xeULL);
L_5733d0:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[8] = (uint32_t)(0x50ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  x[1] = (uint32_t)(0x1ULL);
L_5733e0:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
L_5733ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52b68UL)), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57341c;
  if (x[8] == 0) goto L_573480;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (2924))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_573434;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (2924))), &t, 4); }
  goto L_573434;
L_57341c:;
  if (x[8] == 0) goto L_573480;
L_573420:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (2924))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_573434;
  x[9] = (uint32_t)((uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (2924))), &t, 4); }
L_573434:;
  x[10] = (uint32_t)((uint32_t)x[9] << 7);
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  x[12] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[12] << 5);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[12] = x[9] >> 63;
  x[9] = x[9] >> 36;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[12] = x[11] >> 63;
  x[11] = x[11] >> 36;
  x[10] = (uint32_t)(0xffffffffffffffc0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[9] = (uint32_t)((uint32_t)x[9] + (96));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (35))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (37))), &t, 1); }
L_573480:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_573514;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5734e8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if (!fz) goto L_57354c;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[10] = (uint32_t)(0x80ULL);
  x[11] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[11] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 35);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[20] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  if (!fz) goto L_57355c;
  x[8] = (uint32_t)(0x28ULL);
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 4); }
  goto L_57355c;
L_5734e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  if (!fz) goto L_57350c;
  x[8] = (uint32_t)(0x3cULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 4); }
L_57350c:;
  x[20] = (uint32_t)(0x80ULL);
  goto L_57355c;
L_573514:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[23]), &t, 4); }
  if (fz) goto L_573694;
  x[9] = (uint32_t)(0x8889ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  x[20] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  goto L_57355c;
L_57354c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_573664;
  x[20] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
L_57355c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[20] << 1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[20] << 2));
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[15] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[9]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (4))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (x[11] << 3);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (310))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (306))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[11]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (308))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[23] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[22] = x[10] + (168);
  x[24] = (uint32_t)((uint32_t)x[16] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[25] = (uint32_t)(((uint32_t)x[20] >> 2) & 0x3fULL);
  x[26] = (uint32_t)(((uint32_t)x[19] >> 2) & 0x3fULL);
  x[27] = (uint32_t)(((uint32_t)x[21] >> 2) & 0x3fULL);
  x[28] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x3cULL);
  x[4] = (uint32_t)(0x1eULL);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[19]);
  x[6] = (uint32_t)((uint32_t)x[20]);
  x[7] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  x[3] = (uint32_t)(0x78ULL);
  x[4] = (uint32_t)(0x3cULL);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[19]);
  x[6] = (uint32_t)((uint32_t)x[20]);
  x[7] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[26] = (uint64_t)t; }
L_573664:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5736a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_573694:;
  x[8] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  goto L_573664;
L_5736a0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_572910(0x572910UL, (void *)&asm_572910);
