#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field14KarakuriMapOutEP10ACTIONDATA @ 0x48095c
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

static lift_x01 asm_48095c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-112);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  x[29] = sp + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4809a0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_4809a0:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322580UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15getKaraKuriFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_4809d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4809c8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_4809c8:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322574UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase15setKarakuriFlagEb
L_4809d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_4809f0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_4809f0:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322594UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20getKaraKuriMapSwitchEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_480a28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5eb0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_480a28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_480fc0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_480a80;
  goto L_480fc0;
L_480a28:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_480a44;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
L_480a44:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322588UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase20setKarakuriMapSwitchEb
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint32_t)x[9] | 0x1ULL);
  if (!fz) {
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfeULL);
  x[9] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_480fc0;
L_480a80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x851fULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-778));
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 35);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)(0x19ULL);
  x[21] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9] * (uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  x[13] = (uint32_t)(0x4040ULL);
  x[11] = (uint32_t)(0xffff00ULL);
  x[12] = (uint32_t)(0xffffffULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x400000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (72))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x40ULL);
  x[9] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (11))), &t, 1); }
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(sp), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 8); x[17] = (uint64_t)t; }
  x[9] = x[9] + (24);
  x[16] = (uint32_t)(0x60ULL);
  x[17] = x[17] | 0x3ULL;
  x[10] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[9]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[20] + (35))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10] + (48)), 8); x[4] = (uint64_t)t; }
  x[10] = x[10] + (48);
  x[2] = (uint32_t)(0x30ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[17] = (uint64_t)t; }
  x[4] = x[4] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[10]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (59))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (35))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(0x80008ULL);
  x[23] = 0ULL;
  x[12] = (uint32_t)(0xffULL);
  x[13] = (uint32_t)(0xffffffffffffffc0ULL);
  x[16] = (uint32_t)(0xa00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (40))), &t, 4); }
  x[3] = (uint32_t)((uint32_t)x[4] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (35))), &t, 1); }
  x[1] = (uint64_t)&LIFT_DATA_AT(0x90458aUL);
  if (x[23] != 0) goto L_480b98;
  goto L_480c64;
L_480b84:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[23] = (uint64_t)t; }
  x[23] = x[23] + (1);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_480f80;
  if (x[23] == 0) goto L_480c64;
L_480b98:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 1));
  x[3] = (uint32_t)((uint32_t)x[3] << 3);
  x[2] = (uint32_t)(0x18ULL);
  x[24] = (uint32_t)(0x90ULL);
  x[5] = (uint32_t)((uint32_t)x[3] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[6] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)((x[4] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[4]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[4] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[6] = (uint64_t)t; }
  x[4] = x[17] + x[4] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[4] = (uint64_t)t; }
  x[4] = (x[4] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[6]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[4] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[6] = (uint64_t)t; }
  x[4] = x[17] + x[4] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[7] = (uint64_t)t; }
  x[19] = x[6];
  x[22] = x[6] + (24);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[11]), &t, 8); }
  x[19] = (x[19] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[4] + (2224))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[2]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[8] + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (18))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[7] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[8]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[6] + (40))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[6] + (24))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[6] + (24))), 8); x[19] = (uint64_t)t; }
  x[7] = (x[7] & ~0x3ULL) | ((x[19] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[7]); memcpy((void *)((x[6] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[7] = (uint64_t)t; }
  x[6] = x[6] + (48);
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(x[11]), &t, 8); }
  x[22] = (x[22] & ~0x3ULL) | ((x[7] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[4] + (2224))), &t, 8); }
  goto L_480c70;
L_480c64:;
  x[3] = (uint32_t)((uint32_t)x[23] + ((uint32_t)x[23] << 1));
  x[3] = (uint32_t)((uint32_t)x[3] << 3);
  x[5] = (uint32_t)((uint32_t)x[3] + (24));
L_480c70:;
  x[6] = 0ULL;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (8))), &t, 8); }
  x[7] = x[23] + (x[23] << 2);
  x[22] = (uint32_t)((uint32_t)x[3] + (36));
  x[23] = (uint32_t)((uint32_t)x[3] + (40));
  x[24] = (uint32_t)((uint32_t)x[3] + (32));
  goto L_480c98;
L_480c8c:;
  x[6] = x[6] + (1);
  { uint64_t a = (uint64_t)(x[6]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_480b84;
L_480c98:;
  x[28] = x[6] + x[7];
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)(0ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (34))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[3] = (uint64_t)t; }
  x[30] = x[28] + (11);
  x[3] = x[3] + x[30];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[3] + (108))), 1); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_480d94;
  x[4] = 0x480ce0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904573UL) + (x[3] << 0))), 1); x[19] = (uint64_t)t; }
  x[4] = x[4] + (x[19] << 2);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x904573UL);
  switch (x[4]) { case 0x480ce0ULL: goto L_480ce0; case 0x480d10ULL: goto L_480d10; case 0x480d3cULL: goto L_480d3c; case 0x480d68ULL: goto L_480d68; default: abort(); }  // jump table
