#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5a21e0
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

static lift_x01 asm_5a21e0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (226))), 1); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5a251c;
  x[10] = 0x5a2254ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x918794UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918794UL);
  switch (x[10]) { case 0x5a2254ULL: goto L_5a2254; case 0x5a22acULL: goto L_5a22ac; case 0x5a22f0ULL: goto L_5a22f0; case 0x5a24f8ULL: goto L_5a24f8; default: abort(); }  // jump table
L_5a2254:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5a256c;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_5a2574;
  x[1] = (uint32_t)(0x1eULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x226ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a22a0;
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x7fULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12PlayVoiceBtlP11CHAR_ACTIONsss
L_5a22a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_5a2570;
L_5a22ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  x[11] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x1a20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[10] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4b0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5a22f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5a2574;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5a24c0;
  x[20] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x12c0ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x96ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[20] + (16))) + 8), &t, 8); }
  x[1] = sp + (4);
  x[2] = sp;
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5a2ab8ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (52))), &t, 4); }
  x[9] = 0x5a2ab8ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[26] = (uint64_t)t; }
  x[28] = (uint32_t)(0x300ULL);
  x[21] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[23] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0xd80ULL);
  x[28] = (uint32_t)(((uint32_t)x[28] & ~0xffff0000ULL) | 0xa00000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[20] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
L_5a2384:;
  x[0] = (uint32_t)(0xfffffffffffffffbULL);
  x[1] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffdcULL);
  x[1] = (uint32_t)(0x24ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 2));
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[26] + (28))), &t, 2); }
  x[22] = (uint32_t)((uint32_t)x[22] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[26] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((x[26] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[26] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[26] + (12))) + 4), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x96ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (32);
  if (!fz) goto L_5a2384;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[23] = x[0];
  x[3] = x[0] + (768);
  x[4] = x[0] + (770);
  x[5] = x[0] + (772);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (768))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffcec0ULL);
  x[0] = (uint32_t)(0x24ULL);
  x[1] = (uint32_t)(0xfff2ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 6));
  x[9] = (uint32_t)(0xe21dULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x532a0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 38);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0xffffffffffffffc0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x3fULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[8] + (64));
  x[21] = (uint32_t)((uint32_t)x[8] | 0x7f00ULL);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (56))), &t, 4); }
  x[0] = (uint32_t)(0x22ULL);
  x[1] = (uint32_t)(0xffd0ULL);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (60))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (60))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
L_5a24c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6540))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (6700))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6698))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x424ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6702))), &t, 2); }
  goto L_5a2574;
L_5a24f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x97ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5a2574;
  x[8] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 2); }
  goto L_5a2574;
L_5a251c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  if (!fz) goto L_5a2558;
  x[1] = (uint32_t)(0x28ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5a25a8ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  x[8] = 0x5a25a8ULL;
  goto L_5a2574;
L_5a2558:;
  x[8] = (uint32_t)(0x4ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2208))), &t, 1); }
  goto L_5a2574;
L_5a256c:;
  x[8] = (uint32_t)(0x1ULL);
L_5a2570:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5a2574:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a25a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_5a25a4:;
  abort();
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a26bc;
  x[9] = 0ULL;
  x[0] = (uint32_t)(0ULL);
  x[10] = x[10] + (1728);
  x[11] = sp + (8);
  goto L_5a2604;
L_5a25f8:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5a262c;
L_5a2604:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a25f8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a25f8;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[11] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[0] + (1));
  goto L_5a25f8;
