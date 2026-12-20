#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15Lib_TouchButton11isFlickCombEPN8fine_lib14Lib_MultiInputEbbPf @ 0x2fdb1c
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

static lift_x01 asm_2fdb1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-80)), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (184))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (192))), 1); x[10] = (uint64_t)t; }
  x[20] = x[1];
  x[19] = x[0];
  x[9] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  if ((uint32_t)x[10] == 0) goto L_2fdb88;
  x[22] = x[4];
  x[21] = (uint32_t)((uint32_t)x[2]);
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_2fdbac;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_2fdbd4;
  if ((fc && !fz)) goto L_2fdbbc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 2))), 4); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_2fdbbc;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fdb80;
L_2fdb7c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (192))), &t, 1); }
L_2fdb80:;
  x[10] = (uint32_t)(0x1ULL);
  goto L_2fdca8;
L_2fdb88:;
  if ((((uint32_t)x[8] >> 31) & 1) != 0) goto L_2fdbec;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[21] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fdc08;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 3);
  x[8] = x[9] + (4);
  goto L_2fdc10;
L_2fdbac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2fdc44;
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_2fdc44;
L_2fdbbc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (204))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (192))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fdc3c;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (204))), &t, 1); }
  goto L_2fdeac;
L_2fdbd4:;
  if ((fc && !fz)) goto L_2fdca4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 2))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fdb80;
  goto L_2fdb7c;
L_2fdbec:;
  if ((((uint32_t)x[3] >> 0) & 1) == 0) goto L_2fdc3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fde28;
  x[8] = (uint32_t)(0ULL);
  goto L_2fde74;
L_2fdc08:;
  x[8] = x[21] + (4);
  x[9] = x[21];
L_2fdc10:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fdd40;
  if ((uint32_t)x[10] != 0) goto L_2fdc3c;
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fec44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton12isTouchFlickEff
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fddac;
L_2fdc3c:;
  x[0] = (uint32_t)(0ULL);
  goto L_2fdeb4;
L_2fdc44:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fdc50;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (192))), &t, 1); }
L_2fdc50:;
  if (x[22] == 0) goto L_2fdc90;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (196))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (196))) + 4), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[0] = lift_fbits(atan2f(lift_f32(v[0]), lift_f32(v[1])));  // libm
  x[8] = (uint32_t)(0xffffffffc3b40000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c8de0UL)), 8); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_dbits((double)lift_f32(v[0]));
  v[0] = lift_dbits((lift_f64(v[0]) / lift_f64(v[1])));
  v[0] = lift_fbits((float)lift_f64(v[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[22]), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c8000UL);
L_2fdc90:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fddf8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 4); v[1] = (u128)t; }
  goto L_2fde00;
L_2fdca4:;
  x[10] = (uint32_t)(0ULL);
L_2fdca8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[23] = (uint64_t)t; }
  if (x[22] == 0) goto L_2fdd14;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 4); v[0] = (u128)t; }
  if ((uint32_t)x[10] == 0) goto L_2fdccc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + (x[9] << 3);
  x[8] = x[9] + (4);
  goto L_2fdcd4;
L_2fdccc:;
  x[8] = x[23] + (4);
  x[9] = x[23];
L_2fdcd4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[0] = lift_fbits(atan2f(lift_f32(v[0]), lift_f32(v[1])));  // libm
  x[8] = (uint32_t)(0xffffffffc3b40000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c8de0UL)), 8); v[1] = (u128)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_dbits((double)lift_f32(v[0]));
  v[0] = lift_dbits((lift_f64(v[0]) / lift_f64(v[1])));
  v[0] = lift_fbits((float)lift_f64(v[0]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[22]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8c8000UL);
L_2fdd14:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((((uint32_t)x[21] >> 0) & 1) == 0) goto L_2fdd30;
  if ((fc && !fz)) goto L_2fdde0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  x[8] = x[8] + (4);
  goto L_2fdde4;
L_2fdd30:;
  if ((fc && !fz)) goto L_2fddf0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3);
  goto L_2fddf8;
L_2fdd40:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  v[10] = (u128)(uint64_t)((uint32_t)x[9]);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  if (x[0] == 0) goto L_2fdd78;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (208))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  v[8] = v[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (224))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  v[10] = lift_fbits((lift_f32(v[10]) - lift_f32(v[8])));
  v[9] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
L_2fdd78:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2fdc3c;
L_2fddac:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (192))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fde10;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (196))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[21] = x[8] + (4);
  goto L_2fde18;
L_2fdde0:;
  x[8] = x[23] + (4);
L_2fdde4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 4); v[1] = (u128)t; }
  goto L_2fde00;
L_2fddf0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[8] = (uint64_t)t; }
L_2fddf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 4); v[1] = (u128)t; }
L_2fde00:;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[0] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  goto L_2fdeb4;
L_2fde10:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  x[21] = x[21] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (196))), &t, 4); }
L_2fde18:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (200))), &t, 4); }
  goto L_2fdeb4;
L_2fde28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fde3c;
  x[8] = (uint32_t)(0x1ULL);
  goto L_2fde74;
L_2fde3c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fde50;
  x[8] = (uint32_t)(0x2ULL);
  goto L_2fde74;
L_2fde50:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fde64;
  x[8] = (uint32_t)(0x3ULL);
  goto L_2fde74;
L_2fde64:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fdea8;
  x[8] = (uint32_t)(0x4ULL);
L_2fde74:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[10] = (uint64_t)t; }
  x[8] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fded0;
  if ((uint32_t)x[10] != 0) goto L_2fdea8;
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fec44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton12isTouchFlickEff
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fdf3c;
L_2fdea8:;
  x[0] = (uint32_t)(0ULL);
L_2fdeac:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
L_2fdeb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (8))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[10] = (u128)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_2fded0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  v[10] = (u128)(uint64_t)((uint32_t)x[9]);
  v[9] = (u128)(uint64_t)((uint32_t)x[8]);
  if (x[0] == 0) goto L_2fdf08;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (208))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  v[8] = v[0];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (224))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  v[10] = lift_fbits((lift_f32(v[10]) - lift_f32(v[8])));
  v[9] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
L_2fdf08:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (20))), 4); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2fdea8;
L_2fdf3c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (192))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fdf70;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] << 3;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (196))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + x[8];
  x[8] = x[8] + (4);
  goto L_2fdf80;
L_2fdf70:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (196))), &t, 4); }
L_2fdf80:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (204))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (200))), &t, 4); }
  goto L_2fdeb4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2fdb1c(0x2fdb1cUL, (void *)&asm_2fdb1c);
