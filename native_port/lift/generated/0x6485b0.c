#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z15Extend_FileDataiiPviiii @ 0x5485b0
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

static lift_x01 asm_5485b0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xb0f000UL);
  if (fz) goto L_548610;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (3832))), 4); x[9] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[4]);
  x[23] = (uint32_t)((uint32_t)x[3]);
  x[19] = (uint32_t)((uint32_t)x[1]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548628;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548628;
  x[0] = (uint32_t)(0x4ULL);
  goto L_548fe0;
L_548610:;
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (3832))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52880UL)), &t, 4); }
  x[0] = (uint32_t)(0x3ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_548fe0;
L_548628:;
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (3832))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)(x[2]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((fz || fn != fv)) goto L_54869c;
  x[26] = x[2] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[21] = x[26] + (x[8] << 3);
  if ((fn != fv)) goto L_54866c;
  x[8] = x[2] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 3);
  x[26] = x[8] + (16);
  x[8] = x[2] + (12);
  x[9] = (uint32_t)((uint32_t)x[19]);
L_54865c:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[10] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (8);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  x[21] = x[21] + x[10];
  if (!fz) goto L_54865c;
L_54866c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5486b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(((fc && !fz)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[5]));
  x[8] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2316))), 4); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2320))), 4); x[9] = (uint64_t)t; }
  goto L_5486b8;
L_54869c:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (2180))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52880UL)), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_548fe0;
L_5486b0:;
  x[9] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0ULL);
L_5486b8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[25] = (uint64_t)t; }
  x[20] = 0ULL;
  x[8] = (uint32_t)((uint32_t)x[25] & 0x7ff0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x50fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5486fc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x40fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_54873c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_54878c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_54890c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1368))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_5486fc:;
  x[9] = (uint32_t)(0x10ffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0x2ULL);
  if ((!fz && fn == fv)) goto L_548764;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5487b8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x510ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548920;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x520ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[9] = x[25] & 0xfULL;
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1624))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_54873c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x42fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5487cc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x410ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548934;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x420ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1352))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548764:;
  x[9] = (uint32_t)(0x12ffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5487f4;
  x[9] = (uint32_t)(0x1100ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548fe0;
  x[9] = (uint32_t)(0x1200ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548fe0;
  goto L_548828;
L_54878c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548948;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { uint32_t r = (uint32_t)((uint32_t)x[25]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_548978;
  x[25] = (uint32_t)((uint32_t)x[25] | 0x600000ULL);
  x[20] = 0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(x[26]), &t, 4); }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_5487b8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xa00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548958;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548fe0;
  goto L_548828;
L_5487cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x430ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548968;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x500ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { uint32_t r = (uint32_t)((uint32_t)x[25]) & (uint32_t)(0x3ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_548914;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1416))), 8); x[20] = (uint64_t)t; }
  goto L_548828;
L_5487f4:;
  x[9] = (uint32_t)(0x1300ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548fe0;
  x[9] = (uint32_t)(0x1700ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548828;
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 4); x[0] = (uint64_t)(int64_t)t; }
  x[0] = (uint64_t)(malloc((size_t)x[0]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  x[20] = x[0];
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548828:;
  if ((((uint32_t)x[25] >> 20) & 1) == 0) goto L_548988;
L_54882c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2180))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1710UL)), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_54884c;
  if ((uint32_t)x[23] != 0) goto L_548894;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[3] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_5488c0;
L_54884c:;
  if (x[20] == 0) goto L_5488dc;
  x[3] = x[20];
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_54885c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[27] + (2180))), &t, 1); }
  if ((uint32_t)x[23] == 0) goto L_5488c0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1fd8ULL);
  x[2] = x[21];
  x[1] = x[8] + x[9];
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc584UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress10InitDecodeEP8COMPINFOP10COMPHEADERPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2180))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_548988;
L_548894:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1fd8ULL);
  x[2] = (uint32_t)(0x200000ULL);
  x[1] = x[8] + x[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fc628UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CSplitDecompress6DecodeEP8COMPINFOi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_548988;
  x[0] = (uint32_t)(0x1ULL);
  goto L_548fe0;
L_5488c0:;
  x[0] = x[21];
  x[1] = x[3];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3feb74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CDecompress6DecodeEPK10COMPHEADERPhi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  goto L_548988;
L_5488dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_548fdc;
  { int32_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 4); x[1] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[11] = (uint64_t)t; }
  x[3] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if (x[0] != 0) goto L_54885c;
  goto L_548fdc;
L_54890c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_548fdc;
L_548914:;
  x[20] = 0ULL;
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548920:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[28] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1488))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548934:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548948:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1376))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548958:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (6976))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548968:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1360))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
  goto L_548988;
