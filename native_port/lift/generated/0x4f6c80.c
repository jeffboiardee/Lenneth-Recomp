#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN9XpPs1VRam15createClutTableEv @ 0x3f6c80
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

static lift_x01 asm_3f6c80(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8f1d68UL)), 8); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[3] = (u128)t; }
  x[11] = (uint32_t)(0x437f0000ULL);
  x[8] = 0ULL;
  v[0] = ((u128)0x0ULL << 64) | 0x1f001f001f001fULL;
  v[1] = ((u128)0x41f8000041f80000ULL << 64) | 0x41f8000041f80000ULL;
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[4] = lift_vsplat(e, 4); }
  v[5] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  v[6] = ((u128)0x400000004ULL << 64) | 0x400000004ULL;
  v[7] = ((u128)0x0ULL << 64) | 0x4000400040004ULL;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc26550UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
L_3f6cb8:;
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[3] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 5) & 0xffffULL) << (16 * i); } v[17] = r_; }
  v[17] = (v[17] & v[0]) & (u128)0xffffffffffffffffULL;
  v[16] = (v[2] & v[0]) & (u128)0xffffffffffffffffULL;
  { u128 r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(v[3] >> (32 * i)) & 0xffffffffULL; r_ |= (u128)(((e + 0ULL) >> 10) & 0xffffULL) << (16 * i); } v[18] = r_; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  v[18] = (v[18] & v[0]) & (u128)0xffffffffffffffffULL;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  v[17] = lift_vf1(1, v[17], 4);
  v[16] = lift_vf1(1, v[16], 4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[17] = lift_vf(0, v[17], v[1], 4);
  v[16] = lift_vf(0, v[16], v[1], 4);
  v[18] = lift_vf1(1, v[18], 4);
  v[17] = lift_vf(1, v[17], v[4], 4);
  v[16] = lift_vf(1, v[16], v[4], 4);
  v[18] = lift_vf(0, v[18], v[1], 4);
  v[17] = lift_vf(2, v[17], v[5], 4);
  v[16] = lift_vf(2, v[16], v[5], 4);
  v[18] = lift_vf(1, v[18], v[4], 4);
  v[17] = lift_vf1(2, v[17], 4);
  v[16] = lift_vf1(2, v[16], 4);
  v[18] = lift_vf(2, v[18], v[5], 4);
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[17] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[17] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[16] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[16] = r; }
  v[18] = lift_vf1(2, v[18], 4);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  { u128 r = (u128)0; for (int i = 0; i < 4; ++i) r |= (u128)((uint64_t)(v[18] >> (32 * i)) & 0xffffULL) << (0 + 16 * i); v[18] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[16] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[16] = r; }
  v[17] = lift_vshift(v[17], 0, 32, 4, 8);  // shl
  { u128 a_ = v[18], r_ = 0; for (int i = 0; i < 4; ++i) { uint64_t e = (uint64_t)(a_ >> (16 * (i + 0))) & 0xffffULL; r_ |= (u128)((e << 16) & 0xffffffffULL) << (32 * i); } v[18] = r_; }  // shll
  v[16] = (v[17] | v[16]);
  v[16] = (v[16] | v[18]);
  v[16] = (v[16] | ((((u128)0xff000000ff000000ULL) << 64) | (u128)0xff000000ff000000ULL));
  { u128 t = (u128)(v[16]); memcpy((void *)((x[9] + (x[8] << 0))), &t, 16); }
  x[8] = x[8] + (16);
  v[3] = lift_vi(0, v[3], v[6], 32, 4);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x20000ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[2] = lift_vi(0, v[2], v[7], 16, 4);
  if (!fz) goto L_3f6cb8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc26550UL)), &t, 4); }
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
extern "C" void XpPs1VRam_createClutTable(void)
{
  asm_3f6c80(0, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3f6c80(0x3f6c80UL, (void *)&asm_3f6c80);
