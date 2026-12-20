#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9KiganWallEP10ACTIONDATA @ 0x44ead0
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

static lift_x01 asm_44ead0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[27] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3778UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_44f898;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac11e8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac43a0UL)), 8); x[24] = (uint64_t)t; }
  x[19] = x[0];
  if ((uint32_t)x[8] != 0) goto L_44ec84;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (28))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (28))) + 4), 4); x[1] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (80))), &t, 2); }
  x[3] = (uint32_t)((uint32_t)x[8] >> 16);
  x[12] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (90))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (100))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (124))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (8))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (76))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (82))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (86))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (78))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (84))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_44ec74;
  x[11] = x[11] + (1);
  x[13] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[12] << 48)) >> 51));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[13] << 0))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] & 0x7ULL);
  x[10] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[12] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_44eba0;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_44f898;
L_44eba0:;
  x[10] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[9] << 48)) >> 51));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x7ULL);
  x[11] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[11] << ((uint32_t)x[9] & 31));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_44ec74;
  x[28] = x[27];
  x[22] = x[24] + (34);
  x[23] = (uint32_t)(0x9ULL);
  x[25] = (uint32_t)(0x114ULL);
  x[26] = (uint32_t)(0x42ULL);
  x[8] = (uint32_t)(0x9ULL);
L_44ebd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[27] = (uint64_t)t; }
  x[20] = x[8] + (-1);
  x[1] = (uint32_t)(0xfb3ULL);
  x[9] = x[27] >> 16;
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[0] = (uint32_t)((uint32_t)x[8] + (-1));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (-2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (244))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (244))) + 4), 4); x[11] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (152))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] & 0xfffffffcULL);
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint16_t)(uint32_t)x[27] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (244))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[25]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (248))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (197))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (156))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[0] + (202))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  x[22] = x[22] + (-4);
  x[8] = x[20];
  if (x[20] != 0) goto L_44ebd4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[3] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3ULL);
  x[27] = x[28];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (90))), &t, 1); }
L_44ec74:;
  x[0] = (uint32_t)((uint32_t)x[1] >> 16);
  x[2] = (uint32_t)((uint32_t)x[8] + (10));
  x[4] = (uint32_t)(0x46ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48caacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetBlockDataEttssh
L_44ec84:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[8] = (uint64_t)t; }
  x[23] = x[19] + (40);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[9] = (uint64_t)t; }
  x[26] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (34))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (38))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (90))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_44f1e4;
  x[11] = 0x44ece4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x903308UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[22] = (uint64_t)t; }
  x[10] = (uint64_t)&LIFT_DATA_AT(0x903308UL);
  switch (x[11]) { case 0x44ece4ULL: goto L_44ece4; case 0x44ed4cULL: goto L_44ed4c; case 0x44edc8ULL: goto L_44edc8; case 0x44eea8ULL: goto L_44eea8; case 0x44f0b4ULL: goto L_44f0b4; default: abort(); }  // jump table
L_44ece4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 2); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (51))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (40))), &t, 2); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_44f0f0;
  x[0] = sp + (32);
  x[1] = sp + (24);
  x[2] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4437c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CheckAttackRectEPK8PS1_RECTPS0_b
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_44f0f0;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (60)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (60);
  if ((uint32_t)x[9] == 0) goto L_44f154;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (72)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (72);
  if ((uint32_t)x[9] == 0) goto L_44f15c;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (84)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (84);
  if ((uint32_t)x[9] == 0) goto L_44f164;
  x[8] = x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (96)), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + (96);
  if ((uint32_t)x[9] != 0) goto L_44f1ac;
  x[9] = (uint32_t)(0x3ULL);
  goto L_44f168;
L_44ed4c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x118ULL);
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[23] + (48))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[20] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[11]);
  if (fz) goto L_44f110;
  x[21] = 0ULL;
  x[24] = x[19] + (40);
  goto L_44ed8c;
L_44ed7c:;
  x[21] = x[21] + (4);
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x24ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (280);
  if (fz) goto L_44f1e4;
L_44ed8c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[21] << 0))), 4); x[8] = (uint64_t)t; }
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (236))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x43e8a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11AttribCheckEP8CHARDATA
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44ed7c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 4); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] & 0xfffffffeULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (248))), &t, 4); }
  goto L_44ed7c;
