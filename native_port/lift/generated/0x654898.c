#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z20SplashObject_ControlPv @ 0x554898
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

static lift_x01 asm_554898(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-400);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  x[29] = sp + (384);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = x[29] + (-176);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[9] + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[9] + (48))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (-112))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-176))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[29] + (-176))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (184))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (184))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (200))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (176))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (136))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (136))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (152))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (128))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_5551b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2101))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_5551b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_5551b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (11))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  x[25] = x[0];
  if ((uint32_t)x[8] != 0) goto L_55494c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[19] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5546b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_BlowUpObjectPv
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[25] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2154))), &t, 2); }
L_55494c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (47))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (64))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[10] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2316))), 4); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2308))), 4); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (24))), &t, 8); }
  if ((fc && !fz)) goto L_5549cc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x29ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5549c4;
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_5549c4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x554784UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19SetNew_SplashChiledi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5549c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[10] = x[25] + x[9];
  x[0] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[0]); memcpy((void *)((x[25] + (40))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (41))), &t, 1); }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_5549cc;
L_5549b8:;
  x[0] = (uint32_t)(0ULL);
  goto L_554bbc;
L_5549c0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[0] = (uint64_t)t; }
L_5549c4:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_5549b8;
L_5549cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[14] = (uint64_t)t; }
  x[8] = 0ULL;
  x[9] = x[25] + (41);
  x[10] = x[0] & 0xffULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (1480))), 8); x[14] = (uint64_t)t; }
  x[11] = (uint32_t)(0xb0ULL);
  x[12] = sp + (136);
  x[13] = x[29] + (-128);
  x[15] = x[29] + (-176);
  x[16] = sp + (184);
  x[17] = sp + (160);
  x[1] = sp + (112);
L_5549fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[2] = (uint64_t)t; }
  x[4] = x[8] << 2;
  x[2] = x[14] + x[2] * x[11];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (36))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[12] + (x[4] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (10))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[13] + (x[4] << 0))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (14))), 8); x[3] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[15] + (x[8] << 3))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (28))), 4); x[3] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[16] + (x[4] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (32))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[17] + (x[4] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (40))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[1] + (x[4] << 0))), &t, 4); }
  if ((fc && !fz)) goto L_554a4c;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5549fc;
L_554a4c:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_554bbc;
  x[8] = x[0] & 0xffULL;
  x[8] = x[8] << 2;
  x[9] = x[8] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x13ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x13ULL);
  x[9] = (!fc) ? (uint64_t)x[9] : (uint64_t)(x[10]);
  x[10] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_554a80;
  x[9] = 0ULL;
  goto L_554b94;
L_554a80:;
  x[9] = x[10] & 0x38ULL;
  x[11] = sp + (136);
  x[11] = x[11] | 0x3ULL;
  x[12] = x[9];
  goto L_554aa0;
L_554a94:;
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[11] = x[11] + (8);
  if (fz) goto L_554b8c;
L_554aa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (-3))), 8); v[0] = (u128)t; }
  v[1] = lift_vi(3, v[0], 0, 8, 8);
  v[1] = ~v[1] & (u128)0xffffffffffffffffULL;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 0) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554b20;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 0) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (-3))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 8) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554b28;
L_554ac8:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 16) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554b3c;
L_554ad0:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 16) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (-1))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 24) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554b44;
L_554ae4:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 32) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554b58;
L_554aec:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 32) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (1))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 40) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554b60;
L_554b00:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 48) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554b74;
L_554b08:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 48) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (3))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 56) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554a94;
  goto L_554b7c;
L_554b20:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 8) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554ac8;
L_554b28:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 8) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (-2))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 16) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554ad0;
L_554b3c:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 24) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554ae4;
L_554b44:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 24) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)(x[11]), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 32) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554aec;
L_554b58:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 40) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554b00;
L_554b60:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 40) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (2))), &t, 1); }
  x[13] = (uint32_t)((uint64_t)(v[1] >> 48) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_554b08;
L_554b74:;
  x[13] = (uint32_t)((uint64_t)(v[1] >> 56) & 0xffULL);
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_554a94;
L_554b7c:;
  x[13] = (uint32_t)((uint64_t)(v[0] >> 56) & 0xffULL);
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (4))), &t, 1); }
  goto L_554a94;
L_554b8c:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_554bbc;
L_554b94:;
  x[10] = sp + (136);
L_554b98:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 0))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_554ba8;
  x[11] = (uint32_t)((uint32_t)x[11] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (x[9] << 0))), &t, 1); }
