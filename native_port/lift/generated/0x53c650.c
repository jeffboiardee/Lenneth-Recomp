#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field14SpiritProcMainEP10ACTIONDATA @ 0x43c650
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

static lift_x01 asm_43c650(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_43c72c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 0), 4); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (20))) + 4), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] | 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 1); }
  x[21] = (uint32_t)(0xaaabULL);
  x[8] = (uint32_t)((uint32_t)x[24] >> 16);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (46))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffffffULL);
  x[20] = 0ULL;
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffff0000ULL) | 0xaaaa0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (40))), &t, 4); }
  x[22] = (uint32_t)(0xc0ULL);
  x[8] = (uint32_t)(((uint32_t)x[9] >> 24) & 0x3ULL);
  x[23] = (uint32_t)(0x80ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (44))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (48))), &t, 1); }
L_43c6b4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[21]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[24] << 0));
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-24576));
  x[24] = x[19] + x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (52))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[25] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[0] * (uint64_t)(uint32_t)(uint32_t)x[21]);
  x[8] = x[8] >> 39;
  x[8] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8] * (uint32_t)x[22]);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[25]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[8] + (-24576));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (56))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[24] + (60))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[24] + (64))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0xb0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[24] + (66))), &t, 1); }
  if (fz) goto L_43c72c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[24] = (uint64_t)t; }
  x[20] = x[20] + (16);
  goto L_43c6b4;
L_43c72c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3c78UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac50f8UL)), 8); x[22] = (uint64_t)t; }
  x[20] = 0ULL;
  x[27] = (uint32_t)(0x1ULL);
  x[23] = (uint32_t)(0xfe0ULL);
  x[24] = (uint32_t)(0x20ULL);
  x[25] = (uint32_t)(0xf80ULL);
  x[26] = (uint32_t)(0x80ULL);
  goto L_43c77c;
L_43c758:;
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0xffffff80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (66))), &t, 1); }
L_43c760:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
L_43c768:;
  x[27] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (66))), &t, 1); }
L_43c770:;
  x[20] = x[20] + (16);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43c8ec;
L_43c77c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_43c794;
  x[9] = x[19] + x[20];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (62))), 2); x[9] = (uint64_t)t; }
  goto L_43c82c;
L_43c794:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[22]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1fULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_43c7b0;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4002c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomv
  x[8] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  x[9] = x[19] + x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (62))), &t, 2); }
L_43c7b0:;
  x[28] = x[19] + x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[28] + (52))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[28] + (52))) + 4), 4); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[12] = (uint32_t)((uint32_t)x[8] + (-96));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  if ((fn != fv)) goto L_43c804;
  x[12] = (uint32_t)((uint32_t)x[8] + (96));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_43c804;
  x[12] = (uint32_t)((uint32_t)x[9] + (-96));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43c804;
  x[12] = (uint32_t)((uint32_t)x[9] + (96));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_43c804;
  x[8] = x[19] + x[20];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (62))), 2); x[0] = (uint64_t)t; }
  goto L_43c818;
L_43c804:;
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[11]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (62))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (60))), &t, 2); }
L_43c818:;
  x[8] = x[19] + x[20];
  x[9] = (uint32_t)((uint32_t)x[0] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (62))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 4); x[8] = (uint64_t)t; }
L_43c82c:;
  x[28] = x[19] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (60))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  x[11] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  x[12] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[23]));
  x[11] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[26] : (uint64_t)((uint32_t)x[25]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[11]));
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[0] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + (60))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (52))), 4); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (60))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[0] = (uint32_t)((uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[28] + (52))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (64))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (56))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (66))), 1); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[0] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint64_t)((int32_t)(uint32_t)x[11] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (56))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_43c8cc;
  x[9] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  if ((((uint32_t)x[8] >> 7) & 1) != 0) goto L_43c8dc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x7eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  if (fc) goto L_43c758;
  goto L_43c760;
