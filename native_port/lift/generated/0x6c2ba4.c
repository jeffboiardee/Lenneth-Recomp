#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5c2ba4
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

static lift_x01 asm_5c2ba4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (32))), &t, 8); }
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (66))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (798))), 2); x[22] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_5c2bfc;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (66))), &t, 2); }
L_5c2bfc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (254))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (256))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (38))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (62))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (14))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (34))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 8); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (26))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (4))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[8] + (54))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (50))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[8] + (28))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (52))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (40))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (64))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (50))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53559UL)), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_5c2ca4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (66))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c2d80;
L_5c2ca4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (421))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (316))), 2); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(v[1] >> 48) & 0xffffULL);
  x[2] = (uint32_t)((uint64_t)(v[0] >> 48) & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (520));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x100ULL);
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[5] = sp + (12);
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  x[0] = x[19] + (32);
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522284UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16AnimeCounterUpExP12tagAnimetionPb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4000400ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (2154))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_5c2d10;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[10]));
L_5c2d10:;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (18))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5c2d80;
  x[9] = x[21] + (x[22] << 3);
  x[25] = (uint32_t)(0ULL);
  x[21] = x[8] + (20);
  x[26] = (uint32_t)(0x18ULL);
  x[22] = x[9] + (96);
  x[27] = (uint32_t)(0xeULL);
L_5c2d34:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[3] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[22];
  x[4] = (uint32_t)((uint32_t)x[20]);
  x[5] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (fz) ? (uint64_t)x[27] : (uint64_t)(x[26]);
  x[21] = x[21] + x[9];
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5c2d34;
L_5c2d80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5c2d98;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 2); }
L_5c2d98:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5c2dac;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5c2dac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c2ddc;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_5c2ddc:;
  abort();
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5c2e1c;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 2); }
  goto L_5c358c;
L_5c2e1c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5c2f68;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[20] = (uint64_t)t; }
  x[10] = 0x5c2e54ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x919a88UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[22] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x919a88UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x915000UL);
  switch (x[10]) { case 0x5c2e54ULL: goto L_5c2e54; case 0x5c2e94ULL: goto L_5c2e94; case 0x5c2ea4ULL: goto L_5c2ea4; case 0x5c2f84ULL: goto L_5c2f84; case 0x5c2fa0ULL: goto L_5c2fa0; case 0x5c303cULL: goto L_5c303c; default: abort(); }  // jump table
L_5c2e54:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (2256))), 8); v[0] = (u128)t; }
  x[0] = sp;
  x[1] = x[20];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam10storeImageEPK8PS1_RECTPj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (2264))), 8); v[0] = (u128)t; }
  x[1] = x[20] + (32768);
  x[0] = sp;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam10storeImageEPK8PS1_RECTPj
  goto L_5c3074;
L_5c2e94:;
  x[8] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (59))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 2); }
  goto L_5c3080;
L_5c2ea4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] + (32));
  x[11] = (uint32_t)((uint32_t)x[11] + (16));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)(0x400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x401ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 2); }
  if ((fn != fv)) goto L_5c2ee8;
  x[9] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (46))), &t, 2); }
L_5c2ee8:;
  x[10] = (uint32_t)(((uint32_t)x[9] >> 24) & 0x7fULL);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[11] = (uint32_t)(((uint32_t)x[11] >> 24) & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 7));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (48));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (38))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (54))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (52))), &t, 2); }
  if ((fn == fv)) goto L_5c3080;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (52))), &t, 2); }
  goto L_5c3080;
L_5c2f68:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc53574UL)), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc53574UL)), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  goto L_5c358c;
L_5c2f84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (58))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (59))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_5c35b4;
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (46))), &t, 2); }
  goto L_5c307c;
L_5c2fa0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  x[13] = (uint32_t)((uint32_t)x[9] + (-8));
  x[11] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (50))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_5c35d0;
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_5c35e0;
L_5c2fe4:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_5c35f0;
L_5c2fec:;
  if ((((uint32_t)x[11] >> 31) & 1) != 0) goto L_5c35fc;
L_5c2ff0:;
  x[11] = (uint32_t)(((uint32_t)x[9] >> 24) & 0x7fULL);
  x[12] = (uint32_t)(((uint32_t)x[8] >> 24) & 0x7fULL);
  x[11] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  x[13] = (uint32_t)(0x100ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] >> 7));
  x[11] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (36))), &t, 2); }
  if ((!fz && fn == fv)) goto L_5c3080;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5c3080;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5c3080;
  x[8] = (uint32_t)(0x4ULL);
  goto L_5c307c;
L_5c303c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (2256))), 8); v[0] = (u128)t; }
  x[0] = sp;
  x[1] = x[20];
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (2264))), 8); v[0] = (u128)t; }
  x[1] = x[20] + (32768);
  x[0] = sp;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Flash_RealTimeTexv
