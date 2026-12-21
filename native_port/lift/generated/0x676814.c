#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x576814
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

static lift_x01 asm_576814(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (32))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (229))), 1); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_576900;
  x[10] = 0x576884ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c7fUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915c7fUL);
  switch (x[10]) { case 0x576884ULL: goto L_576884; case 0x5768b0ULL: goto L_5768b0; case 0x5768dcULL: goto L_5768dc; case 0x5768e8ULL: goto L_5768e8; default: abort(); }  // jump table
L_576884:;
  x[1] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb0ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_576cec;
L_5768b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_576910;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_576cdc;
L_5768c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (32))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_576cf8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (235))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_576cf8;
  goto L_576cdc;
L_5768dc:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_576cf8;
  x[8] = (uint32_t)(0x4ULL);
  goto L_576cf4;
L_5768e8:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_576cf8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_576a94;
  x[1] = (uint32_t)(0x15ULL);
  goto L_576ce0;
L_576900:;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  goto L_576cf8;
L_576910:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (229))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_576cd8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_576cd8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x6dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_576aa8;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[24] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_576cd8;
  x[8] = (uint32_t)(0x80ULL);
  x[21] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x577504ULL); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x98ULL);
  x[9] = 0x577504ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x100ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[21] + (56))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (88))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  x[1] = sp + (68);
  x[2] = sp + (64);
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (86))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[27] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[28] = (uint32_t)((uint32_t)x[27] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((x[21] + (64))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0] + (24)), &t, 8); }
  x[0] = x[0] + (24);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)(0x6ULL);
  x[8] = x[19] + x[8] * x[9];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (460))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (254))), 2); x[22] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (1996))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[22] & 0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 2));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (12))), &t, 4); }
  x[25] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[23] = (uint32_t)((uint32_t)x[10] << 4);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[23] >> 7));
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[23] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (20))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[23]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8] * (uint32_t)x[8]);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (24))), &t, 8); }
  x[22] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  if ((uint32_t)x[0] == 0) goto L_576ac0;
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[9] = (uint32_t)(0x38ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  goto L_576ac4;
L_576a94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2211))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c94UL) + (x[8] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915c94UL);
  goto L_576ce0;
L_576aa8:;
  if (!fz) goto L_576cd8;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x577088UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_577088
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_576cdc;
  goto L_5768c8;
L_576ac0:;
  x[8] = (uint32_t)(0ULL);
L_576ac4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[22]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 6);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[1] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (76))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (64))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (80))), &t, 2); }
  x[3] = sp + (52);
  x[4] = sp + (48);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (78))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  x[5] = sp + (36);
  x[0] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[0] = (uint64_t)t; }
  x[3] = sp + (44);
  x[4] = sp + (40);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (258))), 2); x[2] = (uint64_t)t; }
  x[5] = sp + (36);
  x[1] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (52))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (40))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (48))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (16))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (82))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (88))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (92))), &t, 4); }
  x[1] = (uint32_t)(0x6fULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (120))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (96))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (124))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (100))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (128))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (104))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (132))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (76))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (108))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (136))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (112))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (140))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((x[22] + (116))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (144))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (148))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0]);
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[0] = x[8];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  x[3] = sp + (60);
  x[4] = sp + (56);
  x[2] = (uint32_t)(0x6ULL);
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (48))), &t, 8); }
L_576cd8:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_5768c8;
L_576cdc:;
  x[1] = (uint32_t)(0x16ULL);
L_576ce0:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
L_576cec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_576cf4:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_576cf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_576d28;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_576d28:;
  abort();
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[1] = 0ULL;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  x[20] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_576eb8;
  x[10] = 0x576d8cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c83UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915c83UL);
  switch (x[10]) { case 0x576d8cULL: goto L_576d8c; case 0x576e5cULL: goto L_576e5c; case 0x576ea0ULL: goto L_576ea0; case 0x576f00ULL: goto L_576f00; case 0x576f78ULL: goto L_576f78; case 0x576fbcULL: goto L_576fbc; case 0x577070ULL: goto L_577070; default: abort(); }  // jump table
L_576d8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_576ddc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (9))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_576dcc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
L_576dcc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_576ddc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_576e4c;
  x[9] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint64_t t = (uint64_t)(0x577f60ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x78ULL);
  x[8] = 0x577f60ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x1005ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[8] = (uint32_t)(0x728ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xa0000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (32))), &t, 4); }
  x[8] = (uint32_t)(0xe0a0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  x[8] = (uint32_t)(0x1fULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[0]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (48))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (72))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (96))), &t, 1); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (72))), &t, 8); }
