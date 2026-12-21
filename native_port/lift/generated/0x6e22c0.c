#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5e22c0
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

static lift_x01 asm_5e22c0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (72))), &t, 8); }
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
  x[1] = 0ULL;
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5e234c;
  x[10] = 0x5e2314ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91a8d8UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91a8d8UL);
  switch (x[10]) { case 0x5e2314ULL: goto L_5e2314; case 0x5e238cULL: goto L_5e238c; case 0x5e240cULL: goto L_5e240c; case 0x5e2454ULL: goto L_5e2454; case 0x5e2520ULL: goto L_5e2520; case 0x5e26fcULL: goto L_5e26fc; case 0x5e27bcULL: goto L_5e27bc; default: abort(); }  // jump table
L_5e2314:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[10] + (2296))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e2af8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e28f4;
  x[9] = 0ULL;
  x[11] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[17] = (uint32_t)(0ULL);
  goto L_5e2a90;
L_5e234c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5e2b60;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2208))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2211))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2520))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_5e237c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (2016))), &t, 4); }
L_5e237c:;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_5e2b60;
L_5e238c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5e2b60;
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x51eULL);
  x[3] = (uint32_t)(0x46ULL);
  x[0] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x507b0cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_WindowAndMessagessiss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xcULL);
  x[8] = x[8] * x[9];
  x[11] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc538a8UL) + (x[8] << 0))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[8] * x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[8] * x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[8] * x[9];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL);
  goto L_5e26ec;
L_5e240c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_5e2b60;
  x[1] = (uint32_t)(0x32ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x38ULL);
  x[0] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  goto L_5e27b0;
L_5e2454:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0xcULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[9] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[9] = x[9] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc538a8UL) + (x[9] << 0))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc538a8UL) + (x[9] << 0))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[9] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-6));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[10] * x[11];
  { int16_t t = 0; memcpy(&t, (const void *)(x[9] + (2)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x280ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL);
  if ((!fz && fn == fv)) goto L_5e24c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5e24c4:;
  x[11] = (uint32_t)(0xcULL);
  x[8] = x[8] + x[10] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2168))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x5556ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x55550000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2170))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[8] = (uint64_t)t; }
  x[10] = x[9] * x[10];
  x[11] = x[10] >> 63;
  x[10] = x[10] >> 32;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 1);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (256))), &t, 2); }
  goto L_5e2b60;
L_5e2520:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)(0x380ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(0xa0ULL);
  x[9] = (uint32_t)(0x40ULL);
  x[3] = (uint32_t)(0x30ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x20ULL);
  x[7] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  x[21] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x60ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(0x68ULL);
  x[9] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)(0x80ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x3cULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x18ULL);
  x[7] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x6eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(0xffULL);
  x[4] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x12ULL);
  x[7] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x6eULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[4] = (uint32_t)(0x40ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x12ULL);
  x[7] = (uint32_t)(0x4ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  x[10] = (uint32_t)(0x3ULL);
  x[11] = (uint32_t)(0x8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xffULL);
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (2))), &t, 1); }
L_5e26ec:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_5e2b58;
L_5e26fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  x[9] = x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc538a8UL) + (x[9] << 0))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (96));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc538a8UL) + (x[9] << 0))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (160));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL) + x[9] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc538a8UL);
  if ((fn != fv)) goto L_5e2770;
  x[9] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcULL);
  x[10] = x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 2); x[10] = (uint64_t)t; }
L_5e2770:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2168))), &t, 2); }
  x[10] = (uint32_t)(0xcULL);
  x[10] = x[8] + x[9] * x[10];
  { int16_t t = 0; memcpy(&t, (const void *)(x[10] + (2)), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e27a0;
  x[9] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xcULL);
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[9] = (uint64_t)t; }
L_5e27a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2170))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5e2b60;
L_5e27b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  goto L_5e2b58;
L_5e27bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e28bc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5e28bc;
  x[21] = x[0];
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x480ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (9))), &t, 1); }
  x[8] = (uint32_t)(0x10ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[21] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((x[21] + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0x5e2d08ULL); memcpy((void *)(x[21]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91a388UL)), 8); v[8] = (u128)t; }
  x[20] = x[0];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (36))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (36))) + 4), &t, 4); }
  x[21] = (uint32_t)(0xfULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91a000UL);
L_5e2830:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[20]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x6ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20] + (8)), &t, 8); }
  x[20] = x[20] + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffb0ULL);
  x[1] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x50ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (40))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x64ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (-7))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((x[20] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[22] = (uint32_t)((uint32_t)x[22] + (6));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (64);
  if (!fz) goto L_5e2830;
L_5e28bc:;
  x[1] = (uint32_t)(0x64ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0x6eULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x80ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2170))), &t, 2); }
  goto L_5e2b58;
