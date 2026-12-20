#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field14AmrntyBossGassEP10ACTIONDATA @ 0x447b98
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

static lift_x01 asm_447b98(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447bec;
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (34))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (50))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (66))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (82))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (98))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (114))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (130))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (146))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (162))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (178))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (194))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (210))), &t, 1); }
L_447bec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (68))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_447c08;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_448010;
L_447c08:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_447d88;
  x[21] = x[19];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (34)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (34);
  x[20] = x[21] + (-14);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c34;
  x[22] = 0ULL;
  goto L_447d0c;
L_447c34:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (30)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (30);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c48;
  x[22] = (uint32_t)(0x1ULL);
  goto L_447d0c;
L_447c48:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (46)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (46);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c5c;
  x[22] = (uint32_t)(0x2ULL);
  goto L_447d0c;
L_447c5c:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (62)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (62);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c70;
  x[22] = (uint32_t)(0x3ULL);
  goto L_447d0c;
L_447c70:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (78)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (78);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c84;
  x[22] = (uint32_t)(0x4ULL);
  goto L_447d0c;
L_447c84:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (94)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (94);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447c98;
  x[22] = (uint32_t)(0x5ULL);
  goto L_447d0c;
L_447c98:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (110)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (110);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447cac;
  x[22] = (uint32_t)(0x6ULL);
  goto L_447d0c;
L_447cac:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (126)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (126);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447cc0;
  x[22] = (uint32_t)(0x7ULL);
  goto L_447d0c;
L_447cc0:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (142)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (142);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447cd4;
  x[22] = (uint32_t)(0x8ULL);
  goto L_447d0c;
L_447cd4:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (158)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (158);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447ce8;
  x[22] = (uint32_t)(0x9ULL);
  goto L_447d0c;
L_447ce8:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (174)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (174);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447cfc;
  x[22] = (uint32_t)(0xaULL);
  goto L_447d0c;
L_447cfc:;
  x[21] = x[20];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (190)), 1); x[8] = (uint64_t)t; }
  x[21] = x[21] + (190);
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_447d88;
  x[22] = (uint32_t)(0xbULL);
L_447d0c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x6ULL);
  x[20] = x[20] + (x[22] << 4);
  x[10] = (uint32_t)(0x600ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[21] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (18))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0xffb0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (10))), &t, 2); }
  x[10] = (uint32_t)(0x5400ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[0] / (uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[9] * (uint32_t)x[8]);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xfd0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[21]);
  x[9] = (uint32_t)(0x8f00ULL);
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] << 9));
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[11] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2048));
  x[10] = (uint32_t)((uint32_t)x[10] >> 8);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20]) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (15))), &t, 1); }
L_447d88:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2eULL);
  x[9] = x[9] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1990ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x7fc90000ULL);
  x[12] = (uint32_t)((uint32_t)x[12] >> 4);
  x[9] = (uint32_t)(0x199fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (16))), &t, 4); }
  x[10] = (uint32_t)(0x2890ULL);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x10ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (24))), &t, 2); }
  x[13] = (uint32_t)(0x289fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xfULL) | (((uint32_t)x[11] >> 6) & 0xfULL));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (40))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[12] | 0x20ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[12] = (uint64_t)t; }
  x[8] = 0ULL;
  x[11] = (uint32_t)(0xa00ULL);
  goto L_447ed8;
L_447e20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (24))), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int64_t)(uint32_t)x[13] >> 8));
L_447e40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (22))), &t, 2); }
  x[13] = x[19] + x[8];
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (35))), 1); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[0] + (16))) + 16), 16); v[0] = (u128)t; }
  x[14] = x[14] << 3;
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[13] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[15] = (uint64_t)t; }
  x[13] = x[12] + x[13] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 8); x[13] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[15]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[15] = (uint64_t)t; }
  x[13] = x[12] + x[13] * x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[13] + (x[14] << 0))), 8); x[16] = (uint64_t)t; }
  x[17] = x[15] + (48);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[9]), &t, 8); }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[13] + (x[14] << 0))), &t, 8); }
L_447ecc:;
  x[8] = x[8] + (16);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_448010;
L_447ed8:;
  x[13] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (34))), 1); x[16] = (uint64_t)t; }
  if ((((uint32_t)x[16] >> 0) & 1) == 0) goto L_447ecc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (28))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (30))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[13] + (20))) + 0), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[13] + (20))) + 4), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[13] + (20))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[13] + (20))) + 4), &t, 4); }
  if ((fn == fv)) goto L_447f24;
  x[15] = (uint32_t)((uint32_t)x[15] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[13] + (30))), &t, 2); }
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (24))), &t, 4); }
  if ((((uint32_t)x[15] >> 31) & 1) == 0) goto L_447f2c;
  x[14] = (uint32_t)(0x5cULL);
  goto L_447f48;
L_447f24:;
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[13] + (24))), &t, 4); }
L_447f2c:;
  x[14] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (35))), 1); x[15] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[15]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[15]); memcpy((void *)((x[14] + (35))), &t, 1); }
  if (fz) goto L_448008;
  x[14] = (uint32_t)(0x6dULL);
L_447f48:;
  x[1] = x[19] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (32))), 2); x[15] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0xfffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_447f60;
  x[15] = (uint32_t)((uint32_t)x[15] + (32));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[1] + (32))), &t, 2); }
L_447f60:;
  x[15] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[15] << 48)) >> 56));
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 8));
  if ((((uint32_t)x[16] >> 1) & 1) != 0) goto L_447f90;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (20))), 4); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int64_t)(uint32_t)x[17] >> 8));
  goto L_447fb4;
L_447f90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[15]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (20))), 4); x[17] = (uint64_t)t; }
  x[17] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[17] >> 8));
  x[17] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[15]);
L_447fb4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (28))), &t, 2); }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (24))), 4); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (34))), 1); x[17] = (uint64_t)t; }
  x[16] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[16] >> 8));
  if ((((uint32_t)x[17] >> 2) & 1) == 0) goto L_447e20;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[0] = (u128)t; }
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[15]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (24))), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[15]);
  goto L_447e40;
L_448008:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[13] + (34))), &t, 1); }
  goto L_447ecc;
L_448010:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_447b98(0x447b98UL, (void *)&asm_447b98);