L_576e4c:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  goto L_576f70;
L_576e5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_57704c;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x577088UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_577088
  x[1] = (uint32_t)(0x34ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_576e94;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_576e94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_577044;
L_576ea0:;
  if ((((uint32_t)x[20] >> 0) & 1) == 0) goto L_57704c;
  x[1] = (uint32_t)(0x33ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  goto L_576f70;
L_576eb8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_57704c;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[8] = x[8] + x[9];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[8]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (269))), &t, 1); }
  goto L_57704c;
L_576f00:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_576f70;
  x[20] = x[0];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x578344ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (24))), &t, 8); }
  x[1] = sp + (4);
  x[2] = sp;
  x[0] = x[19];
  x[8] = 0x578344ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (44))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[20] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[20] + (32))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (48))), &t, 4); }
  x[3] = (uint64_t)&LIFT_DATA_AT(0x915d20UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
L_576f70:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  goto L_577044;
L_576f78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_57704c;
  x[1] = (uint32_t)(0x32ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x91ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_57703c;
L_576fbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2209))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2209))), &t, 1); }
  if (!fc) goto L_57704c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x70ULL);
  x[9] = (uint32_t)(0x1a20ULL);
  x[13] = (uint32_t)(0x400ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (254))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[9] = x[8] + x[9];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (258))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1a28ULL);
  x[12] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (14))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (x[11] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (6704))), &t, 4); }
L_57703c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2208))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2209))), &t, 1); }
L_577044:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
L_577048:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2208))), &t, 1); }
L_57704c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_577084;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_577070:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_57704c;
  x[8] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_577048;
L_577084:;
  abort();
  sp = sp + (-304);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  x[29] = sp + (288);
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[29] + (-120))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-104))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (160))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (128))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (108))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5774cc;
  x[8] = (uint32_t)(0x80ULL);
  x[20] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x57771cULL); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x19a0ULL);
  x[9] = 0x57771cULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[23] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[20] + (16))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c9aUL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[23] << 1))), 2); x[8] = (uint64_t)t; }
  x[1] = sp + (124);
  x[2] = sp + (120);
  x[0] = x[19];
  x[27] = x[20];
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[20] + (24))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 4); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 4), 4); x[24] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[25] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x6eULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  x[22] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (96))), &t, 8); }
  if ((uint32_t)x[23] == 0) goto L_5771b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[27] + (34))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5774cc;
  x[23] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[0] = x[29] + (-120);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = x[23];
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  x[2] = (uint32_t)((uint32_t)x[23] << 1);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[23] = (uint64_t)t; }
  x[0] = sp + (128);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915ce0UL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  goto L_5772a0;
L_5771b0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (34))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_577244;
  x[23] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[27] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[2] = (uint32_t)((uint32_t)x[8] << 1);
  x[0] = sp + (128);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915cb8UL);
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5771f4;
  x[8] = 0ULL;
  goto L_57722c;
L_5771f4:;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x910970UL)), 16); v[0] = (u128)t; }
  x[8] = x[23] & 0xfffffffffffffff0ULL;
  x[9] = x[29] + (-120);
  v[1] = ((u128)0x101010101010101ULL << 64) | 0x101010101010101ULL;
  v[2] = ((u128)0x1010101010101010ULL << 64) | 0x1010101010101010ULL;
  x[10] = x[8];
L_577210:;
  v[3] = (v[0] & v[1]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  { u128 t = (u128)(v[3]); memcpy((void *)(x[9]), &t, 16); }
  x[9] = x[9] + (16);
  v[0] = lift_vi(0, v[0], v[2], 8, 16);
  if (!fz) goto L_577210;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_577244;
L_57722c:;
  x[9] = x[29] + (-120);
L_577230:;
  x[10] = (uint32_t)((uint32_t)x[8] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (x[8] << 0))), &t, 1); }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_577230;
L_577244:;
  x[23] = (uint32_t)(0x28ULL);
  x[27] = x[29] + (-120);
  x[28] = sp + (128);
L_577250:;
  x[0] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 1); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x14ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-120))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (x[8] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[0] << 32)) >> 32) << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (128))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  x[23] = (uint32_t)x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (128))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (x[8] << 0))), &t, 2); }
  if (!fz) goto L_577250;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5774cc;
