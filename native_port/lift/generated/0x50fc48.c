#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp17MergeCampSaveDataEv @ 0x40fc48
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

static lift_x01 asm_40fc48(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_40fc88;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[20]), &t, 8); }
L_40fc88:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (32))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[19] = (uint64_t)t; }
  x[25] = x[20] + (2214);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dffb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z29Lib_SceneManasger_GetGameTimev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[26] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1229ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[27] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (364))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[28] = (uint64_t)t; }
  x[10] = x[27] + x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (4912))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (104))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (105))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (17))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1515))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (19))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (107))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (368))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1284))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[23] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (21))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (29))), 1); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (203))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (196))), 1); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1007));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x68ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[27] + (388);
  if ((fc && !fz)) goto L_40fd50;
  if ((((uint32_t)x[24] >> 6) & 1) == 0) goto L_40fd50;
  x[11] = (uint32_t)((uint32_t)x[24] & 0xffffffbfULL);
  x[12] = (uint32_t)((uint32_t)x[22] & 0x3fULL);
  x[13] = (uint32_t)((uint32_t)x[21] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (203))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[10] + (196))), &t, 1); }
L_40fd50:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); v[0] = (u128)t; }
  x[0] = x[27] + (1522);
  x[1] = x[20] + (378);
  x[2] = (uint32_t)(0x4c8ULL);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (344))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[27] + (348))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (360))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (328))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1288))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (330))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1290))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (334))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1292))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (336))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1294))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (338))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1296))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (340))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1298))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (342))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1300))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2895))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1514))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2896))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1479))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (376))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (1462))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (16))), 16); v[0] = (u128)t; }
  x[9] = x[27] + (372);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (40))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (48))), 16); v[0] = (u128)t; }
  x[8] = x[27] + (412);
  x[9] = x[20] + (2222);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1480))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1484))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (9))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[27] + (1488);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (9))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[27] + (1488))), &t, 16); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1516))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1516))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2897))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x122aULL);
  x[9] = x[27] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1516))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2898))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1513))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2899))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1517))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2900))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1518))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2901))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1519))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2902))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1520))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2903))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2904))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2905))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 1); }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[0] = x[27] + (2746);
  x[1] = x[20] + (1602);
  x[2] = (uint32_t)(0x264ULL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[20] + (344);
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[8] = x[27] + (1302);
  x[1] = x[20] + (2247);
  x[2] = (uint32_t)(0x180ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (108);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[26] = (uint64_t)t; }
  x[1] = x[20] + (2911);
  x[2] = (uint32_t)(0x500ULL);
  x[0] = x[26] + (3358);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  x[8] = x[25] + (1977);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x121eULL);
  x[10] = x[26] + (1020);
  x[2] = (uint32_t)(0x170cULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (x[9] << 0))), &t, 4); }
  x[9] = (uint32_t)(0x1063ULL);
  x[9] = x[20] + x[9];
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (32))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[9]) + 16), 16); v[3] = (u128)t; }
  x[8] = (uint32_t)(0x12eeULL);
  x[8] = x[26] + x[8];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (72))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (88))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (104))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (120))), 16); v[3] = (u128)t; }
  x[9] = x[20] + (72);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[10]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (32))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (168))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (184))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (136))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (152))), 16); v[3] = (u128)t; }
  x[1] = x[19];
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (64))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (232))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (248))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (200))), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (216))), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (160))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (160))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (128))) + 16), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (224))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (224))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (192))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[9] + (192))) + 16), 16); v[3] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (224))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[10] + (224))) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[10] + (192))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[10] + (192))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[24]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (29))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (203))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] & 0xffffffbfULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x40ULL);
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (196))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (29))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xffffffbfULL);
  x[10] = (uint32_t)((uint32_t)x[10] | 0x40ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x80ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((uint32_t)x[9] & 0x7fULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  x[10] = (uint32_t)((uint32_t)x[11] & 0xfeULL);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x1ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t r = (uint32_t)((uint32_t)x[21]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (203))), &t, 1); }
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (196))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_40fc48(0x40fc48UL, (void *)&asm_40fc48);
