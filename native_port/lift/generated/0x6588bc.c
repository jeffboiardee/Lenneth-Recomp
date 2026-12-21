#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z18Act_AruezeAttackSpPv @ 0x5588bc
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

static lift_x01 asm_5588bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915050UL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91505aUL)), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  x[8] = 0xff380000ULL;
  x[8] = (x[8] & ~0xffff00000000ULL) | 0xfc0000000000ULL;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (74))), &t, 16); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915050UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545574UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CamAttackerP11CHAR_ACTION
  x[1] = (uint32_t)(0xb4ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5455d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CamDefencerP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2195))), 1); x[0] = (uint64_t)t; }
  x[1] = sp + (60);
  x[2] = sp + (56);
  x[3] = sp + (52);
  x[4] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2196))), 1); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  if ((uint32_t)x[8] == 0) goto L_558958;
  x[21] = (uint32_t)(0ULL);
  goto L_558968;
L_558958:;
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[21] = (uint32_t)((uint32_t)x[0]);
L_558968:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5198UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  if (!fz) goto L_558988;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2204))), &t, 2); }
L_558988:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b88UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if (!fz) goto L_5589a4;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2204))), &t, 2); }
L_5589a4:;
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2004))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x528400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Jug_AttackHitP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5728UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_559138;
  x[10] = 0x5589e4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91503aUL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91503aUL);
  switch (x[10]) { case 0x5589e4ULL: goto L_5589e4; case 0x5589f0ULL: goto L_5589f0; case 0x558a54ULL: goto L_558a54; case 0x558a8cULL: goto L_558a8c; case 0x558aa8ULL: goto L_558aa8; case 0x558ac8ULL: goto L_558ac8; case 0x558ca8ULL: goto L_558ca8; case 0x558f98ULL: goto L_558f98; case 0x558fb8ULL: goto L_558fb8; case 0x558fe0ULL: goto L_558fe0; case 0x559054ULL: goto L_559054; default: abort(); }  // jump table
L_5589e4:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  goto L_559138;
L_5589f0:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_559138;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[10] = (uint32_t)(0x5aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (432))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (432))), &t, 2); }
  x[1] = (uint32_t)(0x38ULL);
  goto L_558fa8;
L_558a54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_559138;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x32ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (411))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  goto L_559138;
L_558a8c:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (412))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[1] = (uint32_t)(0x35ULL);
  goto L_558fa8;
L_558aa8:;
  x[8] = (uint32_t)((uint32_t)x[22] & (uint32_t)x[21]);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (412))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[1] = (uint32_t)(0x37ULL);
  goto L_558fa8;
L_558ac8:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x3cULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c40UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e70UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x20cULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (412))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xfffffffffffffff6ULL);
  x[4] = (uint32_t)(0x3ULL);
  x[5] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (-40));
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x559530UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10Set_Flame2P11CHAR_ACTIONiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xfffffffffffffff6ULL);
  x[3] = (uint32_t)(0xfffffffffffffff6ULL);
  x[4] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (-80));
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x9ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x559530UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10Set_Flame2P11CHAR_ACTIONiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xfffffffffffffff6ULL);
  x[3] = (uint32_t)(0x8ULL);
  x[4] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + (-60));
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x12ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x559530UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10Set_Flame2P11CHAR_ACTIONiiiiii
  x[27] = (uint32_t)(0ULL);
  goto L_558bbc;
L_558bb0:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_559084;
L_558bbc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[26] = (uint64_t)t; }
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[28] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x100ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)(0x96ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_558bb0;
  x[23] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_558bb0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1120UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[24]);
  x[9] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[27] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] + (40));
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  x[10] = (uint32_t)((uint32_t)x[27] << 3);
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[10] = (uint32_t)((uint32_t)x[10] + (40));
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (54))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[24] = (uint64_t)t; }
  x[22] = x[0];
  x[3] = x[0] + (55);
  x[4] = x[0] + (57);
  x[5] = x[0] + (58);
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5438d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_EffectMotionPK17MOTION_FILEHEADERssPhS2_S2_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (57))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (62))), &t, 1); }
  x[10] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)((uint32_t)x[21] + (1400));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (60))), &t, 2); }
  x[10] = (uint32_t)(0x1000000ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[22] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[22] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (65))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (59))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (63))), &t, 2); }
  goto L_558bb0;