L_5772a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[25] - (uint32_t)x[26]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (16))), 8); x[25] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[20] << 8);
  x[8] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[24] * (uint32_t)x[11]);
  x[21] = (uint32_t)((uint32_t)x[8] << 8);
  { uint64_t e = (uint32_t)((uint32_t)x[27]); v[0] = lift_vsplat(e, 4); }
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[11] << 1));
  x[20] = (uint32_t)((uint32_t)x[9] << 8);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { uint64_t e = (uint32_t)((uint32_t)x[21]); v[0] = lift_vsplat(e, 4); }
  x[28] = 0ULL;
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  x[24] = x[29] + (-120);
  x[8] = (uint32_t)((uint32_t)x[10] << 8);
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (48))), &t, 16); }
  { uint64_t e = (uint32_t)((uint32_t)x[20]); v[0] = lift_vsplat(e, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (32))), &t, 16); }
  x[26] = (uint64_t)&LIFT_DATA_AT(0x915caaUL);
L_5772f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  x[9] = x[25] + (317);
  x[23] = x[28] + (x[28] << 2);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (316))), &t, 1); }
  x[8] = (uint32_t)(0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (319))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_577324;
  x[8] = (uint32_t)((uint32_t)x[23] + (1));
  goto L_577330;
L_577324:;
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
L_577330:;
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 16), 16); v[0] = (u128)t; }
  x[9] = x[25];
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9] + (232)), &t, 16); }
  x[9] = x[9] + (232);
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[9] + (-28))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[9] + (-28))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[9] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[9] + (52))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (88))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (108))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (90))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (92))), &t, 1); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (-120))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (-60))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (-104))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (-44))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (16))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (-100))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (-84))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (36))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (-80))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[9] + (-20))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (-64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[9] + (-4))), &t, 4); }
  if ((uint32_t)x[8] == 0) goto L_5773b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xfffffffffffffff0ULL);
  x[1] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (292))), &t, 4); }
  x[8] = sp + (128);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 1))), 2); x[23] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[24] = (uint32_t)((uint32_t)x[0]);
  goto L_5773fc;
L_5773b4:;
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (20));
  x[0] = (uint32_t)(0xffffffffffffffd0ULL);
  x[1] = (uint32_t)(0x30ULL);
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (292))), &t, 4); }
  x[8] = sp + (128);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[28] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x70ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[24] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[23] = (uint32_t)((uint32_t)x[0]);
L_5773fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[24] + (uint32_t)x[23]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[25] + (300))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (296))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[24] = x[29] + (-120);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (304))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (1996))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (308))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (312))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (x[28] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_577488;
  x[0] = (uint32_t)(0x100ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[23] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x14ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (308))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[0] + (32));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[0] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (308))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (304))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] + (24));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (304))), &t, 4); }
L_577488:;
  x[23] = 0ULL;
L_57748c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (x[23] << 0))), 1); x[2] = (uint64_t)t; }
  x[3] = sp + (116);
  x[4] = sp + (112);
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[25] + (x[23] << 3))), &t, 8); }
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_57748c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  x[28] = x[28] + (1);
  x[25] = x[25] + (328);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (38))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5772f8;
L_5774cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_577500;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (304);
  return lift_x01{x[0], x[1]};
L_577500:;
  abort();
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
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915938UL)), 8); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (56))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[26] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (14))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[8] = (uint64_t)t; }
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[5] = sp + (12);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (82))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (64))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (64))) + 4), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (72))), 4); x[11] = (uint64_t)t; }
  x[24] = x[8] + (1120);
  x[22] = (uint32_t)((uint32_t)x[9] >> 8);
  x[23] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  x[0] = (uint32_t)((uint32_t)x[22]);
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[3] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[5] = x[8] + (20);
  x[4] = (uint32_t)((uint32_t)x[26] + (1540));
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a13ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5776e8;
  x[8] = (uint32_t)((uint32_t)x[22] << 16);
  x[8] = (uint32_t)((uint32_t)x[8] + (10485760));
  x[9] = (uint32_t)(0x5400000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_577624;
  x[8] = (uint32_t)((uint32_t)x[23] << 16);
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (9961472));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2780000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_577634;
L_577624:;
  x[24] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_577698;
  goto L_577640;