L_5c3074:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_5c307c:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
L_5c3080:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c3094;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (59))), &t, 1); }
L_5c3094:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5c358c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[23] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[3] = x[8] + (1384);
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (42))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[9] >> 21) & 0x3ffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[13] = (uint32_t)(((uint32_t)x[10] >> 21) & 0x3ffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 58));
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[10] << 48)) >> 58));
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[9] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[13] + (255));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c34a4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(0xc500ULL);
  x[16] = (uint32_t)(0x4500ULL);
  x[17] = (uint32_t)(0x70ULL);
  x[0] = (uint32_t)(0xe0ULL);
  x[1] = (uint32_t)(0x3b00ULL);
  x[2] = (uint32_t)(0xbb00ULL);
  x[15] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[15] / (int32_t)(uint32_t)x[13]) : 0);
  x[16] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[16] / (int32_t)(uint32_t)x[13]) : 0);
  x[4] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[0]);
  x[0] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[1] / (int32_t)(uint32_t)x[13]) : 0);
  x[1] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[2] / (int32_t)(uint32_t)x[13]) : 0);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[17]);
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[2] = (uint32_t)((uint32_t)x[17] - (uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[17] = (uint32_t)((uint32_t)x[14] + (197));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  x[2] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[4] >> 8));
  x[9] = (uint32_t)(0x8080ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[12] + (224));
  x[14] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[17]);
  v[7] = lift_fbits((float)((int32_t)(uint32_t)x[2]));
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x12800000ULL);
  x[10] = (uint32_t)(0xff00ULL);
  x[11] = (uint32_t)(0x43000000ULL);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[12] = (uint32_t)(0x100ULL);
  x[13] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x43c50000ULL);
  x[1] = (uint32_t)(0x102ULL);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[2])));
  x[2] = (uint32_t)(0x104ULL);
  goto L_5c3238;
L_5c31f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[3] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[3] = x[3] & 0xfffffffffffffffcULL;
  x[3] = x[3] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[3] = (uint64_t)t; }
  x[5] = (x[5] & ~0x3ULL) | ((x[3] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (1384))), 8); x[4] = (uint64_t)t; }
  x[4] = x[4] + (128);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)((x[3] + (1384))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[4] = (uint32_t)(int32_t)t; }
  x[3] = x[3] + (1384);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[4]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c34a4;
L_5c3238:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[4] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[3] + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[3] + (12))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[3] + (92))), &t, 8); }
  x[4] = x[4] & 0xfffffffffffffffcULL;
  x[4] = x[4] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[3] + (84))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[3] + (116))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[3] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[3] + (20))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[3] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[3] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[3] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[3] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[3] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[3] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[3] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[3] + (64))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[3] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[3] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[3] + (44))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[3] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[3] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[3] + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[3] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[3] + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[3] + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[3]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[3] + (112))), &t, 4); }
  if ((fn == fv)) goto L_5c3428;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3434;
L_5c32b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3440;
L_5c32b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c32c4;
L_5c32c0:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (68))), &t, 4); }
L_5c32c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[4] & 0xfffffffffffffffcULL;
  x[4] = x[4] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[3]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[4] = (uint64_t)t; }
  x[3] = (x[3] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (1384))), 8); x[4] = (uint64_t)t; }
  x[5] = x[4] + (128);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[3] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (128))), 8); x[6] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[4] + (136))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[4] + (140))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (220))), &t, 8); }
  x[6] = x[6] & 0xfffffffffffffffcULL;
  x[6] = x[6] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (212))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (244))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[4] + (148))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[4] + (148))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[4] + (160))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[4] + (160))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[4] + (168))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[4] + (176))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[4] + (176))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[4] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[4] + (192))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[4] + (192))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[4] + (200))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[4] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[4] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[4] + (208))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[4] + (144))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (228))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[4] + (128))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[4] + (240))), &t, 4); }
  if ((fn == fv)) goto L_5c3450;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c345c;
L_5c3364:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3468;
L_5c336c:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c3378;
L_5c3374:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (196))), &t, 4); }
L_5c3378:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[4] & 0xfffffffffffffffcULL;
  x[4] = x[4] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[5]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[4] = (uint64_t)t; }
  x[5] = (x[5] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (1384))), 8); x[4] = (uint64_t)t; }
  x[5] = x[4] + (128);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[3] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (128))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[4] + (136))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[4] + (140))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (220))), &t, 8); }
  x[3] = x[3] & 0xfffffffffffffffcULL;
  x[3] = x[3] | 0x1ULL;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (212))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (244))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[4] + (148))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[4] + (148))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[4] + (160))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[4] + (160))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[4] + (168))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[4] + (176))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[4] + (176))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[4] + (184))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[4] + (192))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[4] + (192))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[4] + (200))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[4] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (188))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[4] + (204))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[4] + (208))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[4] + (144))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[4] + (228))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[4] + (232))), &t, 8); }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[4] + (128))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[4] + (240))), &t, 4); }
  if ((fn == fv)) goto L_5c3478;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3484;
L_5c3414:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3490;
L_5c341c:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c31f8;
  goto L_5c349c;
L_5c3428:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (20))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c32b0;
L_5c3434:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (36))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c32b8;
L_5c3440:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[3] + (52))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c32c0;
  goto L_5c32c4;
L_5c3450:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (148))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c3364;
L_5c345c:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (164))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c336c;
L_5c3468:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (180))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5c3374;
  goto L_5c3378;
