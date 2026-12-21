#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x5e5d7c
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

static lift_x01 asm_5e5d7c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  x[28] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (70))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5e5dc0;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (70))), &t, 2); }
  goto L_5e6640;
L_5e5dc0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  x[5] = sp + (92);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (81))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[20] + (24))) + 8), 8); x[25] = (uint64_t)t; }
  x[1] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = x[25];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (81))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5455d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_CamDefencerP11CHAR_ACTIONi
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (62))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x19ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[24] + (-1));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[23] = (uint64_t)t; }
  x[21] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (62))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[9] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 4));
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (56))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (44))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5e6140;
  x[10] = 0x5e5e70ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91a98cUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91a98cUL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc53000UL);
  switch (x[10]) { case 0x5e5e70ULL: goto L_5e5e70; case 0x5e5e98ULL: goto L_5e5e98; case 0x5e5ee4ULL: goto L_5e5ee4; case 0x5e5f0cULL: goto L_5e5f0c; case 0x5e6108ULL: goto L_5e6108; default: abort(); }  // jump table
L_5e5e70:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  if ((fn != fv)) goto L_5e6670;
  x[9] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 4));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 4); }
  goto L_5e6134;
L_5e5e98:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (83))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e6640;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (2185))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2210))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2210))), &t, 1); }
  goto L_5e6640;
L_5e5ee4:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5e6120;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (58))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  x[10] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (62))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (58))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (11))), &t, 1); }
  goto L_5e6120;
L_5e5f0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (2496))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1b2aULL);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 1); }
  if ((!fz && fn == fv)) goto L_5e6134;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (58))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (58))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (10));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (62))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (1));
  x[0] = (uint32_t)(0x74ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (11))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[11] = x[8] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[10] = (uint64_t)t; }
  x[19] = x[11] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5e6134;
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((sp + (16))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + x[10];
  x[10] = x[26] + (164);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((sp + (4))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[22] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)((uint32_t)x[11] + (1279));
  x[24] = x[8] + (410);
  x[8] = (uint32_t)((uint32_t)x[11] + (1024));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (40))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (2048));
  x[21] = 0ULL;
  x[25] = x[26] + (148);
  x[23] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  x[27] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
L_5e5fd8:;
  x[8] = (uint32_t)(0x6667ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[23] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 33);
  x[28] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 1); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 1));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (-80))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[27] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[10] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (3))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + (1024));
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (-64))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[10] = (uint32_t)(0x1fffULL);
  x[8] = (uint32_t)((uint32_t)x[28] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 13);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (-16))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[28] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (36));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (x[21] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (-32))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (1);
  x[23] = (uint32_t)((uint32_t)x[23] + (-64));
  x[24] = x[24] + (14);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = x[25] + (2);
  if (!fc) goto L_5e5fd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 4), 4); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (4))), 4); x[21] = (uint64_t)t; }
  goto L_5e6134;
L_5e6108:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5e6120;
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0xaULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (70))), &t, 2); }
L_5e6120:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (78))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5e6134;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (78))), &t, 1); }
L_5e6134:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5e61c4;
L_5e6140:;
  x[8] = 0ULL;
  x[9] = x[26] + (164);
  x[10] = x[26] + (84);
  goto L_5e6160;
L_5e6150:;
  x[8] = x[8] + (2);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = x[9] + (1);
  if (fz) goto L_5e61c4;
L_5e6160:;
  x[11] = x[10] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (64))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (48))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (-16))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[15] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-5));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (64))), &t, 2); }
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (-16))), &t, 2); }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[11]), &t, 2); }
  if ((((uint32_t)x[13] >> 31) & 1) == 0) goto L_5e619c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (x[8] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (48))), &t, 2); }
L_5e619c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (32))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e6150;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[9]), &t, 1); }
  goto L_5e6150;
L_5e61c4:;
  x[9] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[21] << 8);
  x[10] = (uint32_t)(0x5ULL);
  x[11] = (uint32_t)(0x2ULL);
  x[12] = (uint32_t)(0xffULL);
  goto L_5e61e8;
L_5e61dc:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e6254;
L_5e61e8:;
  x[13] = x[26] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (40))), 1); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_5e6204;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (40))), &t, 1); }
  if (!fz) goto L_5e61dc;
L_5e6204:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (32))), 1); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_5e621c;
  x[14] = (uint32_t)((uint32_t)x[14] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (32))), &t, 1); }
  if (!fz) goto L_5e61dc;
L_5e621c:;
  x[14] = x[26] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[15] + (1));
  x[15] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[14] + (24))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (67))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[16] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5e61dc;
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[13] + (40))), &t, 1); }
  goto L_5e61dc;
L_5e6254:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (79))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5e6264;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (79))), &t, 1); }
L_5e6264:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_5e6274;
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (80))), &t, 1); }
L_5e6274:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ab6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e6624;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (798))), 2); x[13] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (58))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[19] = (uint64_t)t; }
  x[12] = x[12] + (x[13] << 3);
  x[12] = x[12] + (168);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (48))), &t, 8); }
  if ((uint32_t)x[11] == 0) goto L_5e62c0;
