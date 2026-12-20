#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp18CampItemMakeScrollEP10ACTIONDATA @ 0x40906c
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

static lift_x01 asm_40906c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4090c8;
  x[25] = x[20];
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[25] + (48)), &t, 1); }
  x[25] = x[25] + (48);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[25] + (-40))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[25] + (-32))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[25] + (-24))), &t, 2); }
  goto L_4090d0;
L_4090c8:;
  x[25] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25] + (48)), 1); x[8] = (uint64_t)t; }
  x[25] = x[25] + (48);
L_4090d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0608UL)), 8); x[21] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6ULL);
  x[9] = x[21] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[8] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + x[8];
  x[27] = x[9] + x[10] * x[11];
  { int16_t t = 0; memcpy(&t, (const void *)(x[27] + (2)), 2); x[0] = (uint32_t)(int32_t)t; }
  x[27] = x[27] + (2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[12] = (uint64_t)t; }
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[9] = x[9] + (-1);
  x[28] = x[27];
  x[10] = x[10] + (x[9] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (22))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28] + (2)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[28] = x[28] + (2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[27] + (4))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[24] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[26] = x[20] + (16);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x72ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  if (!fz) goto L_409314;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_40962c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[11] = (uint64_t)t; }
  x[9] = x[9] << 5;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 0))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1730UL)), 8); x[0] = (uint64_t)t; }
  x[22] = x[11];
  x[8] = (uint32_t)(0xfffffffffffffff8ULL);
  x[11] = (uint32_t)(0x50ULL);
  x[21] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[24] = x[1];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[20] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x3bULL);
  x[10] = (uint32_t)((uint32_t)x[21] + (122));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (1))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (14))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[0] = sp;
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2000));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)(0x21ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[0] = sp;
  x[8] = x[22] + (x[8] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (48));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x404e1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17SystemCharOutMainP14windowdata_tag
  x[8] = (uint32_t)(0xf0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[21] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x408b9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_408b9c
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[22] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[1] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[8] = (uint32_t)(0x132ULL);
  x[2] = x[21];
  x[3] = (uint32_t)((uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x408b9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_408b9c
  x[0] = sp;
  x[1] = x[22];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[8] = (uint32_t)(0x170ULL);
  x[2] = x[21];
  x[3] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x408b9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_408b9c
  x[0] = sp;
  x[1] = x[22];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1290))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[9]);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4093d4;
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4094cc;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[0];
  x[3] = (uint32_t)(0x1ULL);
  x[8] = x[9] + (x[8] << 5);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-10))), 1); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe3b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z7SetItemiiib
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (360))), &t, 4); }
  goto L_4094d0;
L_409314:;
  if ((uint32_t)x[0] == 0) goto L_409620;
  x[24] = x[21];
  x[22] = x[2];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x431158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp24GetItemExplanationHeightEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[2] = x[22];
  x[21] = (uint32_t)((uint32_t)x[0]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1292))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_40959c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[2]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_40959c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[28] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (35))), &t, 1); }
  x[9] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x1ULL);
  x[10] = (uint32_t)((uint32_t)x[8] >> 4);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x20ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (34))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_409540;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (976))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x20ULL);
  x[9] = (uint32_t)(0xdcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x30ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[21]);
  x[11] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (30))), &t, 2); }
  goto L_409580;
L_4093d4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 13) & 1) == 0) goto L_409420;
  if ((((uint32_t)x[9] >> 13) & 1) != 0) goto L_4093f0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_409420;
L_4093f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_409420;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[13] = (uint64_t)t; }
  x[12] = x[13] + (x[12] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (-32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_409870;
L_409420:;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_4096f4;
L_409424:;
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_409490;
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_409434;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_409490;
L_409434:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_409490;
  x[9] = (uint32_t)((uint32_t)x[11] + (10));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[19] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  x[10] = x[12] + (x[10] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (-32))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_409484;
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[20]);
  x[8] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (12))), &t, 4); }
L_409484:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_40962c;
  goto L_409878;
L_409490:;
  if ((((uint32_t)x[10] >> 2) & 1) == 0) goto L_40962c;
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_4094a0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_40962c;
L_4094a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_40962c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0xbULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  x[9] = (uint32_t)((uint32_t)x[9] + (-10));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (12))), &t, 4); }
  if (fz) goto L_40962c;
  goto L_409878;
L_4094cc:;
  x[0] = (uint32_t)(0x3ULL);
