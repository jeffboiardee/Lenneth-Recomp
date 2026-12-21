#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16InitMoveLineRectP11tagMoveLineP8PS1_RECTi @ 0x4fdec0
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

static lift_x01 asm_4fdec0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_4fdf28;
  x[10] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[1] + (6);
  if (!fc) goto L_4fdef4;
  x[11] = x[1] + (7);
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4fdf2c;
  x[9] = x[0] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 2);
  x[9] = x[9] + (4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_4fdf2c;
L_4fdef4:;
  x[9] = (uint32_t)(0ULL);
L_4fdef8:;
  x[10] = (uint32_t)(0xa00ULL);
L_4fdefc:;
  x[11] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[9] << 2));
  x[11] = (uint32_t)((uint32_t)x[11] << 1);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(x[0]), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (2))), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] + (-6));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (1))), &t, 1); }
  x[0] = x[0] + (4);
  if (!fz) goto L_4fdefc;
L_4fdf28:;
  return lift_x01{x[0], x[1]};
L_4fdf2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x912798UL)), 8); v[0] = (u128)t; }
  x[9] = x[10] & 0x1fffffff0ULL;
  v[4] = ((u128)0x0ULL << 64) | 0xa0a0a0a0a0a0a0aULL;
  x[11] = x[0] + (32);
  x[0] = x[0] + (x[9] << 2);
  v[5] = ((u128)0x0ULL << 64) | 0xfafafafafafafafaULL;
  v[3] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[6] = ((u128)0x0ULL << 64) | 0x1010101010101010ULL;
  x[12] = x[9];
L_4fdf54:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); v[7] = (u128)t; }
  v[1] = lift_vi(2, v[0], v[4], 8, 8);
  v[16] = ((u128)0x0ULL << 64) | 0x5050505050505050ULL;
  x[13] = x[11] + (-32);
  v[7] = lift_vi(0, v[7], v[5], 8, 8);
  { uint64_t e = (uint64_t)(v[7] >> 0) & 0xffULL; u128 r = 0; for (int k = 0; k < 8; ++k) r |= (u128)e << (8 * k); v[2] = r; }
  { u128 a_ = v[0], b_ = v[4], d_ = v[16], r_ = 0; for (int i = 0; i < 8; ++i) { uint64_t x = (uint64_t)(a_ >> (8 * i)) & 0xffULL, y = (uint64_t)(b_ >> (8 * i)) & 0xffULL; int64_t sx = (int64_t)(int8_t)x, sy = (int64_t)(int8_t)y; (void)sx; (void)sy; uint64_t z = ((uint64_t)(d_ >> (8 * i)) + x * y); r_ |= (u128)(z & 0xffULL) << (8 * i); } v[16] = r_; }  // mla
  v[17] = v[2];
  v[18] = v[3];
  v[19] = v[4];
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x10ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  { uint8_t t = (uint8_t)(v[1] >> 0); memcpy((void *)((x[13]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 0); memcpy((void *)((x[13]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 0); memcpy((void *)((x[13]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 0); memcpy((void *)((x[13]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 8); memcpy((void *)((x[13]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 8); memcpy((void *)((x[13]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 8); memcpy((void *)((x[13]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 8); memcpy((void *)((x[13]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 16); memcpy((void *)((x[13]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 16); memcpy((void *)((x[13]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 16); memcpy((void *)((x[13]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 16); memcpy((void *)((x[13]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 24); memcpy((void *)((x[13]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 24); memcpy((void *)((x[13]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 24); memcpy((void *)((x[13]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 24); memcpy((void *)((x[13]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 32); memcpy((void *)((x[13]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 32); memcpy((void *)((x[13]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 32); memcpy((void *)((x[13]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 32); memcpy((void *)((x[13]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 40); memcpy((void *)((x[13]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 40); memcpy((void *)((x[13]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 40); memcpy((void *)((x[13]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 40); memcpy((void *)((x[13]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 48); memcpy((void *)((x[13]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 48); memcpy((void *)((x[13]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 48); memcpy((void *)((x[13]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 48); memcpy((void *)((x[13]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[1] >> 56); memcpy((void *)((x[13]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[2] >> 56); memcpy((void *)((x[13]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[3] >> 56); memcpy((void *)((x[13]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[4] >> 56); memcpy((void *)((x[13]) + 31), &t, 1); }
  v[0] = lift_vi(0, v[0], v[6], 8, 8);
  { uint8_t t = (uint8_t)(v[16] >> 0); memcpy((void *)((x[11]) + 0), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 0); memcpy((void *)((x[11]) + 1), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 0); memcpy((void *)((x[11]) + 2), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 0); memcpy((void *)((x[11]) + 3), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 8); memcpy((void *)((x[11]) + 4), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 8); memcpy((void *)((x[11]) + 5), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 8); memcpy((void *)((x[11]) + 6), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 8); memcpy((void *)((x[11]) + 7), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 16); memcpy((void *)((x[11]) + 8), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 16); memcpy((void *)((x[11]) + 9), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 16); memcpy((void *)((x[11]) + 10), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 16); memcpy((void *)((x[11]) + 11), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 24); memcpy((void *)((x[11]) + 12), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 24); memcpy((void *)((x[11]) + 13), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 24); memcpy((void *)((x[11]) + 14), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 24); memcpy((void *)((x[11]) + 15), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 32); memcpy((void *)((x[11]) + 16), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 32); memcpy((void *)((x[11]) + 17), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 32); memcpy((void *)((x[11]) + 18), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 32); memcpy((void *)((x[11]) + 19), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 40); memcpy((void *)((x[11]) + 20), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 40); memcpy((void *)((x[11]) + 21), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 40); memcpy((void *)((x[11]) + 22), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 40); memcpy((void *)((x[11]) + 23), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 48); memcpy((void *)((x[11]) + 24), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 48); memcpy((void *)((x[11]) + 25), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 48); memcpy((void *)((x[11]) + 26), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 48); memcpy((void *)((x[11]) + 27), &t, 1); }
  { uint8_t t = (uint8_t)(v[16] >> 56); memcpy((void *)((x[11]) + 28), &t, 1); }
  { uint8_t t = (uint8_t)(v[17] >> 56); memcpy((void *)((x[11]) + 29), &t, 1); }
  { uint8_t t = (uint8_t)(v[18] >> 56); memcpy((void *)((x[11]) + 30), &t, 1); }
  { uint8_t t = (uint8_t)(v[19] >> 56); memcpy((void *)((x[11]) + 31), &t, 1); }
  x[11] = x[11] + (64);
  if (!fz) goto L_4fdf54;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4fdf28;
  goto L_4fdef8;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4fdec0(0x4fdec0UL, (void *)&asm_4fdec0);
