#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14DrawPoly_MultiPmiissPK9STAND_TEXii @ 0x53e750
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

static lift_x01 asm_53e750(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[28] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(0x2ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  if (fz) goto L_53f0f0;
  x[19] = x[0];
  if (x[0] == 0) goto L_53f0f0;
  x[21] = x[5];
  if (x[5] == 0) goto L_53f0f0;
  x[24] = (uint32_t)((uint32_t)x[6]);
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[27] = (uint32_t)((uint32_t)x[3]);
  x[25] = (uint32_t)((uint32_t)x[2]);
  x[26] = (uint32_t)((uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[6] = (uint64_t)t; }
  x[23] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[22]);
  { uint32_t r = (uint32_t)((uint32_t)x[23]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[20] = x[0];
  x[9] = (uint32_t)((!fz) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  if ((((uint32_t)x[23] >> 9) & 1) == 0) goto L_53e834;
  { int16_t t = 0; memcpy(&t, (const void *)((x[6] + (14))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[6] + (16))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); x[27] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[8]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[11] + (1023));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  goto L_53e840;
L_53e834:;
  x[27] = 0ULL;
  x[12] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[8]);
L_53e840:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[13] = (uint32_t)((uint32_t)x[9] + (512));
  x[9] = (uint32_t)((uint32_t)x[9] + (1535));
  x[14] = (uint32_t)((uint32_t)x[10] + (512));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1535));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[14]));
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  if ((((uint32_t)x[23] >> 10) & 1) == 0) goto L_53e938;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_53e938;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[16] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[17] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[17] + (512));
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[8]));
  x[17] = (uint32_t)((uint32_t)x[16] + (512));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  if ((((uint32_t)x[5] >> 3) & 1) != 0) goto L_53ea9c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[17] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[12] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[17]);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[14] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[5] & 0x30ULL);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[12] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  if (fz) goto L_53ebcc;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53eb5c;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ebf4;
  x[11] = (uint32_t)((uint32_t)x[12] + (-1));
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  goto L_53ec00;
L_53e938:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[5] >> 3) & 1) != 0) goto L_53e9c0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[12] = (uint32_t)((uint32_t)x[5] & 0x30ULL);
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[10] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0));
  x[9] = (uint32_t)((uint32_t)x[10] << 16);
  if (fz) goto L_53eb6c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53eb9c;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53ef74;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[10] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_53ed7c;
L_53e9c0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[9] >> 10));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[9] >> 10));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[9] >> 10));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[9] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[9] >> 10));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[9] << 16));
  goto L_53ed7c;
L_53ea9c:;
  x[13] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[14]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[14] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[15] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[13] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[16] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[13]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[15]);
  x[17] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[17]);
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  x[13] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[1]);
  x[1] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[2]);
  x[11] = (uint32_t)((uint32_t)x[13] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[15] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[15]));
  x[15] = (uint32_t)((uint32_t)x[14] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  x[15] = (uint32_t)((uint32_t)x[17] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[17]));
  x[17] = (uint32_t)((uint32_t)x[16] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[12] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[12]));
  x[4] = (uint32_t)((uint32_t)x[1] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[4] : (uint64_t)((uint32_t)x[1]));
  x[17] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  x[14] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[14] >> 10));
  x[12] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[15] >> 10));
  x[15] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[2] >> 10));
  x[11] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[3] >> 10));
  x[13] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  goto L_53ec14;