L_4094d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0608UL)), 8); x[24] = (uint64_t)t; }
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (75));
  x[10] = (uint32_t)(0x1a0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x100000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[9] = (uint32_t)(0x20ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 4); }
  x[9] = x[24] + (x[9] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 4);
  x[9] = (uint32_t)((uint32_t)x[9] + (77));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 2); }
  goto L_40962c;
L_409540:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (976))), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)(0xdcULL);
  x[10] = (uint32_t)(0x20ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 2); }
  x[10] = (uint32_t)(0x1d0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffffefULL);
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[12] = x[22];
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 4); }
L_409580:;
  x[0] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = x[22];
L_40959c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_4095d4;
  x[21] = x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[24] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_409620;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c08UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x40ULL);
  x[2] = (uint32_t)(0x34ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[1] = (uint64_t)t; }
  goto L_40961c;
L_4095d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xdcULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[21]);
  x[2] = (uint32_t)(0ULL);
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[21] = x[24];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x30ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43092cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp18ItemExplanationOutEsii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[24] = (uint64_t)t; }
L_40961c:;
  x[2] = x[22];
L_409620:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x6ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_40965c;
L_40962c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_409e38;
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
L_40965c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4096c4;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_409694;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[26]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (10))), &t, 2); }
  if ((!fz && fn == fv)) goto L_40962c;
  goto L_4096b0;
L_409694:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[26]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (10))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40962c;
L_4096b0:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[26]), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
L_4096c4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_409744;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_409714;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (14))), &t, 2); }
  if ((fn == fv)) goto L_40962c;
  goto L_409730;
L_4096f4:;
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_409700;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_409424;
L_409700:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_409424;
  x[8] = (uint32_t)((uint32_t)x[11] + (-1));
  goto L_409874;
L_409714:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (2))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (14))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (14))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40962c;
L_409730:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (2))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
L_409744:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (20))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4097a4;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_409774;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (18))), &t, 2); }
  if ((fn == fv)) goto L_40962c;
  goto L_409790;
L_409774:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (18))), 2); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (18))), &t, 2); }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40962c;
L_409790:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
L_4097a4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_409804;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_4097d4;
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_40962c;
  goto L_4097f0;
L_4097d4:;
  x[10] = (uint32_t)((uint32_t)x[10] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[26] + (6))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (22))), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[26] + (6))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40962c;
L_4097f0:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[26] + (6))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
L_409804:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4098f8;
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40988c;
  x[10] = (uint32_t)((uint32_t)x[10] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (16))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (20))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[12] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_40962c;
  goto L_4098e4;
L_409870:;
  x[8] = (uint32_t)((uint32_t)x[11] + (1));
L_409874:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (12))), &t, 4); }
L_409878:;
  x[0] = (uint32_t)(0x1ULL);
L_40987c:;
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  goto L_40962c;
L_40988c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (4))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (8))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (16))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[11] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (20))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[12] + (-32));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (24))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 2); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) != 0) goto L_40962c;
L_4098e4:;
  x[10] = (uint32_t)(0xfeffULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xefff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
L_4098f8:;
  if ((((uint32_t)x[9] >> 28) & 1) != 0) goto L_40962c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 2); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 14) & 1) != 0) goto L_409984;
  if ((((uint32_t)x[10] >> 12) & 1) != 0) goto L_4099cc;
  x[17] = x[24];
  x[24] = x[21];
  if ((((uint32_t)x[10] >> 3) & 1) == 0) goto L_409b5c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 3) & 1) != 0) goto L_409924;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_409b5c;
L_409924:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[21] = (uint64_t)t; }
  x[14] = x[24] + (x[21] << 4);
  x[13] = x[14];
  { int16_t t = 0; memcpy(&t, (const void *)(x[13] + (8)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[13] = x[13] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[11] + (9));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_409ae0;
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)(x[13]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[16] = x[24];
  x[10] = x[24] + (x[9] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[10] + (8)), 2); x[12] = (uint32_t)(int32_t)t; }
  x[10] = x[10] + (8);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); x[13] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)((uint32_t)x[12] + (9));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_409db4;
  x[9] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-9));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[10] = x[16] + (x[9] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 2); x[10] = (uint64_t)t; }
  goto L_409db8;
L_409984:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[19] = (uint64_t)t; }
  x[9] = x[21] + (x[19] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_40962c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_409a44;
  x[8] = (uint32_t)(0xfff0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (x[19] << 1))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = x[21] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_409ab0;
L_4099cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[19] = (uint64_t)t; }
  x[8] = x[21] + (x[19] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_40962c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_409a98;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (75));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = x[21] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_40962c;
