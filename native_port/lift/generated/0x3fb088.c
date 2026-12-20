#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15Lib_TouchButton20isTouchAnalogPadTestEPN8fine_lib14Lib_MultiInputEbPhS3_ @ 0x2fb088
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

static lift_x01 asm_2fb088(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-160);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  x[29] = sp + (144);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = x[4];
  x[22] = x[3];
  x[23] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (182))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  x[20] = x[1];
  if ((uint32_t)x[8] == 0) goto L_2fb108;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb14c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1560))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fb14c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (190))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  if ((uint32_t)x[8] != 0) goto L_2fb110;
  goto L_2fb14c;
L_2fb108:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (190))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fb14c;
L_2fb110:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1560))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fb14c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (190))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
L_2fb14c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[9] = (uint64_t)(int64_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) != 0) goto L_2fb258;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1870UL)), 8); x[8] = (uint64_t)t; }
  if (fc) goto L_2fb42c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (205))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_2fb8d8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_2fb6c8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb190;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
L_2fb190:;
  x[9] = x[8] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[10] = (u128)t; }
  if (x[0] == 0) goto L_2fb1cc;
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
  v[9] = lift_fbits((lift_f32(v[9]) - lift_f32(v[8])));
  v[10] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
L_2fb1cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4240ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xf0000ULL);
  if ((uint32_t)x[9] == 0) goto L_2fb208;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (24))) + 4), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[10]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_2fb654;
L_2fb208:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[9]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[10]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_2fb654;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (176))), &t, 4); }
  if ((fn != fv)) goto L_2fb6c8;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (188))), &t, 1); }
  goto L_2fb6c8;
L_2fb258:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb280;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb2dc;
L_2fb280:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (24);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fb3c8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb2dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fb2dc:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb308;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb368;
L_2fb308:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[1] = sp + (24);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x2ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_2fb3c8;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb368;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fb368:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb394;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (32))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb5b4;
L_2fb394:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x2ULL);
  x[1] = sp + (24);
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] | 0x4ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2fb588;
L_2fb3c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (191))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (188))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  if ((uint32_t)x[9] == 0) goto L_2fb6c8;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_2fb6c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (205))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_2fb6c8;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[5] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb6c8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fb6c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (72);
  { uint32_t a = (uint32_t)((uint32_t)x[5]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[2] = x[19] + (96);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  if (fz) goto L_2fb6a8;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  goto L_2fb6b4;
L_2fb42c:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fb4f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_2fb6c8;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb44c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[9] << 3);
L_2fb44c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  x[8] = x[8] + (4);
  x[1] = sp + (16);
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (20))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2fa804UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_TouchButton7isTouchEN7cocos2d4Vec2E
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2fb5c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fba88;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_2fba88;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fba88;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fba88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (181))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fba08;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (189))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_2fba4c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (190))), &t, 1); }
  x[22] = x[19] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  x[23] = x[19] + (96);
L_2fb4bc:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
  goto L_2fba7c;
L_2fb4f4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb51c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[8] = (uint64_t)t; }
  x[10] = x[9] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[9] = x[12] << (x[9] & 63);
  x[9] = x[11] & ~x[9];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 8); }
L_2fb51c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[20]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[20]) + 4), &t, 4); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  goto L_2fb8dc;
L_2fb588:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb5b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fb5b4:;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  goto L_2fb878;
L_2fb5c0:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb5ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fb5ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[25] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (72))), 8); x[0] = (uint64_t)t; }
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[25]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[25]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[25] + (28))), &t, 4); }
  goto L_2fb6c8;
L_2fb654:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
  if ((uint32_t)x[8] == 0) goto L_2fbbd4;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_2fbbd4;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 0), 4); x[5] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (60))) + 4), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fbbd4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (68))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[5]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fbbd4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_2fba28;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (72);
  x[2] = x[19] + (96);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
L_2fb6a0:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  goto L_2fbbc8;
L_2fb6a8:;
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0ULL);
L_2fb6b4:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (64))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fb6c8:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb878;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (104))), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] >> 6;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[10] = x[10] << (x[8] & 63);
  { uint64_t r = (uint64_t)(x[11]) & (uint64_t)(x[10]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_2fb700;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (x[9] << 3))), 8); x[9] = (uint64_t)t; }
  { uint64_t r = (uint64_t)(x[9]) & (uint64_t)(x[10]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_2fb878;
L_2fb700:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (205))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_2fb8d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (56))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 0), 4); v[10] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8]) + 4), 4); v[11] = (u128)t; }
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  if (x[0] == 0) goto L_2fb74c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (208))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  v[10] = lift_fbits((lift_f32(v[10]) - lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (224))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])));  // indirect (float result)
  v[11] = lift_fbits((lift_f32(v[11]) - lift_f32(v[0])));
