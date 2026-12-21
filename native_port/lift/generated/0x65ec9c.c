#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Draw_MoveTexP6MV_TEX @ 0x55ec9c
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

static lift_x01 asm_55ec9c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (46))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_55ecd8;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  goto L_55f090;
L_55ecd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (20);
  x[4] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[5] = sp + (12);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (65))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 1); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[22] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((sp + (26))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (28))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (29))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((sp + (30))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((sp + (34))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (36))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (37))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((sp + (38))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[20] = (uint64_t)(int64_t)t; }
  x[1] = x[20] << 5;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[0];
  if ((fn != fv)) goto L_55f010;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  x[9] = x[9] + (73);
  x[10] = (uint32_t)(0x80ULL);
  x[11] = x[20];
  goto L_55ef24;
L_55ed8c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-41))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-73))), 2); x[15] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[4] = (uint32_t)((uint32_t)x[4] + (1));
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[12] = (uint32_t)(((uint32_t)x[12]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[12]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-39))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-71))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-37))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-69))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (4))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-33))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-65))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (8))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-31))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-63))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-29))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-61))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-25))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-57))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-23))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-55))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (18))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-21))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-53))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (20))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-17))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-49))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (24))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-15))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-47))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (26))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-13))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[14] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (-45))), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[12]);
  x[12] = (uint32_t)(((uint32_t)x[14]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[14]) : 0);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (28))), &t, 2); }
  x[11] = x[11] + (32);
L_55ef10:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = x[9] + (74);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_55f018;
L_55ef24:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55ef10;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-5))), 1); x[13] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  if ((uint32_t)x[13] == 0) goto L_55ef48;
  x[12] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (-5))), &t, 1); }
  goto L_55ef10;
L_55ef48:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55efd8;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55ef90;
  if ((uint32_t)x[12] != 0) goto L_55efbc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-3))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[12] = (uint32_t)((uint32_t)x[12] << 7);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[12] / (uint32_t)x[13]) : 0);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-3))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55efac;
  goto L_55efbc;
L_55ef90:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-2))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 1); }
  if (!fz) goto L_55efbc;
L_55efac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (-4))), &t, 1); }
L_55efbc:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-7))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (-9))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_55ed8c;
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[9] + (-9))), &t, 2); }
  goto L_55ed8c;
L_55efd8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-1))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 1); }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[12] = (uint32_t)((uint32_t)x[12] << 7);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[12] / (uint32_t)x[13]) : 0);
  x[12] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (-1))), 1); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55efac;
  goto L_55efbc;
L_55f010:;
  x[4] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
L_55f018:;
  x[7] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[7] + (48)), 2); x[8] = (uint64_t)t; }
  x[7] = x[7] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (8))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (2))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (12))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[7] + (4))), 2); x[13] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[7]), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[7] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[7] + (4))), &t, 2); }
  if ((fz || fn != fv)) goto L_55f07c;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[6] = (uint64_t)t; }
  x[8] = x[23] + (x[22] << 3);
  x[0] = x[8] + (128);
  x[8] = (uint32_t)(0x1000ULL);
  x[5] = sp + (24);
  x[3] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x504820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z15Draw_RotPolyGT4PmiiPKN8xpLibgte7SVECTOREiPK9GURO_INFOPK8tagRibonS3_i
L_55f07c:;
  x[0] = x[20];
  free((void *)x[0]);
  if ((uint32_t)x[24] != 0) goto L_55f090;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_55f090:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55f0b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_55f0b8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55ec9c(0x55ec9cUL, (void *)&asm_55ec9c);
