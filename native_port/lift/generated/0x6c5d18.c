#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5c5d18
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

static lift_x01 asm_5c5d18(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (48))), &t, 8); }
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
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c6144;
  x[10] = 0x5c5d80ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919ca0UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919ca0UL);
  switch (x[10]) { case 0x5c5d80ULL: goto L_5c5d80; case 0x5c5e04ULL: goto L_5c5e04; case 0x5c5f2cULL: goto L_5c5f2c; case 0x5c5f60ULL: goto L_5c5f60; case 0x5c610cULL: goto L_5c610c; case 0x5c6168ULL: goto L_5c6168; default: abort(); }  // jump table
L_5c5d80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xcULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5c61d0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5c61d0
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x518ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfff8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x5c62f4ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
  x[9] = 0x5c62f4ULL;
  goto L_5c6100;
L_5c5e04:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c5e54;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5c5e30;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5c5e30:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5c5e54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1997))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xfffffffffffffff0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  x[1] = (uint32_t)((uint32_t)x[8] + (16));
  x[0] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[21] = (uint32_t)((uint32_t)x[9] >> 1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[21] + 1) : (uint64_t)(uint32_t)x[21]);
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(-((uint32_t)x[8] >> 1));
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xa0ULL);
  x[1] = (uint32_t)(0x280ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[20] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c6188;
  x[21] = x[0];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x5c6874ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  x[0] = (uint32_t)(0x28ULL);
  x[23] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[27]);
  x[22] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[26]);
  x[8] = 0x5c6874ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (52))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[1] = (uint32_t)((uint32_t)x[0] + (100));
  x[0] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[22] << 8);
  x[10] = (uint32_t)((uint32_t)x[23] << 8);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[8] = x[8] + (20);
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[21] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (32))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[21] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[21] + (48))), &t, 4); }
  goto L_5c6188;
L_5c5f2c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c6188;
  x[1] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  goto L_5c6100;
L_5c5f60:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c6188;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2058))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x16cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_5c5f8c;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x27ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c61c4;
L_5c5f8c:;
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  x[0] = (uint32_t)(0x133ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  x[8] = (uint32_t)(0xe00ULL);
  x[9] = (uint32_t)(0xaULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[0]) : 0);
  x[10] = (uint32_t)(0xfffcULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0] * (uint32_t)x[9]);
  x[9] = (uint32_t)(0xc00ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xffec0000ULL);
  x[9] = (uint32_t)(((uint32_t)x[0]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[0]) : 0);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (288))), &t, 4); }
  x[10] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (414))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (282))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (284))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1410UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0xfULL);
  x[0] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (436))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[20] + (8))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (226))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[1] = x[20];
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (590))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (314))), &t, 2); }
  x[23] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52bc9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_HitMarkP11CHAR_ACTIONS0_iii
  x[1] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[22] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c609c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x916a30UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[22] + (8));
  x[21] = x[0];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((x[0] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)(((x[0] + (24))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)(0x5c67d8ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[0] + (40))) + 4), &t, 4); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x916000UL);
  x[9] = 0x5c67d8ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu5VSyncEi
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (48))), &t, 4); }
L_5c609c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xa6ULL);
  x[3] = (uint32_t)(0x70ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[1] = (uint32_t)(0x18ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x5c61d0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_5c61d0
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[10] = (uint32_t)(0x201ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x919ca6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_5c60fc;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (2016))), &t, 4); }
L_5c60fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
L_5c6100:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_5c6104:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
  goto L_5c6188;
L_5c610c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c6188;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5c61b8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_5c61bc;
L_5c6144:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_5c6188;
L_5c6168:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5c6188;
  x[8] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 2); }
L_5c6188:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c61cc;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_5c61b8:;
  x[8] = (uint32_t)(0x2ULL);
L_5c61bc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  goto L_5c6104;
L_5c61c4:;
  x[8] = (uint32_t)(0xffULL);
  goto L_5c6104;
L_5c61cc:;
  abort();
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 8); x[22] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[2]);
  x[20] = x[0];
  x[21] = (uint32_t)((uint32_t)x[1]);
  if (x[22] == 0) goto L_5c622c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (9))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c6210;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
L_5c6210:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5c622c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5c62e0;
  x[8] = (uint32_t)((uint32_t)x[21] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[21]));
  x[10] = (uint32_t)(0x80ULL);
  x[23] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[22] = x[0];
  { uint64_t t = (uint64_t)(0x5c634cULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[1] = (uint64_t)(((int64_t)((uint64_t)x[23] << 32)) >> 32) << 5;
  x[0] = (uint32_t)(0x1ULL);
  x[9] = 0x5c634cULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[9] = (uint32_t)(0x10ULL);
  x[8] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)(0x1fULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[22] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[22] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (33))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (38))), &t, 1); }
  if ((uint32_t)x[19] == 0) goto L_5c62ac;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c62c0;
  x[9] = (uint32_t)(0xd0ULL);
  x[8] = (uint32_t)(0x78ULL);
  x[10] = (uint32_t)(0x78ULL);
  goto L_5c62b4;
L_5c62ac:;
  x[9] = (uint32_t)(0x68ULL);
  x[10] = (uint32_t)(0xcULL);
L_5c62b4:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (35))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[22] + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (37))), &t, 1); }
L_5c62c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c62dc;
L_5c62c8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[23] = (uint32_t)x[23];
  x[0] = x[0] + (32);
  if (!fz) goto L_5c62c8;
L_5c62dc:;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[20] + (72))), &t, 8); }
L_5c62e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5c5d18(0x5c5d18UL, (void *)&asm_5c5d18);
