#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z19Draw_CharShadeKyokaP11CHAR_ACTION @ 0x55006c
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

static lift_x01 asm_55006c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (258))), 2); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (20);
  x[4] = sp + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[21] = (uint64_t)t; }
  x[5] = sp + (12);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[9] << 2));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (804))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (800))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x13ULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[12] = (uint32_t)(0x7fffULL);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[13] = (uint32_t)(0x3fffULL);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[0] = (uint64_t)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[12] << 33)) >> 48));
  x[11] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 14));
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[0] * (uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (20))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[12] >> 15);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[16] + (6880))), 4); x[12] = (uint64_t)t; }
  x[17] = (uint32_t)(0xc0ULL);
  x[1] = (uint32_t)(0x9600ULL);
  x[3] = (uint32_t)(0x851fULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1536))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 2));
  x[12] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[12] * (uint32_t)x[17]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (7680))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 5);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[3]);
  x[17] = (uint32_t)((uint32_t)x[11] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = x[12] >> 63;
  x[12] = x[12] >> 38;
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[3]);
  x[15] = (uint32_t)(0x1b18ULL);
  x[14] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[2]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[0] = x[16] + x[15];
  x[15] = (uint32_t)((uint32_t)x[14] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[4]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[3] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[17] << 36)) >> 48));
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[9] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[0]), 1); x[2] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1))), 1); x[1] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (2154))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[17]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2))), 1); x[3] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[15] >> 12));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[17] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[17] >> 12));
  if ((uint32_t)x[14] == 0) goto L_550224;
  x[2] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[1]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[3]);
  x[3] = (uint32_t)((uint32_t)x[2] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = (uint32_t)((uint32_t)x[1] + (127));
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[2]));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[14] + (127));
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[1]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[14]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[2] >> 7));
  x[1] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[1] >> 7));
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 7));
L_550224:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (18))), 1); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[2] & 0xffULL);
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  x[3] = (uint32_t)((uint32_t)x[3] & 0xffULL);
  x[4] = (uint32_t)(0xaaabULL);
  x[2] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[2]);
  x[1] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[1]);
  x[4] = (uint32_t)(((uint32_t)x[4] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[3] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[3]);
  x[5] = (uint32_t)(((uint32_t)x[2] >> 7) & 0xffULL);
  x[6] = (uint32_t)(((uint32_t)x[1] >> 7) & 0xffULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1384))), 8); x[19] = (uint64_t)t; }
  x[7] = (uint32_t)(((uint32_t)x[3] >> 7) & 0xffULL);
  x[5] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[5] * (uint64_t)(uint32_t)(uint32_t)x[4]);
  x[6] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[6] * (uint64_t)(uint32_t)(uint32_t)x[4]);
  x[0] = (uint32_t)(((uint32_t)x[2] >> 8) & 0x7fULL);
  x[2] = (uint32_t)(((uint32_t)x[3] >> 8) & 0x7fULL);
  x[7] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[7] * (uint64_t)(uint32_t)(uint32_t)x[4]);
  x[3] = x[5] >> 34;
  x[24] = x[5] >> 33;
  x[5] = x[6] >> 33;
  x[4] = x[6] >> 34;
  x[24] = (uint32_t)(((uint32_t)x[24] & ~0x7f00ULL) | (((uint32_t)x[5] << 8) & 0x7f00ULL));
  x[6] = x[7] >> 33;
  x[14] = 0ULL;
  x[23] = x[16] + (1384);
  x[16] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[9] << 16));
  x[1] = (uint32_t)(((uint32_t)x[1] >> 8) & 0x7fULL);
  x[5] = x[7] >> 34;
  x[6] = (uint32_t)((uint32_t)x[24] | (uint64_t)(uint32_t)((uint32_t)x[6] << 16));
  x[7] = (uint32_t)(0x32ULL);
L_5502a0:;
  x[24] = x[19] + (32);
  x[25] = (uint32_t)((uint32_t)x[14] + (1024));
  x[17] = (uint32_t)((uint32_t)x[17] << 16);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[23]), &t, 8); }
  x[23] = x[25] & 0xf00ULL;
  x[15] = (uint32_t)((uint32_t)x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 1))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[14] << 1))), 2); x[23] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[19] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((x[19] + (20))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[17]);
  x[23] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[23]);
  x[24] = (uint32_t)((uint32_t)x[17] + (4095));
  x[15] = x[15] | 0x3ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint32_t)x[23] + (4095));
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[19]), &t, 8); }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[23]));
  x[17] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[17] << 36)) >> 48));
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[12]);
  x[23] = (uint32_t)((uint32_t)x[17] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[17] >> 12));
  x[15] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[15] >> 12));
  x[23] = (uint32_t)((uint32_t)x[17] << 16);
  x[23] = (uint32_t)((uint32_t)x[23] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[19] + (12))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)(((x[19] + (12))) + 4), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (17))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[19] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[4]); memcpy((void *)((x[19] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[5]); memcpy((void *)((x[19] + (26))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[19] + (28))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[7]); memcpy((void *)((x[19] + (11))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (344))), 8); x[23] = (uint64_t)t; }
  x[14] = x[14] + (256);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(0x1000ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (344))), 8); x[23] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[23] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (344))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1384))), 8); x[19] = (uint64_t)t; }
  x[23] = x[23] + (1384);
  if (!fz) goto L_5502a0;
  x[8] = x[19] + (16);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (344))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (344))), 8); x[8] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (344))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5503dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[25] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
L_5503dc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55006c(0x55006cUL, (void *)&asm_55006c);
