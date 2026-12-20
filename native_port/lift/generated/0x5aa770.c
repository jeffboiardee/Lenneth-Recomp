#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9AryAttackEP10ACTIONDATA @ 0x4aa770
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

static lift_x01 asm_4aa770(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[24] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_4aa7dc;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (20))) + 0), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[24] + (20))) + 4), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x90eb68UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 1); }
  x[2] = (uint32_t)((uint32_t)x[1] >> 16);
  x[8] = (uint32_t)((uint32_t)x[9] >> 16);
  x[0] = (uint32_t)(0x2cULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[24] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[24] + (42))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (46))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[24] + (48))), &t, 8); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x90e000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (56))), &t, 1); }
L_4aa7dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4aa878;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (28))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[28] = (uint64_t)t; }
  x[10] = x[9] & 0xffULL;
  x[11] = x[9] >> 8;
  x[9] = x[10] + ((uint64_t)(uint8_t)(uint32_t)x[9] << 4);
  x[20] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[9] + ((uint64_t)(uint8_t)(uint32_t)x[11] << 0);
  if (fz) goto L_4aa8e4;
  if ((uint32_t)x[8] != 0) goto L_4aaf9c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (50))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4aa84c;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (50))), &t, 2); }
L_4aa84c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (52))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((0x4ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4aaf9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (42))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (56))), 1); x[0] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[8] + (16));
  x[3] = (uint32_t)(0x7fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[24] + (52))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x466c44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18ChangeParamSEFieldEcssss
  goto L_4aaf9c;
L_4aa878:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (52))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (56))), 1); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (52))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4ab160;
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (57))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (52))), 1); x[2] = (uint64_t)t; }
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
  x[3] = (uint32_t)(0x40ULL);
  x[4] = (uint32_t)(0x2000ULL);
  x[5] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  return lift_x01{x[0], x[1]};
L_4aa8e4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (48))), 2); x[8] = (uint64_t)t; }
  x[27] = x[24] + (40);
  if ((uint32_t)x[8] != 0) goto L_4aa944;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  x[0] = (uint32_t)(0xb1ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[0] = (uint32_t)(0x2bULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (16))), &t, 1); }
  x[0] = (uint32_t)(0x30ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  x[8] = (uint32_t)(0x7fULL);
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[27] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (12))), &t, 2); }
L_4aa944:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[8] = (uint32_t)(0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x40ULL);
  x[10] = (uint32_t)(0xcfcfULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x3a000000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xcf0000ULL);
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4aa9a8;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (8))), &t, 2); }
  goto L_4aad7c;
L_4aa9a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_4aaa0c;
  x[22] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  x[19] = x[24] + (60);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (8))), &t, 1); }
L_4aa9c0:;
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + ((uint32_t)x[0] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  x[22] = x[22] + (256);
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 12));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (-2))), &t, 2); }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)((0x1ULL << 12)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 2); }
  x[19] = x[19] + (4);
  if (!fz) goto L_4aa9c0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (20))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (6))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x8dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (84))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
L_4aaa0c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4aaad4;
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (22))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (26))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (30))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (34))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (26))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (38))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (42))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (34))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (46))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (38))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (50))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (42))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (54))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (46))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (58))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (50))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (62))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (54))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (66))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (58))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (70))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[27] + (62))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (74))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (66))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (78))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (70))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[27] + (74))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (78))), &t, 2); }
L_4aaad4:;
  x[8] = x[26] + (4);
  x[10] = 0ULL;
  x[9] = x[26] + (-4);
  x[11] = (uint32_t)(0xa00ULL);
  x[12] = (uint32_t)((uint32_t)x[8]);
  goto L_4aaaf4;
L_4aaaec:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4aace0;
L_4aaaf4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  x[14] = x[27] + (18);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  x[13] = x[14] + (x[10] << 2);
  x[10] = x[10] + (1);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  x[14] = x[14] + (x[10] << 2);
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); v[0] = (u128)t; }
  x[14] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[14]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  x[12] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[14] + 1) : (uint64_t)(uint32_t)x[14]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 1));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[17] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4aaaec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[1] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  x[15] = (uint32_t)((uint32_t)x[15] << 8);
  x[16] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[12];
  x[17] = (uint32_t)(0x2cULL);
  x[0] = (uint32_t)(0xffffffffffffffecULL);
