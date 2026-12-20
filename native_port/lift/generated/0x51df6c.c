#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp14CampPartyArrowEv @ 0x41df6c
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

static lift_x01 asm_41df6c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41eae0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x43ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_41dfbc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_41eae0;
L_41dfbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff48UL)), 8); x[27] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac07e0UL)), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + x[8] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2772))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2768))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2770))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2774))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] >> 15));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[24] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] >> 15));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[22] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5b98UL)), 8); x[25] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((sp + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d0UL)), 8); x[26] = (uint64_t)t; }
  if (!fz) goto L_41e07c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  x[12] = (uint32_t)(0xcULL);
  x[8] = x[26] + x[8] * x[11];
  x[9] = x[9] + x[10] * x[11];
  x[8] = x[8] + x[10] * x[12];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2768))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2772))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2770))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2774))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] >> 15));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] >> 15));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 1));
  x[9] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[9] >> 1));
  x[21] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[20] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (18))), &t, 2); }
  goto L_41e0b4;
L_41e07c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac45e8UL)), 8); x[10] = (uint64_t)t; }
  x[21] = (uint32_t)(0x110ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 1))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] << 4);
  x[22] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[20] = (uint32_t)((uint32_t)x[8] + (123));
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((sp + (26))), &t, 2); }
L_41e0b4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2cULL);
  x[19] = x[0];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  x[9] = x[9] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x3fULL);
  x[9] = (uint32_t)((uint32_t)x[8] ^ 0x3fULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x7fc4ULL);
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)(0xffffffffffffff80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[8] << 1));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[9] >> 6) & 0xfULL));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x108ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  if ((fn != fv)) goto L_41e2dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc000ULL);
  x[11] = (uint32_t)(0xc00cULL);
  x[10] = (uint32_t)(0xd000ULL);
  x[13] = (uint32_t)(0xd00cULL);
  x[12] = (uint32_t)((uint32_t)x[24] + (24));
  x[14] = (uint32_t)((uint32_t)x[22] + (-8));
  x[15] = (uint32_t)((uint32_t)x[24] + (36));
  x[16] = (uint32_t)((uint32_t)x[22] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[9] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[9]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[16] = (uint64_t)t; }
  x[9] = x[15] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (520))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)((uint32_t)x[21] + (16));
  x[9] = (x[9] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[17]), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[17] = (uint64_t)(int64_t)t; }
  x[14] = x[15] + x[9] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (520))), 8); x[9] = (uint64_t)t; }
  x[16] = (uint32_t)(0x20ULL);
  x[12] = x[12] + x[17];
  x[17] = x[10];
  x[17] = (x[17] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[14] + (520))), &t, 8); }
  x[17] = x[10] + (48);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[8]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (1480))), 1); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (25))), &t, 1); }
  x[9] = (uint32_t)(0xd0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (41))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[20] + (-8));
  x[15] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (22))), &t, 2); }
  x[9] = (uint32_t)(0x18ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[1] = (uint32_t)((uint32_t)x[20] + (9));
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[16]));
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[0]));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (24))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[2] = (u128)t; }
  x[15] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[20] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (48))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (520))), 8); x[12] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (520))), 8); x[16] = (uint64_t)t; }
  x[12] = x[10] + (96);
  x[9] = x[14] + (520);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[14] + (520))), &t, 8); }
  if (!fz) goto L_41e33c;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (26))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[11] = (uint64_t)t; }
  goto L_41e56c;
L_41e2dc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  x[10] = (uint32_t)(0xcULL);
  x[11] = x[26] + x[8] * x[11];
  x[10] = x[11] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[12]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (26))), &t, 2); }
  x[11] = x[10] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1480))), 1); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  if ((uint32_t)x[11] == 0) goto L_41e334;
  x[10] = x[10] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1480))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_41e65c;
L_41e334:;
  x[10] = (uint32_t)(0ULL);
  goto L_41e660;
L_41e33c:;
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (16))), &t, 2); }
  x[11] = (uint32_t)(0xc010ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (32))), &t, 2); }
  x[13] = (uint32_t)(0xd010ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (24))), &t, 2); }
  x[11] = (uint32_t)(0xf6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 2); }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  x[11] = (uint32_t)(0x107ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[22] + (-3));
  x[14] = (uint32_t)((uint32_t)x[22] + (5));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[20] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0x5ULL);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)(0xfffffffffffffffdULL);
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (30))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  x[14] = x[10] + (144);
  x[15] = (uint32_t)(0x106ULL);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[12]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (96))), 8); x[13] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0xfaULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[8]), &t, 8); }
  x[12] = (x[12] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[11] + (-4));
  x[13] = (uint32_t)((uint32_t)x[11] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (26))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_41e438;
  x[12] = (uint32_t)(0xe118ULL);
  x[15] = (uint32_t)(0xe124ULL);
  x[16] = (uint32_t)(0xea18ULL);
  x[17] = (uint32_t)(0xea24ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (40))), &t, 2); }
  goto L_41e470;