L_5e28f4:;
  x[9] = x[8] & 0xfffffffffffffffeULL;
  x[11] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[15] = (uint32_t)(0ULL);
  x[16] = (uint32_t)(0ULL);
  x[17] = (uint32_t)(0ULL);
  x[0] = (uint32_t)(0ULL);
  x[1] = x[10] + (1736);
  x[2] = x[9];
  goto L_5e29c8;
L_5e2924:;
  x[6] = (uint32_t)((uint32_t)x[20] & 0xffffULL);
  x[5] = (uint32_t)((uint32_t)x[5] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[25]);
  x[6] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[25] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[5] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[26] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[6] = (uint32_t)((uint32_t)x[27] & (uint32_t)x[6]);
  x[27] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[25] | (uint32_t)x[4]);
  x[4] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[4] = (uint32_t)((uint32_t)x[26] | (uint32_t)x[4]);
  x[5] = (uint32_t)((uint32_t)x[27] & (uint32_t)x[5]);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[6]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[5]);
  x[4] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[22]));
  x[5] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[23]));
  x[6] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[20]));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[4]);
  x[3] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[7]));
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[5]);
  x[4] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[5] = (uint32_t)((!fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[24]));
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[6]);
  { uint64_t a = (uint64_t)(x[2]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[2] = (uint64_t)r; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3]);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[4]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[5]);
  x[1] = x[1] + (16);
  if (fz) goto L_5e2a78;
L_5e29c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (-8))) + 0), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[1] + (-8))) + 8), 8); x[6] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[7] + (2016))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[6] + (2016))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e29e0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (4))), 2); x[5] = (uint64_t)t; }
L_5e29e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e29ec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (4))), 2); x[20] = (uint64_t)t; }
L_5e29ec:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[5] & 0xffffULL);
  x[23] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((uint32_t)x[20] & 0xffffULL);
  x[24] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[22] = (uint32_t)((uint32_t)x[21] & (uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = (uint32_t)((uint32_t)x[25] & (uint32_t)x[23]);
  if (!fz) goto L_5e2a5c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (254))), 2); x[21] = (uint64_t)t; }
  if ((uint32_t)x[24] != 0) goto L_5e2a60;
L_5e2a2c:;
  if ((uint32_t)x[22] == 0) goto L_5e2a68;
L_5e2a30:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (256))), 2); x[26] = (uint64_t)t; }
  if ((uint32_t)x[24] != 0) goto L_5e2a6c;
L_5e2a38:;
  if ((uint32_t)x[22] == 0) goto L_5e2a40;
L_5e2a3c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (258))), 2); x[25] = (uint64_t)t; }
L_5e2a40:;
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  x[7] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  if ((uint32_t)x[24] == 0) goto L_5e2924;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (258))), 2); x[26] = (uint64_t)t; }
  goto L_5e2924;
L_5e2a5c:;
  if ((uint32_t)x[24] == 0) goto L_5e2a2c;
L_5e2a60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (254))), 2); x[23] = (uint64_t)t; }
  if ((uint32_t)x[22] != 0) goto L_5e2a30;
L_5e2a68:;
  if ((uint32_t)x[24] == 0) goto L_5e2a38;
L_5e2a6c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (256))), 2); x[27] = (uint64_t)t; }
  if ((uint32_t)x[22] != 0) goto L_5e2a3c;
  goto L_5e2a40;
L_5e2a78:;
  x[17] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[17]);
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  if (fz) goto L_5e2ae0;
L_5e2a90:;
  x[10] = x[10] + (1728);
  goto L_5e2aa4;
L_5e2a98:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5e2ae0;
L_5e2aa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (2016))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e2a98;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e2a98;
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (254))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (256))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (258))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[16]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  goto L_5e2a98;
L_5e2ae0:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5e2af8;
  x[8] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[17] / (int32_t)(uint32_t)x[11]) : 0);
  x[9] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[11]) : 0);
  x[10] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[11]) : 0);
  goto L_5e2b04;
L_5e2af8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[10] = (uint64_t)t; }
L_5e2b04:;
  x[1] = (uint32_t)(0x7ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (274))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (276))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[2] = (uint32_t)(0x80ULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x526b20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_KemuriObjectP11CHAR_ACTIONiii
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = 0ULL;
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5247a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MoveParameterP11CHAR_ACTIONiiPN8xpLibgte7SVECTOREi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2268))), &t, 1); }
L_5e2b58:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_5e2b60:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); v[8] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5e22c0(0x5e22c0UL, (void *)&asm_5e22c0);
