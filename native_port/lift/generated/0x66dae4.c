#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x56dae4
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

static lift_x01 asm_56dae4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (48))), &t, 8); }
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
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52af8UL)), 8); x[26] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_56dfa0;
  x[8] = (uint32_t)(0x80ULL);
  x[19] = x[0];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(0x56dfd4ULL); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xb18ULL);
  x[21] = (uint32_t)(0x1ULL);
  x[9] = 0x56dfd4ULL;
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[8] = (uint64_t)t; }
  x[23] = x[19];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23] + (24)), &t, 8); }
  x[23] = x[23] + (24);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (64))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[23] + (68))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (72))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56db94;
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (92))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56db94;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (86))), &t, 2); }
L_56db94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[1] = sp + (36);
  x[2] = sp + (32);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (91))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[8] = (uint64_t)t; }
  x[0] = x[20];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (84))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (89))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c968UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Get_CharHeadPointP11CHAR_ACTIONPiS1_
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 4), 4); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[24] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[10]);
  x[22] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56dc20;
  x[1] = (uint32_t)(0x64ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (90))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[11] = (uint32_t)(0xfffeULL);
  x[10] = (uint32_t)(0ULL);
  x[8] = x[20] + x[9] * x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (460))), &t, 2); }
  goto L_56dd40;
L_56dc20:;
  x[1] = (uint32_t)(0x65ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (90))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (188))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (244))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (300))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (356))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (412))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (468))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (524))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (580))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (636))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (692))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (748))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (804))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (860))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (916))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (972))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1028))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1084))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1140))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1196))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1252))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1308))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1364))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1420))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1476))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1532))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1588))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1644))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1700))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1756))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1812))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1868))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1924))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (1980))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2036))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2092))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2148))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2204))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2260))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2316))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2372))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2428))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2484))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2540))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2596))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2652))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2708))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2764))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2820))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0xcULL);
  x[0] = x[19];
  x[1] = x[20];
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x56ee78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_56ee78
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (428))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (92))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[8] = x[20] + x[9] * x[8];
  x[8] = x[8] + (460);
  if ((uint32_t)x[10] == 0) goto L_56dd34;
  x[10] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  goto L_56dd40;
L_56dd34:;
  x[10] = (uint32_t)(0xffd0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  x[10] = (uint32_t)(0x38ULL);
L_56dd40:;
  x[11] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[21] << 8);
  x[11] = x[20] + x[9] * x[11];
  x[9] = (uint32_t)((uint32_t)x[22] << 8);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (462))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (44))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2824))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (48))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (88))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2825))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (52))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (92))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2826))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (56))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (96))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2827))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (60))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (100))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2828))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (64))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (104))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2829))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (68))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (108))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2830))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (72))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (112))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2831))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (76))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (116))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2832))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (80))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (120))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2833))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (84))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (124))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (2824))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[24] + (2834))), &t, 1); }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (128))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[19] + (64))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2210))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (254))), 2); x[23] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (256))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56decc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2211))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56deb0;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[24]) : (uint64_t)(uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_56deb0;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x10ULL);
  x[24] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
L_56deb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1996))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[27] = (uint32_t)(((uint32_t)x[8] >> 3) & 0x1ffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[24]);
  goto L_56ded8;
L_56decc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1996))), 1); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)((uint32_t)x[24] + (-16));
L_56ded8:;
  x[24] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[21]);
  x[9] = (uint32_t)((uint32_t)x[24] - (uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (258))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9] * (uint32_t)x[9]);
  x[27] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25isqrtEj
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(((uint32_t)x[0]) ? ((uint32_t)x[8] / (uint32_t)x[0]) : 0);
  x[10] = (uint32_t)(0x52ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (76))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  x[10] = (uint32_t)((uint32_t)x[10] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (80))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 6);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (78))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (28);
  x[4] = sp + (24);
  x[5] = sp + (12);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (258))), 2); x[2] = (uint64_t)t; }
  x[3] = sp + (20);
  x[4] = sp + (16);
  x[5] = sp + (12);
  x[0] = (uint32_t)((uint32_t)x[23]);
  x[1] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (28))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (24))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  x[8] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
L_56dfa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56dfd0;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[27] = (uint64_t)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_56dfd0:;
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
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x91595cUL)), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915952UL)), 16); v[1] = (u128)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (138))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (128))), &t, 16); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[0] + (84))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_56e030;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (84))), &t, 2); }
  goto L_56ee44;
