#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x89f72c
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

static lift_x01 asm_89f72c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)((sp + (-464)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)((sp + (-464)) + 8), &t, 8); }
  sp = sp + (-464);
  x[29] = sp;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (624))), 8); x[2] = (uint64_t)t; }
  x[19] = x[1];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (372))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (128))), &t, 8); }
  x[23] = x[0];
  if ((uint32_t)x[1] == 0) goto L_89f95c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (64))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_89fb1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (60))), 4); x[0] = (uint64_t)t; }
L_89f76c:;
  if ((uint32_t)x[0] != 0) goto L_89f92c;
L_89f770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[3] = (uint64_t)t; }
  x[26] = (uint32_t)(0xffffffffffffffffULL);
  x[8] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[1] = (uint64_t)t; }
  x[27] = x[29] + (168);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[29] + (136))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (40))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
  x[4] = (uint32_t)((uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (552))), 4); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[2] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[8] << ((uint32_t)x[0] & 31));
  x[0] = (uint32_t)((uint32_t)x[26] << ((uint32_t)x[0] & 31));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (140))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (560))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (144))), &t, 8); }
  x[0] = x[3];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (8))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)(x[27]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (104))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[27] + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[27] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[29] + (152))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[28] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (544))), 4); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[3] + (24))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (540))), 4); x[19] = (uint64_t)t; }
  if ((uint32_t)x[4] != 0) goto L_89f9e0;
L_89f7e4:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89fa78;
L_89f7ec:;
  x[0] = (uint32_t)((uint32_t)x[2] + (-8));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[4] = (uint64_t)t; }
  x[0] = (uint64_t)((int64_t)x[3] >> (x[0] & 63));
  x[0] = (uint32_t)((uint64_t)(int64_t)(uint8_t)(uint32_t)x[0]);
  x[1] = x[0] + (72);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (x[1] << 2))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_89fa54;
  x[0] = x[4] + x[0];
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (1312))), 1); x[0] = (uint64_t)t; }
L_89f814:;
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)(0xfULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; x[25] = (uint64_t)r; }
  x[22] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[0] >> 4));
  if (fz) goto L_89f994;
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89f854;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[4] = (uint64_t)t; }
  x[0] = x[23];
  { uint64_t t = (uint64_t)(x[2]); memcpy((void *)((x[29] + (112))), &t, 8); }
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  x[2] = (uint32_t)(0x79ULL);
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[29] + (120))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[4] + (40))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[10]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (112))), 8); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (120))), 8); x[3] = (uint64_t)t; }
L_89f854:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89fafc;
L_89f85c:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[0] = (uint64_t)((int64_t)x[3] >> (x[2] & 63));
  x[0] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (140))), 4); x[0] = (uint64_t)t; }
  x[25] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[21] : (uint64_t)((uint32_t)x[0]));
L_89f874:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[0] = (uint64_t)t; }
  x[20] = x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 2);
  goto L_89f8bc;
L_89f880:;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89f964;
L_89f888:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[0] = (uint64_t)((int64_t)x[3] >> (x[2] & 63));
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_89f8ac;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[21]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_89f8ac;
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_89f984;
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1))), &t, 2); }
L_89f8ac:;
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  x[20] = x[20] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_89f8d4;
L_89f8bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[24] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1))), 2); x[1] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[1] != 0) goto L_89f880;
  x[22] = (uint32_t)((uint32_t)x[22] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_89f8ac;
L_89f8d4:;
  if ((uint32_t)x[25] == 0) goto L_89f8f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[0] = (uint64_t)t; }
  x[1] = x[29] + (208);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 4); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 2))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[1] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[4] << 2))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[25]); memcpy((void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 1))), &t, 2); }
  x[0] = (uint32_t)((uint32_t)x[4] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (136))), &t, 4); }
L_89f8f8:;
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_89f7e4;
L_89f904:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[4] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((x[0] + (8))), &t, 8); }
  { uint64_t t = (uint64_t)(x[4]); memcpy((void *)(x[0]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[3]); memcpy((void *)((x[0] + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[0] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[0] + (40))), &t, 4); }
L_89f92c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[2] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (64))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[1] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (464);
  return lift_x01{x[0], x[1]};
L_89f95c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (60))), 4); x[0] = (uint64_t)t; }
  goto L_89f76c;
L_89f964:;
  x[1] = x[3];
  x[0] = x[27];
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_89faa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_89f888;
L_89f984:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (140))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[24] << 1))), &t, 2); }
  goto L_89f8ac;
