#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN4Camp13StatusMainOutEv @ 0x40c484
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

static lift_x01 asm_40c484(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2b00UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38a8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  x[10] = (uint32_t)(0xecULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[24] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  x[27] = x[23] + x[24] * x[10];
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[27] + (-236);
  if (!fz) goto L_40c4f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_40c504;
L_40c4f0:;
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x1194ULL);
  x[26] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[24] + (3999));
  goto L_40c50c;
L_40c504:;
  x[26] = (uint32_t)(0x1298ULL);
  x[8] = (uint32_t)(0xfa0ULL);
L_40c50c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902400UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x7ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (1))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (12))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1036ULL);
  x[1] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902408UL)), 8); v[0] = (u128)t; }
  x[20] = (uint32_t)(0x6ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (1))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (12))), &t, 8); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x902000UL);
  if (fz) goto L_40c640;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_40c640;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_40c5e4;
  x[8] = (uint32_t)(0xb7ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x50ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (107))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  goto L_40c624;
L_40c5e4:;
  x[8] = (uint32_t)(0xb0ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[8] = (uint32_t)((uint32_t)x[8] + (88));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x408004UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15GetHeroAptitudeP9PARTYDATA
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
L_40c624:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
L_40c640:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((sp + (1))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[19]), 1); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  x[8] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x380000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (214))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40c710;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x902430UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (214))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_40d06c;
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_40d0a8;
L_40c6d4:;
  if ((((uint32_t)x[8] >> 3) & 1) != 0) goto L_40d0e4;
L_40c6d8:;
  if ((((uint32_t)x[8] >> 4) & 1) == 0) goto L_40c710;
L_40c6dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xc3ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x8ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
L_40c710:;
  x[8] = (uint32_t)(0x50ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x480000ULL);
  x[0] = sp;
  x[1] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x411d08UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10CampDMEOutEP14windowdata_tagP9PARTYDATA
  x[8] = (uint32_t)(0x50ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (18));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (182))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (186))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (188))), 4); x[3] = (uint64_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 4); x[3] = (uint64_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (202))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); x[3] = (uint64_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (204))), 4); x[3] = (uint64_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_40cae4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1918UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  x[9] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)(0xffffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1f30000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x93310eUL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  x[20] = (uint64_t)&LIFT_DATA_AT(0x93310eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[21] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  x[27] = (uint32_t)(0x38ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (157))), 1); x[8] = (uint64_t)t; }
  x[28] = (uint32_t)(0x1002ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[9]));
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0x20ULL);
  x[3] = (uint32_t)(0x2ULL);
  x[2] = x[20];
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (158))), 1); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[9]));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((sp + (12))), &t, 2); }
  x[3] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38a8UL)), 8); x[25] = (uint64_t)t; }
  x[2] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  x[0] = sp;
  x[1] = x[21];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (159))), 1); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[28] : (uint64_t)((uint32_t)x[9]));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)(0x48ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2200000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (155))), 1); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + ((uint32_t)x[8] << 1));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)(0x48ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x22f0000ULL);
  x[9] = (uint32_t)((uint32_t)x[26] + (6));
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  goto L_40cbf0;
L_40cae4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4738UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403b1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MainWindowOutP14windowdata_tagii
  x[8] = (uint32_t)(0x22fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 1); x[8] = (uint64_t)t; }
  x[8] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40cb44;
  x[11] = (uint32_t)(0x176fULL);
  x[9] = (uint32_t)(0xc8ULL);
  x[10] = (uint32_t)(0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
L_40cb44:;
  x[9] = (uint32_t)(0x50ULL);
  x[19] = 0ULL;
  x[8] = (uint32_t)(0xffffULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x1e40000ULL);
  x[20] = (uint32_t)(0x50ULL);
  x[21] = (uint32_t)(0x176fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_40cb84;
L_40cb68:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[19] = x[19] + (2);
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (12))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  if (fz) goto L_40cbf0;
L_40cb84:;
  x[26] = x[27] + x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40cbb8;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  goto L_40cbbc;
L_40cbb8:;
  x[8] = (uint32_t)(0x50ULL);
L_40cbbc:;
  x[8] = (uint32_t)((uint32_t)x[8] + (160));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (-75))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40cb68;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  goto L_40cb68;
