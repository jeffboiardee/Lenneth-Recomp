#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field9MapScrollEv @ 0x43b478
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

static lift_x01 asm_43b478(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp + (-96)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (-96)) + 8), &t, 8); }
  sp = sp + (-96);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  x[29] = sp + (80);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_43bbc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_43bbc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  x[22] = x[8] + (6);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x449ca4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field20ActionBeforeValkyrieEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[23] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[23]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[27] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_43b57c;
  x[0] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x44baa0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14ActionValkyrieEi
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (160))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); v[5] = (u128)t; }
  x[9] = (uint32_t)(0xffffffffc3800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[6] = (u128)(uint64_t)((uint32_t)x[9]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[6])));
  v[7] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  v[5] = lift_fbits(-(lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  x[9] = (uint32_t)(0x44800000ULL);
  v[3] = lift_fbits((lift_f32(v[1]) + lift_f32(v[4])));
  v[1] = lift_fbits(-(lift_f32(v[7])));
  v[4] = lift_fbits(((fn == fv)) ? lift_f32(v[2]) : lift_f32(v[5]));
  { double a = lift_f32(v[7]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  v[6] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits(((fn == fv)) ? lift_f32(v[7]) : lift_f32(v[1]));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { double a = lift_f32(v[2]), b = lift_f32(v[6]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = lift_fbits(__builtin_fmax(lift_f32(v[4]), lift_f32(v[6])));
  if ((!fz && fn == fv)) goto L_43b8a4;
  x[8] = (uint32_t)(0x44800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  goto L_43b8a4;
L_43b57c:;
  if ((((uint32_t)x[9] >> 9) & 1) != 0) goto L_43b65c;
  if ((((uint32_t)x[9] >> 13) & 1) == 0) goto L_43b74c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[28] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (1521))), 1); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)(0x118ULL);
  x[19] = x[28] + x[25] * x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_43b73c;
  x[8] = (uint32_t)(0x118ULL);
  x[8] = x[28] + x[25] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_43b73c;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a790cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field14CharacterQueueEP8CHARDATA
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_43bbdc;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49a570UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field10EventCheckEP8CHARDATA
  x[8] = (uint32_t)(0x118ULL);
  x[25] = x[28] + x[25] * x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (200))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0678UL)), 8); x[9] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (160))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[25] + (160))) + 4), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (176))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); v[5] = (u128)t; }
  x[9] = (uint32_t)(0xffffffffc3800000ULL);
  v[6] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  v[7] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  v[1] = lift_fbits((lift_f32(v[5]) * lift_f32(v[6])));
  v[5] = lift_fbits(-(lift_f32(v[2])));
  v[6] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffff00ULL);
  v[4] = lift_fbits(-(lift_f32(v[6])));
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[0] = lift_fbits(((fn == fv)) ? lift_f32(v[2]) : lift_f32(v[5]));
  { double a = lift_f32(v[6]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[7]) - lift_f32(v[1])));
  v[2] = lift_fbits(((fn == fv)) ? lift_f32(v[6]) : lift_f32(v[4]));
  goto L_43b8a4;
L_43b65c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a38UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x48ULL);
  x[11] = x[21] + x[22] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11] + (32)), 4); v[2] = (u128)t; }
  x[11] = x[11] + (32);
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43b6b8;
  x[10] = (uint32_t)(0x48ULL);
  x[10] = x[21] + x[22] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10] + (36)), 4); v[1] = (u128)t; }
  x[10] = x[10] + (36);
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_43b6b8;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xfffffdffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[3] = (u128)t; }
  goto L_43b758;
L_43b6b8:;
  x[9] = (uint32_t)(0x48ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (8))), &t, 4); }
  x[12] = x[21] + x[22] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12] + (36)), 4); x[10] = (uint64_t)t; }
  x[12] = x[12] + (36);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (56))), 1); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (12))), &t, 4); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_43b6f4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (48))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (48))) + 4), 4); v[1] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43b764;
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_43b764;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 4), 4); v[2] = (u128)t; }
  goto L_43b890;