L_41e438:;
  x[12] = (uint32_t)(0xe124ULL);
  x[15] = (uint32_t)(0xe130ULL);
  x[16] = (uint32_t)(0xea24ULL);
  x[17] = (uint32_t)(0xea30ULL);
  x[0] = (uint32_t)((uint32_t)x[11] + (-3));
  x[1] = (uint32_t)((uint32_t)x[11] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (38))), &t, 2); }
L_41e470:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  x[16] = (uint32_t)(0xfbULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[14] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[14]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (144))), 8); x[15] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (144))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  x[15] = x[10] + (192);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[8]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  x[12] = (uint32_t)((uint32_t)x[13] + (-4));
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[9]), &t, 8); }
  x[14] = (uint32_t)(0x107ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (22))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[13] + (5));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (38))), &t, 2); }
  if ((fz || fn != fv)) goto L_41e518;
  x[12] = (uint32_t)(0xe100ULL);
  x[14] = (uint32_t)(0xe10cULL);
  x[16] = (uint32_t)(0xea00ULL);
  x[17] = (uint32_t)(0xea0cULL);
  x[0] = (uint32_t)((uint32_t)x[13] + (-3));
  x[1] = (uint32_t)((uint32_t)x[13] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (38))), &t, 2); }
  goto L_41e538;
L_41e518:;
  x[12] = (uint32_t)(0xe10cULL);
  x[14] = (uint32_t)(0xe118ULL);
  x[16] = (uint32_t)(0xea0cULL);
  x[17] = (uint32_t)(0xea18ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (40))), &t, 2); }
L_41e538:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[15] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[15] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[15]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (192))), 8); x[14] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[10] + (192))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[12] = x[10] + (240);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[9]), &t, 8); }
L_41e56c:;
  x[10] = (uint32_t)(0xc00cULL);
  x[14] = (uint32_t)(0xc010ULL);
  x[15] = (uint32_t)(0xd00cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (16))), &t, 2); }
  x[10] = (uint32_t)(0xd010ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (-8));
  x[15] = (uint32_t)(0x100ULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (9));
  x[10] = (uint32_t)((uint32_t)x[10] + (36));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  x[14] = x[12] + (48);
  { u128 t = (u128)(v[1]); memcpy((void *)(x[12]), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (16))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[13] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[13] = x[12];
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[8]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = (uint32_t)((uint32_t)x[11] + (-8));
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[12] + (64))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (48))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[12] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[12] + (96);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[9]), &t, 8); }
  goto L_41eae0;
L_41e65c:;
  x[10] = (uint32_t)(0x17ULL);
L_41e660:;
  x[15] = (uint32_t)(0x30ULL);
  x[14] = (uint32_t)(0xcULL);
  x[8] = x[26] + x[8] * x[15];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (16))), &t, 1); }
  x[11] = (uint32_t)(0xc0ULL);
  x[12] = (uint32_t)(0xc00cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 1); }
  x[10] = (uint32_t)(0xd0ULL);
  x[13] = (uint32_t)(0xd00cULL);
  x[1] = x[8] + x[9] * x[14];
  x[2] = sp + (24);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41ecb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17CampPartyArrowSubEP8POLY_FT4PNS_18partyarrowdata_tagEP14pointshort_tag
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[24] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[26] = (uint64_t)t; }
  x[11] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (32))), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = x[28] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (520))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[11] = x[28] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (520))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[13] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[24]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (520))), &t, 8); }
  x[9] = x[10] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_41e738;
L_41e730:;
  x[10] = (uint32_t)(0ULL);
  goto L_41e748;
L_41e738:;
  x[10] = x[10] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1480))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_41e730;
  x[10] = (uint32_t)(0x17ULL);
