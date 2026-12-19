#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field17KorWaterLensFlareEP10ACTIONDATA @ 0x47fe70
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

static lift_x01 asm_47fe70(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(sp + (-160)), &t, 8); }
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  sp = sp + (-1136);
  x[20] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = x[0];
  x[0] = sp + (88);
  x[2] = (uint32_t)(0x408ULL);
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  x[24] = sp + (88);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x48ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[19] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (460))), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x43800000ULL);
  x[9] = (uint32_t)(0x43480000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[8] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  v[9] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[8])));
  x[1] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[9])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9818UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrtanii
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (312))), 2); x[8] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (314))), 1); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[8]) * lift_f32(v[8])));
  v[2] = lift_fbits((lift_f32(v[9]) * lift_f32(v[9])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[11] = lift_fbits(__builtin_sqrt(lift_f32(v[1])));
  x[10] = x[8] + (x[8] << 4);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[21] + (308))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[21] + (304))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_4802a4;
  x[8] = x[19] + (456);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[8] = x[19] + (460);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp) + 8), &t, 8); }
  x[8] = x[21] + (16);
  x[10] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  v[9] = (u128)(uint64_t)(0x40400000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (64))), &t, 8); }
L_47ff64:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[0] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[19] = x[9] + x[8] * x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)(0x3b800000ULL);
  v[13] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((lift_f32(v[8]) * lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[13])));
  v[10] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[19] + (8)), 4); v[0] = (u128)t; }
  x[19] = x[19] + (8);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  v[2] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (32))), &t, 8); }
  if (!fn) goto L_47ffe0;
L_47ffb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (314))), 1); x[8] = (uint64_t)t; }
  x[10] = x[10] + (1);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_48029c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (308))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (304))), 4); v[11] = (u128)t; }
  goto L_47ff64;
L_47ffe0:;
  v[2] = lift_fbits((lift_f32(v[11]) * lift_f32(v[12])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[13])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x39800000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  v[11] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[0]) + lift_f32(v[11])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_47ffb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_47ffb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[11]) - lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_47ffb8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[19] = 0ULL;
  v[12] = (u128)(uint64_t)(0ULL);
  x[21] = x[9] + x[8] * x[10];
  x[23] = (uint32_t)(0x39800000ULL);
  x[25] = (uint32_t)(0x42000000ULL);
L_480060:;
  x[20] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[12])));
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[13] = (u128)(uint64_t)((uint32_t)x[23]);
  x[22] = x[24] + x[19];
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[13])));
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[22]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[2] = (u128)(uint64_t)((uint32_t)x[25]);
  x[19] = x[19] + (8);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[13])));
  { uint32_t a = (uint32_t)((uint32_t)x[19]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[12] = lift_fbits((lift_f32(v[12]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[22] + (4))), &t, 4); }
  if (!fz) goto L_480060;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[11] = 0ULL;
  x[22] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (x[19] << 0))), &t, 8); }
  goto L_4800fc;
L_4800d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[26]);
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[24] + (x[27] << 0))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[19]); memcpy((void *)(((sp + (72))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(((sp + (72))) + 4), &t, 4); }
  if (fz) goto L_47ffb8;
L_4800fc:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (56))), &t, 8); }
  if (!fz) goto L_480124;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[25] = (uint32_t)(0ULL);
  x[19] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  v[12] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  goto L_480148;
L_480124:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[9] + x[8] * x[10];
  x[9] = x[8] + x[11];
  x[8] = x[8] + (x[11] << 2);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (16))), 1); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (18))), 1); x[19] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (20))), 1); x[25] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[12] = (u128)t; }
L_480148:;
  x[27] = 0ULL;
  x[23] = 0ULL;
  v[13] = (u128)(uint64_t)(0ULL);
  goto L_480230;
L_480158:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0xa00ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[10] = (uint64_t)t; }
  x[27] = x[27] + (8);
  v[13] = lift_fbits((lift_f32(v[13]) + lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[27]), b = (uint32_t)(0x400ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  x[24] = sp + (88);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (12))), &t, 4); }
  x[8] = (uint32_t)(0xffULL);
  x[9] = x[11] + x[9] * x[12];
  x[11] = 0xffffffffffffffffULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[23]), &t, 8); }
  x[11] = (uint32_t)(0x7aULL);
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[23] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[23] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[23] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (11))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[23] + (16))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[23] + (20))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)((x[23] + (21))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[23] + (22))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[23] + (23))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[23] + (32))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[11] = (uint64_t)t; }
  x[10] = x[10] << 3;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[23] + (35))), &t, 1); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((x[23] + (36))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[23] + (33))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (34))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[23] + (44))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[23] + (45))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[23] + (46))), &t, 1); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[23] + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[23] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  x[12] = x[23];
  x[8] = x[8] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[13]), 8); x[11] = (uint64_t)t; }
  x[12] = (x[12] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[11] + (56);
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[13]), &t, 8); }
  if (fz) goto L_4800d8;
L_480230:;
  x[8] = sp + (88);
  x[24] = x[8] + x[27];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24]) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24]) + 8), 8); x[21] = (uint64_t)t; }
  x[20] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[13])));
  x[0] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9794UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrcosi
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  x[8] = (uint32_t)(0x39800000ULL);
  v[0] = lift_fbits((lift_f32(v[12]) * lift_f32(v[0])));
  v[14] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[14])));
  v[0] = lift_fbits((lift_f32(v[10]) + lift_f32(v[0])));
  x[0] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[24]), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3f9718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z5rrsini
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[12]) * lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[14])));
  x[9] = (uint32_t)(0x42000000ULL);
  v[1] = lift_fbits((lift_f32(v[11]) + lift_f32(v[0])));
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[24] + (4))), &t, 4); }
  if ((uint32_t)x[27] == 0) goto L_480158;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[23] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[23] + (24))) + 4), &t, 4); }
  goto L_480158;
L_48029c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[10] = (uint64_t)t; }
L_4802a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa00ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x20ULL);
  x[8] = x[11] + x[8] * x[9];
  x[0] = x[8] + (x[10] << 3);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48031c;
  sp = sp + (1136);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_48031c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_47fe70(0x47fe70UL, (void *)&asm_47fe70);
