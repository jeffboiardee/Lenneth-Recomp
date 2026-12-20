#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap8DispNaviEv @ 0x4cdd10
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

static lift_x01 asm_4cdd10(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f10UL)), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x40a8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  x[8] = x[20] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (13))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[10] == 0) goto L_4cdd5c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xfffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4cdd7c;
  x[10] = (uint32_t)(0x100ULL);
  goto L_4cdd68;
L_4cdd5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4ce3f8;
  x[10] = (uint32_t)(0xff00ULL);
L_4cdd68:;
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  if ((fn != fv)) goto L_4ce3f8;
L_4cdd7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x122aULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4cdf10;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4ce3f8;
  x[25] = (uint32_t)(0x40ffULL);
  x[20] = (uint32_t)(0x60ffffffULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x60000000ULL);
  x[26] = (uint32_t)(0x20002ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cd970UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8DispChPeEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x38a8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[24] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[1] = x[9] + x[10];
  x[19] = x[8] + x[11];
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d8ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11AllDrawAreaEPmPv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4028UL)), 8); x[9] = (uint64_t)t; }
  x[1] = x[0];
  x[8] = 0ULL;
  x[10] = (uint32_t)(0x7ffffULL);
  goto L_4cde18;
L_4cde0c:;
  x[8] = x[8] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x450ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ce004;
L_4cde18:;
  x[11] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4cde0c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (832))), 4); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(((uint32_t)x[11] >> 24) & 0x7fULL);
  x[14] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[13]);
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 55));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[11] = (uint32_t)((uint32_t)x[11] - (uint64_t)((int64_t)(uint32_t)x[12] >> 19));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4cde58;
  x[11] = (uint32_t)((uint32_t)x[11] + (-256));
  goto L_4cde64;
L_4cde58:;
  x[12] = (uint32_t)((uint32_t)x[11] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x80ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
L_4cde64:;
  x[12] = (uint32_t)((uint32_t)x[11] + (40));
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x4fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4cde0c;
  x[13] = x[9] + x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (836))), 4); x[12] = (uint64_t)t; }
  x[15] = (uint32_t)(((uint32_t)x[13] >> 24) & 0x7fULL);
  x[14] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[15]);
  x[13] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[13] << 48)) >> 55));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint32_t)x[13] - (uint64_t)((int64_t)(uint32_t)x[12] >> 19));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x81ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4cdeac;
  x[12] = (uint32_t)((uint32_t)x[12] + (-256));
  goto L_4cdeb8;
L_4cdeac:;
  x[13] = (uint32_t)((uint32_t)x[12] + (256));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x80ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
L_4cdeb8:;
  x[13] = (uint32_t)((uint32_t)x[12] + (40));
  x[13] = (uint32_t)((uint32_t)x[13] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x4fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4cde0c;
  x[11] = (uint32_t)((uint32_t)x[11] + (48));
  x[12] = (uint32_t)((uint32_t)x[12] + (97));
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[1] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (12))), &t, 2); }
  x[11] = x[9] + x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[20] : (uint64_t)((uint32_t)x[25]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
  x[12] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[1]), &t, 8); }
  x[12] = x[1] + (24);
  x[1] = (x[1] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[19]), &t, 8); }
  x[1] = x[12];
  goto L_4cde0c;
L_4cdf10:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0138UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac33d8UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1848UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x38a8ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  x[25] = (uint32_t)(0x40ffULL);
  x[1] = x[9] + x[10];
  x[19] = x[8] + x[11];
  x[0] = x[19];
  x[24] = (uint32_t)(0x60ffffffULL);
  x[25] = (uint32_t)(((uint32_t)x[25] & ~0xffff0000ULL) | 0x60000000ULL);
  x[26] = (uint32_t)(0x20002ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d8ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11AllDrawAreaEPmPv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4028UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x381dULL);
  x[1] = x[0];
  x[8] = 0ULL;
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0xe0700000ULL);
  goto L_4cdf84;
L_4cdf78:;
  x[8] = x[8] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x450ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4ce1a4;
L_4cdf84:;
  x[11] = x[9] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4cdf78;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[13] = x[13] >> 32;
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[12] >> 7);
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[12] >> 31));
  x[12] = (uint32_t)((uint32_t)x[12] + (99));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (12))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((x[1] + (16))), &t, 4); }
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[13] = x[13] >> 32;
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[13] = (uint32_t)((uint32_t)x[12] >> 7);
  x[12] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[12] >> 31));
  x[12] = (uint32_t)((uint32_t)x[12] + (7));
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[1] + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (1))), 1); x[11] = (uint64_t)t; }
  x[12] = x[1] + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[25]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[1] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
  x[13] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)(x[1]), &t, 8); }
  x[1] = (x[1] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[19]), &t, 8); }
  x[1] = x[12];
  goto L_4cdf78;
