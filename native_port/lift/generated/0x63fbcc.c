#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16DrawPoly_MultiExPmiissPK9STAND_TEXiiiS2_ @ 0x53fbcc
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

static lift_x01 asm_53fbcc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  if (fz) goto L_5401a8;
  x[19] = x[0];
  if (x[0] == 0) goto L_5401a8;
  x[21] = x[5];
  if (x[5] == 0) goto L_5401a8;
  x[23] = (uint32_t)((uint32_t)x[6]);
  x[24] = (uint32_t)((uint32_t)x[4]);
  x[27] = (uint32_t)((uint32_t)x[3]);
  x[25] = (uint32_t)((uint32_t)x[2]);
  x[26] = (uint32_t)((uint32_t)x[1]);
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (12))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3efa40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // xpGetSPADAddress
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2cULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[5] = (uint64_t)t; }
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[24]);
  { uint32_t r = (uint32_t)((uint32_t)x[22]) & (uint32_t)(0x100ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x1ULL);
  x[20] = x[0];
  x[9] = (uint32_t)((!fz) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  if ((((uint32_t)x[22] >> 9) & 1) == 0) goto L_53fca8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[5] + (16))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[5]), 8); x[27] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 10));
  x[10] = (uint32_t)((uint32_t)x[11]);
  goto L_53fcb0;
L_53fca8:;
  x[27] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[10]);
L_53fcb0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (13))), 1); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[11] + (512));
  x[11] = (uint32_t)((uint32_t)x[11] + (1535));
  x[14] = (uint32_t)((uint32_t)x[12] + (512));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1535));
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[14]));
  if ((((uint32_t)x[22] >> 10) & 1) == 0) goto L_53fd00;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53fd00;
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_53fe8c;
  goto L_53fe98;
L_53fd00:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[12] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[4] >> 3) & 1) != 0) goto L_53fda0;
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 10));
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[9]);
  x[14] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[8] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[13] = (uint32_t)((uint32_t)x[4] & 0x30ULL);
  x[10] = (uint32_t)((uint32_t)x[25] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] << 16);
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[14] << 0));
  if (fz) goto L_5402f0;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_540324;
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_540354;
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (12))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (36))), &t, 4); }
  x[8] = (uint32_t)(0x1cULL);
  goto L_53fe80;
L_53fda0:;
  x[9] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[9]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[10]);
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[11] >> 10));
  x[10] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[10] >> 10));
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[10] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (14))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  x[11] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[11] >> 10));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (18))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[10] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  x[12] = (uint32_t)((uint32_t)x[11] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[10] >> 10));
  x[11] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[11] >> 10));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (20))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (22))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[8] + (1023));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[26] + (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[8] = (uint32_t)((uint32_t)x[25] + ((uint32_t)x[8] >> 10));
  x[9] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] << 16));
L_53fe7c:;
  x[8] = (uint32_t)(0x24ULL);
L_53fe80:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (x[8] << 0))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53fe98;
L_53fe8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53feac;
L_53fe98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (4))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (5))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  goto L_53fedc;
L_53feac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (24))), 8); x[1] = (uint64_t)t; }
  x[26] = x[5];
  x[25] = x[4];
  x[2] = sp + (20);
  x[3] = sp + (16);
  x[4] = sp + (12);
  x[0] = (uint32_t)((uint32_t)x[23]);
  if (x[1] != 0) goto L_53fed0;
  x[1] = x[21];
L_53fed0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53f738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21DynamicTexCashColtroliPK10STAND_TEX2PsS2_S2_
  x[4] = x[25];
  x[5] = x[26];
L_53fedc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52760UL)), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52762UL)), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52764UL)), 2); x[13] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52766UL)), 2); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (7))), 1); x[12] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[13]);
  x[14] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[11]);
  if ((uint32_t)x[14] == 0) goto L_53ff2c;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[15] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[10]);
  x[12] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  x[8] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
L_53ff2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (16))), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[23]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ff4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_53ff70;
L_53ff4c:;
  x[9] = (uint32_t)((uint32_t)x[24] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ffcc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_53ffb4;
  if ((uint32_t)x[9] != 0) goto L_53ffec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13]);
  goto L_53fff4;