L_43b6f4:;
  x[10] = (uint32_t)(0x48ULL);
  x[10] = x[21] + x[22] * x[10];
  if ((((uint32_t)x[9] >> 1) & 1) != 0) goto L_43b7e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (24))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[3] = (u128)t; }
  x[10] = (uint32_t)(0x43800000ULL);
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (u128)(uint64_t)((uint32_t)x[10]);
  if (!fz) goto L_43b72c;
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 1); }
L_43b72c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  v[0] = (u128)(uint64_t)(0ULL);
  goto L_43b8a4;
L_43b73c:;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffffdfffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[23]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[20] = (uint64_t)t; }
L_43b74c:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[8] + (32))) + 4), 4); v[3] = (u128)t; }
L_43b758:;
  v[2] = (u128)(uint64_t)(0ULL);
  v[0] = (u128)(uint64_t)(0ULL);
  goto L_43b8a4;
L_43b764:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); v[3] = (u128)t; }
  if ((((uint32_t)x[9] >> 2) & 1) != 0) goto L_43b81c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 4); v[4] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43b788;
  v[0] = v[4];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
L_43b788:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[3] = (u128)t; }
  x[11] = (uint32_t)(0x43800000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[11]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 4); v[4] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  v[3] = lift_fbits(-(lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits(((fn == fv)) ? lift_f32(v[2]) : lift_f32(v[3]));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_43b834;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); v[2] = (u128)t; }
  if ((((uint32_t)x[9] >> 3) & 1) == 0) goto L_43b83c;
L_43b7c4:;
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[1])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (36))), &t, 4); }
  if (!fn) goto L_43b890;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (36))), &t, 4); }
  v[2] = (u128)(uint64_t)(0ULL);
  goto L_43b890;
L_43b7e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (28))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0x43800000ULL);
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  if (!fz) goto L_43b80c;
  x[9] = (uint32_t)((uint32_t)x[9] ^ 0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 1); }
L_43b80c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); v[0] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  v[2] = (u128)(uint64_t)(0ULL);
  goto L_43b8a4;
L_43b81c:;
  v[0] = lift_fbits((lift_f32(v[3]) - lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (32))), &t, 4); }
  if (!fn) goto L_43b834;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (32))), &t, 4); }
  v[0] = (u128)(uint64_t)(0ULL);
L_43b834:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); v[2] = (u128)t; }
  if ((((uint32_t)x[9] >> 3) & 1) != 0) goto L_43b7c4;
L_43b83c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 4); v[4] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (36))), &t, 4); }
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43b85c;
  v[2] = v[4];
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (36))), &t, 4); }
L_43b85c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); v[1] = (u128)t; }
  x[10] = (uint32_t)(0x43800000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[4] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[3] = lift_fbits(-(lift_f32(v[1])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits(((fn == fv)) ? lift_f32(v[1]) : lift_f32(v[3]));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_43b890;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (56))), &t, 1); }
L_43b890:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); v[3] = (u128)t; }
  x[8] = (uint32_t)(0x43800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[4])));
