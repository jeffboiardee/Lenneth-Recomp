#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp14ItemUseMainOutEv @ 0x41682c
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

static lift_x01 asm_41682c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fb8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1400UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416890;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[28]), &t, 1); }
L_416890:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4168a4;
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[28]), &t, 1); }
L_4168a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4168b8;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 1); }
L_4168b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (17))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  x[9] = (uint32_t)(0x124ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x120000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 4); }
  if (x[8] == 0) goto L_416914;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_416914;
  x[8] = (uint32_t)(0x57ULL);
  x[0] = sp + (16);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)(0x198ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
L_416914:;
  x[8] = (uint32_t)(0x58ULL);
  x[0] = sp + (16);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac52e8UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_416b40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  x[9] = (uint32_t)(0x3eULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  x[22] = (uint32_t)((uint32_t)x[8] + (62));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416b40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0xffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416b40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3eULL);
  x[25] = (uint32_t)(0x20ULL);
  x[24] = (uint32_t)(0xe4ULL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
L_4169c8:;
  x[10] = (uint32_t)((uint32_t)x[22] + (-40));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_416b20;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[1] + (2000));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (20))), &t, 4); }
  if (fz) goto L_416a7c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416ab4;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[10] = (uint64_t)t; }
  x[8] = 0xffffffffffffffffULL;
L_416a1c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  x[8] = x[8] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416a34;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416a1c;
L_416a34:;
  x[9] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416ad4;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416abc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416a9c;
  if ((uint32_t)x[9] != 0) goto L_416ad4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_416ab4;
  goto L_416ad4;
L_416a7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[1] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x6ULL);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(~0ULL));
  goto L_416ad8;
L_416a9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (4);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_416ad4;
L_416ab4:;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_416ad8;
L_416abc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (6);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_416ab4;
L_416ad4:;
  x[21] = (uint32_t)(0x6ULL);
L_416ad8:;
  x[0] = sp + (16);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[2] = x[19];
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2746))), 1); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[0] = sp + (16);
  x[1] = x[20];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[9] = (uint64_t)t; }
L_416b20:;
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27] + (2)), 2); x[8] = (uint64_t)t; }
  x[27] = x[27] + (2);
  x[22] = (uint32_t)((uint32_t)x[22] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416b40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4169c8;
L_416b40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  x[9] = (uint32_t)(0x3eULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  x[22] = (uint32_t)((uint32_t)x[8] + (62));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416d18;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0xffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416d18;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3eULL);
  x[25] = (uint32_t)(0x130ULL);
  x[24] = (uint32_t)(0x1f4ULL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
L_416ba0:;
  x[10] = (uint32_t)((uint32_t)x[22] + (-40));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_416cf8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[1] + (2000));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (20))), &t, 4); }
  if (fz) goto L_416c54;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416c8c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[10] = (uint64_t)t; }
  x[8] = 0xffffffffffffffffULL;
L_416bf4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  x[8] = x[8] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416c0c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416bf4;
L_416c0c:;
  x[9] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416cac;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416c94;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416c74;
  if ((uint32_t)x[9] != 0) goto L_416cac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_416c8c;
  goto L_416cac;
L_416c54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[1] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x6ULL);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(~0ULL));
  goto L_416cb0;
L_416c74:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (4);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_416cac;
L_416c8c:;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
  goto L_416cb0;
L_416c94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (6);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_416c8c;
L_416cac:;
  x[21] = (uint32_t)(0x6ULL);
L_416cb0:;
  x[0] = sp + (16);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[2] = x[19];
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2746))), 1); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[0] = sp + (16);
  x[1] = x[20];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[9] = (uint64_t)t; }