L_40cbf0:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x48ULL);
  x[10] = (uint32_t)(0x1003ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xe80000ULL);
  x[20] = (uint32_t)(0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x10cbULL);
  x[0] = sp;
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0xa000ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x1000000ULL);
  x[11] = (uint32_t)((uint32_t)x[8] + (15));
  x[8] = x[9] + (-1);
  x[9] = x[10] >> (x[8] & 63);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (14))), &t, 2); }
  x[19] = (uint64_t)&LIFT_DATA_AT(0x90243cUL);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_40cd08;
  x[9] = (uint32_t)(0xaULL);
  x[8] = x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = sp;
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_40cd28;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xd4ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[0]);
  x[0] = sp;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  x[8] = (uint32_t)(0x48ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  goto L_40cd28;
L_40cd08:;
  x[8] = (uint32_t)(0xd6ULL);
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
L_40cd28:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0xaULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[9] = (uint64_t)t; }
  x[0] = sp;
  x[8] = x[19] + x[8] * x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-9))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (15));
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (208));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x1067ULL);
  x[0] = sp;
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1a7ULL);
  x[9] = (uint32_t)(0xecULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 4); }
  x[8] = x[23] + x[24] * x[9];
  x[20] = 0ULL;
  x[21] = (uint32_t)(0x20ULL);
  x[26] = (uint32_t)(0x40ULL);
  x[27] = x[8] + (-86);
  x[28] = (uint32_t)(0x1002ULL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xa89758UL);
  goto L_40ce08;
L_40cdd4:;
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
L_40cdf0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[20] = x[20] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  if (fz) goto L_40ce64;
L_40ce08:;
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[21]); memcpy((void *)((sp + (12))), &t, 2); }
  if ((fc && !fz)) goto L_40ce1c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[20] << 3))), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x40d128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_40d128
L_40ce1c:;
  x[0] = sp;
  x[1] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[20] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_40cdd4;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400ULL);
  x[0] = (uint32_t)((uint32_t)x[8] + (-1));
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[1] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x403024UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10Ascii16OutEP14windowdata_tagPKcih
  goto L_40cdf0;
L_40ce64:;
  x[8] = (uint32_t)(0x58ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x2570000ULL);
  x[10] = (uint32_t)(0xecULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  x[8] = x[23] + x[24] * x[10];
  x[19] = 0ULL;
  x[9] = (uint32_t)(0xffffULL);
  x[20] = x[8] + (-216);
  x[21] = (uint32_t)(0x1002ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
L_40ce90:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (x[19] << 0))), 2); x[8] = (uint64_t)t; }
  x[0] = sp;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (2000));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[9]));
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (4))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp10MessageOutEP14windowdata_taghihi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (14))), 2); x[8] = (uint64_t)t; }
  x[19] = x[19] + (2);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] + (15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (14))), &t, 2); }
  if (!fz) goto L_40ce90;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x2affffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[11] = x[12] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d28UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[15] = (uint64_t)t; }
  x[9] = 0ULL;
  x[13] = (uint32_t)(0xa00ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x902536UL);
L_40cf20:;
  x[16] = x[10] + x[9];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[1] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x18ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (26))), 2); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 2); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (16))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (26))), 2); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 2); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (152));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (26))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 2); x[1] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (364));
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (24))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (10))), 2); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (26))), 2); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[16]);
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[0]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[14]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[16] = (uint64_t)t; }
  x[14] = x[15] + x[14] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[17] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (400))), 8); x[14] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[17] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[16]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[14] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[16] = (uint64_t)t; }
  x[17] = x[15] + x[14] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[17] + (400))), 8); x[14] = (uint64_t)t; }
  x[1] = x[16];
  x[1] = (x[1] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  x[14] = x[16] + (32);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[17] + (400))), &t, 8); }
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[8]), &t, 8); }
  if (!fz) goto L_40cf20;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (32))), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x200ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[16] + (40))), &t, 4); }
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  x[10] = x[17] + (400);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[16] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  x[11] = x[16] + (48);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[16] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  x[14] = (x[14] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_40d124;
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
L_40d06c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xc0ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x5ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (214))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_40c6d4;
L_40d0a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xc1ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x4ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (214))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_40c6d8;
L_40d0e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ef0UL)), 8); x[20] = (uint64_t)t; }
  x[0] = (uint32_t)(0xc2ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402778UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp17GetMessageToAsciiEiPc
  x[0] = sp;
  x[2] = (uint32_t)(0x3ULL);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x402a6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN4Camp9Ascii8OutEP14windowdata_tagPKci
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (214))), 2); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_40c6dc;
  goto L_40c710;
L_40d124:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_40c484(0x40c484UL, (void *)&asm_40c484);