L_4aab8c:;
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[5] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[6] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[4] = (uint32_t)((uint32_t)x[17] + (-24));
  x[3] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[21] + (14))), &t, 2); }
  x[2] = (uint32_t)((uint32_t)x[3] + ((uint32_t)x[15] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[5]));
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[0]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[3]));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (38))), &t, 2); }
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[14]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (22))), &t, 2); }
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[2] = (uint64_t)t; }
  x[3] = x[16] << 3;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[1]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1]) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[1] + (32))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[1] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[2] = (uint64_t)t; }
  x[1] = x[28] + x[1] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[3] << 0))), 8); x[1] = (uint64_t)t; }
  x[1] = (x[1] & ~0x3ULL) | ((x[4] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[2]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[1] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[2] = (uint64_t)t; }
  x[4] = x[28] + x[1] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[3] << 0))), 8); x[1] = (uint64_t)t; }
  x[5] = x[2];
  x[6] = x[2] + (40);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[23]), &t, 8); }
  x[5] = (x[5] & ~0x3ULL) | ((x[1] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[4] + (x[3] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (38))), 2); x[5] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[14]);
  x[5] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[1] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (72))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[2] + (56))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[2] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[3] << 0))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 8); x[5] = (uint64_t)t; }
  x[1] = (x[1] & ~0x3ULL) | ((x[5] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[2] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (x[3] << 0))), 8); x[5] = (uint64_t)t; }
  x[1] = x[2] + (80);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[23]), &t, 8); }
  x[6] = (x[6] & ~0x3ULL) | ((x[5] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[4] + (x[3] << 0))), &t, 8); }
  if ((fn != fv)) goto L_4aaca8;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4aacc0;
  x[15] = (uint32_t)((uint32_t)x[15] - ((uint32_t)x[15] >> 2));
  goto L_4aacc0;
L_4aaca8:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x100ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4aacc0;
  x[2] = (uint32_t)((uint32_t)x[15] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint32_t)x[15] - (uint64_t)((int32_t)(uint32_t)x[2] >> 2));
L_4aacc0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4aaaec;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (38))), 2); x[2] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (24));
  x[0] = (uint32_t)((uint32_t)x[0] + (-24));
  goto L_4aab8c;
L_4aace0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x220ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[13] = (uint32_t)(0xa00ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (8))), &t, 4); }
  x[9] = x[9] << 3;
  x[8] = x[8] << 3;
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[11] = (uint64_t)(int64_t)t; }
  x[11] = x[28] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] & 0xfffffffffffffffcULL;
  x[11] = x[11] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[14] = (uint64_t)t; }
  x[11] = x[28] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 8); x[13] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[11] + (x[9] << 0))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14] + (16)), 8); x[9] = (uint64_t)t; }
  x[14] = x[14] + (16);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 8); x[9] = (uint64_t)t; }
  x[10] = x[14] + (16);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[11] + (x[8] << 0))), &t, 8); }
L_4aad7c:;
  x[8] = (uint32_t)(0x80b0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80b0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x3a800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (8))), &t, 4); }
  x[9] = (uint32_t)(0xffffffULL);
  x[8] = x[8] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (24))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[21]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = (u128)(uint64_t)(0xc0800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_4aaf9c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[14] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1000ULL);
  x[8] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0xfffffffffffffff0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x1ffULL) | (((uint32_t)x[0] >> 0) & 0x1ffULL));
  x[11] = (uint32_t)(0x20ULL);
  x[12] = (uint32_t)(0xa00ULL);
  x[13] = x[26] << 3;
  goto L_4aaf20;
L_4aae3c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-16));
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[14]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[14] = x[28] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[15]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[16] = x[28] + x[14] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  x[17] = x[15];
  x[0] = x[15] + (40);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[23]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[16] + (x[13] << 0))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (30))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (38))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] << 1);
  x[2] = (uint32_t)((uint32_t)x[2] << 1);
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[1]);
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[17] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (72))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[15] + (56))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[15] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[13] << 0))), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (40))), 8); x[2] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (x[13] << 0))), 8); x[17] = (uint64_t)t; }
  x[15] = x[15] + (80);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[23]), &t, 8); }
  x[15] = (uint32_t)((uint32_t)x[9] >> 2);
  x[0] = (x[0] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[16] + (x[13] << 0))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[21] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)(0ULL));
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4aaf9c;
L_4aaf20:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[15] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[17] = (uint32_t)((uint32_t)x[14] - ((uint32_t)x[9] >> 8));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[21] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (14))), &t, 2); }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[21] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[15]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4aae3c;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (16))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[16] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[14] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[14]);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[21] + (36))), &t, 2); }
  goto L_4aae3c;
L_4aaf9c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (50))), 2); x[19] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x3ULL);
  x[27] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[19]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xf0f0ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x32f00000ULL);
  x[9] = (uint32_t)(0x20ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[8] = x[10] | 0x3ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  x[21] = x[0];
  x[22] = (uint32_t)(0x100ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[24] + (42))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  x[19] = x[25];
  x[25] = x[24];
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[26] = x[26] << 3;
  x[8] = (uint32_t)((uint32_t)x[27] + (uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 2); }
L_4ab040:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (28))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (20))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 2); x[24] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (42))), 2); x[24] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[27]);
  x[8] = (uint32_t)((uint32_t)x[24] + (uint64_t)((int32_t)(uint32_t)x[8] >> 12));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (30))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xa00ULL);
  x[22] = (uint32_t)((uint32_t)x[22] + (256));
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[28] + x[8] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[26] << 0))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = x[28] + x[9] * x[11];
  x[9] = x[9] + x[26];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1100ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[8];
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  x[10] = x[8] + (32);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  if (!fz) goto L_4ab040;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (32)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (32);
  x[11] = (uint32_t)(0x220ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[11] = x[8] + (16);
  x[10] = x[10] & 0xfffffffffffffffcULL;
  x[10] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[23]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
L_4ab144:;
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
L_4ab160:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[24] + (57))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[24]), &t, 8); }
  goto L_4ab144;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4aa770(0x4aa770UL, (void *)&asm_4aa770);