L_43b8a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (398))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (402))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[8] << 8);
  { double a = lift_f32(v[3]), b = lift_f32(v[5]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[9] << 8);
  v[3] = lift_fbits((fn) ? lift_f32(v[5]) : lift_f32(v[3]));
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  { double a = lift_f32(v[4]), b = lift_f32(v[5]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43b8f4;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_43b8f4:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (36)), 4); v[4] = (u128)t; }
  x[8] = x[8] + (36);
  v[5] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  { double a = lift_f32(v[5]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43b914;
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  goto L_43b924;
L_43b914:;
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { double a = lift_f32(v[5]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_43b924;
  v[3] = lift_fbits((lift_f32(v[4]) - lift_f32(v[2])));
L_43b924:;
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d70UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_43b9ac;
  if ((uint32_t)x[8] != 0) goto L_43bb68;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (396))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (400))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[8] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  x[10] = (uint32_t)((uint32_t)x[10] << 8);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  { double a = lift_f32(v[1]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[11] = (uint32_t)((uint32_t)x[9] << 8);
  v[1] = lift_fbits((fn) ? lift_f32(v[3]) : lift_f32(v[1]));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43b988;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_43b988:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (32)), 4); v[2] = (u128)t; }
  x[8] = x[8] + (32);
  v[3] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43bab8;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  goto L_43bb68;
L_43b9ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)(int64_t)t; }
  x[12] = (uint32_t)(0x118ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (1521))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + x[11] * x[12];
  x[11] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x66660000ULL);
  x[11] = x[8] * x[11];
  x[12] = x[11] >> 63;
  x[11] = x[11] >> 33;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (262))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (396))), 2); x[12] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (400))), 2); x[9] = (uint32_t)(int32_t)t; }
  v[2] = lift_fbits(-(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((fz) ? lift_f32(v[0]) : lift_f32(v[2]));
  x[10] = (uint32_t)((uint32_t)x[12] << 8);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[11] = (uint32_t)((uint32_t)x[8] << 8);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  x[11] = (uint32_t)((uint32_t)x[9] << 8);
  v[0] = lift_fbits((fn) ? lift_f32(v[1]) : lift_f32(v[0]));
  v[1] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43ba3c;
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] << 8);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
L_43ba3c:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8] + (32)), 4); v[1] = (u128)t; }
  x[8] = x[8] + (32);
  v[2] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_43bad0;
  if ((uint32_t)x[9] == 0) goto L_43bb68;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x3ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_43bb40;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1048UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[3] = (u128)t; }
  x[10] = (uint32_t)(0x43800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  v[3] = (u128)(uint64_t)(0x3f800000ULL);
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43baa8;
  v[1] = (u128)(uint64_t)(0xbf800000ULL);
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
L_43baa8:;
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_43bb30;
  goto L_43bb68;
L_43bab8:;
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_43bb38;
  v[0] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  goto L_43bb68;
L_43bad0:;
  x[10] = (uint32_t)(0xffffffffffffd001ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_43bb48;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1048UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 4); v[3] = (u128)t; }
  x[10] = (uint32_t)(0xffffffffc3800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[10]);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  v[3] = (u128)(uint64_t)(0x3f800000ULL);
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43bb24;
  v[1] = (u128)(uint64_t)(0xbf800000ULL);
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
L_43bb24:;
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_43bb68;
L_43bb30:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  goto L_43bb68;
L_43bb38:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  goto L_43bb68;
L_43bb40:;
  x[9] = (uint32_t)(0x44c00000ULL);
  goto L_43bb4c;
L_43bb48:;
  x[9] = (uint32_t)(0xffffffffc4c00000ULL);
L_43bb4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1048UL)), 8); x[10] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)((uint32_t)x[9]);
  x[11] = (uint32_t)(0x40800000ULL);
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[10]), &t, 4); }
L_43bb68:;
  x[8] = (uint32_t)(0x48ULL);
  x[8] = x[21] + x[22] * x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  { uint64_t e = (uint32_t)((uint32_t)x[9]); v[1] = lift_vsplat(e, 2); }
  v[0] = lift_vf(1, v[0], v[1], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[23]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 7) & 1) == 0) goto L_43bbc0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3fa0UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x48ULL);
  v[0] = (u128)(uint32_t)(v[0] >> (32 * 1));
  x[9] = x[21] + x[22] * x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 8));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[9] + (28))), &t, 4); }
L_43bbc0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (96);
  return lift_x01{x[0], x[1]};
L_43bbdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[20] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)(0ULL);
  v[0] = (u128)(uint64_t)(0ULL);
  v[3] = (u128)(uint64_t)(0ULL);
  v[1] = (u128)(uint64_t)(0ULL);
  goto L_43b8a4;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_43b478(0x43b478UL, (void *)&asm_43b478);