L_577634:;
  x[24] = (uint32_t)(0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_577698;
L_577640:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[0] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[3] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[4] = x[21];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_577698;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_577688;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5350e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_NoiseArrowP11CHAR_ACTION
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_TripleDistressP11CHAR_ACTION
L_577688:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (792))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (88))), &t, 1); }
L_577698:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 8); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (89))), 1); x[12] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  v[0] = lift_vi(0, v[0], v[1], 32, 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 4); }
  if ((uint32_t)x[12] == 0) goto L_5776dc;
  if ((uint32_t)x[24] == 0) goto L_5776e8;
L_5776d0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  goto L_5776e8;
L_5776dc:;
  if ((uint32_t)x[24] != 0) goto L_5776d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5776d0;
L_5776e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_577718;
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
L_577718:;
  abort();
  sp = sp + (-336);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  x[29] = sp + (320);
  x[19] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (34))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_577760;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (34))), &t, 2); }
  goto L_577f2c;
L_577760:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-152))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (136))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (512))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (523))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (512))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_577efc;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (80))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (36))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[25] = (uint64_t)t; }
  x[22] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (88))), &t, 8); }
  x[9] = x[9] << 1;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0ULL);
  x[21] = x[0] + (512);
  x[23] = (uint32_t)(0x400ULL);
  x[24] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (116))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (144))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (120))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (324))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_577810;
L_5777f0:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_5777f4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  x[25] = x[25] + (328);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_577ec8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (324))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5777f0;
L_577810:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (320))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_577868;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (320))), &t, 2); }
  if (!fz) goto L_5777f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (112))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915ca2UL) + (x[11] << 0))), 2); x[0] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c9eUL) + (x[11] << 0))), 2); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (232))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915ca6UL) + (x[11] << 0))), 2); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] >> 8);
  x[2] = (uint32_t)((uint32_t)x[9] >> 8);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x915ca6UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_577ec0;
L_577868:;
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (152))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((sp + (152))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (322))), 2); x[8] = (uint64_t)t; }
  x[19] = x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (112))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (172))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (232))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  x[3] = x[29] + (-100);
  x[4] = x[29] + (-104);
  x[5] = x[29] + (-108);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (322))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (116))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (176))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (236))), 4); x[10] = (uint64_t)t; }
  x[3] = x[29] + (-112);
  x[0] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[2] = (uint32_t)((uint32_t)x[10] >> 8);
  x[4] = x[29] + (-116);
  x[5] = x[29] + (-120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[0] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[1] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[0]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[11] = x[8];
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 1));
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[9] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[27] = 0ULL;
  x[20] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (160))), &t, 8); }
  x[25] = (uint32_t)(-(uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[24] = (uint32_t)(0xb0ULL);
L_577960:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[8] = (uint64_t)t; }
  x[23] = x[21];
  x[3] = x[29] + (-112);
  x[4] = x[29] + (-116);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 3))), 8); x[21] = (uint64_t)t; }
  x[8] = x[8] + x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-60))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (60))), 4); x[8] = (uint64_t)t; }
  x[5] = x[29] + (-120);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  x[28] = x[27] + (1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[0] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  x[1] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)(0x800ULL);
  x[11] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  x[12] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[27] << 5);
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffULL);
  x[14] = (uint32_t)((uint32_t)x[14] & 0xffffff80ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(0x780ULL);
  x[14] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[14]);
  x[15] = (uint32_t)(0x8889ULL);
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x88880000ULL);
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[15]);
  x[16] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[15] = x[15] >> 32;
  x[17] = (uint32_t)((uint32_t)x[16] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[13] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[25]);
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 10));
  x[12] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[10] = (uint64_t)t; }
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 3));
  x[11] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[11]);
  x[15] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[14] >> 31));
  x[16] = (uint32_t)((uint32_t)x[11] + (4095));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  x[15] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9]);
  x[17] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[15] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[17] << 16));
  x[0] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[22] + (524))), &t, 4); }
  x[17] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[10]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[0] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  x[16] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[17] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[22] + (540))), &t, 4); }
  x[16] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[0]);
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[20]);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[0]);
  x[16] = (uint32_t)((uint32_t)x[16] + ((uint32_t)x[17] << 16));
  x[13] = (uint32_t)((uint32_t)x[15] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[22] + (532))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[22] + (548))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[0] = (uint64_t)t; }
  x[4] = x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[17] + (421))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[1]);
  x[0] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[0]);
  x[17] = x[16] + (x[17] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (6512))), 2); x[17] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[3] = (uint32_t)((uint32_t)x[15] << 8);
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  x[1] = (uint32_t)((uint32_t)x[1] + (-256));
  x[3] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[3]);
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  x[1] = (uint32_t)((uint32_t)x[1] | (uint32_t)x[13]);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xff00ULL) | (((uint32_t)x[15] << 8) & 0xff00ULL));
  x[15] = x[16] + (x[17] << 5);
  x[15] = x[15] + (x[2] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (5424))), 2); x[15] = (uint64_t)t; }
  x[17] = x[16] + (x[17] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (6448))), 2); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (552))), &t, 4); }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | (((uint32_t)x[15] << 16) & 0xffff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[22] + (528))), &t, 4); }
  x[13] = (uint32_t)(0x9fULL);
  x[13] = (uint32_t)((uint32_t)x[17] & (uint32_t)x[13]);
  x[0] = (uint32_t)(0x101ULL);
  x[13] = (uint32_t)((uint32_t)x[13] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[22] + (544))), &t, 4); }
  x[0] = (uint32_t)(((uint32_t)x[0] & ~0xffff0000ULL) | 0x10000ULL);
  x[1] = (uint32_t)(0x2e000000ULL);
  x[13] = (uint32_t)((uint32_t)x[13] | 0x200000ULL);
  x[14] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[14] * (uint32_t)x[0]);
  x[13] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[22] + (520))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[22] + (536))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1384))), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[23]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[23]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[23] + (32))), 16); v[2] = (u128)t; }
  x[21] = x[23];
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0xeULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[13]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[13]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[13] + (32))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1120))), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[15] = (uint64_t)t; }
  x[25] = (uint32_t)(-(uint32_t)x[11]);
  x[24] = x[24] + (4);
  x[27] = x[28];
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (1120))), 8); x[14] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[12]);
  x[13] = (x[13] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[19] + (1120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (1384))), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + (48);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[13] + (1384))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-104))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-108))), &t, 2); }
  if (!fz) goto L_577960;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)(0x120ULL);