L_56e030:;
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x915938UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (421))), 1); x[19] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (14))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (96))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52af8UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (82))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (4))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (512))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[8] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (523))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (512))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[9] = x[0] + (512);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (44))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (88))), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[22] = x[0];
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  x[3] = x[29] + (-100);
  x[4] = x[29] + (-104);
  x[5] = x[29] + (-116);
  x[23] = x[8] + (1120);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 4); x[10] = (uint64_t)t; }
  x[3] = x[29] + (-108);
  x[0] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint32_t)x[9] >> 8);
  x[2] = (uint32_t)((uint32_t)x[10] >> 8);
  x[4] = x[29] + (-112);
  x[5] = x[29] + (-120);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x800ULL);
  x[9] = (uint32_t)(0x400ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[8] >> 21) & 0x3ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[26] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 58));
  x[8] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[26]);
  x[10] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[28] = 0ULL;
  x[12] = (uint32_t)((uint32_t)x[19] + (1540));
  x[19] = (uint32_t)(0x580ULL);
  x[24] = (uint32_t)(0x5cULL);
  x[20] = (uint32_t)(-(uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (92))), &t, 4); }
  goto L_56e3a0;
L_56e1b0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e33fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7SinCos25rrtanEii
  x[8] = (uint32_t)(0x400ULL);
  x[9] = (uint32_t)(0x800ULL);
  x[10] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-120))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-108))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 2); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[15] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[28] + (2));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[20]);
  x[26] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  x[11] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[26] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[11] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[10] + (4095));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[10]));
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[11] = (uint32_t)((uint32_t)x[21] + (uint32_t)x[9]);
  x[15] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[15] << 16));
  x[16] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (524))), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[13]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[16] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[21]);
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[15] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (532))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[25]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[16]);
  x[11] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[14] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (536))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[16]);
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[15] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (528))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (91))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)(0xaaabULL);
  x[11] = x[11] + (x[11] << 1);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x915946UL) + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[16] = (uint64_t)t; }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[11] = (uint64_t)t; }
  x[12] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[19] * (uint64_t)(uint32_t)(uint32_t)x[12]);
  x[12] = x[12] >> 35;
  x[16] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[16]);
  x[14] = (uint32_t)(0x2a000000ULL);
  x[15] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[15]);
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[16] << 1);
  x[11] = (uint32_t)((uint32_t)x[11] << 9);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0x1ffffffULL) | (((uint32_t)x[15] >> 7) & 0x1ffffffULL));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffff00ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffff0000ULL);
  x[12] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[22] + (520))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[12] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x20ULL);
  x[15] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12]) + 16), 16); v[1] = (u128)t; }
  x[1] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1384))), 8); x[11] = (uint64_t)t; }
  x[20] = (uint32_t)(-(uint32_t)x[10]);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[14] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[11]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[12] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[12] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (1384))), 8); x[28] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-116))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[29] + (-104))), &t, 2); }
  x[25] = x[28] + (32);
  x[8] = x[28] + (48);
  x[0] = x[25];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[11] + (1384))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dbb48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawModeEP7DR_MODEiiiPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (32))), 8); x[9] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (-128));
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[24] + (4);
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[28] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[28] = x[27];
  x[25] = (x[25] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[23]), &t, 8); }
  x[25] = (uint32_t)((uint32_t)x[21]);
  if (fz) goto L_56e444;
L_56e3a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  x[3] = x[29] + (-108);
  x[4] = x[29] + (-112);
  x[5] = x[29] + (-120);
  x[8] = x[8] + x[24];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-88))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-44))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[27] = x[28] + (1);
  x[0] = (uint32_t)((uint32_t)x[9] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[8] >> 8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  if ((uint32_t)x[28] == 0) goto L_56e3fc;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56e1b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[8] = (uint64_t)t; }
  x[7] = (uint32_t)(0x3535ULL);
  x[9] = (uint32_t)(0x3ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x350000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (20))), &t, 2); }
  goto L_56e404;
L_56e3fc:;
  x[7] = (uint32_t)(0x8080ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
L_56e404:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[28];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2824))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56e1b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-116))), 2); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[4] = (uint64_t)t; }
  x[5] = x[8] + (20);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_56e1b0;