L_5a262c:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5a26bc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = sp + (8);
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[0] << 2))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[0] = x[19];
  x[8] = x[9] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50c83cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_EnemyMagicIdP11CHAR_ACTION
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (2060))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3640UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x226ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a26f8;
  x[8] = (uint32_t)((uint32_t)x[0] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5a26f8;
  x[8] = x[0] & 0xffULL;
  x[10] = 0x5a26b4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x918798UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918798UL);
  switch (x[10]) { case 0x5a26b4ULL: goto L_5a26b4; case 0x5a26b8ULL: goto L_5a26b8; case 0x5a26bcULL: goto L_5a26bc; case 0x5a26c0ULL: goto L_5a26c0; case 0x5a26c4ULL: goto L_5a26c4; case 0x5a26c8ULL: goto L_5a26c8; case 0x5a26ccULL: goto L_5a26cc; case 0x5a26d4ULL: goto L_5a26d4; case 0x5a26d8ULL: goto L_5a26d8; case 0x5a26dcULL: goto L_5a26dc; case 0x5a26e0ULL: goto L_5a26e0; case 0x5a26e8ULL: goto L_5a26e8; case 0x5a26ecULL: goto L_5a26ec; case 0x5a26f0ULL: goto L_5a26f0; case 0x5a26f4ULL: goto L_5a26f4; case 0x5a26f8ULL: goto L_5a26f8; case 0x5a2700ULL: goto L_5a2700; case 0x5a2704ULL: goto L_5a2704; case 0x5a270cULL: goto L_5a270c; case 0x5a2714ULL: goto L_5a2714; case 0x5a2724ULL: goto L_5a2724; case 0x5a2728ULL: goto L_5a2728; case 0x5a2730ULL: goto L_5a2730; case 0x5a2734ULL: goto L_5a2734; case 0x5a2750ULL: goto L_5a2750; case 0x5a2774ULL: goto L_5a2774; case 0x5a27b4ULL: goto L_5a27b4; case 0x5a27b8ULL: goto L_5a27b8; case 0x5a27c0ULL: goto L_5a27c0; case 0x5a27ecULL: goto L_5a27ec; case 0x5a2804ULL: goto L_5a2804; case 0x5a280cULL: goto L_5a280c; case 0x5a2834ULL: goto L_5a2834; case 0x5a2874ULL: goto L_5a2874; case 0x5a28a4ULL: goto L_5a28a4; case 0x5a28b4ULL: goto L_5a28b4; case 0x5a2934ULL: goto L_5a2934; case 0x5a294cULL: goto L_5a294c; case 0x5a2980ULL: goto L_5a2980; case 0x5a2984ULL: goto L_5a2984; case 0x5a2988ULL: goto L_5a2988; case 0x5a29bcULL: goto L_5a29bc; case 0x5a29c4ULL: goto L_5a29c4; case 0x5a29c8ULL: goto L_5a29c8; case 0x5a29d4ULL: goto L_5a29d4; case 0x5a29e8ULL: goto L_5a29e8; case 0x5a2a64ULL: goto L_5a2a64; case 0x5a2aa4ULL: goto L_5a2aa4; case 0x5a2ab0ULL: goto L_5a2ab0; default: abort(); }  // jump table
L_5a26b4:;
  x[8] = (uint32_t)(0x3ULL);
L_5a26b8:;
  goto L_5a26d8;
L_5a26bc:;
  x[8] = (uint32_t)(0x4ULL);
L_5a26c0:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
L_5a26c4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_5a26c8:;
  goto L_5a26f8;
L_5a26cc:;
  x[8] = (uint32_t)(0x5ULL);
  goto L_5a26d8;
L_5a26d4:;
  x[8] = (uint32_t)(0x7ULL);
L_5a26d8:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
L_5a26dc:;
  x[9] = x[9] + (2084);
L_5a26e0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
L_5a26e8:;
  x[2] = 0ULL;
L_5a26ec:;
  x[3] = (uint32_t)(0ULL);
L_5a26f0:;
  x[4] = 0ULL;
L_5a26f4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_PlayVoice1ShotiiPviP11CHAR_ACTION
L_5a26f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
L_5a2700:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
L_5a2704:;
  if (!fz) goto L_5a271c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
L_5a270c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
L_5a2714:;
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_5a271c:;
  abort();
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp + (-32)), &t, 8); }
  sp = sp + (-32);