L_577bd0:;
  x[9] = x[25] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-124))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-64))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-4))), 4); x[12] = (uint64_t)t; }
  x[8] = x[8] + (-4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xe8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (-120))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (-60))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[9]), &t, 4); }
  if (!fz) goto L_577bd0;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915d08UL)), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915d18UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (112))), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (172))), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (232))), 4); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[29] + (-144))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-128))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (292))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (116))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (152))), 4); x[19] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[24] >> 8));
  x[8] = (uint32_t)((uint32_t)x[8] >> 10);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-138))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (296))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[29] + (-128))), &t, 2); }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[20] >> 8));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-136))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (132))), &t, 4); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (317))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_577d84;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (136))), 8); x[1] = (uint64_t)t; }
  x[4] = x[29] + (-144);
  x[2] = (uint32_t)((uint32_t)x[13]);
  x[3] = (uint32_t)((uint32_t)x[12]);
  x[5] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint32_t)x[13]);
  x[28] = (uint32_t)((uint32_t)x[12]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[13] = (uint32_t)((uint32_t)x[27]);
  x[12] = (uint32_t)((uint32_t)x[28]);
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_577d84;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (100))), &t, 4); }
  if ((uint32_t)x[8] != 0) goto L_577d54;
  x[0] = (uint32_t)(0x10ULL);
  x[1] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x7ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xc0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x28ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  x[4] = (uint32_t)(0x2dULL);
  x[5] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x78ULL);
  x[7] = (uint32_t)(0x68ULL);
  x[8] = (uint32_t)(0x38ULL);
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[28]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0x40ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  x[8] = (uint32_t)(0x68ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  x[3] = (uint32_t)(0x20ULL);
  x[4] = (uint32_t)(0x30ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x14ULL);
  x[8] = (uint32_t)(0x78ULL);
  x[2] = (uint32_t)((uint32_t)x[24]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
L_577d54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[24] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (792))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (317))), 1); x[8] = (uint64_t)t; }
  x[0] = x[24];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (317))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5350e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_NoiseArrowP11CHAR_ACTION
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_TripleDistressP11CHAR_ACTION
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[24] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[28]);
  x[13] = (uint32_t)((uint32_t)x[27]);
L_577d84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (319))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_577e4c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (304))), 4); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (32))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (308))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (312))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  if (!fz) goto L_577dbc;
  if ((((uint32_t)x[20] >> 31) & 1) != 0) goto L_577dc4;
L_577db0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (319))), &t, 1); }
  goto L_577e48;