L_53ff70:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (12))), 2); x[13] = (uint64_t)(int64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[24] & 0xfcULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0ULL);
  x[13] = x[9] + (x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6464))), 2); x[13] = (uint64_t)t; }
  if ((fc && !fz)) goto L_5402d4;
  x[16] = x[24] & 0xfcULL;
  x[0] = 0x53ffacULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9146a5UL) + (x[16] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[0] + (x[1] << 2);
  x[17] = (uint64_t)&LIFT_DATA_AT(0x9146a5UL);
  switch (x[0]) { case 0x53ffacULL: goto L_53ffac; case 0x53ffb0ULL: goto L_53ffb0; case 0x53ffb4ULL: goto L_53ffb4; case 0x53ffb8ULL: goto L_53ffb8; case 0x53ffbcULL: goto L_53ffbc; case 0x53ffc0ULL: goto L_53ffc0; case 0x53ffc4ULL: goto L_53ffc4; case 0x53ffc8ULL: goto L_53ffc8; case 0x53ffccULL: goto L_53ffcc; case 0x53ffd0ULL: goto L_53ffd0; case 0x53ffd4ULL: goto L_53ffd4; case 0x53ffd8ULL: goto L_53ffd8; case 0x53ffdcULL: goto L_53ffdc; case 0x53ffe8ULL: goto L_53ffe8; case 0x53ffecULL: goto L_53ffec; case 0x53fff8ULL: goto L_53fff8; case 0x540000ULL: goto L_540000; case 0x540008ULL: goto L_540008; case 0x540018ULL: goto L_540018; case 0x540024ULL: goto L_540024; case 0x540028ULL: goto L_540028; case 0x54002cULL: goto L_54002c; case 0x540030ULL: goto L_540030; case 0x540034ULL: goto L_540034; case 0x540044ULL: goto L_540044; case 0x540064ULL: goto L_540064; case 0x540068ULL: goto L_540068; case 0x540090ULL: goto L_540090; case 0x54009cULL: goto L_54009c; case 0x5400a0ULL: goto L_5400a0; case 0x5400a4ULL: goto L_5400a4; case 0x5400acULL: goto L_5400ac; case 0x5400b0ULL: goto L_5400b0; case 0x5400bcULL: goto L_5400bc; case 0x5400ccULL: goto L_5400cc; case 0x5400dcULL: goto L_5400dc; case 0x5400e8ULL: goto L_5400e8; case 0x5400f8ULL: goto L_5400f8; case 0x540108ULL: goto L_540108; case 0x540118ULL: goto L_540118; case 0x540130ULL: goto L_540130; case 0x540134ULL: goto L_540134; case 0x54013cULL: goto L_54013c; case 0x540140ULL: goto L_540140; case 0x540144ULL: goto L_540144; case 0x54014cULL: goto L_54014c; case 0x540150ULL: goto L_540150; case 0x54015cULL: goto L_54015c; case 0x540164ULL: goto L_540164; case 0x540168ULL: goto L_540168; case 0x54016cULL: goto L_54016c; case 0x540178ULL: goto L_540178; case 0x54017cULL: goto L_54017c; case 0x540194ULL: goto L_540194; case 0x5401acULL: goto L_5401ac; case 0x5401f0ULL: goto L_5401f0; case 0x540208ULL: goto L_540208; case 0x54020cULL: goto L_54020c; case 0x54021cULL: goto L_54021c; case 0x54036cULL: goto L_54036c; case 0x540384ULL: goto L_540384; case 0x540390ULL: goto L_540390; case 0x5403a0ULL: goto L_5403a0; case 0x5403a8ULL: goto L_5403a8; default: abort(); }  // jump table
L_53ffac:;
  x[14] = (uint32_t)((uint32_t)x[15]);
L_53ffb0:;
  goto L_540000;
L_53ffb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_53ffb8:;
  x[13] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
L_53ffbc:;
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
L_53ffc0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6512))), 2); x[13] = (uint64_t)t; }
L_53ffc4:;
  x[14] = (uint32_t)((uint32_t)x[13]);
L_53ffc8:;
  goto L_53fff4;
L_53ffcc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_53ffd0:;
  x[14] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
L_53ffd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (1))), 1); x[13] = (uint64_t)t; }
L_53ffd8:;
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1);
L_53ffdc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6528))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
L_53ffe8:;
  goto L_53fff4;
L_53ffec:;
  x[13] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
