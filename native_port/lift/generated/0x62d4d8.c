#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x52d4d8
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

static lift_x01 asm_52d4d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (50))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_52d51c;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 2); }
  goto L_52d874;
L_52d51c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[23] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[24] = (uint64_t)t; }
  x[3] = sp + (36);
  x[4] = sp + (32);
  x[5] = sp + (28);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[26] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (5416))), 8); x[10] = (uint64_t)t; }
  x[11] = x[12] & 0xffULL;
  x[11] = (uint32_t)((uint32_t)x[11] | 0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (6))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  if ((fn != fv)) goto L_52d854;
  x[9] = x[10] + (x[9] << 3);
  x[27] = (uint32_t)(0ULL);
  x[20] = x[9] + (88);
  x[28] = x[8] + (34);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-33))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_52d5c4;
  goto L_52d5b0;
L_52d5a8:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (-34))), &t, 1); }
L_52d5b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[28] = x[28] + (70);
  if (fz) goto L_52d850;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-33))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_52d5b0;
L_52d5c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-34))), 1); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[27] + (1));
  if ((uint32_t)x[8] != 0) goto L_52d5a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-30))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-29))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_52d5f4;
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-30))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  goto L_52d608;
L_52d5f4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (-32))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (-33))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[22]);
L_52d608:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (-4))), 2); x[15] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (28))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  x[10] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[10] / (uint32_t)x[8]) : 0);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-12))), 2); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (-2))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[12] / (uint32_t)x[8]) : 0);
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (30))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[12] << 8));
  x[12] = (uint32_t)(((uint32_t)x[15] >> 28) & 0x7ULL);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  x[15] = (uint32_t)(((uint32_t)x[17] >> 28) & 0x7ULL);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-10))), 2); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[3] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  x[17] = (uint32_t)(((uint32_t)x[1] >> 28) & 0x7ULL);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[12] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (22))), 2); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  x[1] = (uint32_t)(((uint32_t)x[2] >> 28) & 0x7ULL);
  x[1] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[1]);
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[1]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(((uint32_t)x[3] >> 28) & 0x7ULL);
  x[17] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[17] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-8))), 2); x[0] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[1] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (24))), 2); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (34))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[2]);
  x[3] = (uint32_t)(((uint32_t)x[4] >> 28) & 0x7ULL);
  x[3] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[3]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (20))), 2); x[16] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[2]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[3]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); x[14] = (uint64_t)t; }
  x[4] = (uint32_t)(((uint32_t)x[5] >> 28) & 0x7ULL);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[2] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-6))), 2); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[3] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (26))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-20))), 2); x[11] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[4]);
  x[5] = (uint32_t)(((uint32_t)x[6] >> 28) & 0x7ULL);
  x[5] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[5]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-18))), 2); x[6] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[16] + (uint64_t)((int32_t)(uint32_t)x[15] >> 3));
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[4]);
  x[5] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[5]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[16] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] + (uint64_t)((int32_t)(uint32_t)x[4] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-16))), 2); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (uint64_t)((int32_t)(uint32_t)x[5] >> 3));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (16))), 2); x[5] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[28] + (20))), &t, 2); }
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (18))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (-12))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-14))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[28] + (-10))), &t, 2); }
  x[17] = (uint32_t)((uint32_t)x[6] + (uint32_t)x[17]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[28] + (22))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (-8))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[4] + (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[28] + (24))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[28] + (26))), &t, 2); }
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[3]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[2]);
  x[1] = (uint32_t)(((uint32_t)x[1] >> 25) & 0x3fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] >> 25) & 0x3fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[28] + (-6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (-20))), &t, 2); }
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[28] + (-18))), &t, 2); }
  x[4] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[5] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  x[6] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[1]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[3]);
  x[3] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[5] = (uint32_t)(((uint32_t)x[5] >> 25) & 0x3fULL);
  x[7] = (uint32_t)(((uint32_t)x[1] >> 25) & 0x3fULL);
  x[30] = (uint32_t)(((uint32_t)x[2] >> 25) & 0x3fULL);
  x[4] = (uint32_t)(((uint32_t)x[4] >> 25) & 0x3fULL);
  x[6] = (uint32_t)(((uint32_t)x[6] >> 25) & 0x3fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] >> 25) & 0x3fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[28] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[28] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[28] + (-16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (-14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[28] + (18))), &t, 2); }
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[5]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[7]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[30]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[4]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[6]);
  x[15] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[3]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[11] >> 6);
  x[17] = (uint32_t)((uint32_t)x[17] >> 6);
  x[16] = (uint32_t)((uint32_t)x[16] >> 6);
  x[12] = (uint32_t)((uint32_t)x[12] >> 6);
  x[14] = (uint32_t)((uint32_t)x[14] >> 6);
  x[13] = (uint32_t)((uint32_t)x[13] >> 6);
  x[0] = (uint32_t)((uint32_t)x[0] >> 6);
  x[15] = (uint32_t)((uint32_t)x[15] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((sp + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((sp + (22))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (56))), 2); x[4] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[9] / (uint32_t)x[8]) : 0);
  x[7] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] << 16));
  x[5] = sp;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_52d5b0;
L_52d850:;
  if ((uint32_t)x[27] != 0) goto L_52d874;
L_52d854:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
L_52d874:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52d8a4;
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
L_52d8a4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52d4d8(0x52d4d8UL, (void *)&asm_52d4d8);