L_2fb74c:;
  v[1] = lift_fbits((lift_f32(v[9]) - lift_f32(v[10])));
  v[0] = lift_fbits((lift_f32(v[8]) - lift_f32(v[11])));
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[1])));
  v[3] = lift_fbits((lift_f32(v[0]) * lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[9] = lift_fbits(__builtin_sqrt(lift_f32(v[2])));
  v[0] = lift_fbits(atan2f(lift_f32(v[0]), lift_f32(v[1])));  // libm
  x[8] = (uint32_t)(0x428c0000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[8] = v[0];
  if ((fz || fn != fv)) goto L_2fb7cc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[1] = (u128)t; }
  v[0] = lift_dbits((double)lift_f32(v[8]));
  x[0] = sp + (8);
  x[1] = sp;
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[1] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int32_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[1] = r; }
  v[10] = lift_dbits((double)((int64_t)(uint64_t)(v[1] & 0xffffffffffffffffULL)));
  x[0] = (uint64_t)((*(double *)x[0] = sin(lift_f64(v[0])), *(double *)x[1] = cos(lift_f64(v[0])), 0));  // libc
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[0] = (u128)t; }
  x[8] = 0x800000000000ULL;
  x[8] = (x[8] & ~0xffff000000000000ULL) | 0x4051000000000000ULL;
  v[3] = (u128)(uint64_t)(x[8]);
  { u128 r = 0; for (int i = 0; i < 2; ++i) { uint32_t e = (uint32_t)(v[2] >> (32 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int32_t)e << 0) & 0xffffffffffffffffULL)) << (64 * i); } v[2] = r; }
  v[1] = lift_dbits((lift_f64(v[1]) * lift_f64(v[3])));
  v[0] = lift_dbits((lift_f64(v[0]) * lift_f64(v[3])));
  v[2] = lift_dbits((double)((int64_t)(uint64_t)(v[2] & 0xffffffffffffffffULL)));
  v[1] = lift_dbits((lift_f64(v[10]) - lift_f64(v[1])));
  v[0] = lift_dbits((lift_f64(v[2]) - lift_f64(v[0])));
  v[10] = lift_fbits((float)lift_f64(v[1]));
  v[11] = lift_fbits((float)lift_f64(v[0]));
L_2fb7cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0x41500000ULL);
  x[9] = (uint32_t)(0x80ULL);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[10] & 0xffffffffULL)); memcpy((void *)((x[19]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[11] & 0xffffffffULL)); memcpy((void *)((x[19]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (28))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  if ((!fc || fz)) goto L_2fb8d8;
  x[8] = (uint32_t)(0xf983ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x44220000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[8]) * lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[9] = (uint32_t)((uint32_t)x[8] + (1635));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x17fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb910;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = (uint32_t)(0ULL);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fb940;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[21]), &t, 1); }
  goto L_2fb8dc;
L_2fb878:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (191))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fb8d4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (57))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fb8d4;
  if ((((uint32_t)x[23] >> 0) & 1) == 0) goto L_2fb8d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[20] = (uint64_t)t; }
  x[21] = x[19] + (72);
  x[22] = x[19] + (96);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = x[21];
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (191))), &t, 1); }
L_2fb8d4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (205))), &t, 1); }
L_2fb8d8:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
L_2fb8dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_2fbd4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); v[10] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_2fb910:;
  x[9] = (uint32_t)((uint32_t)x[8] + (1251));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1c6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb954;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[9] = (uint32_t)(0x80ULL);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 1); }
  if ((fz || fn != fv)) goto L_2fb980;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  goto L_2fb8dc;
L_2fb940:;
  x[8] = (uint32_t)(0xd0ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  goto L_2fb8dc;
L_2fb954:;
  x[9] = (uint32_t)((uint32_t)x[8] + (796));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x17fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb990;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fb9c0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  goto L_2fb8dc;
L_2fb980:;
  x[8] = (uint32_t)(0x30ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x1ULL);
  goto L_2fb8dc;
L_2fb990:;
  x[9] = (uint32_t)((uint32_t)x[8] + (412));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x339ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fb9d8;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fbb30;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x3ULL);
  goto L_2fb8dc;
