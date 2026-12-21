#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z22BattleScenario_Contorlv @ 0x51cec4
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

static lift_x01 asm_51cec4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint64_t)lift_tls;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525a4UL)), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[20] = (uint64_t)t; }
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_51cf14;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (1444))), &t, 4); }
L_51cf14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[23] = (uint64_t)t; }
  x[21] = (uint64_t)&LIFT_DATA_AT(0x913450UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52608UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_51cf64;
L_51cf48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525c0UL)), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52598UL)), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0xaULL);
  x[0] = x[8] + x[9] * x[10];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51d5dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Init_SceCodePK7BTL_SCE
L_51cf64:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1436))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_51cf64;
  x[9] = 0x51cf48ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x51cf48ULL: goto L_51cf48; case 0x51cf64ULL: goto L_51cf64; case 0x51cf80ULL: goto L_51cf80; case 0x51cffcULL: goto L_51cffc; case 0x51d02cULL: goto L_51d02c; case 0x51d084ULL: goto L_51d084; case 0x51d0b0ULL: goto L_51d0b0; case 0x51d0c8ULL: goto L_51d0c8; case 0x51d110ULL: goto L_51d110; case 0x51d13cULL: goto L_51d13c; case 0x51d218ULL: goto L_51d218; default: abort(); }  // jump table
L_51cf80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (1444))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_51d288;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_51cfa4;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[27]), &t, 8); }
L_51cfa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327e9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20IsScenarioSkipButtonEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_51d288;
  x[0] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525e0UL)), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52608UL);
  if (!fz) goto L_51cff0;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc525a0UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_51cff0:;
  x[8] = (uint32_t)(0x270fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (1444))), &t, 4); }
  goto L_51cf64;
L_51cffc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (1500))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (1500))), &t, 4); }
  if (!fz) goto L_51d298;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525e0UL)), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_51d160;
  x[8] = (uint32_t)(0xaULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (1444))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d02c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (1444))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_51d288;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_51d050;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[27]), &t, 8); }
L_51d050:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] & (uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327e9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager20IsScenarioSkipButtonEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_51d288;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1436))), &t, 1); }
  x[8] = (uint32_t)(0xeULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (1444))), &t, 4); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52608UL);
  goto L_51cf64;
L_51d084:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (1444))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_51d2a8;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525e4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_51d1f8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((fc && !fz)) goto L_51d170;
  x[10] = 0ULL;
  goto L_51d1b8;
L_51d0b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0098UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_51d298;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d0c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1488))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1488))), &t, 4); }
  if (!fz) goto L_51d2bc;
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525d4UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525d8UL)), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (1492))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51d2c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (1500))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_51d168;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d110:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (1484))), 4); x[8] = (uint64_t)t; }
  x[9] = x[25];
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (1484))), &t, 4); }
  if (!fz) goto L_51d298;
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc525a0UL)), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_51cf64;
L_51d13c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5360UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_51d158;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_51d298;
L_51d158:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d160:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d168:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (1436))), &t, 1); }
  goto L_51cf64;
L_51d170:;
  x[10] = x[9] & 0xfffffffffffffff8ULL;
  x[13] = x[10];
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc5261cUL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc525fcUL);
L_51d188:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[12] + (-16))) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (-16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[11] + (-16))) + 16), 16); v[3] = (u128)t; }
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[13] = (uint64_t)r; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (-20))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[12] + (-4))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11] + (-20))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[11] + (-4))), &t, 16); }
  x[12] = x[12] + (32);
  x[11] = x[11] + (32);
  if (!fz) goto L_51d188;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51d1f8;
L_51d1b8:;
  x[11] = x[10] << 2;
  x[12] = x[19] + x[11];
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc525e8UL) + x[11];
  x[11] = x[12] + (4);
  x[12] = x[13] + (4);
L_51d1d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[14] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (-4))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[11] + (-4))), &t, 4); }
  x[11] = x[11] + (4);
  x[12] = x[12] + (4);
  if ((fn != fv)) goto L_51d1d4;
L_51d1f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525c8UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52628UL)), &t, 4); }
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (1488))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (1436))), &t, 1); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_51cf64;
L_51d218:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5360UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_51d588;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa460UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14GWindowManager9deleteAllEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52630UL)), 8); x[19] = (uint64_t)t; }
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[19] == 0) goto L_51d248;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9488UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonD1Ev
  x[0] = x[19];
  lift_delete((void *)x[0]);
L_51d248:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[20] + (1584))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + x[9];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[9] + (256))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (2564))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[9]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2582))), 2); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51d588;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x65ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51fa6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Call_CharFuncP11CHAR_ACTIONi
  goto L_51d588;