L_53fff4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
L_53fff8:;
  x[13] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[13] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6448))), 2); x[13] = (uint64_t)t; }
L_540000:;
  x[15] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 1);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
L_540008:;
  if (x[27] == 0) goto L_540050;
  if (!fz) goto L_54005c;
  if ((((uint32_t)x[4] >> 7) & 1) == 0) goto L_540064;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2261))), 1); x[16] = (uint64_t)t; }
L_540018:;
  x[17] = (uint32_t)((uint32_t)x[16] + (-1));
  x[17] = (uint32_t)((uint32_t)x[17] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_540024:;
  if ((fc && !fz)) goto L_540064;
L_540028:;
  x[17] = (uint64_t)&LIFT_DATA_AT(0x914000UL);
L_54002c:;
  x[17] = x[17] + (1936);
L_540030:;
  x[0] = (uint32_t)(0x1b26ULL);
L_540034:;
  x[16] = x[17] + (x[16] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[0] << 0))), 1); x[17] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (-2))), 2); x[16] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] & 0x1ULL);
L_540044:;
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  x[16] = x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[16] << 1);
  goto L_5400a0;
L_540050:;
  if (fz) goto L_540078;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_540090;
L_54005c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (5424))), 2); x[16] = (uint64_t)t; }
  goto L_5400ac;
L_540064:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2185))), 1); x[16] = (uint64_t)t; }
L_540068:;
  if (x[16] == 0) goto L_540078;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_540084;
  goto L_5400a8;
L_540078:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5400a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[16] = (uint64_t)t; }
L_540084:;
  x[17] = x[9] + (x[14] << 5);
  x[16] = x[17] + (x[16] << 1);
  goto L_5400a0;
L_540090:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5400a8;
  x[16] = x[9] + (x[14] << 5);
L_54009c:;
  x[16] = x[16] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 1);
L_5400a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (5424))), 2); x[16] = (uint64_t)t; }
L_5400a4:;
  goto L_5400ac;
L_5400a8:;
  x[16] = (uint32_t)(0ULL);
L_5400ac:;
  x[17] = (uint64_t)&LIFT_DATA_AT(0x912000UL);
L_5400b0:;
  x[17] = x[17] + (2624);
  if ((((uint32_t)x[4] >> 0) & 1) == 0) goto L_5401d8;
  x[0] = (x[4] >> 1) & 0x3ULL;
L_5400bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (x[0] << 2))), 4); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x9fULL);
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[1]);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[0]);
L_5400cc:;
  x[0] = (uint32_t)(0x2e000000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (20))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_540114;
L_5400d8:;
  if ((((uint32_t)x[22] >> 9) & 1) == 0) goto L_540114;
L_5400dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5400fc;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
L_5400e8:;
  if ((fc && !fz)) goto L_5400fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[16] = (uint64_t)t; }
  x[0] = x[9] + (x[14] << 5);
  x[16] = x[0] + (x[16] << 1);
L_5400f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (5436))), 2); x[16] = (uint64_t)t; }
L_5400fc:;
  x[0] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[1] << 48)) >> 49));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2))), 4); x[17] = (uint64_t)t; }
  x[0] = (uint32_t)(0x9fULL);
L_540108:;
  x[13] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[0]);
  x[0] = (uint32_t)(0x2e000000ULL);
  x[13] = (uint32_t)((uint32_t)x[13] | (uint32_t)x[17]);
L_540114:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[1] = (uint32_t)(int32_t)t; }
L_540118:;
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (20))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[1] << 8);
  x[1] = (uint32_t)((uint32_t)x[1] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[12] << 0));
  x[12] = (uint32_t)((uint32_t)x[2] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0));
  x[1] = (uint32_t)((uint32_t)x[1] << 8);
  x[10] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[2]);
L_540130:;
  x[2] = (uint32_t)((uint32_t)x[2] + (uint32_t)x[1]);
L_540134:;
  x[1] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[1]);
  x[3] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[16] << 16));
L_54013c:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-256));
L_540140:;
  x[1] = (uint32_t)((uint32_t)x[1] + (-257));
L_540144:;
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[20] + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[20] + (32))), &t, 4); }
L_54014c:;
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[20] + (40))), &t, 4); }
L_540150:;
  if ((((uint32_t)x[22] >> 9) & 1) != 0) goto L_5401e8;
