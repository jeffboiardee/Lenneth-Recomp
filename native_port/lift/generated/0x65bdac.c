#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x55bdac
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

static lift_x01 asm_55bdac(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (33))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (10))), 1); x[23] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (34))), &t, 1); }
  if (!fz) goto L_55bea4;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (34))), &t, 1); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_55bea4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_55be48;
  x[8] = x[23] + (-1);
  x[9] = (uint32_t)(0x18ULL);
  x[9] = x[19] + x[8] * x[9];
L_55be24:;
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-24))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (-8))), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (-1);
  x[11] = x[9] + (-24);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  x[9] = x[11];
  if ((!fz && fn == fv)) goto L_55be24;
L_55be48:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[0]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (312))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (200))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (316))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2168))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2170))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (14))), &t, 2); }
L_55bea4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (420))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2195))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (421))), 1); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x4ULL);
  x[1] = sp + (72);
  x[2] = sp + (68);
  x[3] = sp + (64);
  x[4] = sp + (60);
  x[20] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x70000ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (18))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (48))), &t, 8); }
  if ((uint32_t)x[23] == 0) goto L_55c128;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x600ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[27] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x700ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x80ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  x[8] = x[9] + (x[10] << 3);
  x[28] = (uint32_t)(0ULL);
  x[24] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0x18ULL);
  x[20] = x[8] + (96);
  x[19] = (uint32_t)(0xeULL);
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_55bf5c;
L_55bf44:;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[27] + (24);
  if (fz) goto L_55c12c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55bf44;
L_55bf5c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (6))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[21] = (uint64_t)t; }
  x[3] = sp + (84);
  x[4] = sp + (80);
  x[5] = sp + (76);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (10))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55bfb0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  goto L_55bfcc;
L_55bfb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  x[8] = (uint32_t)(0xfbffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
L_55bfcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 3));
  x[9] = (uint32_t)((uint32_t)x[9] << 5);
  x[9] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 3));
  x[9] = (uint32_t)((uint32_t)x[9] << 5);
  x[9] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[9] = (uint32_t)((uint32_t)x[9] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  if ((uint32_t)x[26] == 0) goto L_55c110;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (35))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (36))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (37))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (38))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[9]);
  x[12] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[12] / (uint32_t)x[8]) : 0);
  x[13] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[13] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[9] / (uint32_t)x[8]) : 0);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[14] = (uint64_t)t; }
  x[23] = (uint32_t)(((uint32_t)x[23] & ~0xff0000ULL) | (((uint32_t)x[8] << 16) & 0xff0000ULL));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (40))), &t, 4); }
  x[21] = x[21] + (20);
  x[22] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[14]);
  x[24] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  goto L_55c0d4;
L_55c094:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[24]);
L_55c0b0:;
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_55c0bc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[19] : (uint64_t)(x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[21] = x[21] + x[8];
  if (fz) goto L_55c104;
L_55c0d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_55c094;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_55c0bc;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[22]);
  goto L_55c0b0;
L_55c104:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[24] = (uint64_t)t; }
L_55c110:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1))), &t, 1); }
  if (!fz) goto L_55bf44;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[27]), &t, 1); }
  goto L_55bf44;
L_55c128:;
  x[24] = (uint32_t)(0ULL);
L_55c12c:;
  if ((uint32_t)x[24] != 0) goto L_55c168;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_55c168;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (72))), &t, 8); }
L_55c168:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55c19c;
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
L_55c19c:;
  abort();
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 8), 8); x[22] = (uint64_t)t; }
  x[26] = x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  if (fz) goto L_55c314;
  if ((uint32_t)x[8] != 0) goto L_55c4f8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (48))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = x[9] >> 32;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  if ((uint32_t)x[8] != 0) goto L_55c4f8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x57ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_55c4f8;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x5ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55c4f8;
  x[19] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0x18ULL);
  x[21] = (uint32_t)(0xfffffffffffffffdULL);
  goto L_55c250;
L_55c238:;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x5ULL);
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_55c4f8;
L_55c250:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (52))), 2); x[23] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x57ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_55c238;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xfffffffffffffffaULL);
  x[1] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[24] = x[27] + x[23] * x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (256))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[25] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xfffffffffffffff8ULL);
  x[1] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (1408));
  x[0] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (18))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (21))), &t, 1); }
  x[0] = (uint32_t)(0x60ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (20))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (576));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (20))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[23] + (1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 8)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[21]) : (uint64_t)(uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (12))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (52))), &t, 2); }
  goto L_55c238;
