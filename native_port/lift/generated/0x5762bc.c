#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12LastDataSaveEv @ 0x4762bc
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

static lift_x01 asm_4762bc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x4000ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)(0x288ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (440))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (440))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x20e4ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (2248))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (440))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x1229ULL);
  x[2] = (uint32_t)(0x180ULL);
  x[11] = x[19] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (105))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[12] << 0))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (107))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[11] + (2))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (344))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2248))), 8); x[0] = (uint64_t)t; }
  x[21] = x[19] + (2214);
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (348))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[10] = (uint64_t)t; }
  x[11] = x[8] + (388);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 4); x[10] = (uint64_t)t; }
  x[1] = x[9] + (108);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (32))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (328))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1290))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (330))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (334))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1294))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (336))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1296))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (338))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1298))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (340))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1300))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (342))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1514))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2256))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2248))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0x108ULL);
  x[0] = x[8] + (384);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[1] = x[9] + (1);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[20] = (uint64_t)t; }
  x[0] = x[19] + (378);
  x[2] = (uint32_t)(0x4c8ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1479))), 1); x[8] = (uint64_t)t; }
  x[9] = x[20] + (372);
  x[1] = x[20] + (1522);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2257))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (1462))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (376))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  x[8] = x[20] + (388);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (16))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[20] + (412);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (64))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  x[9] = x[20] + (1488);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (48))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1480))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1484))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (4))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (1488))), 16); v[1] = (u128)t; }
  x[8] = x[19] + (2222);
  x[9] = (uint32_t)(0x122aULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1516))), 1); x[8] = (uint64_t)t; }
  x[9] = x[20] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2258))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1513))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2259))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1517))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1518))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2261))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1519))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2262))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1520))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2263))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2264))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2265))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2266))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[19] + (1602);
  x[1] = x[20] + (2746);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[20] + (1302);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[19] + (344);
  x[0] = x[19] + (2272);
  x[1] = x[20] + (3358);
  x[2] = (uint32_t)(0x500ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[9] = (uint32_t)(0x121eULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (x[9] << 0))), 4); x[13] = (uint64_t)t; }
  x[11] = (uint32_t)(0x12eeULL);
  x[11] = x[20] + x[11];
  x[10] = x[19] + (3556);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (3552))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[11]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[11]) + 16), 16); v[3] = (u128)t; }
  x[14] = x[20] + (1020);
  x[12] = x[19] + (72);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[14]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[14]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (32))) + 16), 16); v[3] = (u128)t; }
  x[9] = (uint32_t)(0x5f90ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (72))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[19] + (88))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[19] + (104))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[19] + (120))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (64))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (64))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (96))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (96))) + 16), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(0x851fULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (136))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[19] + (184))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[19] + (168))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[19] + (152))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (128))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (128))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (160))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (160))) + 16), 16); v[2] = (u128)t; }
  x[8] = 0ULL;
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (200))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[19] + (248))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[19] + (232))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[19] + (216))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[14] + (192))) + 16), 16); v[3] = (u128)t; }
  x[11] = x[19] + (3808);
  x[13] = (uint32_t)(0x19ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[12] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[12] + (192))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)(0xc8ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x51eb0000ULL);
  x[16] = (uint32_t)(0x1eULL);
  goto L_476788;
L_4765a0:;
  x[17] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[16]);
  x[17] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[17] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[1] = x[17] >> 63;
  x[17] = (uint64_t)((int64_t)x[17] >> 37);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  x[0] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[0]);
L_4765b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[0] : (uint64_t)((uint32_t)x[9]));
  x[17] = x[12] + x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-184))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (16))), 4); x[0] = (uint64_t)t; }
  x[8] = x[8] + (236);
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-180))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (204))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-176))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-172))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (10))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-170))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (12))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-168))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (14))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-166))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (20))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-164))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (22))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-162))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (24))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-160))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (26))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-158))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (28))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-156))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (30))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-154))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-152))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (34))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-150))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (36))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-148))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (38))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-146))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (208))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-144))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (210))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-142))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (212))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-138))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-136))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (160))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-135))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (161))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-134))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (162))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-133))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (163))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-132))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (164))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-131))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (165))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-130))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (166))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-129))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (167))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-128))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (168))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-127))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (169))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-126))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (156))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (48))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (49))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xfffffff0ULL) | (((uint32_t)x[1] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-125))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (50))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (51))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xfffffff0ULL) | (((uint32_t)x[1] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-124))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (52))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (53))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xfffffff0ULL) | (((uint32_t)x[1] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-123))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (54))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (55))), 1); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xfffffff0ULL) | (((uint32_t)x[1] << 4) & 0xfffffff0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-122))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (87))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (72))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (56))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (-90))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (-105))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11] + (-121))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (134))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (119))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (103))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (-43))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11] + (-58))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11] + (-74))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (150))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-27))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (159))), 1); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (157))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-21))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[11] + (-23))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (155))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-20))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (214))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-140))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (216))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-19))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (217))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[11] + (-18))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (218))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)(x[11]), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[17] + (219))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (-17))), &t, 16); }
  x[11] = x[11] + (192);
  if (fz) goto L_4767f8;
L_476788:;
  x[17] = x[12] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (4))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[11] + (-188))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[17] = (uint64_t)t; }
  x[2] = x[17] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (4))), 4); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (30))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[2] + (132))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3] * (uint32_t)x[14]);
  if (fz) goto L_4767c0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 2); x[2] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x34ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4767dc;
L_4767c0:;
  x[2] = (uint32_t)((uint32_t)x[0] << 4);
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[0]);
  x[2] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[2] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[3] = x[2] >> 63;
  x[2] = (uint64_t)((int64_t)x[2] >> 37);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[3]);
  x[0] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[0]);
L_4767dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4765a0;
  x[17] = x[17] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (32))), 2); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4765a0;
  goto L_4765b8;
L_4767f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4762bc(0x4762bcUL, (void *)&asm_4762bc);
