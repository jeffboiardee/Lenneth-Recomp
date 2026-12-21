#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5c21dc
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

static lift_x01 asm_5c21dc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (258))), 2); x[21] = (uint64_t)t; }
  x[1] = 0ULL;
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  if ((fc && !fz)) goto L_5c2368;
  x[10] = 0x5c2238ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919a75UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919a75UL);
  switch (x[10]) { case 0x5c2238ULL: goto L_5c2238; case 0x5c2274ULL: goto L_5c2274; case 0x5c22e8ULL: goto L_5c22e8; case 0x5c2314ULL: goto L_5c2314; case 0x5c23a8ULL: goto L_5c23a8; case 0x5c23e8ULL: goto L_5c23e8; case 0x5c241cULL: goto L_5c241c; default: abort(); }  // jump table
L_5c2238:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x78ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8ef8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver12FadeOutMusicEs
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[22] + (1400))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (1404))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (6688))), &t, 8); }
  goto L_5c2414;
L_5c2274:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c2484;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53571UL)), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c2484;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_5c2668;
L_5c22b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53580UL)), 8); x[9] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  if (x[9] == 0) goto L_5c2458;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  x[11] = x[8] + x[10] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (8)), 8); x[12] = (uint64_t)t; }
  x[11] = x[11] + (8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c2440;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  x[12] = x[12] + (8);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[11]), &t, 8); }
  goto L_5c2454;
L_5c22e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c2484;
  x[9] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(0xc8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2208))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1400))), &t, 2); }
  goto L_5c2490;
L_5c2314:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (1400))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5c2490;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3a4ULL);
  x[9] = (uint32_t)(0x1a20ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x48ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (14))), &t, 2); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53559UL)), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  goto L_5c2414;
L_5c2368:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x51ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c2484;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (2208))), &t, 2); }
  { uint64_t t = (uint64_t)(0x5c1d20ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5c2484;
L_5c23a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c2484;
  x[0] = (uint32_t)(0x388ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53571UL)), &t, 1); }
  x[2] = 0x5c2b94ULL;
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_PlayVoice1ShotiiPviP11CHAR_ACTION
  goto L_5c2474;
L_5c23e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53580UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53588UL)), 4); x[2] = (uint64_t)t; }
  x[5] = (uint32_t)(0x4bULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8180UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13SendMusicWaveEPhjP11CPSCallbackji
L_5c2414:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5c247c;
L_5c241c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10IsTransferEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_5c2484;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8a34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver10StartMusicEi
  goto L_5c2474;
L_5c2440:;
  x[9] = (uint32_t)(0x18ULL);
  x[0] = x[8] + x[10] * x[9];
  x[1] = (uint64_t)&LIFT_DATA_AT(0xc53580UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300eecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE21__push_back_slow_pathIRKS1_EEvOT_
L_5c2454:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[24] + (1408))), &t, 8); }
L_5c2458:;
  x[1] = (uint32_t)(0x4bULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0xc53580UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53588UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
L_5c2474:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
L_5c247c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5c2484:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (1400))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c2654;
L_5c2490:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (1404))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919a80UL) + (x[9] << 1))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c264c;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919ab6UL) + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x919abaUL) + (x[8] << 4);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919abaUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = (uint32_t)(0x75ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffeULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0xb8ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff8ULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1404))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c2558;
  x[1] = (uint32_t)(0x3cULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xa0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0x3cULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[0] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)(0x3cULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[0] = (uint32_t)(0x73ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_5c257c;
L_5c2558:;
  x[1] = (uint32_t)(0x14ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[0] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)(0x14ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
L_5c257c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1404))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c263c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c263c;
  x[8] = (uint32_t)(0xa0ULL);
  x[20] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x48ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[20] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[20] + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0x5c2ba4ULL); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x60000ULL);
  x[1] = (uint32_t)(0x64ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20] + (32)), &t, 8); }
  x[20] = x[20] + (32);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (32))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint64_t q = (uint64_t)((uint32_t)x[9] & 0xffffULL) * 0x1000100010001ULL; v[0] = (u128)q; }
  { uint64_t q = (uint64_t)((uint32_t)x[10] & 0xffffULL) * 0x1000100010001ULL; v[1] = (u128)q; }
  { uint64_t q = (uint64_t)((uint32_t)x[8] & 0xffffULL) * 0x1000100010001ULL; v[2] = (u128)q; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (66))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (48))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (58))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (42))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (46))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (34))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (70))), &t, 2); }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
L_5c263c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (1404))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (1400))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (1404))), &t, 2); }
L_5c264c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1400))), &t, 2); }
L_5c2654:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_5c2668:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_5c22b4;
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (48))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e30c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE8__appendEm
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[10] >> 3);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x80ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5c26dc;
  x[8] = (uint32_t)(0x80ULL);
  x[1] = x[8] - x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e30c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIPvNS_9allocatorIS1_EEE8__appendEm
  goto L_5c26f4;
L_5c26dc:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x400ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c26f4;
  x[9] = x[8] + (1024);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
L_5c26f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b50UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ae0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac53c0UL)), 8); x[8] = (uint64_t)t; }
  goto L_5c22b4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5c21dc(0x5c21dcUL, (void *)&asm_5c21dc);
