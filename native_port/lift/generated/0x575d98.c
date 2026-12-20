#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field12LastDataLoadEb @ 0x475d98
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

static lift_x01 asm_475d98(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (440))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_476288;
  x[9] = (uint32_t)(0x20e4ULL);
  x[21] = x[22] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1229ULL);
  x[10] = x[8] + x[10];
  x[11] = x[8] + (388);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); v[0] = (u128)t; }
  x[19] = (uint32_t)((uint32_t)x[0]);
  x[2] = (uint32_t)(0x180ULL);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (344))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (4))), 4); v[0] = (u128)t; }
  x[24] = x[22] + (2214);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (348))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (360))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[9] = (uint64_t)t; }
  x[0] = x[10] + (108);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (328))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1288))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (330))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1290))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (334))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1292))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (336))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1294))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (338))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1296))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (340))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1298))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (342))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1300))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2256))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1514))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (2248))), 8); x[1] = (uint64_t)t; }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (2248))), 8); x[9] = (uint64_t)t; }
  x[2] = (uint32_t)(0x108ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[1] = x[9] + (384);
  x[0] = x[8] + (1);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2257))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[23] = (uint64_t)t; }
  x[1] = x[22] + (378);
  x[2] = (uint32_t)(0x4c8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1479))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (376))), 2); x[8] = (uint64_t)t; }
  x[9] = x[23] + (388);
  x[0] = x[23] + (1522);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1462))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (16))), 16); v[0] = (u128)t; }
  x[8] = x[23] + (372);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (64))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (40))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (48))), 16); v[0] = (u128)t; }
  x[8] = x[23] + (412);
  x[9] = x[22] + (2222);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1480))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1484))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[1] = (u128)t; }
  x[8] = x[23] + (1488);
  x[9] = (uint32_t)(0x122aULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[23] + (1488))), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2258))), 1); x[8] = (uint64_t)t; }
  x[9] = x[23] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1516))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2259))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1513))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1517))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1518))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2262))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1519))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2263))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (1520))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2264))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2265))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2266))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[23] + (2746);
  x[1] = x[22] + (1602);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[22] + (344);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[23] + (1302);
  x[0] = x[23] + (3358);
  x[1] = x[22] + (2272);
  x[2] = (uint32_t)(0x500ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (3552))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x121eULL);
  x[10] = x[23] + (1020);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (x[9] << 0))), &t, 4); }
  x[9] = x[22] + (3556);
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[3] = (u128)t; }
  x[8] = (uint32_t)(0x12eeULL);
  x[8] = x[23] + x[8];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (72))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (88))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (104))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (120))), 16); v[3] = (u128)t; }
  x[9] = x[22] + (72);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (32))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (168))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (184))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (136))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (152))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (232))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (248))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (200))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[22] + (216))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (128))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (192))) + 16), 16); v[3] = (u128)t; }
  x[9] = x[22] + (3808);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (192))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x19ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_47602c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-188))), 4); x[11] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-184))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (172))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-180))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-176))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (204))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-172))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-170))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-168))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-166))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-164))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-162))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-160))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-158))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (26))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-156))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (28))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-154))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-152))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-150))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-148))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-146))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-144))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (208))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-142))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (210))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-138))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (212))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-136))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-135))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (160))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-134))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (161))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-133))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (162))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-132))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (163))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-131))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (164))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-130))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (165))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-129))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (166))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-128))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (167))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-127))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (168))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-126))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (169))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-1))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (156))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-125))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (48))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-125))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (49))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-124))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (50))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-124))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (51))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-123))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (52))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-123))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (53))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-122))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (54))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-122))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (55))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-90))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-105))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-121))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (87))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (72))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (56))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-43))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-58))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-74))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (134))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (119))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (103))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-27))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (150))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-21))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-23))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (159))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (157))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-20))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (214))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (155))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-19))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (216))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-18))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (217))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (218))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-17))), 16); v[0] = (u128)t; }
  x[9] = x[9] + (192);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (219))), &t, 16); }
  x[8] = x[8] + (236);
  if (!fz) goto L_47602c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[19] & 0x1ULL);
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40ee4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18UpdateCampSaveDataEbbhh
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_476250;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[21]), &t, 8); }
L_476250:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323540UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18registLastSaveDataEP14SAVEHEDDERDATAP8SAVEDATA
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (440))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2248))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (440))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (2248))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (440))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (440))), &t, 8); }
L_476288:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_475d98(0x475d98UL, (void *)&asm_475d98);