L_5c3478:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (148))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c3414;
L_5c3484:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (164))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c341c;
L_5c3490:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (180))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5c31f8;
L_5c349c:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[4] + (196))), &t, 4); }
  goto L_5c31f8;
L_5c34a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[3]), 8); x[19] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbac0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu10SetDrawStpEP6DR_STPi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[12] = (uint32_t)(0xf4ULL);
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[8] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac43a8UL)), 8); x[10] = (uint64_t)t; }
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[10];
  x[10] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (27))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (32))), &t, 16); }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (1056))), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[23] + (1056))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1384))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4800UL)), 8); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (43))), &t, 1); }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[13];
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1408))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[9] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1408))), 8); x[11] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1408))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1384))), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] + (32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1384))), &t, 8); }
L_5c358c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c3604;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_5c35b4:;
  x[8] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(0x4000400ULL);
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (50))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (46))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 1); }
  goto L_5c3080;
L_5c35d0:;
  x[8] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (48))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_5c2fe4;
L_5c35e0:;
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_5c2fec;
L_5c35f0:;
  x[10] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (42))), &t, 2); }
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5c2ff0;
L_5c35fc:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (50))), &t, 2); }
  goto L_5c2ff0;
L_5c3604:;
  abort();
  sp = sp + (-192);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  x[29] = sp + (176);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5c364c;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 2); }
  goto L_5c3cd4;
L_5c364c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[22] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c3900;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[23] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5c3928;
  if ((uint32_t)x[8] != 0) goto L_5c3cc0;
  x[0] = (uint32_t)(0x1cULL);
  x[1] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x16ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (24))), &t, 2); }
  x[28] = (uint32_t)(0x70ULL);
  x[2] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x1cULL);
  x[1] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x16ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x1cULL);
  x[1] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x16ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x1cULL);
  x[1] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x16ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  x[2] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x1cULL);
  x[1] = (uint32_t)(0x28ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xfULL);
  x[1] = (uint32_t)(0x16ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[26] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x30ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  x[5] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[2] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x9bULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0x1dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  goto L_5c3acc;
L_5c3900:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-12));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_5c3ad4;
  x[8] = (uint32_t)(0x3ULL);
  goto L_5c3ad0;
L_5c3928:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (33))), 1); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8e39ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[10] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[9] * (uint64_t)(uint32_t)(uint32_t)x[10]);
  x[10] = x[10] >> 33;
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 3));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (33))), &t, 1); }
  if (!fz) goto L_5c39a0;
  x[8] = (uint32_t)(0x3cULL);
  x[1] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x30ULL);
  x[4] = (uint32_t)(0x48ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0xaULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_5c39a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (36))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (4));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (38))), &t, 2); }
  if ((fn != fv)) goto L_5c3ad4;
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x1cULL);
  x[24] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x10ULL);
  x[6] = (uint32_t)(0xeULL);
  x[7] = (uint32_t)(0xaULL);
  x[0] = x[22];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x919adaUL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x919af4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)(0x32ULL);
  x[8] = x[8] + x[9];
  x[1] = (uint32_t)(0x16ULL);
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (2))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x37ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0x32ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[0] = (uint32_t)(0xb8ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffcULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0xbbULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xfffcULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[0] = (uint32_t)(0x9dULL);
  x[2] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x60ULL);
  x[4] = (uint32_t)(0xfffeULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[23];
  x[1] = x[22];
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x919afcUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (33))), &t, 1); }
L_5c3acc:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_5c3ad0:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (32))), &t, 1); }
L_5c3ad4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5c3cd4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[3] = sp + (84);
  x[4] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[5] = sp + (76);
  x[1] = (uint32_t)(0x10ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[8] = x[8] + (x[9] << 3);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[22] = x[8] + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (38))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xaULL);
  x[20] = (uint32_t)((uint32_t)x[8] + (32));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[28] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x80ULL);
  x[23] = (uint32_t)(0xc8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[9]));
  x[24] = (uint32_t)(0xd8ULL);
  x[3] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[23]);
  x[25] = (uint32_t)(0xf0ULL);
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[24]);
  x[15] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  x[12] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 3));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[8]));
  x[15] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = (uint32_t)(0x58ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  x[15] = (uint32_t)((uint32_t)x[11] + (127));
  x[12] = (uint32_t)((uint32_t)x[12] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  x[15] = (uint32_t)((uint32_t)x[12] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  x[15] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[13]));
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[12] >> 7);
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[28] = (uint32_t)(0x3ULL);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  x[0] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[0]);
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  x[9] = (uint32_t)(0xaaabULL);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[19]);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[23]);
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[24]);
  x[3] = x[8] >> 41;
  x[8] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[25]);
  x[13] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 3));
  x[15] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] + (127));
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[26]);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[13] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[14] + (127));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[4] = (uint32_t)(((uint32_t)x[13] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[12] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  goto L_5c3cd4;
L_5c3cc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2210))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (2210))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_5c3cd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5c3d04;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (192);
  return lift_x01{x[0], x[1]};
L_5c3d04:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5c2ba4(0x5c2ba4UL, (void *)&asm_5c2ba4);