L_55c314:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (54))), 2); x[23] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = x[23] * x[8];
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 33);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55c484;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[8] = x[27] + x[23] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (258))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (798))), 2); x[24] = (uint32_t)(int32_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (80))), &t, 16); }
  x[19] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55c3d8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(0x55bb40ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 8); x[8] = (uint64_t)t; }
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xfffffffffffffffdULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21] + (24)), &t, 8); }
  x[21] = x[21] + (24);
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[1] = (uint32_t)(0x66ULL);
  x[0] = x[21];
  x[24] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { u128 t = 0; memcpy(&t, (const void *)((sp + (80))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915108UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x140ULL);
  v[1] = (v[1] & ~ ((((u128)0x0ULL) << 64) | (u128)0xff000000ffULL)) & (u128)0xffffffffffffffffULL;
  x[8] = (uint32_t)(0x10001ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (32))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((x[21] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (56))) + 4), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (44))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (52))), &t, 4); }
L_55c3d8:;
  x[0] = (uint32_t)((uint32_t)x[19] >> 8);
  x[8] = (uint32_t)(0x2d8ULL);
  x[9] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)(0x1eULL);
  x[11] = (uint32_t)(0x30ULL);
  x[3] = (uint32_t)(0x30ULL);
  x[4] = (uint32_t)(0x70ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x16ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[20]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xa0ULL);
  x[0] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (56))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_55c47c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b39ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (2))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (56))), 2); x[8] = (uint64_t)t; }
L_55c47c:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (56))), &t, 2); }
L_55c484:;
  x[8] = (uint32_t)(0x18ULL);
  x[8] = x[27] + x[23] * x[8];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (20))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[23]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_55c4e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_55c4e0;
  x[9] = 0x7000000000ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(0x55c68cULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((x[0] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((x[0] + (16))) + 8), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 2); }
L_55c4e0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (54))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (52))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (54))), &t, 2); }
  if ((fz || fn != fv)) goto L_55c668;
L_55c4f8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (421))), 1); x[8] = (uint64_t)t; }
  x[20] = x[0];
  x[28] = 0ULL;
  x[9] = x[0] + (640);
  x[22] = x[0] + (642);
  x[23] = x[0] + (644);
  x[24] = (uint32_t)((uint32_t)x[8] + (4));
  x[19] = x[26] + (32);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  goto L_55c5ec;
L_55c524:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[27] + (8))) + 4), 4); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[13];
  x[0] = (uint32_t)((uint32_t)x[11] >> 8);
  x[2] = (uint32_t)((uint32_t)x[12] >> 8);
  x[8] = x[9] + (x[10] << 3);
  x[8] = x[8] + (x[13] << 3);
  x[4] = x[22];
  x[5] = x[23];
  x[25] = x[8] + (128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (18))), 2); x[26] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x30ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[26] >> 4));
  x[9] = (uint32_t)((uint32_t)x[8] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (652))), &t, 4); }
  x[11] = (uint32_t)((uint32_t)x[8] << 16);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[10] << 4);
  x[10] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffff00ULL);
  x[6] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[6]); memcpy((void *)((x[20] + (648))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (21))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (644))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (642))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (640))), 2); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 3))), 8); x[5] = (uint64_t)t; }
  x[0] = x[25];
  x[4] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19DrawPoly_MultiLightPmsssiPK9STAND_TEXi
  x[27] = x[21];
L_55c5e0:;
  x[28] = x[28] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x840ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55c638;
L_55c5ec:;
  x[9] = x[27] + x[28];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_55c5e0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 4); }
  if ((fn != fv)) goto L_55c618;
  x[10] = (uint32_t)((uint32_t)x[10] + (-24));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (16))), &t, 2); }
L_55c618:;
  x[21] = x[27];
  x[27] = x[27] + x[28];
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_55c524;
  x[9] = (uint32_t)((uint32_t)x[9] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (18))), &t, 2); }
  goto L_55c524;
L_55c638:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (48))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_55c668:;
  x[0] = x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_55bdac(0x55bdacUL, (void *)&asm_55bdac);