L_577dbc:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_577db0;
L_577dc4:;
  x[21] = x[25];
  x[25] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[12]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (132))), 4); x[9] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[20] * (uint32_t)x[20]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25] * (uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  if ((uint32_t)x[0] == 0) goto L_577e00;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  if ((uint32_t)x[9] == 0) goto L_577e08;
  x[9] = (uint32_t)(0xeULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  goto L_577e10;
L_577e00:;
  x[8] = (uint32_t)(0ULL);
  goto L_577e10;
L_577e08:;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] << 1);
L_577e10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (292))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (296))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (300))), 4); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[20]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[10] = (uint32_t)((uint32_t)x[12] + (uint64_t)((int32_t)(uint32_t)x[11] >> 6));
  x[8] = (uint32_t)((uint32_t)x[13] + (uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[25] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (292))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (296))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (300))), &t, 4); }
  x[21] = x[23];
L_577e48:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (100))), 4); x[20] = (uint64_t)t; }
L_577e4c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (292))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (112))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (296))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (172))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (300))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (232))), 4); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[24] + (40960));
  x[14] = (uint32_t)((uint32_t)x[14] >> 8);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x540ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (112))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (172))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[25] + (232))), &t, 4); }
  if ((fc && !fz)) goto L_577ea0;
  x[8] = (uint32_t)(0x9800ULL);
  x[8] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x279ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_577eac;
L_577ea0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (324))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (324))), &t, 1); }
L_577eac:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (156))), 4); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[28] = (uint64_t)t; }
  x[23] = (uint32_t)(0x400ULL);
  x[24] = (uint32_t)(0x800ULL);
L_577ec0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  goto L_5777f4;
L_577ec8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  if ((uint32_t)x[9] != 0) goto L_577f04;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[19] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_577f08;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[10] = (uint32_t)(0x201ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (38))), 2); x[8] = (uint64_t)t; }
  goto L_577f08;
L_577efc:;
  x[20] = (uint32_t)(0ULL);
  goto L_577f08;
L_577f04:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[19] = (uint64_t)t; }
L_577f08:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_577f2c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-152))), 8); x[9] = (uint64_t)t; }
  x[0] = x[26];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2210))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2210))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_577f2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_577f5c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (336);
  return lift_x01{x[0], x[1]};
L_577f5c:;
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
  if (!fz) goto L_578048;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[22] + (34))), &t, 1); }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_578048;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 8); x[19] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_577ffc;
  x[8] = x[23] + (-1);
  x[9] = (uint32_t)(0x18ULL);
  x[9] = x[19] + x[8] * x[9];
L_577fd8:;
  { u128 t = 0; memcpy(&t, (const void *)((x[9] + (-24))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (-8))), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (-1);
  x[11] = x[9] + (-24);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (16))), &t, 8); }
  x[9] = x[11];
  if ((!fz && fn == fv)) goto L_577fd8;
L_577ffc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xaULL);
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
L_578048:;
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
  if ((uint32_t)x[23] == 0) goto L_5782cc;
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
  if ((uint32_t)x[8] != 0) goto L_578100;
L_5780e8:;
  x[28] = (uint32_t)((uint32_t)x[28] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[27] + (24);
  if (fz) goto L_5782d0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[27]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5780e8;
L_578100:;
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
  if ((uint32_t)x[8] == 0) goto L_578154;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (44))), &t, 4); }
  goto L_578170;
L_578154:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (44))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  x[8] = (uint32_t)(0xfbffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (44))), &t, 4); }
L_578170:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[10] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  x[9] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[9] = (uint32_t)((uint32_t)x[9] << 7);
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
  if ((uint32_t)x[26] == 0) goto L_5782b4;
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
  goto L_578278;
L_578238:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[24]);
L_578254:;
  x[5] = x[21];
  x[7] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
L_578260:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[19] : (uint64_t)(x[25]);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[26] = (uint64_t)r; }
  x[26] = (uint32_t)x[26];
  x[21] = x[21] + x[8];
  if (fz) goto L_5782a8;
L_578278:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_578238;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[8]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_578260;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (60))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[3] = (uint64_t)t; }
  x[0] = x[20];
  x[4] = (uint32_t)((uint32_t)x[22]);
  goto L_578254;
L_5782a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (1))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (40))), 4); x[24] = (uint64_t)t; }
L_5782b4:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (1))), &t, 1); }
  if (!fz) goto L_5780e8;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[27]), &t, 1); }
  goto L_5780e8;
L_5782cc:;
  x[24] = (uint32_t)(0ULL);