L_416cf8:;
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27] + (2)), 2); x[8] = (uint64_t)t; }
  x[27] = x[27] + (2);
  x[22] = (uint32_t)((uint32_t)x[22] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416d18;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416ba0;
L_416d18:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_416ed0;
L_416d28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_416dd0;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_416dd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x20ULL);
  x[10] = (uint32_t)(0x16ULL);
  x[11] = (uint32_t)(0x1d0ULL);
  x[21] = x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x240000ULL);
  x[19] = (uint32_t)(0x7ULL);
  x[0] = sp + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x111ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (17))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x21ULL);
  x[10] = (uint32_t)(0x15ULL);
  x[11] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x240000ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[0] = sp + (16);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((sp + (17))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
L_416dd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4171a0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4170ac;
  if ((uint32_t)x[8] != 0) goto L_417780;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-143));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_416e8c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff48UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x134ULL);
  x[9] = (uint32_t)(0xfffeULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x520000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  x[0] = sp + (16);
  x[9] = (uint32_t)((uint32_t)x[10] + (2000));
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (17))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x111ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  x[0] = sp + (16);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5740UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
L_416e8c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416eac;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac36a0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
L_416eac:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x96ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_417780;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac37a8UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  goto L_417780;
L_416ed0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  x[9] = (uint32_t)(0x3eULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  x[22] = (uint32_t)((uint32_t)x[8] + (62));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416d28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0xffffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416d28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3eULL);
  x[25] = (uint32_t)(0x240ULL);
  x[24] = (uint32_t)(0x304ULL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
L_416f30:;
  x[10] = (uint32_t)((uint32_t)x[22] + (-40));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_417088;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[1] + (2000));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (20))), &t, 4); }
  if (fz) goto L_416fe4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41703c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[10] = (uint64_t)t; }
  x[8] = 0xffffffffffffffffULL;
L_416f84:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  x[8] = x[8] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_416f9c;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416f84;
L_416f9c:;
  x[9] = (uint32_t)((uint32_t)x[11] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41701c;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417024;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417004;
  if ((uint32_t)x[9] != 0) goto L_41701c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_41703c;
  goto L_41701c;
L_416fe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[1] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x6ULL);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(~0ULL));
  goto L_417040;
L_417004:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (4);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_41703c;
L_41701c:;
  x[21] = (uint32_t)(0x6ULL);
  goto L_417040;
L_417024:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  x[8] = x[8] + (6);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_41701c;
L_41703c:;
  x[21] = (uint32_t)(0xffffffffffffffffULL);
L_417040:;
  x[0] = sp + (16);
  x[2] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[2] = x[19];
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2746))), 1); x[3] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[21]));
  x[0] = sp + (16);
  x[1] = x[20];
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (30))), 2); x[9] = (uint64_t)t; }
L_417088:;
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27] + (2)), 2); x[8] = (uint64_t)t; }
  x[27] = x[27] + (2);
  x[22] = (uint32_t)((uint32_t)x[22] + (16));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xe7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_416d28;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_416f30;
  goto L_416d28;
L_4170ac:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_417294;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c88UL)), 8); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4170ec;
  x[10] = 0x148ULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0x1480000ULL;
  x[9] = x[8] << 4;
  x[10] = (x[10] & ~0xffff00000000ULL) | 0x13a00000000ULL;
  x[9] = x[10] >> (x[9] & 63);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 2); }
L_4170ec:;
  x[8] = (uint32_t)((uint32_t)x[8] + (323));
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b98UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[8] = (uint64_t)t; }
  x[9] = 0xffffffffffffffffULL;
  x[11] = x[8];
L_41714c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[11] + (8);
  x[9] = x[9] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417164;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41714c;
L_417164:;
  x[11] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[10] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41738c;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[11] = (uint64_t)t; }
  x[9] = x[9] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417534;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417540;
  if ((uint32_t)x[11] != 0) goto L_41738c;
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (2);
  goto L_417548;
L_4171a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-32));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4173d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b98UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[19] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0ac8UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902870UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (28))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[8] = (uint32_t)(0xb4ULL);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (30))), &t, 2); }
  if (fz) goto L_4173a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[19] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  goto L_4173d0;
L_417294:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_417780;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1620UL)), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0xfffffffffffffff0ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b98UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902880UL)), 8); v[0] = (u128)t; }
  x[0] = sp + (16);
  x[8] = x[10] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[11] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[2] = (uint32_t)(0ULL);
  x[9] = x[10] + (x[11] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[22] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (28))), &t, 8); }
  x[19] = x[22] << 1;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  x[8] = x[8] + x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (2000));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = 0xffffffffffffffffULL;
  x[8] = x[8] + x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3468UL)), 8); x[8] = (uint64_t)t; }
  x[11] = x[8];