L_548978:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1288))), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[25] >> 20) & 1) != 0) goto L_54882c;
L_548988:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[27] + (2180))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] & 0x7ff0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5489d8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xb0fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_548a10;
  x[10] = (uint32_t)(0x11ffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_548a70;
  x[10] = (uint32_t)(0x15ffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548cd0;
  x[10] = (uint32_t)(0x1200ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548a8c;
  x[10] = (uint32_t)(0x1300ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548a8c;
  goto L_548e70;
L_5489d8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548a40;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x11fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_548c74;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x120ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d5c;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x130ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d94;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x140ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548e70;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x18ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_548e60;
L_548a10:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x5ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548c34;
  x[9] = (uint32_t)((uint32_t)x[9] + (-1280));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x20ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_548e70;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[10] << (x[9] & 63);
  x[10] = 0x100000001ULL;
  x[10] = (x[10] & ~0xffff0000ULL) | 0x10000ULL;
  { uint64_t r = (uint64_t)(x[9]) & (uint64_t)(x[10]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_548cf4;
  goto L_548e70;
L_548a40:;
  x[10] = (uint32_t)((uint32_t)x[9] + (-1024));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_548a5c;
  x[11] = (uint32_t)(0x1ULL);
  x[10] = x[11] << (x[10] & 63);
  { uint64_t r = (uint64_t)(x[10]) & (uint64_t)(0x1000100010001ULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_548cf4;
L_548a5c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548cf4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x300ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548cf4;
  goto L_548e70;
L_548a70:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xb10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548e98;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548a8c;
  x[10] = (uint32_t)(0x1100ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548e70;
L_548a8c:;
  if (x[20] == 0) goto L_548aa8;
  if ((((uint32_t)x[8] >> 20) & 1) != 0) goto L_548aa8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 4); x[2] = (uint64_t)(int64_t)t; }
  if ((uint32_t)x[2] == 0) goto L_548aa8;
  x[0] = x[20];
  x[1] = x[21];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_548aa8:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x400ad0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14SafeFlushCachev
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
L_548ab4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6a54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z24Battle_DelayFreeReq_PushPv
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  x[8] = (uint32_t)((uint32_t)x[9] & 0x7ff0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548b4c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x81fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548c58;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548d1c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548f20;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x500ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fe0;
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x7ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_548fdc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[19] = (uint32_t)((uint32_t)x[9] & 0x3ULL);
  x[20] = x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + ((uint64_t)(uint32_t)(uint32_t)x[19] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6aa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z35Battle_DelayFreeReq_SetCurrentMode1v
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[19]);
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1416))), &t, 8); }
  goto L_548fdc;
L_548b4c:;
  x[9] = (uint32_t)(0x78ffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548c94;
  x[9] = (uint32_t)(0xffffffffffffe800ULL);
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_548efc;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[10] << (x[9] & 63);
  { uint64_t r = (uint64_t)(x[9]) & (uint64_t)(0x1000100010001ULL); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_548efc;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6a84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z23Battle_DelayFreeReq_Popv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[19]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fa7ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN3CCD15checkFileRealSEEii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[0] = (uint32_t)(0ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (15));
  x[19] = x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(((uint32_t)x[10] >> 4) & 0x3ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0x7ULL;
  x[8] = x[9] + (x[8] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[8] + (168))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(((uint32_t)x[10] >> 4) & 0x3ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0x7ULL;
  x[8] = x[9] + (x[8] << 3);
  x[2] = x[8] + (96);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (15));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)(((uint32_t)x[10] >> 4) & 0x3ULL);
  x[9] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1760))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] & 0x7ULL;
  x[8] = x[9] + (x[8] << 2);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (144))), &t, 4); }
  goto L_548fdc;
L_548c34:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x600ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548cf4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xa00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548cf4;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xb00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548e70;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[22]);
  goto L_548ea4;
L_548c58:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x90fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548d30;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x820ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x900ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d40;
  goto L_548fe0;
L_548c74:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x100ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548e54;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x110ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548e70;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[22] + (4));
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  goto L_548e60;
L_548c94:;
  x[9] = (uint32_t)(0x7900ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548f4c;
  x[9] = (uint32_t)(0x7910ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548f68;
  x[9] = (uint32_t)(0x7920ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fe0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4210UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  goto L_548d54;
L_548cd0:;
  x[10] = (uint32_t)(0x1600ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548eb4;
  x[10] = (uint32_t)(0x1700ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548e70;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (1688))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
L_548cf4:;
  if (x[20] == 0) goto L_548fb4;
  if ((((uint32_t)x[8] >> 20) & 1) != 0) goto L_548fb4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 4); x[2] = (uint64_t)(int64_t)t; }
  if ((uint32_t)x[2] == 0) goto L_548fb4;
  x[0] = x[20];
  x[1] = x[21];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548d1c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x810ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d40;
  goto L_548fe0;
L_548d30:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x910ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_548d40;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x920ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fe0;
L_548d40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (2184))), &t, 8); }
L_548d54:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6a84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z23Battle_DelayFreeReq_Popv
  goto L_548fdc;