L_5782d0:;
  if ((uint32_t)x[24] != 0) goto L_57830c;
  { int8_t t = 0; memcpy(&t, (const void *)((x[22] + (11))), 1); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) == 0) goto L_57830c;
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
L_57830c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_578340;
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
L_578340:;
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
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (50))), 2); x[9] = (uint64_t)t; }
  { int8_t t = 0; memcpy(&t, (const void *)((x[0] + (44))), 1); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (24))), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 0), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (32))) + 4), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[22] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (50))), &t, 2); }
  if ((fc && !fz)) goto L_578b8c;
  x[10] = 0x5783b4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915c8aUL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915c8aUL);
  switch (x[10]) { case 0x5783b4ULL: goto L_5783b4; case 0x57867cULL: goto L_57867c; case 0x57869cULL: goto L_57869c; case 0x5786d0ULL: goto L_5786d0; case 0x57890cULL: goto L_57890c; default: abort(); }  // jump table
L_5783b4:;
  x[8] = (uint32_t)(0x1cULL);
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  x[10] = (uint32_t)(0x1800ULL);
  x[6] = (uint32_t)(0x2aULL);
  x[7] = (uint32_t)(0x1aULL);
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915d50UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x915d48UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  x[26] = (uint32_t)((uint32_t)x[0] + (38));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[27] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[28] = (uint32_t)((uint32_t)x[0] + (112));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0] + (96));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[25] = (uint32_t)((uint32_t)x[0] + (14));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = (uint32_t)((uint32_t)x[27]);
  x[6] = (uint32_t)((uint32_t)x[28]);
  x[7] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[9] = (uint32_t)(0xcULL);
  x[8] = (uint32_t)(0x1800ULL);
  x[6] = (uint32_t)(0x2aULL);
  x[7] = (uint32_t)(0x1aULL);
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915d50UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x915d48UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0] + (38));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[27] = (uint32_t)((uint32_t)x[0] + (112));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[28] = (uint32_t)((uint32_t)x[0] + (96));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[25] = (uint32_t)((uint32_t)x[0] + (14));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0xcULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  x[8] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[26]);
  x[6] = (uint32_t)((uint32_t)x[27]);
  x[7] = (uint32_t)((uint32_t)x[28]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[8] = (uint32_t)(0x1cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (32))), &t, 2); }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 4); }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)(0x1800ULL);
  x[6] = (uint32_t)(0x2aULL);
  x[7] = (uint32_t)(0x1aULL);
  x[0] = x[19];
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[5] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x915d50UL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x915d48UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0] + (38));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[25] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)((uint32_t)x[0] + (112));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[27] = (uint32_t)((uint32_t)x[0] + (96));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[28] = (uint32_t)((uint32_t)x[0] + (14));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)(0x32ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  x[6] = (uint32_t)((uint32_t)x[26]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[26] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x18ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  x[8] = (uint32_t)(0x40ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[24]);
  x[5] = (uint32_t)((uint32_t)x[25]);
  x[7] = (uint32_t)((uint32_t)x[27]);
  { uint16_t t = (uint16_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[8] = (uint32_t)(0x58ULL);
  x[4] = (uint32_t)(0x4ULL);
  x[5] = (uint32_t)(0x19ULL);
  x[6] = (uint32_t)(0x46ULL);
  x[7] = (uint32_t)(0x46ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b6fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z19Set_GlobalLensFlareP11CHAR_ACTIONssssssss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[8] = (uint64_t)t; }
  goto L_578924;
L_57867c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-120));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (48))), &t, 2); }
  if ((!fz && fn == fv)) goto L_57892c;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (48))), &t, 2); }
  goto L_578924;
L_57869c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (46))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int8_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (46))), &t, 1); }
  if ((fn != fv)) goto L_57892c;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (46))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2210))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2210))), &t, 1); }
  goto L_57892c;