L_44edc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_44f1e4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x8ULL);
  x[1] = (uint32_t)(0xfb3ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[21] = x[10] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0);
  x[0] = (uint32_t)((uint32_t)x[21] + ((uint32_t)x[8] >> 16));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (48))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a3c50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetCharacterEci
  x[9] = x[24] + (x[21] << 2);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (244))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (244))) + 4), 4); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0x114ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (152))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x9ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (197))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[12] & 0xfffffffcULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] | 0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(((x[0] + (244))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[0] + (244))) + 4), &t, 4); }
  x[10] = (uint32_t)(0x42ULL);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[20] = x[0];
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[0] + (156))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (202))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6ab4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12SetAnimationEP8CHARDATAcb
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44ee78;
  x[9] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (50))), &t, 1); }
L_44ee78:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  x[10] = (uint32_t)(0xfffffffffffffffaULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  x[4] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[3] = (uint32_t)((uint32_t)x[4] + (127));
  x[0] = (uint32_t)(0x72ULL);
  goto L_44f1e0;
L_44eea8:;
  x[0] = sp + (32);
  x[1] = sp + (24);
  x[2] = (uint32_t)(0x1ULL);
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4437c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15CheckAttackRectEPK8PS1_RECTPS0_b
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_44f1e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x118ULL);
  x[24] = (uint32_t)(0x9ULL);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 16));
  x[22] = x[9] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (244))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (524))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (524))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (44))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (804))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (804))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1084))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1084))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (52))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1364))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1364))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (56))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1644))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1644))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (60))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1924))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (1924))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (64))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (2204))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2204))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (2484))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffffffdULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[24]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[22] + (2484))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (34))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] & 0x1ffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (-256));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (72))), &t, 4); }
  x[0] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x48cddcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15DeleteBlockDataEi
  x[8] = (uint32_t)(0x4ULL);
  x[9] = (uint32_t)(0x78ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (84))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (90))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (88))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 3));
  x[10] = (uint32_t)((uint32_t)x[10] & 0x7ULL);
  x[10] = (uint32_t)((uint32_t)x[20] << ((uint32_t)x[10] & 31));
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1))), 1); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x5dULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[8] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (152))) + 4), 4); v[1] = (u128)t; }
  x[0] = (uint32_t)(0x13ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xffe0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[8])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 3));
  x[9] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1))), 1); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7ULL);
  x[8] = (uint32_t)((uint32_t)x[20] << ((uint32_t)x[8] & 31));
  x[8] = (uint32_t)((uint32_t)x[10] | (uint32_t)x[8]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (1))), &t, 1); }
  goto L_44f1e4;
L_44f0b4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (48))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (48))), &t, 2); }
  if (!fz) goto L_44f1e4;
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0xffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (50))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[23] + (40))), &t, 2); }
  goto L_44f1e4;
L_44f0f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f148;
L_44f100:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (51))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xfeULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (51))), &t, 1); }
  goto L_44f1e4;
L_44f110:;
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 48);
  x[10] = (uint32_t)(0x118ULL);
  x[8] = x[9] + x[8] * x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (192))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (472))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (752))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (1032))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (1312))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (1592))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (1872))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2152))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2432))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_44f898;
L_44f148:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (260))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_44f1e4;
  goto L_44f100;
L_44f154:;
  x[9] = 0ULL;
  goto L_44f168;
L_44f15c:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_44f168;
L_44f164:;
  x[9] = (uint32_t)(0x2ULL);
L_44f168:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (262))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xfffffffeULL) | (((uint32_t)x[10] << 1) & 0xfffffffeULL));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (26))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0xcULL);
  x[9] = x[23] + x[9] * x[11];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (52))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] + (4));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (58))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (262))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0xfffffffffffffa00ULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (56))), &t, 2); }