L_554ba8:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_554bbc;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x14ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_554b98;
L_554bbc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ab6ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_554f08;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (108))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (104))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (100))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (36))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (32))), 2); x[0] = (uint64_t)t; }
  x[3] = sp + (108);
  x[4] = sp + (104);
  x[5] = sp + (100);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_554efc;
  x[9] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (56))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (798))), 2); x[10] = (uint64_t)(int64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (60))), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (5416))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[22] + ((uint32_t)x[24] << 3));
  x[23] = (uint32_t)((uint32_t)x[8] + (8));
  x[21] = 0ULL;
  x[8] = x[9] + (x[10] << 3);
  x[3] = (uint32_t)(0ULL);
  x[22] = 0ULL;
  x[4] = sp + (136);
  x[12] = x[29] + (-128);
  x[6] = x[29] + (-176);
  x[26] = (uint32_t)(0x400ULL);
  x[27] = (uint32_t)(0xc00ULL);
  x[28] = (uint32_t)(0x401ULL);
  x[30] = (uint32_t)(0xc01ULL);
  x[20] = x[11] & 0xfffULL;
  x[9] = x[8] + (168);
  x[8] = x[8] + (88);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((sp + (68))), &t, 4); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (56))), &t, 8); }
L_554c84:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[4] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_554ee0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_554d44;
  x[10] = 0x554cb4ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914da0UL) + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  x[10] = x[10] + (x[9] << 2);
  x[9] = x[22] << 1;
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914da0UL);
  switch (x[10]) { case 0x554cb4ULL: goto L_554cb4; case 0x554cd4ULL: goto L_554cd4; case 0x554cf4ULL: goto L_554cf4; case 0x554d1cULL: goto L_554d1c; default: abort(); }  // jump table
L_554cb4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[21] = (uint64_t)t; }
  x[3] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[10] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[6] + (x[9] << 0))), &t, 2); }
  goto L_554d48;
L_554cd4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  goto L_554d38;
L_554cf4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[21] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x800ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[6] + (x[9] << 0))), &t, 2); }
  goto L_554d48;
L_554d1c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (x[9] << 0))), 2); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x100ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1000ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xfffULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
L_554d38:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[6] + (x[9] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[21] = (uint64_t)t; }
  goto L_554d48;
L_554d44:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[6] + (x[22] << 1))), 2); x[8] = (uint64_t)t; }
L_554d48:;
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[8] + (1024));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xfffULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[7] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 1))), 2); x[11] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[7] + (x[20] << 1))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (108))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[2]);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[2]);
  x[11] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[13] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (104))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 12));
  x[12] = (uint32_t)((0 - (uint32_t)x[13] * (uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[12] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  if (x[1] == 0) goto L_554de0;
  x[13] = sp + (184);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[22] << 0))), 1); x[14] = (uint64_t)t; }
  x[13] = x[1];
  if ((uint32_t)x[14] == 0) goto L_554dd4;
  x[15] = (uint32_t)(0ULL);
  x[13] = x[1];
L_554dbc:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[16] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[13] + x[16];
  if (!fc) goto L_554dbc;
  if (x[13] == 0) goto L_554de0;
L_554dd4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (2))), 1); x[19] = (uint64_t)t; }
  x[24] = x[13] + (20);
  goto L_554de8;
L_554de0:;
  x[19] = (uint32_t)(0ULL);
  x[24] = 0ULL;
L_554de8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x7ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(0xfffffffffffffc00ULL);
  x[14] = (uint32_t)(0xfffffffffffff400ULL);
  x[17] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[13] = (uint32_t)(0x20ULL);
  x[14] = (uint32_t)(0x10ULL);
  x[15] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[27] : (uint64_t)((uint32_t)x[26]));
  x[16] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[30] : (uint64_t)((uint32_t)x[28]));
  x[13] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[13]));
  x[14] = (uint32_t)(0x60ULL);
  x[5] = (uint32_t)(0xc0ULL);
  x[14] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[5] : (uint64_t)((uint32_t)x[14]));
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[8]);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[17]));
  if (x[24] == 0) goto L_554edc;
  if ((uint32_t)x[19] == 0) goto L_554edc;
  x[25] = (uint32_t)((uint32_t)x[9] + (uint64_t)((int32_t)(uint32_t)x[10] >> 12));
  x[8] = (uint32_t)(((uint32_t)x[13]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[13]) : 0);
  x[9] = (uint32_t)(0x101ULL);
  x[8] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[8]);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (88))), &t, 8); }
  x[26] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[12] >> 12));
  x[27] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  x[28] = (uint32_t)((uint32_t)x[3] + (128));
  x[22] = (uint32_t)(0xeULL);
  x[20] = (uint32_t)(0x18ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((sp + (96))), &t, 4); }