L_56e444:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[26] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a13ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (96))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (96))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56ee44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (91))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_56e690;
  x[0] = (uint32_t)(0x100ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0xbfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56e4c4;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x3ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[26];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (44))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (88))), 4); x[10] = (uint64_t)t; }
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x56ee78UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_56ee78
L_56e4c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (56))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (1120);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (104))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (421))), 1); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)(0x101ULL);
  x[23] = x[0];
  x[21] = 0ULL;
  x[24] = x[0] + (640);
  x[25] = x[0] + (642);
  x[26] = x[0] + (644);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  x[27] = (uint32_t)(((uint32_t)x[27] & ~0xffff0000ULL) | 0x10000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (92))), &t, 4); }
  goto L_56e51c;
L_56e50c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[28] + (188))), &t, 1); }
L_56e510:;
  x[21] = x[21] + (56);
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xa80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_56e5e8;
L_56e51c:;
  x[28] = x[19] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (188))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56e510;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (184))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_56e50c;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (184))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = x[19] + x[21];
  x[3] = x[24];
  x[4] = x[25];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (652))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[27]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (648))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (180))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (168))) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (168))) + 4), 4); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (182))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[5] = x[26];
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (176))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[8] >> 8);
  x[1] = (uint32_t)((uint32_t)x[10] >> 8);
  x[2] = (uint32_t)((uint32_t)x[11] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[9] + (168))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (168))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (640))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x18aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56e510;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0xe0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56e510;
  x[22] = x[19] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (144))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (408))), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (648))), 4); x[7] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (644))), 2); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[4] = (uint64_t)t; }
  x[5] = x[8] + (20);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (186))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (184))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (184))), &t, 2); }
  goto L_56e510;
L_56e5e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[25] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56e690;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56e690;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56e690;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (88))), 4); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_56e690;
  { uint64_t t = (uint64_t)(0x56ef80ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  x[22] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x6eULL);
  x[21] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[21] >> 8));
  x[20] = (uint32_t)((uint32_t)x[20] & 0xffffff00ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22] + (24)), &t, 8); }
  x[22] = x[22] + (24);
  x[0] = x[22];
  x[19] = (uint32_t)((uint32_t)x[19] & 0xffffff00ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)(0xb0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((x[22] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[22] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[22] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[22] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[22] + (40))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (52))), &t, 8); }
L_56e690:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2833))), 1); x[8] = (uint64_t)t; }
  x[9] = x[12] + (2831);
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (24))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (68))), 16); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (2834))), &t, 1); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (96))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (96))) + 16), 16); v[3] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (28))), &t, 16); }
  x[9] = x[12] + (2829);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[12] + (72))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[12] + (116))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (2832))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  x[9] = x[12] + (2827);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2825))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (2830))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2826))), 1); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (8))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (52))), 16); v[1] = (u128)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[12] + (2826))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[12] + (2827))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (44))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (88))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[12] + (4))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2824))), 1); x[11] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (12))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[12] + (56))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[12] + (100))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[12] + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[12] + (92))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (2828))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (2825))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (64))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (64))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (72))), 4); x[23] = (uint64_t)t; }
  x[10] = (uint32_t)(((uint32_t)x[8] >> 8) & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (uint32_t)((uint32_t)x[9] >> 8);
  if ((fc && !fz)) goto L_56e74c;
  x[9] = (uint32_t)((uint32_t)x[28] << 16);
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (3145728));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x1c00000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_56e754;
L_56e74c:;
  x[27] = (uint32_t)(0x1ULL);
  goto L_56e758;
L_56e754:;
  x[27] = (uint32_t)(0ULL);
L_56e758:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (88))), 1); x[9] = (uint64_t)t; }
  x[24] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  if ((uint32_t)x[9] != 0) goto L_56ecf4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (76))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (78))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[28]);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[24] + (uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  x[3] = (uint32_t)((uint32_t)x[1] + (uint64_t)((int32_t)(uint32_t)x[9] >> 8));
  x[4] = x[20];
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c7e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16MoveObj_HitJudgeiiiiP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_56ecf4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (92))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56e7c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)(0xffffffffffffffffULL);
  x[3] = (uint32_t)(0xffffffffffffffffULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5293bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Attack_SuccessP11CHAR_ACTIONS0_ii
  x[8] = (uint32_t)(0x100ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (236))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (415))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1994))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (89))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56e7f4;
  goto L_56e814;