L_44f1ac:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (51))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x5fULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (51))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[20] + (152))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[2] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
L_44f1e0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4666ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field11PlaySEFieldEsssss
L_44f1e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); v[0] = (u128)t; }
  x[22] = (uint32_t)((uint32_t)x[26]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x48ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  x[28] = x[9] + (6);
  x[8] = x[24] + x[28] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); v[1] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); v[1] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[0] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (38))), 2); v[0] = (u128)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (34))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (38))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (50))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[12] = (uint64_t)t; }
  x[20] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_44f740;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (60))), 1); x[26] = (uint64_t)t; }
  if ((uint32_t)x[26] == 0) goto L_44f2ec;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (56))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (52))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (52))), &t, 4); }
  if ((((uint32_t)x[26] >> 1) & 1) != 0) goto L_44f6b4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f2e0;
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (56))), &t, 2); }
L_44f2e0:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f2ec;
L_44f2e4:;
  x[26] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (60))), &t, 1); }
L_44f2ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (72))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_44f320;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (68))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (64))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (64))), &t, 4); }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_44f6d0;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f318;
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (68))), &t, 2); }
L_44f318:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f320;
L_44f31c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (72))), &t, 1); }
L_44f320:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (84))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_44f354;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (76))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (76))), &t, 4); }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_44f6ec;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f34c;
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (80))), &t, 2); }
L_44f34c:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f354;
L_44f350:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (84))), &t, 1); }
L_44f354:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (96))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_44f388;
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (92))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (88))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (88))), &t, 4); }
  if ((((uint32_t)x[10] >> 1) & 1) != 0) goto L_44f708;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f380;
  x[9] = (uint32_t)((uint32_t)x[9] + (128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (92))), &t, 2); }
L_44f380:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f388;
L_44f384:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (96))), &t, 1); }
L_44f388:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_44f744;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_44f740;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_44f740;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_44f740;
  x[9] = (uint32_t)(0xf0ULL);
  x[25] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[22]);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x7aULL);
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (16))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((sp + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (8))) + 4), &t, 4); }
  x[27] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[10] = (uint32_t)(0x5556ULL);
  x[21] = x[0];
  x[8] = 0ULL;
  x[9] = (uint32_t)(0x3bULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x55550000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[26]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_44f410;
  goto L_44f478;
L_44f3fc:;
  x[11] = x[19] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (112))), 1); x[26] = (uint64_t)t; }
  x[8] = x[8] + (12);
  { uint32_t r = (uint32_t)((uint32_t)x[26]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_44f478;
L_44f410:;
  x[11] = x[19] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (98))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[12] >> 29) & 0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x3ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[12] << 48)) >> 50));
  x[12] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x3cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (92))), 4); x[13] = (uint64_t)t; }
  x[11] = x[21] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[12] << 1);
  { int16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[14] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 8));
  x[13] = (uint32_t)((uint32_t)x[13] >> 8);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[26] >> 1) & 1) != 0) goto L_44f458;
  if ((fn == fv)) goto L_44f478;
  goto L_44f45c;
L_44f458:;
  if ((fz || fn != fv)) goto L_44f478;
L_44f45c:;
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[11]), &t, 2); }
  x[13] = x[12] >> 63;
  x[12] = x[12] >> 32;
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (-2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (2))), &t, 2); }
L_44f478:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x24ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44f3fc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (114))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (116))), 2); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (2))), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (18))), 16); v[2] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (114))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (118))), 2); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (34))), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (50))), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (66))), 16); v[5] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (82))), 16); v[6] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (98))), 16); v[7] = (u128)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  { uint64_t q = (uint64_t)((uint32_t)x[25] & 0xffffULL) * 0x1000100010001ULL; v[0] = ((u128)q << 64) | q; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[21] + (116))), &t, 2); }
  x[10] = (uint32_t)(0ULL & 0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  v[1] = lift_vi(0, v[1], v[0], 16, 8);
  v[2] = lift_vi(0, v[2], v[0], 16, 8);
  v[3] = lift_vi(0, v[3], v[0], 16, 8);
  v[4] = lift_vi(0, v[4], v[0], 16, 8);
  v[5] = lift_vi(0, v[5], v[0], 16, 8);
  v[6] = lift_vi(0, v[6], v[0], 16, 8);
  v[0] = lift_vi(0, v[7], v[0], 16, 8);
  x[8] = (uint32_t)(0x48ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (118))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[25]);
  { u128 t = (u128)(v[1]); memcpy((void *)((x[21] + (2))), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[21] + (18))), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[21] + (34))), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[21] + (50))), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((x[21] + (66))), &t, 16); }
  x[8] = x[24] + x[28] * x[8];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (120))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)(x[21]), &t, 2); }
  { u128 t = (u128)(v[6]); memcpy((void *)((x[21] + (82))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (98))), &t, 16); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (120))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (57))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3fULL);
  x[11] = (uint32_t)(0x7e00ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (8))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (58))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (9))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (59))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x95ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (32))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (24))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (18))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (26))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (10))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_44f724;
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 4), 4); x[10] = (uint64_t)t; }
  x[26] = (uint32_t)(0xf0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 2); x[19] = (uint32_t)(int32_t)t; }
  x[28] = x[21] + (2);
  x[24] = (uint32_t)((uint32_t)x[22] + (uint32_t)x[9]);
  x[9] = (uint32_t)(0xf3ULL);
  x[23] = (uint32_t)((uint32_t)x[10] + (-240));
  x[10] = (uint32_t)((uint32_t)x[26] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 2));
  x[25] = (uint32_t)((uint32_t)x[8] + (1));
  x[22] = (uint32_t)(0xa00ULL);
  x[8] = (uint32_t)((uint32_t)x[27]);