L_5a2724:;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
L_5a2728:;
  x[29] = sp + (16);
  x[19] = x[0];
L_5a2730:;
  x[1] = (uint32_t)(0x1eULL);
L_5a2734:;
  x[2] = (uint32_t)(0x55bULL);
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
L_5a2750:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x226ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2784;
  x[1] = (uint32_t)(0x4ULL);
L_5a2774:;
  x[2] = (uint32_t)(0x7fULL);
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12PlayVoiceBtlP11CHAR_ACTIONsss
L_5a2784:;
  v[0] = (u128)(uint64_t)(0x5a1f9cULL);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)0x5a2ec8ULL << 64);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
  x[8] = 0x5a2ec8ULL;
L_5a27b4:;
  x[29] = sp + (16);
L_5a27b8:;
  x[19] = x[0];
  x[1] = (uint32_t)(0x1eULL);
L_5a27c0:;
  x[2] = (uint32_t)(0x55cULL);
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_5a27ec:;
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1832))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x226ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2810;
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x7fULL);
L_5a2804:;
  x[0] = x[19];
  x[3] = (uint32_t)(0ULL);
L_5a280c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b320UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12PlayVoiceBtlP11CHAR_ACTIONsss
L_5a2810:;
  v[0] = (u128)(uint64_t)(0x5a1f9cULL);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)0x5a2ec8ULL << 64);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  x[8] = 0x5a2ec8ULL;
L_5a2834:;
  return lift_x01{x[0], x[1]};
L_5a2874:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (226))), 1); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5a2a74;
  x[10] = 0x5a28acULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9187d0UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9187d0UL);
L_5a28a4:;
  x[10] = x[10] + (x[11] << 2);
  switch (x[10]) { case 0x5a28acULL: goto L_5a28ac; case 0x5a2928ULL: goto L_5a2928; case 0x5a2948ULL: goto L_5a2948; case 0x5a29b8ULL: goto L_5a29b8; default: abort(); }  // jump table
L_5a28ac:;
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x56dULL);
L_5a28b4:;
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x74ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] + x[8] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1832))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x226ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2918;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91885cUL) + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = 0ULL;
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  x[8] = (uint64_t)&LIFT_DATA_AT(0x91885cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_PlayVoice1ShotiiPviP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
L_5a2918:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc53008UL) + (x[8] << 2))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53008UL);
  goto L_5a2988;
L_5a2928:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
L_5a2934:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_5a2994;
  x[8] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 2); }
  goto L_5a2994;
L_5a2948:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[20] = (uint64_t)t; }
L_5a294c:;
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x918850UL) + ((uint64_t)(uint32_t)(uint32_t)x[0] << 1))), 2); x[8] = (uint64_t)t; }
  x[4] = sp;
  x[0] = x[19];
  x[1] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0ULL);
L_5a2980:;
  x[2] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 7));
L_5a2984:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
L_5a2988:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5a2994:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2ab4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[21] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_5a29b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (226))), 1); x[8] = (uint64_t)t; }
L_5a29bc:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5a2994;
L_5a29c4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
L_5a29c8:;
  if (x[0] == 0) goto L_5a2a1c;
  x[8] = (uint32_t)(0x80ULL);
  x[9] = 0x5a2000ULL;
L_5a29d4:;
  x[9] = x[9] + (3804);
  x[20] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
L_5a29e8:;
  x[1] = (uint32_t)(0x3e30ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9187b0UL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9187c0UL)), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[20] + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (88))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (68))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[20] + (36))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[20] + (52))), &t, 16); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (92))), &t, 2); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x918000UL);
L_5a2a1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a28ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x1a20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6536))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (6540))), 4); x[11] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
L_5a2a64:;
  x[11] = (uint32_t)(0x424ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  goto L_5a2994;
L_5a2a74:;
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5a2994;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc53008UL) + (x[8] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53008UL);
  if ((fn != fv)) goto L_5a2994;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_5a2aa4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_5a2ab0:;
  goto L_5a2994;