L_417338:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = x[11] + (8);
  x[9] = x[9] + (1);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_417350;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_417338;
L_417350:;
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[11] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41752c;
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48becUL)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] & 0xffffffffULL;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4175dc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4175e8;
  if ((uint32_t)x[10] != 0) goto L_41752c;
  x[8] = x[8] + (x[9] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  goto L_4175f0;
L_41738c:;
  x[8] = (uint32_t)(0x130ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xc40000ULL);
  x[9] = (uint32_t)(0x7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  goto L_417584;
L_4173a8:;
  x[8] = (uint32_t)(0x180ULL);
  x[9] = (uint32_t)(0x114ULL);
  x[0] = sp + (16);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
L_4173d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint64_t)t; }
L_4173d4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_417780;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_417780;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3b98UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e7e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18SearchActionBufferEPFvP10ACTIONDATAE
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (48))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fd0UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = x[9] + (x[8] << 4);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[10] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = x[9] + (x[10] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 1))), 2); x[19] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1510UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902878UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[21] = x[19] << 1;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (17))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (28))), &t, 8); }
  x[8] = x[8] + x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[9] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (2000));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x68ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x8a0000ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x160ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x8a0000ULL);
  x[8] = x[8] + x[21];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (3036))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[2] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 4); }
  x[8] = x[10] + (x[8] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[3] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  x[0] = sp + (16);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x170ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x9a0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (3036))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21] * (uint32_t)x[9]);
  goto L_417764;
L_41752c:;
  x[8] = (uint32_t)(0ULL);
  goto L_4175f0;
L_417534:;
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (6);
  goto L_417548;
L_417540:;
  x[8] = x[8] + (x[9] << 3);
  x[8] = x[8] + (4);
L_417548:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x130ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xc40000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  x[8] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (17))), &t, 1); }
  if ((uint32_t)x[1] == 0) goto L_417584;
  x[8] = (uint32_t)((uint32_t)x[1] + (2000));
  x[0] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  goto L_4175a4;
L_417584:;
  x[8] = (uint32_t)(0x1002ULL);
  x[0] = sp + (16);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
L_4175a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902888UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (28))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp + (16);
  x[3] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  goto L_41777c;
L_4175dc:;
  x[8] = x[8] + (x[9] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  goto L_4175f0;
L_4175e8:;
  x[8] = x[8] + (x[9] << 3);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[8] = (uint64_t)t; }
L_4175f0:;
  x[19] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)(0x42ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (30))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[19] + (2000));
  x[0] = sp + (16);
  x[1] = (uint32_t)((uint32_t)x[19]);
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41192cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp11ItemNameOutEP14windowdata_tagii
  x[8] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x520000ULL);
  x[9] = (uint32_t)(0x1c0ULL);
  x[10] = (uint32_t)((uint32_t)x[19] + (3000));
  x[0] = sp + (16);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (34))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bdcUL)), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x70ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x9a0000ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (34))), &t, 2); }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc48000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x15aULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (28))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (3036))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = x[8] + x[22];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2746))), 1); x[8] = (uint64_t)t; }
  x[2] = x[20];
  x[3] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  x[0] = sp + (16);
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = 0ULL;
  x[10] = x[9] + (2746);
L_4176d0:;
  x[11] = x[10] + (x[8] << 1);
  x[11] = x[11] + (-1224);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4176f8;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x264ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4176d0;
  x[8] = (uint32_t)(0ULL);
  goto L_417708;
L_4176f8:;
  x[9] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2746))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x264ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[9]));
L_417708:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (3036))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xaaULL);
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (30))), &t, 2); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = sp + (16);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (3036))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc48bf0UL)), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x170ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xba0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (28))), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
L_417764:;
  x[2] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4177b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4177b8
  x[0] = sp + (16);
  x[1] = x[20];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
L_41777c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
L_417780:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4177b4;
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
L_4177b4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_41682c(0x41682cUL, (void *)&asm_41682c);
