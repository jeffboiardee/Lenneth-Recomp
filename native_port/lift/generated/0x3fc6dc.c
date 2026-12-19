#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15Lib_TouchButton18updateControlInfo3EPN8fine_lib14Lib_MultiInputEbPhS3_ @ 0x2fc6dc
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

static lift_x01 asm_2fc6dc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-224);
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)((sp + (128))), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  x[29] = sp + (208);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5408UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2fc8e0;
  x[21] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fc880;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac34a8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac19c0UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (104))), 8); x[11] = (uint64_t)t; }
  x[10] = x[8] >> 6;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (4))) + 0), 4); x[27] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (4))) + 4), 4); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x1ULL);
  x[11] = x[11] << (x[8] & 63);
  x[19] = x[4];
  x[20] = x[3];
  { uint64_t r = (uint64_t)(x[12]) & (uint64_t)(x[11]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_2fc788;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (80))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[10] << 3))), 8); x[10] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[10]) & (uint64_t)(x[11]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_2fc880;
L_2fc788:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (205))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_2fc8e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (56))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x42c80000ULL);
  v[10] = (u128)(uint64_t)((uint32_t)x[10]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[10])));
  x[8] = x[11] + (x[8] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (12))) + 0), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (12))) + 4), 4); v[2] = (u128)t; }
  x[25] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); v[9] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); v[8] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[25]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  x[22] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[13] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[12] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[15] = v[8];
  v[14] = v[9];
  if (x[0] == 0) goto L_2fc7fc;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (208))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  v[14] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (224))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  v[15] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
L_2fc7fc:;
  v[1] = lift_fbits((lift_f32(v[13]) - lift_f32(v[14])));
  v[0] = lift_fbits((lift_f32(v[12]) - lift_f32(v[15])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  v[2] = lift_fbits(__builtin_sqrt(lift_f32(v[2])));
  v[11] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  { double a = lift_f32(v[2]), b = lift_f32(v[11]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[3] = lift_dbits((double)((int32_t)(uint32_t)x[22]));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (16))), &t, 8); }
  if ((fz || fn != fv)) goto L_2fc924;
  v[15] = v[3];
  v[0] = lift_fbits(atan2f(lift_f32(v[0]), lift_f32(v[1])));  // libm
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (12))), 4); v[1] = (u128)t; }
  v[0] = lift_dbits((double)lift_f32(v[0]));
  x[0] = sp + (32);
  x[1] = sp + (24);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[1] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int32_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[1] = r; }
  v[14] = lift_dbits((double)((int64_t)(uint64_t)(v[1] & 0xffffffffffffffffULL)));
  x[0] = (uint64_t)((*(double *)x[0] = sin(lift_f64(v[0])), *(double *)x[1] = cos(lift_f64(v[0])), 0));  // libc
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (24))) + 8), 8); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (16))), 4); v[1] = (u128)t; }
  x[27] = (uint32_t)(0x1ULL);
  v[0] = lift_dbits((lift_f64(v[0]) * lift_f64(v[15])));
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[1] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int32_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[1] = r; }
  v[2] = lift_dbits((lift_f64(v[2]) * lift_f64(v[15])));
  v[0] = lift_dbits((lift_f64(v[14]) - lift_f64(v[0])));
  v[1] = lift_dbits((double)((int64_t)(uint64_t)(v[1] & 0xffffffffffffffffULL)));
  v[14] = lift_fbits((float)lift_f64(v[0]));
  v[0] = lift_dbits((lift_f64(v[1]) - lift_f64(v[2])));
  v[15] = lift_fbits((float)lift_f64(v[0]));
  goto L_2fc94c;
L_2fc880:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (191))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fc8dc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (57))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fc8dc;
  if ((((uint32_t)x[2] >> 0) & 1) == 0) goto L_2fc8dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 8); x[19] = (uint64_t)t; }
  x[20] = x[21] + (72);
  x[22] = x[21] + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[1] = x[20];
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (191))), &t, 1); }
L_2fc8dc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[21] + (205))), &t, 1); }
L_2fc8e0:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
L_2fc8e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fcc10;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); v[12] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[14] = (u128)t; }
  sp = sp + (224);
  return lift_x01{x[0], x[1]};
L_2fc924:;
  x[8] = (uint32_t)((uint32_t)x[27] * (uint32_t)x[25]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fc || fz)) goto L_2fc948;
  x[27] = (uint32_t)(0x1ULL);
  goto L_2fc94c;
L_2fc948:;
  x[27] = (uint32_t)(0ULL);
L_2fc94c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((sp + (40))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((sp + (40))) + 4), &t, 4); }
  x[0] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d7f40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z10isDispAreaRN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fc96c;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[21] + (12))) + 4), 4); v[1] = (u128)t; }
  x[27] = (uint32_t)(0ULL);
  v[14] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[15] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
