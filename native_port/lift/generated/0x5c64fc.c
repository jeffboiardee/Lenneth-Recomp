#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7MiniMap16AutoPointMoveMapEi @ 0x4c64fc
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

static lift_x01 asm_4c64fc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1516))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3890UL)), 8); x[20] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_4c661c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5700UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[9] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[0] << 2);
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[22] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (1))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (8))), 2); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x6c17ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x16c10000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & 0xfffffULL) << 9);
  x[8] = (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[8] * (uint64_t)(uint32_t)(uint32_t)x[9]);
  x[19] = x[8] >> 34;
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  x[0] = (uint32_t)((uint32_t)x[19]);
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (14))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (18))), 2); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (16))), 2); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((lift_f32(v[2]) * lift_f32(v[0])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (20))), 2); v[2] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (348))), 4); v[1] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[2])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x39800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (12))), 2); v[2] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ca8UL)), 8); x[10] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[14] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 14);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  x[11] = (uint32_t)((uint32_t)x[9] + (786432));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[9] << 2);
  x[10] = (uint32_t)((uint32_t)x[10] << 2);
  x[13] = (uint32_t)((uint32_t)x[8] + (uint64_t)((int64_t)(uint32_t)x[11] >> 12));
  goto L_4c6640;
L_4c661c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (404))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (406))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (408))), 2); x[13] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1ca8UL)), 8); x[11] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[14] = (uint32_t)(0ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 2); x[19] = (uint32_t)(int32_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[11] + (4))), &t, 2); }
L_4c6640:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfdb0UL)), 8); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[19] << 8);
  x[16] = (uint32_t)((uint32_t)x[10] << 8);
  x[1] = (uint32_t)((uint32_t)x[19] - (uint32_t)x[14]);
  x[14] = (uint32_t)(0x6667ULL);
  x[0] = (uint32_t)((uint32_t)x[13] << 8);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffff0000ULL) | 0x66660000ULL);
  x[13] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)(((x[11] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[11] + (16))) + 4), &t, 4); }
  x[15] = (uint32_t)((uint32_t)x[1] << 8);
  x[17] = (uint32_t)((uint32_t)x[9] << 8);
  x[13] = (uint32_t)((uint32_t)x[13] << 8);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[2] = (uint32_t)(0xb3c5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[11] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[11] + (24))) + 4), &t, 4); }
  x[17] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[0] = x[16] >> 32;
  x[16] = x[16] >> 63;
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xffff0000ULL) | 0x91a20000ULL);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint64_t)((int64_t)(uint32_t)x[0] >> 3));
  x[0] = x[17] >> 32;
  x[17] = x[17] >> 63;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[12] = (uint32_t)(int32_t)t; }
  x[17] = (uint32_t)((uint32_t)x[17] + (uint64_t)((int64_t)(uint32_t)x[0] >> 3));
  x[0] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[15] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[0] = x[0] >> 32;
  x[15] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[15]);
  x[0] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[0] = x[0] >> 32;
  x[13] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[13]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[0] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] << 8);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[11]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[11]) + 4), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (64))), 1); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[0]);
  x[0] = (uint32_t)((uint32_t)x[0] << 8);
  x[12] = (uint32_t)((uint32_t)x[12] | 0xfULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)(((x[11] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[11] + (8))) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] << 8);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 9));
  x[9] = (uint32_t)((uint32_t)x[9] << 8);
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (64))), &t, 1); }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[13] >> 9));
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[15] >> 31));
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[13] >> 31));
  x[13] = x[15] >> 32;
  x[15] = x[15] >> 63;
  x[13] = (uint32_t)((uint32_t)x[15] + (uint64_t)((int64_t)(uint32_t)x[13] >> 3));
  x[15] = x[14] >> 32;
  x[14] = x[14] >> 63;
  x[14] = (uint32_t)((uint32_t)x[14] + (uint64_t)((int64_t)(uint32_t)x[15] >> 3));
  x[15] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[0] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[2]);
  x[15] = x[15] >> 32;
  x[0] = x[0] >> 32;
  x[8] = (uint32_t)((uint32_t)x[15] + (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[0] + (uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)(((x[11] + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[11] + (32))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[14]); memcpy((void *)(((x[11] + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(((x[11] + (40))) + 4), &t, 4); }
  x[13] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 9));
  x[14] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 9));
  x[8] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[8] >> 31));
  x[9] = (uint32_t)((uint32_t)x[14] + ((uint32_t)x[9] >> 31));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[11] + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[11] + (48))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[11] + (56))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[11] + (56))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[8] = (u128)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4c64fc(0x4c64fcUL, (void *)&asm_4c64fc);