L_5a2ab4:;
  abort();
  sp = sp + (-160);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[20] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[21] = x[8] + (1120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0ULL);
  x[22] = x[0] + (512);
  x[23] = x[0] + (514);
  x[24] = x[0] + (516);
  x[28] = (uint32_t)(0x96ULL);
  x[25] = x[8] + (28);
  x[8] = (uint32_t)(0x96ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  goto L_5a2b30;
L_5a2b20:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 2); }
L_5a2b24:;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[28] = (uint64_t)r; }
  x[28] = (uint32_t)x[28];
  x[25] = x[25] + (32);
  if (fz) goto L_5a2c20;
L_5a2b30:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn == fv)) goto L_5a2b20;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (-2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5a2c10;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-16))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-16))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (-8))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] + (-4));
  x[9] = (uint32_t)((uint32_t)x[9] + (-64));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (-2))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[25] + (-16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[25] + (-16))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-28))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (-28))) + 4), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (-20))), 4); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (-4))), 2); x[15] = (uint64_t)t; }
  x[3] = x[22];
  x[9] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(uint16_t)(uint32_t)x[8] << 2));
  x[12] = (uint32_t)((uint32_t)x[11] >> 2);
  x[10] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 5);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x3fff0000ULL) | (((uint32_t)x[12] << 16) & 0x3fff0000ULL));
  x[12] = (uint32_t)((uint32_t)x[15] + (112));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffff00ULL);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[2] = (uint32_t)((uint32_t)x[13] >> 8);
  x[4] = x[23];
  x[5] = x[24];
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[25] + (-4))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[25] + (-28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[25] + (-28))) + 4), &t, 4); }
  x[26] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (-4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[23]), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[0] = x[21];
  x[4] = (uint32_t)(0ULL);
  x[6] = (uint32_t)((uint32_t)x[26]);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x9187d4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  goto L_5a2b24;
L_5a2c10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (60))), &t, 4); }
  goto L_5a2b24;
L_5a2c20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[27] << 2);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x7fULL);
  x[23] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[24] = x[0];
  x[3] = x[0] + (768);
  x[4] = x[0] + (770);
  x[5] = x[0] + (772);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (768))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffcec0ULL);
  x[10] = (uint32_t)(0xe21dULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x532a0000ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 6));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[25] = (uint64_t)t; }
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[9] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[11] = (uint32_t)(0xffffffffffffffc0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x3fULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[0] = (uint32_t)(0x800ULL);
  x[24] = (uint32_t)((uint32_t)x[8] + (64));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)(0x1c00ULL);
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)(0x800ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[4] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[26]);
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5a2dbc;
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 32;
  x[9] = x[9] >> 63;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2dbc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 4), 4); x[4] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (fz) ? (uint64_t)(uint64_t)&LIFT_DATA_AT(0x9187e2UL) : (uint64_t)((uint64_t)&LIFT_DATA_AT(0x9187eaUL));
  x[8] = (uint32_t)(0x1cULL);
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0xceULL);
  x[11] = (uint32_t)(0x3c0ULL);
  x[6] = (uint32_t)(0x10ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[20];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9187f2UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[0] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x68ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); x[8] = (uint64_t)t; }
L_5a2dbc:;
  x[9] = (uint32_t)(0x8889ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x88880000ULL);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] >> 31));
  x[10] = (uint32_t)(0x1eULL);
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5a2e5c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5a2e5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[21] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0xa0ULL);
  x[2] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10] * (uint32_t)x[8]);
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[20] + (40))), &t, 8); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91880cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x2ULL);
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (44))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (44))) + 4), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 4); }
L_5a2e5c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5a2e8c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_5a2e8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5a21e0(0x5a21e0UL, (void *)&asm_5a21e0);
