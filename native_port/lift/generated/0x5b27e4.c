#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12SeqGraphDispPN7GodCamp8MAINWORKE @ 0x4b27e4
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

static lift_x01 asm_4b27e4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint32_t)(0x322cULL);
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (x[8] << 0))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4b2ce8;
  x[9] = (uint32_t)(0x3180ULL);
  x[11] = 0x4b2838ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90f91cUL) + (x[8] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[19] = x[0];
  x[24] = x[0] + x[9];
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90f91cUL);
  switch (x[11]) { case 0x4b2838ULL: goto L_4b2838; case 0x4b286cULL: goto L_4b286c; case 0x4b290cULL: goto L_4b290c; case 0x4b292cULL: goto L_4b292c; case 0x4b2ae4ULL: goto L_4b2ae4; case 0x4b2b9cULL: goto L_4b2b9c; case 0x4b2cccULL: goto L_4b2ccc; default: abort(); }  // jump table
L_4b2838:;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2860;
  x[8] = (uint32_t)(0x38ULL);
  x[9] = (uint32_t)(0xb8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 4); }
L_4b2860:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (175))), &t, 1); }
  goto L_4b28f4;
L_4b286c:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2898;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f8e0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xcULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
L_4b2898:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b28c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f8e8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x45ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
L_4b28c4:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b28f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f8f0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x49ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
L_4b28f0:;
  x[0] = (uint32_t)(0ULL);
L_4b28f4:;
  x[8] = (uint32_t)(0x8ULL);
L_4b28f8:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
L_4b28fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (172))), 1); x[8] = (uint64_t)t; }
L_4b2900:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (172))), &t, 1); }
  goto L_4b2d0c;
L_4b290c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b2ce8;
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (175))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  goto L_4b28fc;
L_4b292c:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2958;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f8d0UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x1aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
L_4b2958:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2988;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90f8d8UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x46ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (12))), &t, 8); }
L_4b2988:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5af8UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3182ULL);
  x[22] = 0ULL;
  x[23] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0x70ULL);
  x[26] = (uint32_t)(0x60000ULL);
  x[27] = (uint32_t)(0x50ULL);
  x[24] = x[19] + x[8];
  x[28] = (uint32_t)(0xb0ULL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0x90f94cUL);
  goto L_4b29f4;
L_4b29bc:;
  x[8] = x[24] + x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (-2))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = 0xffffffffffffffffULL;
  x[0] = x[20];
  x[2] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b2d2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4b2d2c
  x[22] = x[22] + (4);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[25] = (uint32_t)((uint32_t)x[25] + (24));
  x[26] = (uint32_t)((uint32_t)x[26] + (98304));
  x[27] = (uint32_t)((uint32_t)x[27] + (68));
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0xcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (256);
  if (fz) goto L_4b2cf0;
L_4b29f4:;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2a28;
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (44))), &t, 4); }
  x[8] = x[24] + x[22];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (48))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (52))), &t, 4); }
L_4b2a28:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2a50;
  x[8] = (uint32_t)((uint32_t)x[23] + (27));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  x[8] = (uint32_t)(0x110000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
L_4b2a50:;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2a80;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x47ULL);
  x[8] = (uint32_t)((fz) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (91))), &t, 1); }
  x[8] = (uint32_t)(0x150000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
L_4b2a80:;
  x[0] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b2aa8;
  x[8] = (uint32_t)(0xc000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x190000ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
L_4b2aa8:;
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b9b24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp8CharMakeEiiii
  if (x[0] == 0) goto L_4b29bc;
  x[8] = (uint32_t)(0x110ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[0] + (12))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0f20UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[22] << 0))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (44))), &t, 4); }
  x[8] = (uint32_t)(0xf8ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (48))), &t, 4); }
  goto L_4b29bc;
L_4b2ae4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b2ce8;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x40ULL);
  x[20] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b0c28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp11SoundEffectEii
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1fULL);
  x[0] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12752))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12764))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12756))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12768))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1fULL);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (12760))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] << 16);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | (((uint32_t)x[8] << 16) & 0xffff0000ULL));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 5));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12772))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (172))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[24] + (175))), &t, 1); }
  goto L_4b2900;
L_4b2b9c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12764))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12752))), 4); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)(0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12752))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5af8UL)), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[4] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[10]);
  x[1] = 0xffffffffffffffffULL;
  x[0] = x[21];
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90f950UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b2d2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4b2d2c
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2bf8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (12764))), &t, 4); }
L_4b2bf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12768))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12756))), 4); x[9] = (uint64_t)t; }
  x[0] = x[21] + (256);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12756))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[4] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[10]);
  x[1] = 0xffffffffffffffffULL;
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90f950UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b2d2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4b2d2c
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2c48;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (12768))), &t, 4); }
L_4b2c48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12772))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12760))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffULL);
  x[0] = x[21] + (512);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12760))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[23] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[4] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[10]);
  x[1] = 0xffffffffffffffffULL;
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x90f950UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4b2d2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4b2d2c
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (10))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2c9c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (12772))), &t, 4); }
L_4b2c9c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2ce8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2d0c;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4b2d0c;
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x10ULL);
  goto L_4b28f8;
L_4b2ccc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4bb838UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7GodCamp15CtrlInput_MsgGoEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4b2ce8;
  x[8] = (uint32_t)(0x3ULL);
  x[0] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (172))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (175))), &t, 1); }
  goto L_4b2d0c;
L_4b2ce8:;
  x[0] = (uint32_t)(0ULL);
  goto L_4b2d0c;
L_4b2cf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12812))), &t, 4); }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (172))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (172))), &t, 1); }
L_4b2d0c:;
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4b27e4(0x4b27e4UL, (void *)&asm_4b27e4);