L_53eb5c:;
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  goto L_53ebdc;
L_53eb6c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  goto L_53ed7c;
L_53eb9c:;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  goto L_53ed7c;
L_53ebcc:;
  x[11] = (uint32_t)((uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
L_53ebdc:;
  x[17] = (uint32_t)((uint32_t)x[13] + (-1));
  x[13] = (uint32_t)((uint32_t)x[14]);
  x[15] = (uint32_t)((uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[17]);
  x[16] = (uint32_t)((uint32_t)x[11]);
  goto L_53ec10;
L_53ebf4:;
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
L_53ec00:;
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  x[15] = (uint32_t)((uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[11]);
  x[17] = (uint32_t)((uint32_t)x[14]);
L_53ec10:;
  x[0] = (uint32_t)((uint32_t)x[12]);
L_53ec14:;
  x[1] = (uint32_t)(0x1000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[2] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[23]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[10]);
  x[10] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[1]));
  x[1] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  x[10] = (uint32_t)((uint32_t)x[10] + (1024));
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[1] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[2] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[17]);
  x[14] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[14]);
  x[17] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[17]);
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  x[0] = (uint32_t)((uint32_t)x[0] - (uint32_t)x[8]);
  x[16] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[8]);
  x[15] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[15]);
  x[13] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[13]);
  x[2] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[17]);
  x[3] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[14]);
  x[0] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[0]);
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[16]);
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[13]);
  x[2] = (uint32_t)(-(uint32_t)x[2]);
  x[17] = (uint32_t)((uint32_t)x[17] * (uint32_t)x[10]);
  x[3] = (uint32_t)(-(uint32_t)x[3]);
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[8]);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[10] * (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[1] * (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[15]);
  x[3] = (uint32_t)((uint32_t)x[3] + (uint32_t)x[10] * (uint32_t)x[16]);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[1] * (uint32_t)x[16]);
  x[16] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[13]);
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[0] = (uint32_t)(-(uint32_t)x[0]);
  x[16] = (uint32_t)(-(uint32_t)x[16]);
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  x[15] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[10]);
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[10] * (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[10] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[1] * (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[2] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[1] * (uint32_t)x[12]);
  x[15] = (uint32_t)((uint32_t)x[17] + (4095));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[2]));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[3] + (4095));
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[17]));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[14] + (4095));
  x[16] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[16] : (uint64_t)((uint32_t)x[3]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((uint32_t)x[0] + (4095));
  x[14] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[14]));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[12] + (4095));
  x[0] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[2] : (uint64_t)((uint32_t)x[0]));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((uint32_t)x[10] + (4095));
  x[15] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[15] >> 12));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[17] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((uint32_t)x[11] + (4095));
  x[13] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[13] >> 12));
  x[15] = (uint32_t)((uint32_t)x[15] << 16);
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[3] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[16] >> 12));
  x[13] = (uint32_t)((uint32_t)x[15] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[13] << 0));
  x[15] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[0] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 12));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[11]));
  x[14] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[14] >> 12));
  x[12] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[12] >> 12));
  x[9] = (uint32_t)((uint32_t)x[9] - ((uint32_t)x[10] >> 12));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (12))), &t, 4); }
  x[13] = (uint32_t)((uint32_t)x[14] << 16);
  x[11] = (uint32_t)((uint32_t)x[12] << 16);
  x[9] = (uint32_t)((uint32_t)x[9] << 16);
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[16] << 0));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[15] << 0));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 4); }
L_53ed7c:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 4); }
  if (fz) goto L_53ed94;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53eda8;
L_53ed94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  goto L_53edd0;
L_53eda8:;
  x[2] = sp + (20);
  x[3] = sp + (16);
  x[4] = sp + (12);
  x[0] = (uint32_t)((uint32_t)x[24]);
  x[1] = x[21];
  x[25] = x[5];
  x[26] = x[6];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  x[6] = x[26];
  x[5] = x[25];
L_53edd0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52760UL)), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52762UL)), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52764UL)), 2); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52766UL)), 2); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[12]);
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  if ((uint32_t)x[14] == 0) goto L_53ee28;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
L_53ee28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ee44;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53ee68;
L_53ee44:;
  x[9] = (uint32_t)((uint32_t)x[22] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53eec8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53eeb0;
  if ((uint32_t)x[9] != 0) goto L_53eee8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13]);
  goto L_53eef0;
L_53ee68:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[22] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0ULL);
  x[12] = x[9] + (x[12] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6464))), 2); x[12] = (uint64_t)t; }
  if ((fc && !fz)) goto L_53ef54;
  x[15] = x[22] & 0xfcULL;
  x[17] = 0x53eea4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914690UL) + (x[15] << 0))), 1); x[0] = (uint64_t)t; }
  x[17] = x[17] + (x[0] << 2);
  x[16] = (uint64_t)&LIFT_DATA_AT(0x914690UL);
  switch (x[17]) { case 0x53eea4ULL: goto L_53eea4; case 0x53eef8ULL: goto L_53eef8; case 0x53eefcULL: goto L_53eefc; case 0x53efa4ULL: goto L_53efa4; case 0x53efb4ULL: goto L_53efb4; case 0x53efc8ULL: goto L_53efc8; default: abort(); }  // jump table
L_53eea4:;
  x[13] = (uint32_t)((uint32_t)x[14]);
  if (x[27] != 0) goto L_53ef00;
  goto L_53efdc;
L_53eeb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[23] & 0x3ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6512))), 2); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13]);
  goto L_53eef0;
L_53eec8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[23] & 0x3ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[12] = (uint64_t)t; }
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6528))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  goto L_53eef0;
L_53eee8:;
  x[13] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(0ULL);
L_53eef0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[12] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[12] << 1);
L_53eef8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (6448))), 2); x[12] = (uint64_t)t; }
L_53eefc:;
  if (x[27] == 0) goto L_53efdc;
L_53ef00:;
  if ((((uint32_t)x[5] >> 7) & 1) == 0) goto L_53ef40;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2261))), 1); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[14] + (-1));
  x[15] = (uint32_t)((uint32_t)x[15] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53ef40;
  x[16] = (uint32_t)(0x1b26ULL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0x914790UL) + (x[14] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[16] << 0))), 1); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 2); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] & 0x1ULL);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  x[14] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[14] << 1);
  goto L_53eff0;
L_53ef40:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2185))), 1); x[14] = (uint64_t)t; }
  if (x[14] == 0) goto L_53efdc;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_53efe8;
  goto L_53eff8;