L_2fb9c0:;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x2ULL);
  goto L_2fb8dc;
L_2fb9d8:;
  x[9] = (uint32_t)((uint32_t)x[8] + (-414));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x17fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fbb48;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fbc68;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  goto L_2fb8dc;
L_2fba08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)(((fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[5]));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  goto L_2fba70;
L_2fba28:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (180))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fbb74;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (181))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[22] = x[19] + (72);
  x[23] = x[19] + (96);
  if ((uint32_t)x[8] == 0) goto L_2fbcb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  goto L_2fbb94;
L_2fba4c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[22] = x[19] + (72);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[23] = x[19] + (96);
  if (fz) goto L_2fbcb0;
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
L_2fba70:;
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
L_2fba7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fba88:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (182))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fbabc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fbabc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[20] = (uint64_t)t; }
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (72))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (24))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (344))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (4))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[20]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[20]) + 4), &t, 4); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (28))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (188))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  goto L_2fb8dc;
L_2fbb30:;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x3ULL);
  goto L_2fb8dc;
L_2fbb48:;
  x[9] = (uint32_t)((uint32_t)x[8] + (-798));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1c6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fbc80;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  x[9] = (uint32_t)(0x80ULL);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 1); }
  if ((fz || fn != fv)) goto L_2fbcf4;
  x[8] = (uint32_t)(0xffULL);
  goto L_2fbcf8;
L_2fbb74:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (189))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_2fbcd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (190))), &t, 1); }
  x[22] = x[19] + (72);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  x[23] = x[19] + (96);
L_2fbb94:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305cf8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK2ss6Player11getMaxFrameEv
  x[5] = (uint32_t)((uint32_t)x[0] + (-1));
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5f6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib16Lib_SpriteStudio12setAnimationERKNSt6__ndk112basic_stringIcNS1_11char_traitsIcEENS1_9allocatorIcEEEES9_bbif
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[8] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xbf800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (72))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305d34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss6Player7setStepEf
L_2fbbc8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (60))), 4); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (183))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (68))), &t, 4); }
L_2fbbd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (12))) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  v[9] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[8] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (152))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (32);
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
  { uint32_t t = (uint32_t)((uint64_t)(v[9] & 0xffffffffULL)); memcpy((void *)((x[21]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[21]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (28))), &t, 4); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fbc5c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = x[8] >> 3;
  x[10] = x[10] & 0x1ffffffffffffff8ULL;
  x[12] = (uint32_t)(0x1ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[10] << 0))), 8); x[11] = (uint64_t)t; }
  x[8] = x[12] << (x[8] & 63);
  x[8] = x[11] & ~x[8];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[10] << 0))), &t, 8); }
L_2fbc5c:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (184))), &t, 4); }
  goto L_2fb8dc;
L_2fbc68:;
  x[8] = (uint32_t)(0x30ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x4ULL);
  goto L_2fb8dc;
L_2fbc80:;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1253));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_2fbd04;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fbd1c;
  x[8] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x6ULL);
  goto L_2fb8dc;
L_2fbcb0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (72))), 8); x[0] = (uint64_t)t; }
  goto L_2fb4bc;
L_2fbcb8:;
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[1] = x[22];
  x[2] = x[23];
  x[3] = (uint32_t)(0ULL);
  goto L_2fbcec;
L_2fbcd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (48))), 8); x[0] = (uint64_t)t; }
  x[1] = x[19] + (120);
  x[2] = x[19] + (144);
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0ULL);
L_2fbcec:;
  x[5] = (uint32_t)(0ULL);
  goto L_2fb6a0;
L_2fbcf4:;
  x[8] = (uint32_t)(0xd0ULL);
L_2fbcf8:;
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x5ULL);
  goto L_2fb8dc;
L_2fbd04:;
  x[8] = (uint32_t)(0x428c0000ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  { double a = lift_f32(v[9]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fz || fn != fv)) goto L_2fbd34;
  x[8] = (uint32_t)(0xffULL);
  goto L_2fbd38;
L_2fbd1c:;
  x[8] = (uint32_t)(0xd0ULL);
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x6ULL);
  goto L_2fb8dc;
L_2fbd34:;
  x[8] = (uint32_t)(0xd0ULL);
L_2fbd38:;
  x[9] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 1); }
  x[0] = (uint32_t)(0x7ULL);
  goto L_2fb8dc;
L_2fbd4c:;
  abort();
  abort();
  abort();
  abort();
  abort();
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2fb088(0x2fb088UL, (void *)&asm_2fb088);