L_480ce0:;
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[25] = (uint32_t)((uint32_t)x[3] << 3);
  x[3] = (uint32_t)((uint32_t)x[25] + (36));
  x[4] = (uint32_t)((uint32_t)x[25] + (40));
  x[27] = (uint32_t)((uint32_t)x[25] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (76))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (78))), &t, 2); }
  goto L_480da0;
L_480d10:;
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[25] = (uint32_t)((uint32_t)x[3] << 3);
  x[3] = (uint32_t)((uint32_t)x[25] + (36));
  x[27] = (uint32_t)((uint32_t)x[25] + (32));
  x[4] = (uint32_t)((uint32_t)x[25] + (40));
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[4]); memcpy((void *)((x[0] + (76))), &t, 2); }
  goto L_480d60;
L_480d3c:;
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[25] = (uint32_t)((uint32_t)x[3] << 3);
  x[3] = (uint32_t)((uint32_t)x[25] + (40));
  x[27] = (uint32_t)((uint32_t)x[25] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (76))), &t, 2); }
L_480d60:;
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (78))), &t, 2); }
  goto L_480da0;
L_480d68:;
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[25] = (uint32_t)((uint32_t)x[3] << 3);
  x[27] = (uint32_t)((uint32_t)x[25] + (32));
  x[3] = (uint32_t)((uint32_t)x[25] + (40));
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[0] + (70))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[0] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (68))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[0] + (76))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (78))), &t, 2); }
  goto L_480da0;
L_480d94:;
  x[3] = (uint32_t)((uint32_t)x[6] + ((uint32_t)x[6] << 1));
  x[25] = (uint32_t)((uint32_t)x[3] << 3);
  x[27] = (uint32_t)((uint32_t)x[25] + (32));
L_480da0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[3] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 16), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[3]) + 16), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[3] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[4] = (uint64_t)t; }
  x[3] = x[17] + x[3] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[4]), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (2224))), 8); x[3] = (uint64_t)t; }
  x[3] = (x[3] & ~0x3ULL) | ((x[19] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)(x[4]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[15]), 4); x[4] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[3] = (uint64_t)t; }
  x[4] = x[17] + x[4] * x[16];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[19] = (uint64_t)t; }
  x[26] = x[3];
  x[8] = x[3] + (32);
  x[26] = (x[26] & ~0x3ULL) | ((x[19] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((x[4] + (2224))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[19] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[3] + (48))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[3] + (32))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (32))), 8); x[26] = (uint64_t)t; }
  x[19] = (x[19] & ~0x3ULL) | ((x[26] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[3] + (32))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (2224))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[2] = (uint64_t)t; }
  x[26] = x[3] + (56);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[11]), &t, 8); }
  x[8] = (x[8] & ~0x3ULL) | ((x[19] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[4] + (2224))), &t, 8); }
  x[8] = x[2] + x[30];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (108))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[1] + (x[28] << 0))), 1); x[30] = (uint64_t)t; }
  if ((uint32_t)x[19] == 0) goto L_480e54;
L_480e40:;
  x[8] = (uint32_t)(((uint32_t)x[30] & 0x1ULL) << 3);
  x[19] = (uint32_t)((uint32_t)x[19] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[30] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[30] >> 1));
  if ((!fz && fn == fv)) goto L_480e40;
L_480e54:;
  x[28] = x[4] + (2224);
  if ((((uint32_t)x[30] >> 0) & 1) != 0) goto L_480e6c;
  if ((((uint32_t)x[30] >> 1) & 1) != 0) goto L_480eac;
L_480e60:;
  if ((((uint32_t)x[30] >> 2) & 1) != 0) goto L_480ef4;
L_480e64:;
  if ((((uint32_t)x[30] >> 3) & 1) == 0) goto L_480c8c;
  goto L_480f38;
L_480e6c:;
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[5]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (56))), 8); x[2] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[3] + (56))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[26] = (x[26] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[28]), &t, 8); }
  x[26] = x[3] + (80);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[11]), &t, 8); }
  if ((((uint32_t)x[30] >> 1) & 1) == 0) goto L_480e60;
L_480eac:;
  x[8] = (uint32_t)((uint32_t)x[25] + (40));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[2] = x[26];
  x[26] = x[26] + (24);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[11]), &t, 8); }
  x[2] = (x[2] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[28]), &t, 8); }
  if ((((uint32_t)x[30] >> 2) & 1) == 0) goto L_480e64;
L_480ef4:;
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[2] = x[26];
  x[26] = x[26] + (24);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[11]), &t, 8); }
  x[2] = (x[2] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[28]), &t, 8); }
  if ((((uint32_t)x[30] >> 3) & 1) == 0) goto L_480c8c;
L_480f38:;
  x[8] = (uint32_t)((uint32_t)x[25] + (24));
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[9]), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[26]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[2] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[2] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[2] = x[26];
  x[26] = x[26] + (24);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[11]), &t, 8); }
  x[2] = (x[2] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[28]), &t, 8); }
  goto L_480c8c;
L_480f80:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x200ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[26] + (8))), &t, 4); }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  x[9] = x[26] + (16);
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[26]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[26] = (x[26] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(x[28]), &t, 8); }
L_480fc0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (112);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_48095c(0x48095cUL, (void *)&asm_48095c);