L_56e7c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x529a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Jug_DeffenceP11CHAR_ACTIONi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_56ece0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[19] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5350e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_NoiseArrowP11CHAR_ACTION
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_TripleDistressP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (89))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56e814;
L_56e7f4:;
  x[0] = (uint32_t)(0x100ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_56e814;
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3f90UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_WrongStatusP11CHAR_ACTIONss
L_56e814:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (91))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_56ece0;
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((sp + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (104))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[24] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  x[4] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xb1ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[1] = (uint32_t)((uint32_t)x[24]);
  x[2] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (86))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56e860;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (430))), &t, 1); }
L_56e860:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2210))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56ece0;
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((sp + (64))) + 4), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[27] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[25] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[23] = (uint32_t)((uint32_t)x[0] + (28));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[20] = (uint32_t)((uint32_t)x[0] + (56));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[21] = (uint32_t)((uint32_t)x[0] + (16));
  x[0] = (uint32_t)(0x8ULL);
  x[22] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[22] = (uint64_t)t; }
  x[19] = (uint32_t)(0x30ULL);
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[0]);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[23] = (uint32_t)((uint32_t)x[0] + (28));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[20] = (uint32_t)((uint32_t)x[0] + (56));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[21] = (uint32_t)((uint32_t)x[0] + (16));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x12ULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[27] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (258))), 2); x[24] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[26] = (uint32_t)((uint32_t)x[0] + (40));
  x[0] = (uint32_t)(0x6ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[23] = (uint32_t)((uint32_t)x[0] + (28));
  x[0] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[20] = (uint32_t)((uint32_t)x[0] + (56));
  x[0] = (uint32_t)(0x4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[21] = (uint32_t)((uint32_t)x[0] + (16));
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[0]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  x[8] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0x50ULL);
  x[0] = x[22];
  x[1] = (uint32_t)((uint32_t)x[27]);
  x[2] = (uint32_t)((uint32_t)x[25]);
  x[3] = (uint32_t)((uint32_t)x[24]);
  x[4] = (uint32_t)((uint32_t)x[26]);
  x[5] = (uint32_t)((uint32_t)x[23]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  x[19] = 0ULL;
  x[20] = (uint32_t)(0x1ULL);
  x[23] = (uint64_t)&LIFT_DATA_AT(0x91596cUL);
  goto L_56ea68;
L_56ea54:;
  x[19] = x[19] + (6);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0x24ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (8);
  x[20] = (uint32_t)(0x1ULL);
  if (fz) goto L_56ecac;
L_56ea68:;
  x[0] = (uint32_t)(0x8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (128))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[1] = sp + (128);
  x[4] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[9] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[19] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (24))), &t, 2); }
  x[9] = (uint32_t)(0x1cULL);
  x[6] = (uint32_t)(0x12ULL);
  x[7] = (uint32_t)(0xaULL);
  x[0] = x[21];
  x[2] = x[23];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506124UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_3DHitTexRingP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[0] = (uint64_t)t; }
  x[24] = (uint32_t)((uint32_t)x[19] + (6));
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[20] = (uint32_t)(0x48ULL);
  x[22] = (uint32_t)(0x80ULL);
  x[3] = (uint32_t)(0x38ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1aULL);
  x[25] = (uint32_t)(0xa0ULL);
  x[7] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x38ULL);
  x[1] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] >> 1));
  x[4] = (uint32_t)(0x50ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1aULL);
  x[7] = (uint32_t)((uint32_t)x[24]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffc0ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xffffffffffffffe0ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[26] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_56ec04;
  { uint64_t t = (uint64_t)(0x56ef80ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[20]);
  x[1] = (uint32_t)(0x6eULL);
  x[20] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[22] >> 1));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24] + (24)), &t, 8); }
  x[24] = x[24] + (24);
  x[0] = x[24];
  x[22] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[28]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)((uint32_t)x[22] << 8);
  x[9] = (uint32_t)((uint32_t)x[20] << 8);
  x[10] = (uint32_t)(0x100ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[24] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[24] + (32))) + 4), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[24] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[24] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[24] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[24] + (48))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[24] + (56))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (58))), &t, 2); }