L_41e748:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (16))), &t, 1); }
  x[11] = (uint32_t)(0xc0ULL);
  x[12] = (uint32_t)(0xc00cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 1); }
  x[10] = (uint32_t)(0xd0ULL);
  x[13] = (uint32_t)(0xd00cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (33))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac28d0UL)), 8); x[23] = (uint64_t)t; }
  x[22] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0xcULL);
  x[2] = sp + (16);
  x[8] = x[23] + x[8] * x[22];
  x[8] = x[8] + x[9] * x[11];
  x[1] = x[8] + (6);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x41ecb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17CampPartyArrowSubEP8POLY_FT4PNS_18partyarrowdata_tagEP14pointshort_tag
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[2] = (u128)t; }
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (32))), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[8] = x[28] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (520))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[12] = (uint64_t)t; }
  x[9] = x[28] + x[9] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (520))), 8); x[14] = (uint64_t)t; }
  x[13] = x[8];
  x[10] = x[8] + (48);
  x[11] = x[23] + x[11] * x[22];
  x[13] = (x[13] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[9] + (520))), &t, 8); }
  x[13] = (uint32_t)(0xcULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[24]), &t, 8); }
  x[12] = x[11] + x[12] * x[13];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12] + (4)), 1); x[13] = (uint64_t)t; }
  x[12] = x[12] + (4);
  x[9] = x[9] + (520);
  x[11] = x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11] + (6)), 1); x[14] = (uint64_t)t; }
  x[11] = x[11] + (6);
  x[13] = (uint32_t)((uint32_t)x[13] & 0x1ULL);
  x[14] = (uint32_t)((uint32_t)x[14] & 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_41e87c;
  x[11] = (uint32_t)(0xc00cULL);
  x[13] = (uint32_t)(0xd00cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (16))), &t, 2); }
  x[11] = (uint32_t)(0xc010ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (32))), &t, 2); }
  x[13] = (uint32_t)(0xd010ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_41e99c;
  x[11] = (uint32_t)((uint32_t)x[21] + (-9));
  x[21] = (uint32_t)((uint32_t)x[21] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (28))), &t, 2); }
  goto L_41e9bc;
L_41e87c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0xe1ULL);
  x[15] = (uint32_t)(0x24ULL);
  x[17] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[3]));
  x[16] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[21]));
  x[0] = (uint32_t)((uint32_t)x[17] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (22))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[16] + (-5));
  x[16] = (uint32_t)((uint32_t)x[16] + (8));
  x[17] = (uint32_t)((uint32_t)x[17] + (6));
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[19] + (38))), &t, 2); }
  x[17] = (fz) ? (uint64_t)x[12] : (uint64_t)(x[11]);
  x[16] = (fz) ? (uint64_t)x[11] : (uint64_t)(x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[16]), 1); x[16] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (17))), &t, 1); }
  x[13] = (uint32_t)((uint32_t)x[17] & 0x2ULL);
  x[0] = (uint32_t)(0xc30ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0x1ULL) | (((uint32_t)x[16] >> 1) & 0x1ULL));
  x[14] = (uint32_t)(0xeaULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0xc180000ULL);
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x18240000ULL);
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (33))), &t, 1); }
  x[14] = (uint32_t)((uint32_t)x[15] >> ((uint32_t)x[13] & 31));
  x[13] = (uint32_t)((uint32_t)x[0] >> ((uint32_t)x[13] & 31));
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (40))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (32))), 16); v[2] = (u128)t; }
  x[13] = x[8] + (96);
  x[16] = (uint32_t)(0xd010ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10] + (32))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[15] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0xc010ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[24]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  x[10] = (uint32_t)(0xc00cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (16))), &t, 2); }
  x[10] = (uint32_t)(0xd00cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[19] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[19] + (40))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[12]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_41e9f4;
  x[12] = (uint32_t)((uint32_t)x[1] + (-9));
  x[10] = (uint32_t)((uint32_t)x[1] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (20))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[3]);
  x[14] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (28))), &t, 2); }
  goto L_41ea18;
L_41e99c:;
  x[11] = (uint32_t)((uint32_t)x[13] + (-8));
  x[20] = (uint32_t)((uint32_t)x[13] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (28))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[20]);
L_41e9bc:;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[8] = x[8] + (96);
  goto L_41ead4;
L_41e9f4:;
  x[10] = (uint32_t)((uint32_t)x[3] + (-8));
  x[12] = (uint32_t)((uint32_t)x[3] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (28))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[21]);
  x[14] = (uint32_t)((uint32_t)x[12]);
L_41ea18:;
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (96))), 8); x[12] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (96))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[11] = (uint64_t)t; }
  x[10] = x[8] + (144);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[24]), &t, 8); }
  x[13] = (x[13] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[9]), &t, 8); }
  if ((((uint32_t)x[11] >> 0) & 1) != 0) goto L_41ea80;
  x[11] = (uint32_t)((uint32_t)x[21] + (-9));
  x[1] = (uint32_t)((uint32_t)x[21] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (28))), &t, 2); }
  goto L_41eaa0;
L_41ea80:;
  x[11] = (uint32_t)((uint32_t)x[20] + (-8));
  x[20] = (uint32_t)((uint32_t)x[20] + (9));
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (28))), &t, 2); }
  x[3] = (uint32_t)((uint32_t)x[20]);
L_41eaa0:;
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[19] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[19]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (144))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  x[8] = x[8] + (192);
L_41ead4:;
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
L_41eae0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_41df6c(0x41df6cUL, (void *)&asm_41df6c);