L_43c8cc:;
  if ((uint32_t)x[8] == 0) goto L_43c770;
  x[8] = (uint32_t)((uint32_t)x[8] & 0x7fULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  goto L_43c768;
L_43c8dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  if ((!fc || fz)) goto L_43c758;
  goto L_43c760;
L_43c8ec:;
  if ((((uint32_t)x[27] >> 0) & 1) == 0) goto L_43c8f8;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  goto L_43cb40;
L_43c8f8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43c990;
  x[20] = 0ULL;
  goto L_43c91c;
L_43c910:;
  x[20] = x[20] + (16);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43c990;
L_43c91c:;
  x[21] = x[19] + x[20];
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (52))) + 0), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (52))) + 4), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] - (uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  x[1] = (uint32_t)((uint32_t)x[9] - (uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (64))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[21] + (62))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_43c950;
  x[8] = (uint32_t)((uint32_t)x[8] + (16));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (64))), &t, 2); }
L_43c950:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (46))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (52))), 8); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (v[1] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(uint32_t)x[9] << 32);
  v[0] = lift_vshift(v[0], 2, 32, 2, 8);  // sshr
  v[0] = lift_vi(1, v[1], v[0], 32, 2);
  v[0] = lift_vi(2, v[0], v[0], 32, 2);
  x[8] = (uint32_t)((uint32_t)(v[0] >> (32 * 1)));
  x[9] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  x[0] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f997cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5isqrtj
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_43c910;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[21] + (64))), &t, 2); }
  goto L_43c910;
L_43c990:;
  x[0] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5708UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field13GetMapInfoAdrEi
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x902c48UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x66ULL);
  x[10] = x[10] | 0x3ULL;
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[9] = 0ULL;
  v[0] = (u128)(uint64_t)(0xc0800000ULL);
  x[12] = (uint32_t)(0xa00ULL);
L_43c9e8:;
  x[15] = x[19] + x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[15] + (66))), 1); x[16] = (uint64_t)t; }
  x[9] = x[9] + (16);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0xc0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[14] & 0xffULL);
  x[1] = (uint32_t)(((uint32_t)x[14] >> 8) & 0xffULL);
  x[14] = (uint32_t)(((uint32_t)x[14] >> 16) & 0xffULL);
  x[16] = (uint32_t)((uint32_t)x[16] & 0x7fULL);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[16]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[17] >> 7);
  x[17] = (uint32_t)((uint32_t)x[1] >> 7);
  x[14] = (uint32_t)((uint32_t)x[14] >> 7);
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (10))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (52))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); v[1] = (u128)t; }
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 8));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (12))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (56))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (28))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[15] = (uint64_t)t; }
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[14] >> 8));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[14]); memcpy((void *)((x[0] + (14))), &t, 2); }
  { u128 t = 0; memcpy(&t, (const void *)(x[0]), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[10] + (16))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[10]), &t, 16); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[14] = (uint64_t)t; }
  x[10] = x[13] + x[10] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (1016))), 8); x[10] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[14]), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[14] = (uint64_t)t; }
  x[15] = x[13] + x[10] * x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (1016))), 8); x[16] = (uint64_t)t; }
  x[17] = x[14];
  x[10] = x[14] + (24);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  x[17] = (x[17] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[15] + (1016))), &t, 8); }
  if (!fz) goto L_43c9e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[12] = (uint64_t)t; }
  x[11] = x[15] + (1016);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 1); x[13] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] >> 4);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x10ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xfULL) | (((uint32_t)x[12] >> 6) & 0xfULL));
  x[12] = (uint32_t)(0x200ULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0xe1000000ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x60ULL) | (((uint32_t)x[13] << 5) & 0x60ULL));
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  x[12] = x[14] + (40);
  x[9] = x[9] & 0xfffffffffffffffcULL;
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[8]), &t, 8); }
  x[10] = (x[10] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[11]), &t, 8); }
L_43cb40:;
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


static lift_fn_register lift_reg_asm_43c650(0x43c650UL, (void *)&asm_43c650);
