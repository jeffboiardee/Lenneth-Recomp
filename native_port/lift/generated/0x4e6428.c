#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z28xplibgpu_ImageConvBpp4toBpp8PjPKvjjj @ 0x3e6428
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

static lift_x01 asm_3e6428(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  if ((uint32_t)x[3] == 0) goto L_3e65f0;
  x[9] = (uint32_t)((uint32_t)x[2] >> 3);
  x[16] = (uint32_t)((uint32_t)x[4] >> 3);
  x[10] = (uint32_t)((uint32_t)x[3]);
  x[11] = 0xfULL;
  x[12] = 0xf000000000000ULL;
  x[13] = 0xf0000000000ULL;
  x[14] = 0xf00000000ULL;
  x[15] = (uint32_t)(0xf000000ULL);
  x[17] = (uint32_t)(0xf0000ULL);
  x[2] = (uint32_t)(0xf00ULL);
  x[3] = (uint32_t)(0xfULL);
  x[8] = 0ULL;
  x[11] = (x[11] & ~0xffff000000000000ULL) | 0xf000000000000ULL;
  v[0] = ((u128)0xff00000000000000ULL << 64) | (u128)0xff00000000000000ULL;
  v[1] = ((u128)x[12] << 64) | (u128)x[12];
  x[12] = (uint32_t)((uint32_t)x[9] << 1);
  v[2] = ((u128)x[13] << 64) | (u128)x[13];
  x[13] = (uint32_t)((uint32_t)x[16] << 2);
  v[3] = ((u128)x[14] << 64) | (u128)x[14];
  x[14] = (uint32_t)((uint32_t)x[9] << 2);
  v[4] = ((u128)x[15] << 64) | (u128)x[15];
  x[15] = x[9] & 0x1ffffffeULL;
  x[16] = x[16] << 2;
  v[5] = ((u128)x[17] << 64) | (u128)x[17];
  x[17] = x[9] << 3;
  v[6] = ((u128)x[2] << 64) | (u128)x[2];
  v[7] = ((u128)x[3] << 64) | (u128)x[3];
  x[2] = x[0];
  x[3] = x[1];
  if ((uint32_t)x[9] != 0) goto L_3e64c4;
L_3e64ac:;
  x[8] = x[8] + (1);
  x[3] = x[3] + x[16];
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = x[2] + x[17];
  if (fz) goto L_3e65f0;
  if ((uint32_t)x[9] == 0) goto L_3e64ac;
L_3e64c4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3e6514;
  x[19] = x[8] * x[13];
  x[7] = x[8] * x[12];
  x[4] = x[19] + x[14];
  x[4] = x[1] + x[4];
  x[5] = x[0] + (x[7] << 2);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[15];
  x[5] = x[2];
  x[6] = x[3];
  if ((!fc || fz)) goto L_3e6574;
  x[5] = x[7] + x[12];
  x[4] = x[1] + x[19];
  x[5] = x[0] + (x[5] << 2);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(x[5]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[15];
  x[5] = x[2];
  x[6] = x[3];
  if (fc) goto L_3e6574;
L_3e6514:;
  x[4] = 0ULL;
L_3e6518:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[3] + (x[4] << 2))), 4); x[5] = (uint64_t)t; }
  x[20] = x[5] | (x[5] << 24);
  x[19] = x[5] >> 28;
  x[20] = x[20] & x[11];
  x[7] = x[5] >> 20;
  x[20] = (x[20] & ~0xf00000000000000ULL) | ((x[19] << 56) & 0xf00000000000000ULL);
  x[6] = x[5] >> 16;
  x[21] = (uint32_t)((uint32_t)x[5] << 12);
  x[20] = (x[20] & ~0xf0000000000ULL) | ((x[7] << 40) & 0xf0000000000ULL);
  x[22] = (uint32_t)((uint32_t)x[5] << 8);
  x[21] = x[21] & 0xf000000ULL;
  x[20] = (x[20] & ~0xf00000000ULL) | ((x[6] << 32) & 0xf00000000ULL);
  x[5] = (uint32_t)((uint32_t)x[5] << 4);
  x[22] = x[22] & 0xf0000ULL;
  x[6] = x[20] | x[21];
  x[5] = x[5] & 0xf00ULL;
  x[6] = x[6] | x[22];
  x[5] = x[6] | x[5];
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)((x[2] + (x[4] << 3))), &t, 8); }
  x[4] = x[4] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3e6518;
  goto L_3e64ac;
L_3e6574:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[6]), 8); v[16] = (u128)t; }
  x[6] = x[6] + (8);
  { uint64_t a = (uint64_t)(x[4]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[4] = (uint64_t)r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[17] = r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 24) & 0xffffffffffffffffULL)) << (64 * i); } v[19] = r; }
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 28) & 0xffffffffffffffffULL)) << (64 * i); } v[18] = r; }
  v[19] = (v[19] & v[1]);
  v[17] = (v[17] & v[7]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 20) & 0xffffffffffffffffULL)) << (64 * i); } v[20] = r; }
  v[18] = (v[18] & v[0]);
  v[17] = (v[19] | v[17]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 16) & 0xffffffffffffffffULL)) << (64 * i); } v[21] = r; }
  v[20] = (v[20] & v[2]);
  v[17] = (v[17] | v[18]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 12) & 0xffffffffffffffffULL)) << (64 * i); } v[22] = r; }
  v[21] = (v[21] & v[3]);
  v[17] = (v[17] | v[20]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 8) & 0xffffffffffffffffULL)) << (64 * i); } v[23] = r; }
  v[22] = (v[22] & v[4]);
  v[17] = (v[17] | v[21]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[16] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)e << 4) & 0xffffffffffffffffULL)) << (64 * i); } v[16] = r; }
  v[23] = (v[23] & v[5]);
  v[17] = (v[17] | v[22]);
  v[16] = (v[16] & v[6]);
  v[17] = (v[17] | v[23]);
  v[16] = (v[17] | v[16]);
  { u128 t = (u128)(v[16]); memcpy((void *)(x[5]), &t, 16); }
  x[5] = x[5] + (16);
  if (!fz) goto L_3e6574;
  { uint64_t a = (uint64_t)(x[15]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[4] = x[15];
  if (!fz) goto L_3e6518;
  goto L_3e64ac;
L_3e65f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (32);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3e6428(0x3e6428UL, (void *)&asm_3e6428);