L_89f994:;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0xfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_89f874;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[0] << ((uint32_t)x[22] & 31));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
  if ((uint32_t)x[22] == 0) goto L_89f9d8;
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89fbc4;
L_89f9b4:;
  x[2] = (uint32_t)((uint32_t)x[2] - (uint32_t)x[22]);
  x[0] = (uint64_t)((int64_t)x[3] >> (x[2] & 63));
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x96af50UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[22] << 2))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1] & (uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[0]);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
L_89f9d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89f904;
L_89f9e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (144))), 8); x[0] = (uint64_t)t; }
  x[22] = x[0] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[19] << 2);
  goto L_89fa20;
L_89f9ec:;
  x[2] = (uint32_t)((uint32_t)x[2] + (-1));
  x[0] = (uint64_t)((int64_t)x[3] >> (x[2] & 63));
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_89fa10;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[0]) & (uint32_t)((uint32_t)x[21]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_89fa10;
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_89fba8;
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[21]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 1))), &t, 2); }
L_89fa10:;
  x[19] = (uint32_t)((uint32_t)x[19] + (1));
  x[22] = x[22] + (4);
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[19]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_89fb98;
L_89fa20:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 1))), 2); x[0] = (uint32_t)(int32_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89fa10;
  if ((!fz && fn == fv)) goto L_89f9ec;
  x[1] = x[3];
  x[0] = x[27];
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_89faa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_89f9ec;
L_89fa54:;
  x[4] = (uint32_t)(0x9ULL);
L_89fa58:;
  x[1] = x[3];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (152))), 8); x[3] = (uint64_t)t; }
  x[0] = x[27];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f594UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f594
  if ((((uint32_t)x[0] >> 31) & 1) != 0) goto L_89faa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_89f814;
L_89fa78:;
  x[1] = x[3];
  x[0] = x[27];
  x[3] = (uint32_t)(0x0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_89faa4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_89f7ec;
  x[4] = (uint32_t)(0x1ULL);
  goto L_89fa58;
L_89faa4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 4); x[0] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_89fadc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (136))), 4); x[0] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[0] + (-1));
  x[0] = x[29] + (208);
  x[19] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[21];
  x[21] = x[19] - ((uint64_t)(uint32_t)(uint32_t)x[21] << 0);
  x[21] = x[0] + (x[21] << 2);
  x[1] = x[21] + (-4);
  x[0] = x[0] + (x[19] << 2);
L_89facc:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[19] = (uint64_t)(int64_t)t; }
  x[0] = x[0] + (-4);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[1]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (x[19] << 1))), &t, 2); }
  if (!fz) goto L_89facc;
L_89fadc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[28] = (uint64_t)t; }
  x[0] = (uint32_t)(0x0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[30] = (uint64_t)t; }
  sp = sp + (464);
  return lift_x01{x[0], x[1]};
L_89fafc:;
  x[1] = x[3];
  x[0] = x[27];
  x[3] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_89faa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_89f85c;
L_89fb1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (616))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (32))), 4); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (36))), 4); x[4] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[3] + (7));
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[1] : (uint64_t)((uint32_t)x[3]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[2] + (16))), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[4] + (uint64_t)((int32_t)(uint32_t)x[1] >> 3));
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[5] + (32))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[3]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((uint32_t)x[0] == 0) goto L_89fadc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (448))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_89fb78;
  x[2] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[0] = (uint64_t)t; }
  x[2] = x[2] + (1);
  x[1] = (uint32_t)(0x0ULL);
  x[0] = x[0] + (44);
  x[2] = x[2] << 2;
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
L_89fb78:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (372))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (572))), 4); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[2] + (64))), &t, 4); }
  if ((uint32_t)x[0] != 0) goto L_89fbb8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[2] + (60))), &t, 4); }
  goto L_89f770;
L_89fb98:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (108))), 4); x[0] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[29] + (108))), &t, 4); }
  goto L_89f904;
L_89fba8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[29] + (140))), 4); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[1]);
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[28] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[20] << 1))), &t, 2); }
  goto L_89fa10;
L_89fbb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (128))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (60))), 4); x[0] = (uint64_t)t; }
  goto L_89f76c;
L_89fbc4:;
  x[1] = x[3];
  x[0] = x[27];
  x[3] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x89f3fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_89f3fc
  if ((uint32_t)x[0] == 0) goto L_89faa4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (16))), 8); x[3] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (24))), 4); x[2] = (uint64_t)t; }
  goto L_89f9b4;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
undefined8 FUN_0099f72c(long *param_1,long *param_2) LIFT_C_LABEL("FUN_0099f72c");
undefined8 FUN_0099f72c(long *param_1,long *param_2)
{
  return (undefined8)asm_89f72c((uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_89f72c(0x89f72cUL, (void *)&asm_89f72c);
