#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN7CCursor6ActionEv @ 0x2ecf7c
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

static lift_x01 asm_2ecf7c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed3cc;
L_2ecfa8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); v[13] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  if (x[9] != 0) goto L_2ed000;
  x[0] = (uint32_t)(0x74ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[0]), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (112))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (4))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (20))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (36))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (52))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (63))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[0] + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[19]), &t, 8); }
L_2ed000:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed414;
L_2ed008:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2ed034;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2ed034;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2ed034;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2ed034;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2ed3ac;
L_2ed034:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[10] + (1));
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (4))), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
L_2ed054:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac59c0UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2450UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0da8UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[8] = (u128)t; }
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03a0UL)), 8); x[21] = (uint64_t)t; }
  v[10] = lift_fbits(((fc && !fz)) ? lift_f32(v[1]) : lift_f32(v[0]));
  { double a = lift_f32(v[13]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[11] = (u128)(uint64_t)(0xbf800000ULL);
  if (!fz) goto L_2ed0a8;
  { double a = lift_f32(v[12]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_2ed0a8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
  goto L_2ed0e8;
L_2ed0a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[13])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (8))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[11])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[12])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(((x[11] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(((x[11] + (8))) + 4), &t, 4); }
L_2ed0e8:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[11]), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (1))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (2))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed45c;
L_2ed104:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[22] + (260))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2ed118;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (100))), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
L_2ed118:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (100))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed4a4;
L_2ed124:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x302394UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInput21getMultiInputTouchNumEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[8] + (20))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed4ec;
L_2ed140:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3023c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInput18getMultiInputDatasEv
  x[10] = 0ULL;
  x[9] = (uint32_t)(0ULL);
  x[8] = (uint32_t)(0ULL);
  x[11] = x[0] + (8);
  goto L_2ed1d8;
L_2ed160:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[8])));
  x[16] = x[10] << 2;
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[10])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[15] = x[15] + x[16];
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[15] + (24))), &t, 4); }
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[11])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[9])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  x[17] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[15] = x[15] + x[16];
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)((x[15] + (44))), &t, 4); }
L_2ed1a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[13]);
  x[11] = x[11] + (12);
  x[15] = x[15] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[15] + (64))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[14] = (uint64_t)t; }
  x[14] = x[14] + x[10];
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (69))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  x[12] = x[12] + x[10];
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (74))), &t, 1); }
  if (fz) goto L_2ed234;
L_2ed1d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[11]), 1); x[13] = (uint64_t)t; }
  x[15] = x[12] + (x[10] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (80))), 4); x[17] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_2ed208;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(0ULL);
  x[16] = (uint32_t)((uint32_t)x[17] + (1));
  x[8] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)((fz) ? 1ULL : 0ULL);
  x[13] = (uint32_t)(0x1ULL);
  goto L_2ed218;
L_2ed208:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)(0ULL);
  x[14] = (uint32_t)(0ULL);
  x[12] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
L_2ed218:;
  { uint32_t t = (uint32_t)((uint32_t)x[16]); memcpy((void *)((x[15] + (80))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[11] + (-8))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[11] + (-8))) + 4), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_2ed160;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_2ed1a0;
  goto L_2ed160;
L_2ed234:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[10] + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe18UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_2ed25c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (20))), 4); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_2ed25c;
  x[11] = x[10] + (108);
  goto L_2ed264;
L_2ed25c:;
  x[11] = x[10] + (108);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ed270;
L_2ed264:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  goto L_2ed274;
L_2ed270:;
  x[9] = (uint32_t)(0ULL);
L_2ed274:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
  if ((!fz && fn == fv)) goto L_2ed288;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2ed2a0;
L_2ed288:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_2ed298;
  x[9] = (uint32_t)(0xcULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[11]), &t, 4); }
L_2ed298:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + (16))), &t, 1); }
L_2ed2a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (104))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2ed320;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2ed2f8;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (104))), &t, 4); }
  if (x[0] != 0) goto L_2ed2d4;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
L_2ed2d4:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[0]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (56))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (40))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (24))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (8))), &t, 16); }
L_2ed2f8:;
  if (x[0] != 0) goto L_2ed318;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
L_2ed318:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ed680UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CJoyPad6ActionEv
  goto L_2ed390;
L_2ed320:;
  if (x[0] != 0) goto L_2ed340;
  x[0] = (uint32_t)(0x3cULL);
  x[0] = (uint64_t)lift_new(x[0]);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0]) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (32))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (44))), &t, 16); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
L_2ed340:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[0]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (56))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (40))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (24))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (8))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_2ed534;
L_2ed37c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2ed390;
L_2ed384:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (104))), &t, 4); }
L_2ed390:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[12] = (u128)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_2ed3ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? 1ULL : 0ULL);
  goto L_2ed054;
L_2ed3cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ecfa8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ecfa8;
L_2ed414:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ed008;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ed008;
L_2ed45c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ed104;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ed104;
L_2ed4a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ed124;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ed124;
L_2ed4ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2ed140;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2ed140;
L_2ed534:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[0] == 0) goto L_2ed37c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffff80808080ULL);
  x[11] = (uint32_t)(0x43f00000ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (26))), &t, 4); }
  x[10] = x[8];
  { uint64_t e = (uint32_t)((uint32_t)x[11]); v[1] = lift_vsplat(e, 4); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (24))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (144))), &t, 4); }
  x[11] = x[8] + (340);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (120))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (227))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8]) + 8), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[9] = (uint32_t)(0xcULL);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
  x[9] = x[8] + (349);
  x[10] = (uint32_t)(0x101ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[8] + (356);
  x[8] = x[8] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2ed384;
  goto L_2ed390;
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void CCursor_Action(void)
{
  asm_2ecf7c(0, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_2ecf7c(0x2ecf7cUL, (void *)&asm_2ecf7c);