L_56ec04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[28] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0xffffffffffffffc0ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (256))), 2); x[20] = (uint32_t)(int32_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0xffffffffffffffe0ULL);
  x[1] = (uint32_t)(0x20ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1996))), 1); x[22] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[27] = (uint32_t)(int32_t)t; }
  x[26] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_56ea54;
  { uint64_t t = (uint64_t)(0x56ef80ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  x[24] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[20]);
  x[1] = (uint32_t)(0x6eULL);
  x[21] = (uint32_t)((uint32_t)x[19] + (3));
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24] + (24)), &t, 8); }
  x[24] = x[24] + (24);
  x[0] = x[24];
  x[20] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[22] >> 1));
  x[22] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[28]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[10] = (uint32_t)(0x100ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[24] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[24] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[24] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[24] + (48))) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[24] + (56))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] << 8);
  x[9] = (uint32_t)((uint32_t)x[20] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[24] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[24] + (32))) + 4), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (58))), &t, 2); }
  goto L_56ea54;
L_56ecac:;
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2204))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b35ULL);
  x[10] = (uint32_t)(0x201ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[26] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (104))), 4); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (92))), 4); x[24] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 4); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 4), 4); x[27] = (uint64_t)t; }
L_56ece0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (88))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (88))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (792))), &t, 1); }
L_56ecf4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (76))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (72))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (78))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (64))), 8); v[1] = (u128)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[10] = (uint64_t)t; }
  v[0] = (v[0] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[11] << 32);
  v[0] = lift_vi(0, v[1], v[0], 32, 2);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (72))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[26] + (64))), &t, 8); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (68))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (72))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (2824))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (88))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (91))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_56ee20;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56ee20;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (94))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_56ee20;
  x[19] = (uint32_t)((uint32_t)x[8] + (1));
  x[8] = (uint32_t)(0x5556ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x55550000ULL);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[19] * (int64_t)(int32_t)(uint32_t)x[8]);
  x[9] = x[8] >> 63;
  x[8] = x[8] >> 32;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[26] + (94))), &t, 2); }
  if (!fz) goto L_56ee20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (76))), 2); x[20] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (78))), 2); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_56ee20;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0x56ef80ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (192))), 8); x[11] = (uint64_t)t; }
  x[21] = x[0];
  x[8] = (uint32_t)(0xffffffffffffffecULL);
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] >> 28) & 0x7ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] >> 28) & 0x7ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[21] + (24)), &t, 8); }
  x[21] = x[21] + (24);
  x[19] = (uint32_t)((uint32_t)x[8] + (288));
  x[8] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[20] + (uint32_t)x[10]);
  x[1] = (uint32_t)(0x6eULL);
  x[0] = x[21];
  x[20] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 51));
  x[22] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 51));
  x[23] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[23] << 40)) >> 48));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)((uint32_t)x[24] << 8);
  x[9] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[28] << 48)) >> 48) << 8);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[19]);
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[21] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[22]); memcpy((void *)(((x[21] + (40))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[21] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[21] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)(((x[21] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[21] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (56))), &t, 4); }
L_56ee20:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (90))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_56ee38;
  if ((uint32_t)x[27] == 0) goto L_56ee44;
L_56ee2c:;
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  goto L_56ee44;
L_56ee38:;
  if ((uint32_t)x[27] != 0) goto L_56ee2c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (88))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56ee2c;
L_56ee44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56ee74;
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
L_56ee74:;
  abort();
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
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[26] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[4]);
  x[20] = (uint32_t)((uint32_t)x[3]);
  x[21] = (uint32_t)((uint32_t)x[2]);
  x[22] = x[1];
  x[24] = 0ULL;
  x[25] = (uint32_t)(0ULL);
  x[27] = (uint32_t)((uint32_t)x[5] << 8);
  goto L_56ef50;
L_56eeb8:;
  x[0] = (uint32_t)(0x18ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[23] = x[26] + x[24];
  x[0] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (168))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[0] = (uint32_t)(0x1c0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[23] + (172))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)(((x[23] + (172))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (192));
  x[0] = (uint32_t)(0xffffffffffffff80ULL);
  x[1] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (182))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4004ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[23] + (180))), &t, 2); }
  x[8] = (uint32_t)(0x80ULL);
  x[0] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (184))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (186))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (192))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23] + (136)), &t, 8); }
  x[23] = x[23] + (136);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[1] = (uint32_t)((uint32_t)x[0] + (102));
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x527fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_NewMotionExP12tagAnimetioni
  x[8] = (uint32_t)(0x1ULL);
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (188))), &t, 1); }
L_56ef44:;
  x[24] = x[24] + (56);
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xa80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_56ef64;
L_56ef50:;
  x[28] = x[26] + x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (188))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_56ef44;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_56eeb8;
L_56ef64:;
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


static lift_fn_register lift_reg_asm_56dae4(0x56dae4UL, (void *)&asm_56dae4);