L_4ce004:;
  x[0] = x[19];
  x[2] = (uint64_t)&LIFT_DATA_AT(0xb095d8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ce4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4ce4b8
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (832))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (836))), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0x7ffffULL);
  x[12] = (uint32_t)(((uint32_t)x[12] & ~0xffff0000ULL) | 0x390000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (12))), &t, 4); }
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 19));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 19));
  x[17] = (uint32_t)((uint32_t)x[9] + (216));
  x[11] = (uint32_t)(0x100ULL);
  x[12] = (uint32_t)((uint32_t)x[8] + (216));
  x[14] = (uint32_t)((uint32_t)x[17] & 0xffULL);
  x[13] = (uint32_t)(0x50ULL);
  x[10] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  x[9] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xb0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  x[11] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[13]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xb0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(0x7fbfULL);
  x[16] = (uint32_t)(0x67ULL);
  x[9] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[13]));
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (18))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (22))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (20))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[1] = x[0];
  x[1] = (x[1] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = x[0] + (24);
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[19]), &t, 8); }
  if ((!fc || fz)) goto L_4ce100;
  x[1] = (uint32_t)((uint32_t)x[9] + (8));
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (41))), &t, 1); }
  x[17] = (uint32_t)(0x39ULL);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (40))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (46))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[0] + (42))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[16]); memcpy((void *)((x[0] + (35))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (36))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)((x[0] + (38))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[13] = (uint64_t)t; }
  x[15] = x[13] | 0x3ULL;
  x[8] = (x[8] & ~0x3ULL) | ((x[13] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  x[8] = x[0] + (48);
L_4ce100:;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0xb1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4ce308;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[8] + (16))), &t, 1); }
  x[12] = (uint32_t)(0x50ULL);
  x[15] = (uint32_t)(0x8ULL);
  x[13] = (uint32_t)((uint32_t)x[11] + (57));
  x[16] = (uint32_t)(0x7fbfULL);
  x[14] = (uint32_t)(0x67ULL);
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (17))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (20))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[15]); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[16]); memcpy((void *)((x[8] + (18))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (22))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[16] = x[8];
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xb1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[8] + (24);
  x[10] = x[15] | 0x3ULL;
  x[16] = (x[16] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[16]); memcpy((void *)(x[19]), &t, 8); }
  if (!fc) goto L_4ce30c;
  x[10] = (uint32_t)((uint32_t)x[9] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (38))), &t, 2); }
  x[13] = (uint32_t)(0x7fbf0000ULL);
  x[9] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (46))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[8] + (35))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (36))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[8] + (40))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (44))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = x[9] | 0x3ULL;
  x[24] = (x[24] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[19]), &t, 8); }
  x[24] = x[8] + (48);
  goto L_4ce30c;
L_4ce1a4:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (832))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = 0xffffffffffff381dULL;
  x[9] = (x[9] & ~0xffff0000ULL) | 0xe0700000ULL;
  x[2] = sp + (8);
  x[10] = x[8] * x[9];
  x[10] = x[10] >> 32;
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 19));
  x[8] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[8] >> 31));
  x[8] = (uint32_t)((uint32_t)x[8] + (100));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 2); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (836))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[0] = x[19];
  x[9] = x[8] * x[9];
  x[9] = x[9] >> 32;
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 19));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[8] >> 31));
  x[8] = (uint32_t)((uint32_t)x[8] + (8));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (10))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ce4b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_4ce4b8
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911520UL)), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x64ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xe80000ULL);
  x[10] = (uint32_t)(0xff00ULL);
  x[11] = (uint32_t)(0xffffULL);
  x[9] = (uint32_t)(0x2fULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (28))), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[8] + (224));
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (36))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (12))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = x[0];
  x[11] = (uint32_t)(0x1fffULL);
  x[20] = x[0];
  x[10] = x[8] | 0x3ULL;
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x40a8ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xe0ULL);
  x[21] = x[0] + (48);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e74UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e76UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35e8UL)), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)(0xd4ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 13));
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e70UL)), &t, 2); }
  x[11] = (uint32_t)(0x78ULL);
  x[11] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e72UL)), &t, 2); }
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc51e70UL);
  if ((uint32_t)x[9] != 0) goto L_4ce2cc;
  x[9] = (uint32_t)(0x178ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e72UL)), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4ce2cc:;
  x[0] = x[21];
  x[1] = (uint64_t)&LIFT_DATA_AT(0xc51e70UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dba50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawAreaEP7DR_AREAPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (48))), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[20] + (48))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[21] = (x[21] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[8] = x[20] - x[8];
  x[8] = x[8] + (64);
  goto L_4ce3f4;
L_4ce308:;
  x[24] = x[8];
L_4ce30c:;
  x[9] = (uint32_t)(0x20eULL);
  x[8] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0xe1000000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[24] + (8))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = x[24];
  x[20] = x[24] + (16);
  x[10] = x[8] & 0xfffffffffffffffcULL;
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[10] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x40a8ULL);
  x[10] = (uint32_t)(0x1fffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 2));
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[11] = (uint32_t)((uint32_t)x[8] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[11] >> 12);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e74UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e76UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35e8UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(0x30ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 13));
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e70UL)), &t, 2); }
  x[10] = (uint32_t)(0x61ULL);
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e72UL)), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51e70UL);
  if ((uint32_t)x[11] != 0) goto L_4ce3bc;
  x[9] = (uint32_t)(0x161ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc51e72UL)), &t, 2); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc51000UL);
L_4ce3bc:;
  x[0] = x[20];
  x[1] = (uint64_t)&LIFT_DATA_AT(0xc51e70UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3dba50UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11SetDrawAreaEP7DR_AREAPK8PS1_RECT
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (16))), 8); x[9] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[20] = (x[20] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[19]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[8] = x[24] - x[8];
  x[8] = x[8] + (32);
L_4ce3f4:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_4ce3f8:;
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
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4cdd10(0x4cdd10UL, (void *)&asm_4cdd10);