L_51d288:;
  x[23] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0x1ULL);
  goto L_51d2e0;
L_51d298:;
  x[23] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  goto L_51d2e0;
L_51d2a8:;
  x[10] = (uint32_t)(0xeULL);
  x[22] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[23] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  goto L_51d2e0;
L_51d2bc:;
  x[23] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  goto L_51d2dc;
L_51d2c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525c8UL)), 4); x[9] = (uint64_t)t; }
  x[23] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (1488))), &t, 4); }
L_51d2dc:;
  x[22] = (uint32_t)(0x1ULL);
L_51d2e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525acUL)), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc525acUL)), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_51d314;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525b0UL)), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (1452))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[11] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[11] + 1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc525b0UL)), &t, 4); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_51d314:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525b8UL)), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525b4UL)), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (!fz) goto L_51d344;
  x[11] = (uint32_t)((uint32_t)x[11] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (1460))), &t, 4); }
  if ((fn != fv)) goto L_51d358;
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  goto L_51d354;
L_51d344:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (1460))), &t, 4); }
  if (!fz) goto L_51d358;
  x[10] = (uint32_t)(0x1ULL);
L_51d354:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (1464))), &t, 4); }
L_51d358:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52630UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[21] = (uint64_t)t; }
  x[24] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc52638UL);
  if ((uint32_t)x[8] == 0) goto L_51d404;
  if (x[0] != 0) goto L_51d3a0;
  x[0] = (uint32_t)(0x8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  v[0] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9374UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButtonC1Ebff
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[24] + (1584))), &t, 8); }
L_51d3a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] >> 15));
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  v[2] = (u128)(uint64_t)(0x3f800000ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[0] = sp + (24);
  x[1] = sp + (36);
  v[3] = v[2];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ef0a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu15PspToCocosPosWHEffRfS0_ff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1584))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (24))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); v[1] = (u128)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9514UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton11setPositionEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1584))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f954cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton10setVisibleEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (1584))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9524UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton6updateEv
  goto L_51d410;
L_51d404:;
  if (x[0] == 0) goto L_51d410;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f954cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14PageWaitButton10setVisibleEb
L_51d410:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525a0UL)), 4); x[8] = (uint64_t)t; }
  x[0] = x[21] + (1216);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51d49c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51d588;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (1484))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (24))), &t, 2); }
  x[10] = (uint32_t)(0xffffffff99999999ULL);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[13] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((sp + (28))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[8] & 0x8000ULL);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] >> 15));
  x[12] = x[9] >> 63;
  x[9] = x[9] >> 35;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[10] = x[11] >> 63;
  x[11] = x[11] >> 34;
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 1));
  x[10] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (26))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (30))), &t, 2); }
  x[1] = sp + (24);
  goto L_51d578;
L_51d49c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52628UL)), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc525e4UL)), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  x[24] = (uint32_t)x[24];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (8))), &t, 8); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc525e8UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc52608UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fn != fv)) goto L_51d56c;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc5263aUL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52638UL)), 2); x[9] = (uint64_t)t; }
  x[27] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[11] = x[19];
  x[8] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[23]);
  x[12] = x[25];
  x[19] = (uint32_t)((uint32_t)x[22]);
  x[22] = (uint32_t)((uint32_t)x[23]);
  x[26] = 0ULL;
  x[20] = (uint32_t)((uint32_t)x[9] + (6));
  x[21] = (uint32_t)((uint32_t)x[8] + (5));
L_51d508:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (1492))), 2); x[8] = (uint64_t)t; }
  x[9] = x[26] << 2;
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (x[9] << 0))), 4); x[4] = (uint64_t)t; }
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[26]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[9]);
  x[9] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[19]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)(0xffULL);
  x[7] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[25] = x[11];
  x[23] = x[12];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51d8a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16BtlMessageOutLocPmssisbss
  x[26] = x[26] + (1);
  x[12] = x[23];
  x[11] = x[25];
  { uint64_t a = (uint64_t)(x[26]), b = (uint64_t)(x[27]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[21] + (15));
  if ((fn != fv)) goto L_51d508;
L_51d56c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint64_t)&LIFT_DATA_AT(0xc52638UL);
L_51d578:;
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51cc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutPmPK8PS1_RECTbiS2_
L_51d588:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51d5bc;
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
L_51d5bc:;
  abort();
  goto L_51d5c8;
L_51d5c8:;
  x[20] = x[0];
  x[0] = x[19];
  lift_delete((void *)x[0]);
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_51cec4(0x51cec4UL, (void *)&asm_51cec4);
