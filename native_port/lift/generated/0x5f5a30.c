#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z25Set_SelctWindowSmartPhonei @ 0x4f5a30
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

static lift_x01 asm_4f5a30(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2018ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[11] = x[10] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4f5a58;
  x[9] = (uint32_t)(0x7ULL);
  goto L_4f5b08;
L_4f5a58:;
  x[12] = (uint32_t)((uint32_t)x[9] + (1));
  x[13] = (uint32_t)(0x78ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  x[11] = x[9] * x[13];
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = x[11] + x[10];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[10] + (8336))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8320))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8304))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8288))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8272))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8256))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8240))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (8224))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2020ULL);
  x[13] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[10] + x[11];
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2021ULL);
  x[10] = x[10] + x[11];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2022ULL);
  x[10] = x[10] + x[11];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2023ULL);
  x[10] = x[10] + x[11];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (x[12] << 0))), &t, 1); }
  if ((fn != fv)) goto L_4f5af8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[10] = x[10] + x[9] * x[11];
  x[11] = (uint32_t)(0x1fa8ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[11] << 0))), &t, 1); }
L_4f5af8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (2))), &t, 2); }
L_4f5b08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1bf8UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x78ULL);
  x[10] = x[10] + x[9] * x[11];
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (8232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[10] = (uint64_t)t; }
  if ((fc && !fz)) goto L_4f5c64;
  x[11] = (uint32_t)((uint32_t)x[0]);
  x[13] = 0x4f5b48ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911d60UL) + (x[11] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[13] + (x[14] << 2);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x911d60UL);
  switch (x[13]) { case 0x4f5b48ULL: goto L_4f5b48; case 0x4f5b64ULL: goto L_4f5b64; case 0x4f5bacULL: goto L_4f5bac; case 0x4f5bf0ULL: goto L_4f5bf0; case 0x4f5c1cULL: goto L_4f5c1c; case 0x4f5c64ULL: goto L_4f5c64; default: abort(); }  // jump table
L_4f5b48:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x78ULL);
  x[11] = x[11] + x[9] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4688UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (8240))), &t, 8); }
  goto L_4f5c64;
L_4f5b64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac19f0UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x78ULL);
  x[12] = x[9] * x[12];
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0540UL)), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8240))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x2052ULL);
  x[11] = x[11] + x[12];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[13] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (104))), &t, 4); }
  goto L_4f5c64;
L_4f5bac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0ca8UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x78ULL);
  x[12] = x[9] * x[12];
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e0UL)), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8240))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x2052ULL);
  x[11] = x[11] + x[12];
  x[12] = (uint32_t)(0x1ULL);
  goto L_4f5c5c;
L_4f5bf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x78ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc520acUL)), &t, 1); }
  x[11] = x[12] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0760UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[11] + (8240))), &t, 8); }
  goto L_4f5c64;
L_4f5c1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4fd8UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x78ULL);
  x[12] = x[9] * x[12];
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8232))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0758UL)), 8); x[13] = (uint64_t)t; }
  x[11] = x[11] + x[12];
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[11] + (8240))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x2052ULL);
  x[11] = x[11] + x[12];
  x[12] = (uint32_t)(0x2ULL);
L_4f5c5c:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (x[13] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (104))), &t, 4); }
L_4f5c64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2dc0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x78ULL);
  x[13] = x[9] * x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x2038ULL);
  x[12] = x[12] + x[13];
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[12] + (x[15] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (18))), 2); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x203aULL);
  x[12] = x[12] + x[13];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (x[14] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x203cULL);
  x[14] = (uint32_t)(0x64ULL);
  x[11] = x[11] + x[13];
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2040ULL);
  x[14] = (uint32_t)(0x4ULL);
  x[11] = x[11] + x[13];
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x204eULL);
  x[14] = (uint32_t)(0x10ULL);
  x[11] = x[11] + x[13];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x204fULL);
  x[11] = x[11] + x[13];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2050ULL);
  x[11] = x[11] + x[13];
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x2051ULL);
  x[14] = (uint32_t)(0x204bULL);
  x[11] = x[11] + x[13];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] + x[13];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[12] << 0))), 1); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (48))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[14] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0x204cULL);
  x[11] = x[11] + x[13];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[12] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2296))), 4); x[12] = (uint64_t)t; }
  if ((fc && !fz)) goto L_4f5da4;
  x[13] = (uint32_t)(0x1ULL);
  x[15] = (uint32_t)((uint32_t)x[13] << ((uint32_t)x[0] & 31));
  x[16] = (uint32_t)(0x13ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)((uint32_t)x[16]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4f5da4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2300))), 4); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0x78ULL);
  x[9] = x[9] * x[16];
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  x[14] = (uint32_t)(0x204dULL);
  x[15] = x[15] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (x[14] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0x2051ULL);
  x[12] = x[12] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (x[14] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (48))), &t, 4); }
  goto L_4f5e2c;
L_4f5da4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x78ULL);
  x[10] = x[10] + x[9] * x[13];
  x[13] = (uint32_t)(0x204dULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[13] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[12] + (2296))), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f5e08;
  x[10] = 0ULL;
L_4f5dcc:;
  x[14] = x[12] + (x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1728))), 8); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4f5df0;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[13]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4f5dcc;
  goto L_4f5e08;
L_4f5df0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x78ULL);
  x[12] = x[12] + x[9] * x[13];
  x[13] = (uint32_t)(0x204bULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (x[13] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[12] = (uint64_t)t; }
L_4f5e08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x78ULL);
  x[8] = x[8] + x[9] * x[10];
  x[9] = (uint32_t)(0x204bULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = x[12] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51fc0UL)), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4f5e2c:;
  x[8] = (uint32_t)(0x23e4ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[12] + (x[8] << 0))), &t, 1); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4f5a30(0x4f5a30UL, (void *)&asm_4f5a30);