L_5e62b0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  x[10] = x[10] + x[12];
  if (!fz) goto L_5e62b0;
L_5e62c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[11]), &t, 4); }
  if ((uint32_t)x[25] == 0) goto L_5e64c8;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[24] & 0xffffULL);
  x[24] = x[10] + (20);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (24))), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[8] + (1032));
  x[28] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  x[21] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  goto L_5e6334;
L_5e6314:;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[26] + (16))), &t, 8); }
L_5e6318:;
  x[8] = x[24] + (24);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[9] = (uint64_t)t; }
  x[24] = x[24] + (14);
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[24] = (fz) ? (uint64_t)x[24] : (uint64_t)(x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e64b4;
L_5e6334:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5e635c;
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[21] << ((uint32_t)x[8] & 31));
  x[11] = x[26] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (100))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  goto L_5e6364;
L_5e635c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0ULL);
L_5e6364:;
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[11] = x[26] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11] + (164)), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (164);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5e6318;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0x400ULL);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (4))), &t, 2); }
  if (!fc) goto L_5e63a4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  goto L_5e63a8;
L_5e63a4:;
  x[9] = (uint32_t)(0x80ULL);
L_5e63a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (81))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)(0x5556ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x55550000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[22]));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[24]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x101ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x10000ULL);
  x[7] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  if ((uint32_t)x[10] == 0) goto L_5e6404;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (6))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (78))), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (72))), &t, 8); }
  if (!fz) goto L_5e6430;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[19] = (uint64_t)t; }
  goto L_5e6490;
L_5e6404:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5e6314;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_5e6314;
L_5e6430:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (85))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (80))), &t, 2); }
  x[8] = x[26] + (x[8] << 1);
  x[13] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(-((uint32_t)x[9] >> 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (82))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (84))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[28]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 16);
  x[19] = (uint32_t)((uint32_t)x[11] - ((uint32_t)x[8] >> 16));
  x[27] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12] * (uint32_t)x[9]);
L_5e6490:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[5] = sp + (72);
  x[4] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_5e6318;
L_5e64b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[27] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (79))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[28] = (uint64_t)t; }
  goto L_5e64d0;
L_5e64c8:;
  x[8] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[8]);
  x[23] = (uint32_t)((uint32_t)x[8] + (1032));
L_5e64d0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (68))), 2); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x59ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  if ((fc && !fz)) goto L_5e6580;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5e6514;
  if ((uint32_t)x[8] == 0) goto L_5e6580;
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0xa2e9ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  goto L_5e6540;
L_5e6514:;
  x[10] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[11] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0xa2e9ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
L_5e6540:;
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (-64));
  x[7] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[21]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xcULL);
  x[1] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9] * (uint32_t)x[8]);
  x[4] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_5e6580:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5e6624;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5e65b8;
  if ((uint32_t)x[8] == 0) goto L_5e6624;
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)(0xa2e9ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 35);
  goto L_5e65e4;
L_5e65b8:;
  x[10] = (uint32_t)(0x5aULL);
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  x[11] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0xa2e9ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x2e8b0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[12]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
L_5e65e4:;
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (64));
  x[7] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[5] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[21]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0xfffffffffffffff4ULL);
  x[1] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9] * (uint32_t)x[8]);
  x[4] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_5e6624:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (178))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5e6640;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (172))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (178))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (172))), &t, 2); }
L_5e6640:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5e67f8;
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
L_5e6670:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (74))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x400ULL);
  x[12] = (uint32_t)(0x4ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (72))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  x[8] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (-6));
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (68))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (74))), &t, 2); }
  if ((fn != fv)) goto L_5e6134;
  x[8] = (uint32_t)(0x20ULL);
  x[19] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (62))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (180))), 2); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb4ULL);
  x[3] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0xfffeULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (178))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (66))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b2aULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[1] = x[25];
  x[3] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2496))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (64))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x91aa48UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_5e67e4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b2aULL);
  x[10] = (uint32_t)(0xc0ULL);
  x[11] = (uint32_t)(0x280000ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (216))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (184))) + 0), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (184))) + 8), 8); x[11] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (240))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (252))), &t, 1); }
  x[9] = (uint32_t)(0x10ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (3))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (241))), &t, 1); }
  x[9] = (uint32_t)(0x3c0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (222))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (260))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (256))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[26] + (244))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (253))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (3))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x500000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (228))), &t, 4); }
  x[11] = (uint32_t)(0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (261))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (257))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (200))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[26] + (200))) + 8), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (242))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[26] + (245))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (254))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (3))), 1); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x30ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (243))), &t, 1); }
  x[11] = (uint32_t)(0x640000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[26] + (234))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[26] + (246))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (255))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (262))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (258))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (3))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  x[11] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[26] + (247))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (263))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (259))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (15))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (17))), &t, 1); }
L_5e67e4:;
  x[0] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  goto L_5e6134;
L_5e67f8:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5e5d7c(0x5e5d7cUL, (void *)&asm_5e5d7c);