L_5786d0:;
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0x3cULL);
  x[10] = (uint32_t)(0x48ULL);
  x[3] = (uint32_t)(0x38ULL);
  x[4] = (uint32_t)(0x26ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x22ULL);
  x[7] = (uint32_t)(0x4ULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  x[25] = (uint32_t)(0x38ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[24] = (uint32_t)(0x40ULL);
  x[8] = (uint32_t)(0x68ULL);
  x[9] = (uint32_t)(0x80ULL);
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x28ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1cULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x10ULL);
  x[9] = (uint32_t)(0x30ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x38ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x32ULL);
  x[25] = (uint32_t)(0xaULL);
  x[4] = (uint32_t)(0x32ULL);
  x[5] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x70ULL);
  x[7] = (uint32_t)(0x64ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[8] = (uint32_t)(0x36ULL);
  x[9] = (uint32_t)(0x5ULL);
  x[4] = (uint32_t)(0x2dULL);
  x[5] = (uint32_t)(0x24ULL);
  x[6] = (uint32_t)(0x70ULL);
  x[7] = (uint32_t)(0x64ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[23]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[3] = (uint32_t)((uint32_t)x[22]);
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x1eULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  x[1] = (uint32_t)(0x14ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0xc0ULL);
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x514ebcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_VibratePaddiiii
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915d6aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[24] = x[0];
  x[3] = x[0] + (768);
  x[4] = x[0] + (770);
  x[5] = x[0] + (772);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (768))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffd800ULL);
  x[0] = (uint32_t)(0x8cULL);
  x[1] = (uint32_t)(0xfff4ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 6));
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 32;
  x[8] = x[8] >> 63;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[9] = (uint32_t)(0xffffffffffffffc6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3aULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x39ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x39ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[25] = (uint32_t)((uint32_t)x[8] + (64));
  x[24] = (uint32_t)((uint32_t)x[25] | 0x7f00ULL);
  x[2] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[0] = (uint32_t)(0x8cULL);
  x[1] = (uint32_t)(0x8ULL);
  x[2] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[2] = (uint32_t)((uint32_t)x[25] | 0x7000ULL);
  x[0] = (uint32_t)(0x8dULL);
  x[1] = (uint32_t)(0xffe8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[8] = (uint64_t)t; }
  goto L_578924;
L_57890c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3c01ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (48))), &t, 2); }
  if ((!fz && fn == fv)) goto L_57892c;
L_578924:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (44))), &t, 1); }
L_57892c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_578afc;
  x[3] = sp + (84);
  x[4] = sp + (80);
  x[5] = sp + (76);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x68ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x88ULL);
  x[23] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  x[21] = x[8] + (152);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
  x[10] = (uint32_t)(0xf0ULL);
  x[25] = (uint32_t)(0xe8ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[10] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[10]);
  x[24] = (uint32_t)(0xe0ULL);
  x[11] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[8] >> 10);
  x[8] = (uint32_t)((uint32_t)x[10] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[12] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[24]);
  x[14] = (uint32_t)((uint32_t)x[11] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[9] << 5);
  x[10] = (uint32_t)((uint32_t)x[12] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[14] = (uint32_t)((uint32_t)x[13] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[9] + (127));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  x[4] = (uint32_t)(((uint32_t)x[14] >> 3) & 0x1ffffffULL);
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[8] = (uint32_t)((uint32_t)x[13] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[27] = (uint32_t)(0x3ULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  x[0] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0x38ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (76))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[9] = (uint32_t)(0xf0ULL);
  x[9] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[23]);
  x[10] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[25]);
  x[13] = (uint32_t)((uint32_t)x[9] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[24]);
  x[12] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[22] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[28]);
  x[14] = (uint32_t)((uint32_t)x[10] + (127));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[11] + (127));
  x[13] = (uint32_t)((uint32_t)x[12] << 5);
  x[3] = (uint32_t)((uint32_t)x[8] >> 9);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (80))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[10] = (uint32_t)((uint32_t)x[13] + (127));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[12] + (127));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[3] << 1));
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[4] = (uint32_t)(((uint32_t)x[13] >> 3) & 0x1ffffffULL);
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[7] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 7));
  x[8] = (uint32_t)((uint32_t)x[10] >> 7);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_578afc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_578b94;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (50))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x8e39ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x38e30000ULL);
  x[9] = x[8] * x[9];
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 33);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 3));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_578b94;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x358ULL);
  x[9] = (uint32_t)(0x40ULL);
  x[10] = (uint32_t)(0x60ULL);
  x[11] = (uint32_t)(0x70ULL);
  x[1] = (uint32_t)(0xfffeULL);
  x[3] = (uint32_t)(0x1aULL);
  x[4] = (uint32_t)(0x90ULL);
  x[5] = (uint32_t)(0xcULL);
  x[6] = (uint32_t)(0x1aULL);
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
  goto L_578b94;
L_578b8c:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
L_578b94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_578bc4;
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
L_578bc4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_576814(0x576814UL, (void *)&asm_576814);