L_548d5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52880UL)), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (8));
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547d74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Load_ToVramPKvii
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2176))), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2176))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ec6e8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu8DrawSyncEi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548d94:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x10ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21] + (12)), 8); x[8] = (uint64_t)t; }
  x[21] = x[21] + (12);
  x[0] = sp;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (-8))), 4); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  x[8] = x[21] + (8);
  x[22] = x[21] + (-4);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[1] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f65c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam8loadClutEPK8PS1_RECTPKj
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (-8))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_548de0;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  x[22] = x[22] + x[8];
  x[21] = x[22] + (4);
L_548de0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  x[1] = x[22] + (12);
  x[0] = sp;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(sp), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f6760UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9XpPs1VRam9loadImageEPK8PS1_RECTPKj
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x914ae0UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x8cULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x8d0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6472))), &t, 4); }
  x[9] = (uint32_t)(0x8eULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6476))), &t, 2); }
  x[9] = (uint32_t)(0x1964ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (x[9] << 0))), &t, 8); }
  x[9] = (uint32_t)(0x9eULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6508))), &t, 2); }
  x[9] = (uint32_t)(0x7800ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5808))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5840))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5872))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6320))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6352))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6384))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548e54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
L_548e60:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x547d74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Load_ToVramPKvii
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548e70:;
  x[9] = (uint32_t)((uint32_t)x[8] & 0xff00ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x700ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fb4;
  x[9] = (uint32_t)(~(uint32_t)x[8]);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x780ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_548f84;
  { uint32_t a = (uint32_t)((uint32_t)x[28]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_548f8c;
  x[1] = (uint32_t)((uint32_t)x[28] + (8));
  goto L_548f90;
L_548e98:;
  x[1] = (uint32_t)(0x100ULL);
  x[1] = (uint32_t)(((uint32_t)x[1] & ~0x3ULL) | (((uint32_t)x[8] >> 0) & 0x3ULL));
  x[0] = x[21];
L_548ea4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549090UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_PersonDataPvi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548eb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21]) + 16), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (32))) + 16), 16); v[3] = (u128)t; }
  x[8] = x[8] & 0x3ULL;
  x[10] = (uint32_t)(0x74ULL);
  x[8] = x[9] + x[8] * x[10];
  x[8] = x[8] + (1832);
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[8] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (112))), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (80))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (80))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[21] + (64))), 16); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (112))), &t, 4); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (64))), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) == 0) goto L_548fbc;
  goto L_548ab4;
L_548efc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xf00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_548fe0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (1720))), &t, 8); }
  goto L_548d54;
L_548f20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0x7ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (-1));
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 3);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[8] + (1320))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6aa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z35Battle_DelayFreeReq_SetCurrentMode1v
  goto L_548fdc;
L_548f4c:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6aa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z35Battle_DelayFreeReq_SetCurrentMode1v
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e70UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  goto L_548fdc;
L_548f68:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4f6aa4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z35Battle_DelayFreeReq_SetCurrentMode1v
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac36b8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  goto L_548fdc;
L_548f84:;
  x[1] = (uint32_t)((uint32_t)x[8] & 0x1fULL);
  goto L_548f90;
L_548f8c:;
  x[1] = (uint32_t)((uint32_t)x[28] + (12));
L_548f90:;
  x[9] = (uint32_t)(0x788ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & ~(uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_548fa8;
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  goto L_548fb0;
L_548fa8:;
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
L_548fb0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549374UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Load_PalettePvii
L_548fb4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 21) & 1) != 0) goto L_548ab4;
L_548fbc:;
  x[0] = (uint32_t)(0x2ULL);
  if (x[20] != 0) goto L_548fe0;
  if ((((uint32_t)x[8] >> 20) & 1) == 0) goto L_548fe0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52888UL)), 8); x[0] = (uint64_t)t; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (2184))), &t, 8); }
L_548fdc:;
  x[0] = (uint32_t)(0x2ULL);
L_548fe0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_549010;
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
L_549010:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_5485b0(0x5485b0UL, (void *)&asm_5485b0);
