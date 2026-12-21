#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15ItemUse_ControlP10tagItemUse @ 0x5115e4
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

static lift_x01 asm_5115e4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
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
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_511628;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
  goto L_511cb4;
L_511628:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x19feULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_511650;
  x[8] = (uint32_t)(0xfULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (11))), &t, 1); }
  goto L_511cb4;
L_511650:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_511bc0;
  x[11] = 0x51167cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913108UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x913108UL);
  switch (x[11]) { case 0x51167cULL: goto L_51167c; case 0x5116e8ULL: goto L_5116e8; case 0x5117c0ULL: goto L_5117c0; case 0x51186cULL: goto L_51186c; case 0x511884ULL: goto L_511884; default: abort(); }  // jump table
L_51167c:;
  x[8] = (uint32_t)(0xffffULL);
  x[21] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21] + (32)), &t, 2); }
  x[21] = x[21] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (-16))), 8); x[25] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_5116dc;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f20UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (43))), &t, 1); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (254))), 2); x[1] = (uint64_t)t; }
  x[20] = x[0];
  x[0] = (uint32_t)(0x87ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[20] + (32))), &t, 8); }
L_5116dc:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
  goto L_511bc0;
L_5116e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 1); }
  if (!fz) goto L_511bc0;
  x[10] = (uint32_t)(0xffffULL);
  x[20] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[20] + (32)), &t, 2); }
  x[20] = x[20] + (32);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (-8))), 8); x[21] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (-22))), &t, 1); }
  if (x[21] == 0) goto L_5118dc;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[9] = 0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[10] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = x[8] + (16);
L_511748:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511768;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x21ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (24);
  if (!fz) goto L_511748;
  x[9] = 0ULL;
L_511768:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51177c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2058))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511bc0;
L_51177c:;
  x[9] = x[9] & 0xffffffffULL;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (19))), 1); x[8] = (uint64_t)t; }
  x[1] = x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e2e0UL) + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[2] = x[20];
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e2e0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  goto L_511bc0;
L_5117c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 1); }
  if (!fz) goto L_511bc0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffffffbULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_511800;
  x[9] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
L_511800:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (52))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_511854;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 1))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[10] = x[10] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2746))), 1); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (2746))), &t, 1); }
  if (!fz) goto L_511854;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[10] + (x[8] << 1);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (1522))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511854;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549600UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z8ItemSortv
L_511854:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511bc0;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549798UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10ItemUseEndi
  goto L_511bc0;
L_51186c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511bc0;
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x28ULL);
  goto L_511bb8;
L_511884:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511bc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_5119c4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  x[9] = 0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = x[11] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[10] = (uint64_t)t; }
L_5118bc:;
  x[11] = x[10] + x[9];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511a48;
  x[9] = x[9] + (24);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x318ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5118bc;
  goto L_511bb0;
L_5118dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_511a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_511bc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[27] = (uint64_t)t; }
  x[25] = 0ULL;
  x[26] = (uint32_t)(0xffffULL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xa8e2e0UL);
  goto L_511958;
L_51190c:;
  x[8] = x[9] & 0xffffffffULL;
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[27] + x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (19))), 1); x[8] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_511948:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_511bc0;
L_511958:;
  x[10] = x[8] + (x[25] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1760))), 8); x[21] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[9] = 0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 1))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[11] = x[27] + (16);
  x[10] = x[12] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1522))), 2); x[10] = (uint64_t)t; }
L_511988:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5119a8;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x21ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (24);
  if (!fz) goto L_511988;
  x[9] = 0ULL;
L_5119a8:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51190c;
  if (x[21] == 0) goto L_511948;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2058))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51190c;
  goto L_511948;
L_5119c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (50))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_511b34;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_511bb0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[21] = (uint64_t)t; }
  x[20] = 0ULL;
  goto L_511a04;
L_5119e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_5119f4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_511bb0;
L_511a04:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 1))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1760))), 8); x[0] = (uint64_t)t; }
  x[10] = 0ULL;
  x[9] = x[11] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[9] = (uint64_t)t; }
L_511a28:;
  x[11] = x[21] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5119e8;
  x[10] = x[10] + (24);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x318ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511a28;
  goto L_5119f4;
L_511a48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_511bb0;
L_511a54:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_511bc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[27] = (uint64_t)t; }
  x[25] = 0ULL;
  x[26] = (uint32_t)(0xffffULL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xa8e2e0UL);
  goto L_511ac8;
L_511a7c:;
  x[8] = x[9] & 0xffffffffULL;
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[27] + x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (19))), 1); x[8] = (uint64_t)t; }
  x[1] = x[21];
  x[2] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_511ab8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[25] = x[25] + (1);
  { uint64_t a = (uint64_t)(x[25]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_511bc0;
L_511ac8:;
  x[10] = x[8] + (x[25] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1728))), 8); x[21] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((x[19] + (32))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[0] = (uint64_t)t; }
  x[9] = 0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 1))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[11] = x[27] + (16);
  x[10] = x[12] + (x[10] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (1522))), 2); x[10] = (uint64_t)t; }
L_511af8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511b18;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x21ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (24);
  if (!fz) goto L_511af8;
  x[9] = 0ULL;
L_511b18:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511a7c;
  if (x[21] == 0) goto L_511ab8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2058))), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511a7c;
  goto L_511ab8;
L_511b34:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_511bb0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4aa0UL)), 8); x[21] = (uint64_t)t; }
  x[20] = 0ULL;
  goto L_511b6c;
L_511b50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
L_511b5c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_511bb0;
L_511b6c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 1))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[8] + (x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1728))), 8); x[0] = (uint64_t)t; }
  x[10] = 0ULL;
  x[9] = x[11] + (x[9] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (1522))), 2); x[9] = (uint64_t)t; }
L_511b90:;
  x[11] = x[21] + x[10];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (16))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_511b50;
  x[10] = x[10] + (24);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x318ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511b90;
  goto L_511b5c;
L_511bb0:;
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x14ULL);
L_511bb8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_511bc0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9deleteAllEv
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_511cb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (49))), 1); x[9] = (uint64_t)t; }
  x[8] = x[10] + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1522))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x7d0ULL);
  x[10] = (uint32_t)(0x12cULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[19] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549f5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12MessageWidthis
  x[8] = (uint32_t)((uint32_t)x[0] + (40));
  x[21] = (uint32_t)(0x18aULL);
  x[9] = (uint32_t)(0x18bULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[21] - (uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x12ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (18))), &t, 2); }
  x[10] = (uint32_t)(0x19ULL);
  x[8] = (uint32_t)((uint32_t)x[8] >> 1);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (5416))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (16);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  x[20] = x[8] + (1216);
  x[0] = x[20];
  x[4] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51cc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutPmPK8PS1_RECTbiS2_
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_511cb4;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[9] = (uint64_t)t; }
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[1] = (uint32_t)((uint32_t)x[8] + (20));
  x[8] = (uint32_t)(0x8080ULL);
  x[2] = (uint32_t)((uint32_t)x[9] + (5));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z13BtlMessageOutPmssisssssi
L_511cb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_511ce4;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_511ce4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5115e4(0x5115e4UL, (void *)&asm_5115e4);