L_540154:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (8))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[12]);
L_54015c:;
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[13] << 16));
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
L_540164:;
  x[10] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[10]);
L_540168:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
L_54016c:;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (8))), &t, 4); }
L_540170:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[8] = (uint64_t)t; }
  x[10] = x[8] + (48);
L_540178:;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[9] + (1384))), &t, 8); }
L_54017c:;
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
L_540194:;
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
L_5401a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[28] + (40))), 8); x[8] = (uint64_t)t; }
L_5401ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5403b0;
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
L_5401d8:;
  x[0] = (uint32_t)(0x2c000000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (20))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] != 0) goto L_5400d8;
  goto L_540114;
L_5401e8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (18))), 2); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_540154;
L_5401f0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[5] + (20))), 2); x[2] = (uint64_t)t; }
  if ((uint32_t)x[2] != 0) goto L_540154;
  x[0] = (uint32_t)((uint32_t)x[1] & 0xffULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xffff00ULL) | (((uint32_t)x[1] << 8) & 0xffff00ULL));
  x[1] = (uint32_t)((uint32_t)x[1] & 0xffffULL);
  x[2] = (uint32_t)(0x2e000000ULL);
L_540208:;
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0xff0000ULL) | (((uint32_t)x[0] << 16) & 0xff0000ULL));
L_54020c:;
  x[0] = (uint32_t)((uint32_t)x[1] | (uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[20] + (8))), &t, 4); }
  if (fz) goto L_540228;
L_54021c:;
  x[11] = (uint32_t)(0x1530ULL);
  x[11] = x[15] + x[11];
  goto L_540244;
L_540228:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_540248;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (3))), 1); x[11] = (uint64_t)t; }
  x[14] = x[9] + (x[14] << 5);
  x[11] = x[14] + (x[11] << 1);
  x[14] = (uint32_t)(0x153cULL);
  x[11] = x[11] + x[14];
L_540244:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[16] = (uint64_t)t; }
L_540248:;
  x[15] = (uint32_t)(0x9fULL);
  x[14] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[16] << 16));
  x[11] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[15]);
  { uint32_t r = (uint32_t)((uint32_t)x[4]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)((x[20] + (16))), &t, 4); }
  x[14] = (uint32_t)((uint32_t)x[12] | 0x20ULL);
  x[13] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[14]));
  x[13] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[13] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1384))), 8); x[13] = (uint64_t)t; }
  x[14] = x[13] + (48);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[9] + (1384))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[20] + (16))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(x[20]), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[13] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[13] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[13]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[14] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[14] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[13]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[19]), &t, 8); }
  if ((((uint32_t)x[4] >> 0) & 1) != 0) goto L_5401a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] << 16);
  x[8] = (uint32_t)((uint32_t)x[8] | 0x400000ULL);
  x[8] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (5426))), 2); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[12] << 16));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (16))), &t, 4); }
  goto L_540170;
L_5402d4:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_540000;
  x[14] = (uint32_t)((uint32_t)x[23] & 0x7ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5403a8;
  x[14] = (uint32_t)((uint32_t)x[14] | 0x8ULL);
  goto L_540000;
L_5402f0:;
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (36))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (20))), &t, 4); }
  x[8] = (uint32_t)(0xcULL);
  goto L_53fe80;
L_540324:;
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  x[11] = (uint32_t)((uint32_t)x[12] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[20] + (28))), &t, 4); }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[11]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (20))), &t, 4); }
  goto L_53fe7c;
L_540354:;
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  x[10] = (uint32_t)((uint32_t)x[10] << 16);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (20))), &t, 4); }
L_54036c:;
  x[9] = (uint32_t)((uint32_t)x[10] + (-65536));
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[20] + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  goto L_53fe7c;
L_540384:;
  x[14] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[23] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6512))), 2); x[14] = (uint64_t)t; }
  goto L_540000;
L_540390:;
  x[14] = (uint32_t)((uint32_t)x[22] & 0x3ULL);
  x[14] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[14] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6528))), 2); x[14] = (uint64_t)t; }
  goto L_540000;
L_5403a0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2))), 1); x[14] = (uint64_t)t; }
  goto L_540000;
L_5403a8:;
  x[14] = (uint32_t)((uint32_t)x[14] + (12));
  goto L_540000;
L_5403b0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_53fbcc(0x53fbccUL, (void *)&asm_53fbcc);