L_554e60:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[3] = (uint64_t)t; }
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[25]);
  x[2] = (uint32_t)((uint32_t)x[26]);
  x[4] = (uint32_t)((uint32_t)x[28]);
  x[5] = x[24];
  x[6] = (uint32_t)((uint32_t)x[23]);
  x[7] = (uint32_t)((uint32_t)x[27]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint8_t t = 0; memcpy(&t, (const void *)(x[24]), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (fz) ? (uint64_t)x[22] : (uint64_t)(x[20]);
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[19] = (uint64_t)r; }
  x[19] = (uint32_t)x[19];
  x[24] = x[24] + x[8];
  if (!fz) goto L_554e60;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (96))), 4); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[7] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[22] = (uint64_t)t; }
  x[4] = sp + (136);
  x[12] = x[29] + (-128);
  x[6] = x[29] + (-176);
  x[26] = (uint32_t)(0x400ULL);
  x[27] = (uint32_t)(0xc00ULL);
  x[28] = (uint32_t)(0x401ULL);
  x[30] = (uint32_t)(0xc01ULL);
  goto L_554ee0;
L_554edc:;
  x[12] = x[29] + (-128);
L_554ee0:;
  x[22] = x[22] + (1);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x13ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_554efc;
  x[8] = x[0] & 0xffULL;
  x[8] = x[8] << 2;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_554c84;
L_554efc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
L_554f08:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_55506c;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[6] = (uint64_t)t; }
  x[1] = x[0] & 0xffULL;
  x[8] = 0ULL;
  x[9] = sp + (136);
  x[10] = sp + (160);
  x[11] = sp + (184);
  x[12] = (uint32_t)(0x3ULL);
  x[13] = x[29] + (-128);
  x[16] = sp + (112);
  x[17] = x[29] + (-176);
  x[1] = x[1] << 2;
  x[2] = (uint32_t)(0xffULL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0x914e08UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0x914e10UL);
L_554f50:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] != 0) goto L_554fb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  if ((uint32_t)x[3] == 0) goto L_554f6c;
  x[3] = (uint32_t)((uint32_t)x[3] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 1); }
  goto L_554fb8;
L_554f6c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[3] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[6]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[3] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[11] + (x[8] << 0))), &t, 1); }
  if ((fc && !fz)) goto L_554fac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[3] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_554fb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[13] + (x[8] << 0))), 1); x[3] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[16] + (x[8] << 0))), 1); x[4] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[11] + (x[8] << 0))), &t, 1); }
  x[3] = x[3] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (x[3] << 0))), 2); x[5] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[3] << 0))), 2); x[3] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[5] + (uint32_t)x[3] * (uint32_t)x[4]);
  { uint16_t t = (uint16_t)((uint32_t)x[3]); memcpy((void *)((x[17] + (x[8] << 1))), &t, 2); }
L_554fac:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[10] + (x[8] << 0))), &t, 1); }
  goto L_554fb8;
L_554fb4:;
  { uint8_t t = (uint8_t)((uint32_t)x[2]); memcpy((void *)((x[9] + (x[8] << 0))), &t, 1); }
L_554fb8:;
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x13ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_554fcc;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_554f50;
L_554fcc:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_55506c;
  x[14] = sp + (136);
  x[8] = 0ULL;
  x[9] = x[25] + (41);
  x[10] = (uint32_t)(0xb0ULL);
  x[11] = x[29] + (-128);
  x[12] = x[29] + (-176);
  x[13] = sp + (184);
  x[14] = x[14] | 0x3ULL;
  x[15] = sp + (160);
L_554ff8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[17] = (uint64_t)t; }
  x[0] = x[8] << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (x[0] << 0))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[16] + (1480))), 8); x[16] = (uint64_t)t; }
  x[16] = x[16] + x[17] * x[10];
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[16] + (10))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[8] << 3))), 8); x[17] = (uint64_t)t; }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)((x[16] + (14))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[0] << 0))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (28))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (x[0] << 0))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-3))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (36))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-2))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (37))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (-1))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (38))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[14]), 1); x[17] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[17]); memcpy((void *)((x[16] + (39))), &t, 1); }
  if ((fc && !fz)) goto L_55506c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 1); x[16] = (uint64_t)t; }
  x[14] = x[14] + (4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[16]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_554ff8;
L_55506c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (38))), &t, 2); }
  if (!fz) goto L_555160;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (41))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55509c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_55509c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (42))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5550b8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5550b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (43))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5550d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5550d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (44))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5550f0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_5550f0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (45))), 1); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xffULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_55510c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_55510c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 1); x[9] = (uint64_t)t; }
  x[0] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[1] = (uint64_t)t; }
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x2512ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  if (!fz) goto L_555154;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffefULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
L_555154:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3d5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_DeadPramP11CHAR_ACTION
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (38))), 2); x[8] = (uint64_t)t; }
L_555160:;
  x[9] = (uint32_t)((uint32_t)x[8] + (-10));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x35ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5551b0;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2168))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (2170))), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x48ULL);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8]);
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x40ULL);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xc00ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0xc00ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[21] + (2168))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (2170))), &t, 2); }
L_5551b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5551e0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (400);
  return lift_x01{x[0], x[1]};
L_5551e0:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_554898(0x554898UL, (void *)&asm_554898);