L_558ca8:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x34ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[24] = (uint32_t)(0x1cULL);
  x[23] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)((uint32_t)x[22] + (-146));
  x[8] = (uint32_t)(0x10ULL);
  x[1] = sp + (64);
  x[2] = sp + (96);
  x[4] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[3] = (uint32_t)((uint32_t)x[22] + (-172));
  x[25] = (uint32_t)(0x14ULL);
  x[1] = sp + (64);
  x[2] = sp + (96);
  x[4] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[3] = (uint32_t)((uint32_t)x[22] + (-198));
  x[8] = (uint32_t)(0x18ULL);
  x[1] = sp + (64);
  x[2] = sp + (96);
  x[4] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[3] = (uint32_t)((uint32_t)x[22] + (-224));
  x[1] = sp + (64);
  x[2] = sp + (96);
  x[4] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  x[3] = (uint32_t)((uint32_t)x[22] + (-250));
  x[8] = (uint32_t)(0x20ULL);
  x[1] = sp + (64);
  x[2] = sp + (96);
  x[4] = (uint32_t)(0x1eULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c40UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e70UL)), 8); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x5ULL);
  x[5] = (uint32_t)(0xeULL);
  x[6] = (uint32_t)(0xfULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)(0ULL);
  x[21] = (uint32_t)((uint32_t)x[22] + (-20));
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)(x[9]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5591a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_FlameP11CHAR_ACTIONiiiiii
  x[3] = (uint32_t)(0xfffffffffffffff0ULL);
  x[4] = (uint32_t)(0x5ULL);
  x[5] = (uint32_t)(0xeULL);
  x[6] = (uint32_t)(0x23ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5591a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_FlameP11CHAR_ACTIONiiiiii
  x[1] = (uint32_t)((uint32_t)x[22] + (-40));
  x[4] = (uint32_t)(0x5ULL);
  x[5] = (uint32_t)(0xeULL);
  x[6] = (uint32_t)(0x37ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5591a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_FlameP11CHAR_ACTIONiiiiii
  x[1] = (uint32_t)((uint32_t)x[22] + (-60));
  x[3] = (uint32_t)(0xfffffffffffffff8ULL);
  x[4] = (uint32_t)(0x5ULL);
  x[5] = (uint32_t)(0xeULL);
  x[6] = (uint32_t)(0x4bULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5591a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_FlameP11CHAR_ACTIONiiiiii
  x[27] = (uint32_t)(0ULL);
  goto L_558e98;
L_558e8c:;
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5590b8;
L_558e98:;
  x[0] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[28] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x100ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[1] = (uint32_t)(0x96ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_558e8c;
  x[24] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_558e8c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1120UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc8ULL);
  x[8] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[8]);
  x[10] = (uint32_t)(0x4925ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  x[9] = (uint32_t)((uint32_t)x[27] + ((uint32_t)x[27] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfff8ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x24920000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (70));
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 2); }
  x[9] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 1));
  x[8] = (uint32_t)((uint32_t)x[21] - ((uint32_t)x[8] >> 2));
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((x[0] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (54))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[25] = (uint64_t)t; }
  x[23] = x[0];
  x[3] = x[0] + (55);
  x[4] = x[0] + (57);
  x[5] = x[0] + (58);
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5438d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_EffectMotionPK17MOTION_FILEHEADERssPhS2_S2_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (57))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (62))), &t, 1); }
  x[10] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)((uint32_t)x[22] + (1400));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (60))), &t, 2); }
  x[10] = (uint32_t)(0x1000000ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (56))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (69))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (65))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (59))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (63))), &t, 2); }
  goto L_558e8c;
L_558f98:;
  if ((((uint32_t)x[22] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)(0x3aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
L_558fa8:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  goto L_559138;
L_558fb8:;
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_559138;
  x[8] = (uint32_t)(0x7ULL);
  x[1] = (uint32_t)(0x3bULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  goto L_559138;
L_558fe0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_559024;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (256))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1450UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_559020;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_55901c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (11))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (11))), &t, 1); }
L_55901c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[8]), &t, 4); }
L_559020:;
  x[22] = (uint32_t)(0x1ULL);
L_559024:;
  x[8] = (uint32_t)((uint32_t)x[21] & (uint32_t)x[22]);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_559138;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (411))), &t, 1); }
  goto L_559138;
L_559054:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_559138;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2195))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xbULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (410))), &t, 1); }
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  goto L_559138;
L_559084:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5198UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x28ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[11]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5728UL)), 8); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)(0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[26] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[23]), &t, 4); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
  goto L_559134;
L_5590b8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  x[10] = (uint32_t)(0xffffffffffffff9cULL);
  x[9] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (274))), &t, 2); }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (436))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1c0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (284))), &t, 4); }
  x[10] = (uint32_t)(0x2dULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5728UL)), 8); x[23] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xac3000UL);
L_559134:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (2128))), 8); x[24] = (uint64_t)t; }
L_559138:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  if (!fz) goto L_559170;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[10] = (uint32_t)(0x201ULL);
  x[11] = (uint32_t)(0x270fULL);
  x[1] = (uint32_t)(0xaULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[23]), &t, 4); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x91506aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
L_559170:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5591a0;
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
L_5591a0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5588bc(0x5588bcUL, (void *)&asm_5588bc);