L_2fc96c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (48))), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[14] & 0xffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[15] & 0xffffffffULL)); memcpy((void *)(((sp + (48))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (48);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  { uint32_t t = (uint32_t)((uint64_t)(v[14] & 0xffffffffULL)); memcpy((void *)((x[21]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[15] & 0xffffffffULL)); memcpy((void *)((x[21]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[19]), &t, 1); }
  if ((uint32_t)x[27] == 0) goto L_2fc8e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (12))), 4); v[22] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (28))) + 0), 4); v[21] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (28))) + 4), 4); v[18] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (36))) + 0), 4); v[20] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (36))) + 4), 4); v[19] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (44))) + 0), 4); v[17] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (44))) + 4), 4); v[6] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (52))) + 0), 4); v[16] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (52))) + 4), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (60))) + 0), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (60))) + 4), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (68))) + 0), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[26] + (68))) + 4), 4); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[14]) - lift_f32(v[13])));
  v[1] = lift_fbits((lift_f32(v[15]) - lift_f32(v[12])));
  v[22] = lift_fbits((lift_f32(v[22]) * lift_f32(v[11])));
  x[8] = (uint32_t)(0ULL);
  { double a = lift_f32(v[0]), b = lift_f32(v[22]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits(-(lift_f32(v[1])));
  if (fn) goto L_2fca38;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (20))), 4); v[22] = (u128)t; }
  v[22] = lift_fbits((lift_f32(v[22]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[22]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_2fca38;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 4); v[23] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 4); v[22] = (u128)t; }
  v[23] = lift_fbits((lift_f32(v[23]) * lift_f32(v[11])));
  v[22] = lift_fbits((lift_f32(v[22]) * lift_f32(v[11])));
  { double a = lift_f32(v[23]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { double a = lift_f32(v[22]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((!fn) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[8]);
L_2fca38:;
  v[21] = lift_fbits((lift_f32(v[21]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[21]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_2fca68;
  v[20] = lift_fbits((lift_f32(v[20]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[20]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_2fca68;
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[11])));
  v[18] = lift_fbits((lift_f32(v[18]) * lift_f32(v[11])));
  { double a = lift_f32(v[19]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) { double a = lift_f32(v[18]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x2ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_2fca68:;
  v[17] = lift_fbits((lift_f32(v[17]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[17]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[25]);
  if (fn) goto L_2fca9c;
  v[16] = lift_fbits((lift_f32(v[16]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[16]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_2fca9c;
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[11])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[11])));
  { double a = lift_f32(v[7]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) { double a = lift_f32(v[6]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint32_t)x[8] | 0x4ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
L_2fca9c:;
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[5]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  if (fn) goto L_2fcad0;
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[11])));
  { double a = lift_f32(v[0]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_2fcad0;
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[11])));
  { double a = lift_f32(v[3]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } } else { fn = 0; fz = 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((uint32_t)x[8] | 0x8ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_2fcad0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); v[4] = (u128)t; }
  x[9] = x[8] + (-1);
  v[2] = lift_fbits((lift_f32(v[5]) / lift_f32(v[10])));
  x[10] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[19]), &t, 1); }
  if (fc) goto L_2fcb08;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8c8e20UL) + (x[9] << 2))), 4); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[10] = (uint64_t)&LIFT_DATA_AT(0x8c8e20UL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2fcb14;
  goto L_2fcb20;
L_2fcb08:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_2fcb20;
L_2fcb14:;
  if ((((uint32_t)x[8] >> 2) & 1) == 0) goto L_2fcb28;
  x[10] = (uint32_t)(0xffULL);
  goto L_2fcb24;
L_2fcb20:;
  x[10] = (uint32_t)(0x1ULL);
L_2fcb24:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(x[19]), &t, 1); }
L_2fcb28:;
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_2fcb90;
  if ((((uint32_t)x[8] >> 3) & 1) == 0) goto L_2fc8e4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  v[3] = (u128)(uint64_t)(0x3fe0000000000000ULL);
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[3] = lift_dbits((lift_f64(v[4]) * lift_f64(v[3])));
  x[8] = (uint32_t)((uint32_t)x[8] + (-80));
  { double a = lift_f64(v[3]), b = lift_f64(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  if (!fn) goto L_2fcbfc;
  x[10] = 0x3333333333333333ULL;
  x[9] = (uint32_t)(-(uint32_t)x[22]);
  x[10] = (x[10] & ~0xffff000000000000ULL) | 0x3fe3000000000000ULL;
  v[1] = lift_dbits((double)((int32_t)(uint32_t)x[9]));
  v[2] = (u128)(uint64_t)(x[10]);
  v[0] = lift_dbits((double)lift_f32(v[0]));
  v[1] = lift_dbits((lift_f64(v[1]) * lift_f64(v[2])));
  x[8] = (uint32_t)(0x50ULL);
  { double a = lift_f64(v[1]), b = lift_f64(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  if (!fn) goto L_2fc8e4;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  goto L_2fc8e4;
L_2fcb90:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  v[3] = (u128)(uint64_t)(0x3fe0000000000000ULL);
  v[1] = lift_dbits((double)lift_f32(v[1]));
  v[3] = lift_dbits((lift_f64(v[4]) * lift_f64(v[3])));
  x[8] = (uint32_t)((uint32_t)x[8] + (80));
  { double a = lift_f64(v[3]), b = lift_f64(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  if (!fn) goto L_2fcbe4;
  x[9] = 0x3333333333333333ULL;
  x[9] = (x[9] & ~0xffff000000000000ULL) | 0x3fe3000000000000ULL;
  v[1] = (u128)(uint64_t)(x[9]);
  v[0] = lift_dbits((double)lift_f32(v[0]));
  v[1] = lift_dbits((lift_f64(v[4]) * lift_f64(v[1])));
  x[8] = (uint32_t)(0x50ULL);
  { double a = lift_f64(v[1]), b = lift_f64(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  if ((fz || fn != fv)) goto L_2fc8e4;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[19]), &t, 1); }
  x[0] = (uint32_t)(0x6ULL);
  goto L_2fc8e4;
L_2fcbe4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_2fc8e4;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[20]), &t, 1); }
  goto L_2fc8e4;
L_2fcbfc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_2fc8e4;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[20]), &t, 1); }
  goto L_2fc8e4;
L_2fcc10:;
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2fc6dc(0x2fc6dcUL, (void *)&asm_2fc6dc);