L_44f5a0:;
  x[9] = (uint32_t)((uint32_t)x[23] + (uint32_t)x[26]);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (25))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (17))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (41))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (33))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (-2))), 2); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[19]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (22))), &t, 2); }
  x[9] = (uint32_t)((uint32_t)x[10] + (64));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  x[8] = (uint32_t)((uint32_t)x[0] >> 9);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint16_t)(uint32_t)x[27] << 0));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] + (-236));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x3cULL);
  if ((fz || fn != fv)) {
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x3bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[11] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[10] + x[8] * x[22];
  x[13] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1016))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[13] + x[8] * x[22];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1016))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1016))), &t, 8); }
  if ((!fz && fn == fv)) goto L_44f724;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (30))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (34))), 2); x[27] = (uint64_t)t; }
  x[19] = (uint32_t)((uint32_t)x[19] + (128));
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  x[26] = (uint32_t)((uint32_t)x[26] + (4));
  x[28] = x[28] + (2);
  goto L_44f5a0;
L_44f6b4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_44f6c4;
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (56))), &t, 2); }
L_44f6c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f2ec;
  goto L_44f2e4;
L_44f6d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_44f6e0;
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (68))), &t, 2); }
L_44f6e0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f320;
  goto L_44f31c;
L_44f6ec:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_44f6fc;
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (80))), &t, 2); }
L_44f6fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f354;
  goto L_44f350;
L_44f708:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7fULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_44f718;
  x[9] = (uint32_t)((uint32_t)x[9] + (-128));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[23] + (92))), &t, 2); }
L_44f718:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f388;
  goto L_44f384;
L_44f724:;
  x[0] = x[21];
  free((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[11] = (uint64_t)t; }
L_44f740:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (36))), 2); x[8] = (uint64_t)t; }
L_44f744:;
  x[9] = (uint32_t)(0xfffffffffffffff8ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_44f898;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (32))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_44f898;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (38))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_44f898;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (-8));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_44f898;
  x[13] = (uint32_t)(0x80ULL);
  x[14] = (uint32_t)(0x8080ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (10))), &t, 1); }
  x[13] = (uint32_t)(0x19a0ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x7fc90000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[14] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] | 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (11))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (-8));
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 2); }
  x[10] = (uint32_t)(0x19c0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[13] >> 4);
  x[12] = (uint32_t)(0x39a0ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x400000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xfULL) | (((uint32_t)x[14] >> 6) & 0xfULL));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (32))), &t, 2); }
  x[12] = (uint32_t)(0x39c0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (8));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0x1f0000ULL) | (((uint32_t)x[8] << 16) & 0x1f0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (30))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[20] + (32))), 16); v[2] = (u128)t; }
  x[12] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa00ULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[8] + (32))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[13] = x[8];
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[8] = x[11] + x[8] * x[10];
  x[14] = x[11];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1016))), 8); x[8] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[9] = (uint64_t)t; }
  x[8] = x[14] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1016))), 8); x[10] = (uint64_t)t; }
  x[11] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[12]), &t, 8); }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (1016))), &t, 8); }
L_44f898:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_44f8cc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); v[8] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_44f8cc:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_44ead0(0x44ead0UL, (void *)&asm_44ead0);