L_409a44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (75));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = x[21] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_40962c;
L_409a98:;
  x[8] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (x[19] << 1))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[8] = x[21] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
L_409ab0:;
  x[0] = (uint32_t)(0x1ULL);
  x[19] = x[2];
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (8))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x100ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 4); }
  goto L_40962c;
L_409ae0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (12))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_409b5c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_409b5c;
  x[11] = (uint32_t)(~(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_409b5c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[21] + (75));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x8ULL);
  x[8] = x[24] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (12))), &t, 2); }
  goto L_40962c;
L_409b5c:;
  if ((((uint32_t)x[10] >> 2) & 1) != 0) goto L_409c5c;
L_409b60:;
  x[21] = x[24];
  if ((((uint32_t)x[10] >> 13) & 1) != 0) goto L_409cc0;
  if ((((uint32_t)x[10] >> 15) & 1) != 0) goto L_409ce8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 2); x[10] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_409dd0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[9] = (uint64_t)t; }
  x[9] = x[21] + (x[9] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_409e30;
  { int16_t t = 0; memcpy(&t, (const void *)(x[27]), 2); x[9] = (uint64_t)(int64_t)t; }
  if (x[9] == 0) goto L_409bc4;
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_409e30;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (360))), 4); x[8] = (uint64_t)t; }
  x[9] = x[10] + (x[9] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (-32))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_409e30;
L_409bc4:;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[26] + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2ULL);
  x[19] = (uint32_t)(0x72ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[19]); memcpy((void *)((x[0] + (16))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d60UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (26))), &t, 1); }
  x[10] = (uint32_t)(0xcaULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac04d0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x28ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c60UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  x[8] = (uint32_t)(0xe8ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (4))), &t, 2); }
  x[0] = (uint32_t)(0x2ULL);
  x[8] = x[21] + (x[8] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[19]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_40987c;
L_409c5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_409c6c;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[17]), 1); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[11] >> 0) & 1) == 0) goto L_409b60;
L_409c6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[19] = (uint64_t)t; }
  x[10] = x[24] + (x[19] << 4);
  x[11] = x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11] + (8)), 2); x[9] = (uint64_t)t; }
  x[11] = x[11] + (8);
  if ((uint32_t)x[9] == 0) goto L_409d6c;
  x[10] = (uint32_t)((uint32_t)x[9] + (-9));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[10] = (uint64_t)t; }
  x[12] = x[24] + (x[10] << 4);
  { int16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[11] = (uint32_t)(int32_t)t; }
  x[12] = x[12] + (8);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_409ca8;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[12]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[10] = (uint64_t)t; }
  x[11] = x[24] + (x[10] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (8))), 2); x[11] = (uint64_t)t; }
L_409ca8:;
  x[8] = x[8] + (x[10] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[9] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
  goto L_409878;
L_409cc0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 1); x[8] = (uint64_t)t; }
  x[12] = (uint32_t)(0x100ULL);
  x[10] = (uint32_t)(0x5a0ULL);
  x[11] = (uint32_t)(0xfffffffffffffe20ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x10000000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  x[19] = (uint32_t)((fc) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[8] + 1));
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  goto L_409d14;
L_409ce8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 1); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0x100ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x10000000ULL);
  x[10] = (uint32_t)(0x3ULL);
  x[11] = (uint32_t)(0x1e0ULL);
  x[12] = (uint32_t)(0xfffffffffffffa60ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[13]));
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
L_409d14:;
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[20] + (48))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[2]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] & 0xffULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)((uint32_t)x[9] + (75));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 1); x[8] = (uint64_t)t; }
  x[8] = x[21] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff48UL)), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[8] = (uint32_t)((uint32_t)x[8] + (77));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 2); }
  goto L_40962c;
L_409d6c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (12))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40962c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2828UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[19] + (75));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[25]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0cf0UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[24] + (x[8] << 4);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  x[10] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[11] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (2))), &t, 2); }
  goto L_40962c;
L_409db4:;
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
L_409db8:;
  x[8] = x[8] + (x[9] << 2);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (10))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[10] << 4));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
  goto L_409878;
L_409dd0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1290))), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_40962c;
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0xfULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x412eccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp8FadeInitE11CS_FadeTypet
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1c80UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (18))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[0] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40e784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp15GetActionBufferEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5e38UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x87fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  goto L_40962c;
L_409e30:;
  x[0] = (uint32_t)(0x4ULL);
  goto L_40987c;
L_409e38:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_40906c(0x40906cUL, (void *)&asm_40906c);