L_53ef54:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53eefc;
  x[13] = (uint32_t)((uint32_t)x[24] & 0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53efd4;
  x[13] = (uint32_t)((uint32_t)x[13] | 0x8ULL);
  if (x[27] != 0) goto L_53ef00;
  goto L_53efdc;
L_53ef74:;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  goto L_53ed7c;
L_53efa4:;
  x[13] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6512))), 2); x[13] = (uint64_t)t; }
  if (x[27] != 0) goto L_53ef00;
  goto L_53efdc;
L_53efb4:;
  x[13] = (uint32_t)((uint32_t)x[23] & 0x3ULL);
  x[13] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6528))), 2); x[13] = (uint64_t)t; }
  if (x[27] != 0) goto L_53ef00;
  goto L_53efdc;
L_53efc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[13] = (uint64_t)t; }
  if (x[27] != 0) goto L_53ef00;
  goto L_53efdc;
L_53efd4:;
  x[13] = (uint32_t)((uint32_t)x[13] + (12));
  if (x[27] != 0) goto L_53ef00;
L_53efdc:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53eff8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[14] = (uint64_t)t; }
L_53efe8:;
  x[15] = x[9] + (x[13] << 5);
  x[14] = x[15] + (x[14] << 1);
L_53eff0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (5424))), 2); x[14] = (uint64_t)t; }
  goto L_53effc;
L_53eff8:;
  x[14] = (uint32_t)(0ULL);
L_53effc:;
  x[15] = (uint64_t)&LIFT_DATA_AT(0x912a40UL);
  if ((((uint32_t)x[5] >> 0) & 1) == 0) goto L_53f120;
  x[16] = (x[5] >> 1) & 0x3ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[16] << 2))), 4); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)(0x9fULL);
  x[12] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[17]);
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[16]);
  x[16] = (uint32_t)(0x2e000000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (20))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_53f068;
L_53f028:;
  if ((((uint32_t)x[23] >> 9) & 1) == 0) goto L_53f068;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (x[27] == 0) goto L_53f210;
  if ((fc && !fz)) goto L_53f050;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2185))), 1); x[16] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_53f050;
L_53f040:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[14] = (uint64_t)t; }
  x[16] = x[9] + (x[13] << 5);
  x[14] = x[16] + (x[14] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (5436))), 2); x[14] = (uint64_t)t; }
L_53f050:;
  x[16] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[17] << 48)) >> 49));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[16] << 2))), 4); x[15] = (uint64_t)t; }
  x[16] = (uint32_t)(0x9fULL);
  x[12] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[16]);
  x[16] = (uint32_t)(0x2e000000ULL);
  x[12] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[15]);
L_53f068:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[17] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[15] = (uint32_t)((uint32_t)x[17] << 8);
  x[17] = (uint32_t)((uint32_t)x[17] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[11] << 0));
  x[11] = (uint32_t)((uint32_t)x[0] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  x[10] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[17] << 8);
  x[14] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[14] << 16));
  x[0] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[0]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[20] + (40))), &t, 4); }
  if ((((uint32_t)x[23] >> 9) & 1) != 0) goto L_53f130;
L_53f0a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (8))), &t, 4); }
L_53f0b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (48);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
L_53f0f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f218;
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
L_53f120:;
  x[16] = (uint32_t)(0x2c000000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (20))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] != 0) goto L_53f028;
  goto L_53f068;
L_53f130:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (18))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[17] == 0) goto L_53f0a0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (20))), 2); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] != 0) goto L_53f0a0;
  x[0] = (uint32_t)((uint32_t)x[17] & 0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xffff00ULL) | (((uint32_t)x[17] << 8) & 0xffff00ULL));
  x[17] = (uint32_t)((uint32_t)x[17] & 0xffffULL);
  x[1] = (uint32_t)(0x2e000000ULL);
  x[16] = (uint32_t)((uint32_t)x[22] & 0xfcULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xff0000ULL) | (((uint32_t)x[0] << 16) & 0xff0000ULL));
  x[17] = (uint32_t)((uint32_t)x[17] | (uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[20] + (8))), &t, 4); }
  if (fz) goto L_53f170;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53f18c;
L_53f170:;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53f18c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[14] = (uint64_t)t; }
  x[13] = x[9] + (x[13] << 5);
  x[13] = x[13] + (x[14] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (5436))), 2); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[13] << 16));
L_53f18c:;
  x[13] = (uint32_t)(0x9fULL);
  x[13] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[13]);
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint32_t r = (uint32_t)((uint32_t)x[5]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((uint32_t)x[13] | 0x20ULL);
  x[11] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[11]);
  x[12] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  x[12] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[12] = (uint64_t)t; }
  x[14] = x[12] + (48);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[12] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[12] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[12]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[12]), 8); x[14] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[12]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[19]), &t, 8); }
  if ((((uint32_t)x[5] >> 0) & 1) != 0) goto L_53f0f0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[13] << 16);
  x[12] = (uint32_t)((uint32_t)x[12] | 0x400000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5426))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (24))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (16))), &t, 4); }
  goto L_53f0b8;
L_53f210:;
  if ((!fc || fz)) goto L_53f040;
  goto L_53f050;
L_53f218:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53e750(0x53e750UL, (void *)&asm_53e750);
