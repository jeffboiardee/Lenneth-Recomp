#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x48d304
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

static lift_x01 asm_48d304(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2340UL)), 8); x[9] = (uint64_t)t; }
  x[20] = x[1];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (4))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0xcULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (52))), 1); x[13] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[1] + (2))), 2); x[11] = (uint32_t)(int32_t)t; }
  x[21] = x[10] + x[12] * x[8];
  { int16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 2); x[9] = (uint64_t)t; }
  x[19] = x[0];
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  if ((((uint32_t)x[13] >> 1) & 1) != 0) goto L_48d448;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5e8UL)), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48d608;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f0UL)), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48d608;
  x[13] = (uint32_t)(0xcULL);
  x[10] = x[10] + x[12] * x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5ecUL)), 4); x[12] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48d608;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f4UL)), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48d608;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 4); v[2] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a610UL)), &t, 4); }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); v[0] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[1] = lift_fbits((lift_f32(v[3]) - lift_f32(v[1])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); v[3] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (44))), 4); v[2] = (u128)t; }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc4a618UL)) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc4a618UL)) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a620UL)), 8); x[9] = (uint64_t)t; }
  x[2] = sp + (16);
  x[0] = x[19];
  x[1] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_48d608;
L_48d448:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[13] = (uint32_t)(0xcULL);
  x[10] = x[10] + x[12] * x[13];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (10))), 2); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); v[1] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_48d604;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[27] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[24] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[26] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[24]));
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[26]));
  x[23] = (uint64_t)&LIFT_DATA_AT(0xc4a610UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  goto L_48d504;
L_48d4cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); x[8] = (uint64_t)t; }
L_48d4d0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
L_48d4e4:;
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 2); }
  if ((fz || fn != fv)) goto L_48d604;
L_48d504:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5e8UL)), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[12] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[24]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48d4e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5f0UL)), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48d4e4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[10] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (18))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_48d588;
  goto L_48d4d0;
L_48d568:;
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
L_48d570:;
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  x[8] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (18))), &t, 2); }
  if ((fz || fn != fv)) goto L_48d4cc;
L_48d588:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (1516))), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[12] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[26]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48d568;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (1524))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48d568;
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (16))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 4); v[2] = (u128)t; }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (1568))), 8); x[8] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[3]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[23]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[23]) + 4), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  x[2] = sp + (16);
  x[0] = x[19];
  x[1] = x[21];
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[23] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[23] + (8))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (18))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (28))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[27]), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[9] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  goto L_48d570;
L_48d604:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[22] = (uint64_t)t; }
L_48d608:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48d63c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_48d63c:;
  abort();
  { uint64_t t = (uint64_t)((uint64_t)(v[13] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-144)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[12] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-144)) + 8), &t, 8); }
  sp = sp + (-144);
  { uint64_t t = (uint64_t)((uint64_t)(v[11] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[10] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[9] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  x[29] = sp + (128);
  sp = sp + (-2208);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[21] = x[2];
  x[19] = x[1];
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-144))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_48e1b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03f8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[11] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc4a610UL)) + 0), 4); v[12] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc4a610UL)) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[25] + (48))), 4); v[10] = (u128)t; }
  x[11] = (uint32_t)(0x47800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[11]);
  v[13] = lift_fbits((lift_f32(v[12]) - lift_f32(v[11])));
  v[3] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[8] = (uint64_t)t; }
  v[4] = lift_fbits((lift_f32(v[13]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  v[4] = lift_fbits((lift_f32(v[4]) / lift_f32(v[10])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[10])));
  v[8] = lift_fbits((lift_f32(v[11]) + lift_f32(v[4])));
  v[9] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc4a610UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if (x[8] == 0) goto L_48d774;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (8))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[9] + (8))) + 4), 4); v[4] = (u128)t; }
  x[9] = x[10] + (8);
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[11])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[0])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[4]) * lift_f32(v[2])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[10])));
  v[4] = lift_fbits((lift_f32(v[2]) / lift_f32(v[10])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[3])));
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  goto L_48d720;
L_48d718:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (8);
  if (x[8] == 0) goto L_48d774;
L_48d720:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[8]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48d718;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48d718;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[9]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48d718;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48d718;
  goto L_48e1b4;
L_48d774:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (6))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5d8UL)), 1); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[13] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa08ULL);
  x[12] = (uint32_t)(0xa00ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc491c8UL) + x[9] * x[10];
  x[9] = x[13] + x[9] * x[12];
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (!fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc491c8UL);
  if (!fz) goto L_48d82c;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc491c4UL)), 4); x[22] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc49000UL);
L_48d7c4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3388UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48d928;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48d864;
  if ((uint32_t)x[9] != 0) goto L_48e1b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[11] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[10])));
  x[10] = (uint32_t)(0x8400ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = x[8] + x[11];
  x[10] = (uint32_t)(((fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((0x4ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x2ULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = x[27];
  x[20] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[10]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48fb98UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48fb98
  if (x[0] == 0) goto L_48dacc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (16))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = (fz) ? (uint64_t)0ULL : (uint64_t)(x[0]);
  goto L_48dad0;
L_48d82c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x15cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48dab0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48daa0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48dac4;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x77ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x11ULL);
  x[22] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  goto L_48d7c4;
L_48d864:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (57))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[20] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[0] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x490498UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_490498
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x47800000ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  x[19] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[21] << 3);
  x[8] = (uint32_t)(((uint32_t)x[8] & 0x1ULL) << 25);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[0]) / lift_f32(v[10])));
  v[3] = lift_fbits((lift_f32(v[1]) / lift_f32(v[10])));
  x[2] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[0]);
  x[3] = (uint32_t)(0xffULL);
  x[0] = x[19];
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_48da7c;
  goto L_48e1b4;
L_48d928:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); v[3] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (58))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (59))), 1); x[12] = (uint64_t)t; }
  x[20] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[15] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  x[13] = (uint32_t)(0x47800000ULL);
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (57))), 1); x[10] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  v[3] = (u128)(uint64_t)((uint32_t)x[13]);
  x[8] = (uint32_t)((uint32_t)x[11] << 1);
  x[9] = (uint32_t)((uint32_t)x[12] << 9);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (7))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (10))), 1); x[1] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (11))), 1); x[2] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (14))), 1); x[14] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (15))), 1); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); v[2] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (12))), 1); x[3] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[13]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[10]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[10]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 1); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[17]);
  x[2] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[15]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[15] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[12]) + lift_f32(v[2])));
  x[0] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[3]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)((((uint64_t)(uint32_t)(uint32_t)x[15] << 32) | (uint32_t)(uint32_t)x[13]) >> 7));
  x[14] = (uint32_t)((uint32_t)x[17] & 0xff00ULL);
  x[15] = (uint32_t)((uint32_t)x[2] & 0xff00ULL);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffULL) | (((uint32_t)x[16] >> 7) & 0xffULL));
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffULL) | (((uint32_t)x[1] >> 7) & 0xffULL));
  x[16] = (uint32_t)(0xffULL);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[11])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0x2000000ULL);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[10])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[10])));
  x[11] = (uint32_t)((uint32_t)x[11] >> 7);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff00ULL);
  x[2] = (uint32_t)((uint32_t)x[13] & (uint32_t)x[16]);
  x[19] = x[23] + ((uint64_t)(uint32_t)(uint32_t)x[21] << 3);
  x[12] = (uint32_t)((uint32_t)x[12] >> 7);
  x[17] = (uint32_t)((uint32_t)x[0] & 0xff0000ULL);
  x[0] = (uint32_t)((uint32_t)x[3] & 0xff0000ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & 0xff0000ULL);
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffULL) | (((uint32_t)x[10] >> 7) & 0xffULL));
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xff00ULL) | (((uint32_t)x[11] << 8) & 0xff00ULL));
  x[3] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[17]);
  x[4] = (uint32_t)((uint32_t)x[15] | (uint32_t)x[0]);
  x[5] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xff0000ULL) | (((uint32_t)x[12] << 16) & 0xff0000ULL));
  x[6] = (uint32_t)(0xffULL);
  v[0] = v[8];
  v[1] = v[9];
  v[3] = v[9];
  v[4] = v[8];
  v[6] = v[2];
  v[7] = v[5];
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_48e1b4;
L_48da7c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[4] = (uint32_t)((uint32_t)x[8] & 0x60ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  goto L_48e1b4;
L_48daa0:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x77ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x121ULL);
  x[22] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  goto L_48d7c4;
L_48dab0:;
  x[8] = (uint32_t)((uint32_t)x[21] + (-100));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(0x11ULL);
  x[22] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  goto L_48d7c4;
L_48dac4:;
  x[22] = (uint32_t)(0ULL);
  goto L_48d7c4;
L_48dacc:;
  x[28] = 0ULL;
L_48dad0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (57))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (58))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[25] + (59))), 1); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff00ULL) | (((uint32_t)x[9] << 8) & 0xff00ULL));
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (32))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (32))), &t, 8); }
  x[11] = (uint32_t)(0xff00ULL);
  x[9] = (uint32_t)(0x68ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (44))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (128))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (96))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (64))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (116))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (124))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (43))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (132))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[8] = (uint64_t)t; }
  x[0] = sp + (144);
  x[2] = (uint32_t)(0x800ULL);
  x[1] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0x2ULL) | (((uint32_t)x[8] << 1) & 0x2ULL));
  x[26] = x[27] + (4);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (43))), &t, 1); }
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_48db58;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  goto L_48db5c;
L_48db58:;
  x[8] = (uint32_t)(0x1ULL);
L_48db5c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (2))), 1); x[10] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint32_t)x[9]));
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(sp), &t, 8); }
  if ((((uint32_t)x[10] >> 4) & 1) != 0) goto L_48dbbc;
  if ((uint32_t)x[8] == 0) goto L_48dba0;
  x[9] = (uint32_t)((uint32_t)x[8]);
  x[10] = sp + (144);
  x[11] = (uint32_t)(0x47800000ULL);
L_48db80:;
  v[1] = (u128)(uint64_t)((uint32_t)x[11]);
  v[1] = lift_fbits((lift_f32(v[13]) * lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[10])));
  v[1] = lift_fbits((lift_f32(v[11]) + lift_f32(v[1])));
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  x[10] = x[10] + (4);
  v[13] = lift_fbits((lift_f32(v[13]) + lift_f32(v[0])));
  if (!fz) goto L_48db80;
L_48dba0:;
  x[9] = sp + (144);
  x[8] = x[9] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-4))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x40000000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[8] + (-4))), &t, 4); }
  goto L_48dc18;
L_48dbbc:;
  if ((uint32_t)x[8] == 0) goto L_48dc10;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); v[1] = (u128)t; }
  x[8] = (uint32_t)((uint32_t)x[8]);
  x[9] = sp + (144);
  x[10] = (uint32_t)(0x47800000ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[12]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[11])));
L_48dbe0:;
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[2] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[10])));
  v[2] = lift_fbits((lift_f32(v[11]) + lift_f32(v[2])));
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[9] + (4);
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  if (!fz) goto L_48dbe0;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (144))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x40000000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  goto L_48dc14;
L_48dc10:;
  v[0] = (u128)(uint64_t)(0x40000000ULL);
L_48dc14:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (144))), &t, 4); }
L_48dc18:;
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[20]));
  x[24] = x[23] + (x[21] << 3);
  v[9] = (u128)(uint64_t)(0ULL);
  v[10] = (u128)(uint64_t)(0x3f800000ULL);
  x[27] = sp + (144);
  v[11] = (u128)(uint64_t)(0xbf800000ULL);
  x[23] = (uint32_t)(0xffffULL);
  v[12] = (u128)(uint64_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
L_48dc3c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[26]), 2); x[8] = (uint64_t)t; }
L_48dc40:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48dc5c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48dc78;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48dc40;
  goto L_48e194;
L_48dc5c:;
  if ((uint32_t)x[8] == 0) goto L_48df38;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48dc40;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[8] = (uint64_t)t; }
  x[26] = x[26] + (4);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  goto L_48dc3c;
L_48dc78:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_48e180;
  x[26] = x[26] + (4);
  if ((uint32_t)x[20] == 0) goto L_48dc3c;
  x[25] = (uint32_t)(0ULL);
  if (x[28] != 0) goto L_48dd0c;
  goto L_48dd74;
L_48dc98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[1] = (u128)t; }
  x[11] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (80))) + 16), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (112))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (48))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (96))), &t, 8); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (64))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[24]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[11]), &t, 8); }
L_48dcf8:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[20]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[26] = x[26] + (6);
  if (fz) goto L_48dc3c;
  if (x[28] == 0) goto L_48dd74;
L_48dd0c:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48dd74;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); v[0] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[9] << 2))), 4); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[0] = lift_fbits((fz) ? lift_f32(v[10]) : lift_f32(v[0]));
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_48ddcc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[9] / (uint32_t)x[8]) : 0);
  goto L_48ddd0;
L_48dd74:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (x[8] << 2))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (84))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (52))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[8] = (uint64_t)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  if ((uint32_t)x[8] == 0) goto L_48dd9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[8]) ? ((uint32_t)x[9] / (uint32_t)x[8]) : 0);
  goto L_48dda0;
L_48dd9c:;
  x[9] = 0ULL;
L_48dda0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[10] = (uint64_t)t; }
  x[10] = x[27] + (x[10] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 2))), 4); x[9] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((fn) ? lift_f32(v[2]) : lift_f32(v[1]));
  v[1] = lift_fbits((fn) ? lift_f32(v[1]) : lift_f32(v[2]));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (68))), &t, 4); }
  if (x[28] != 0) goto L_48de14;
  goto L_48de20;
L_48ddcc:;
  x[9] = 0ULL;
L_48ddd0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[26]), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (10))), 2); v[4] = (u128)t; }
  x[10] = x[27] + (x[10] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (x[9] << 2))), 4); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[3]) * lift_f32(v[2])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  v[0] = lift_fbits((fn) ? lift_f32(v[2]) : lift_f32(v[1]));
  v[1] = lift_fbits((fn) ? lift_f32(v[1]) : lift_f32(v[2]));
L_48de14:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48deb4;
L_48de20:;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_48dcf8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_48dcf8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_48deb4;
  x[9] = x[9] + (8);
  goto L_48de60;
L_48de58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  x[9] = x[9] + (8);
  if (x[10] == 0) goto L_48deb4;
L_48de60:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48de58;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48de58;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[12]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48de58;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[9]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48de58;
  goto L_48dcf8;
L_48deb4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (1))), 1); v[0] = (u128)t; }
  v[2] = lift_fbits((float)((uint32_t)x[8]));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[8])));
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (60))), &t, 4); }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (3))), 1); v[3] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[8])));
  v[4] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[4]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((lift_f32(v[4]) + lift_f32(v[11])));
  v[0] = lift_fbits((fn) ? lift_f32(v[0]) : lift_f32(v[4]));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((sp + (64))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((sp + (76))) + 4), &t, 4); }
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[11])));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((fn) ? lift_f32(v[4]) : lift_f32(v[3]));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((sp + (92))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((sp + (92))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((sp + (108))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((sp + (108))) + 4), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (4))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (48))), 4); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (46))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] | 0x1000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (48))), &t, 4); }
  if ((uint32_t)x[22] == 0) goto L_48dc98;
  x[2] = sp + (32);
  x[0] = x[24];
  x[1] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48fea4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48fea4
  goto L_48dcf8;
L_48df38:;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[26] + (2))), 2); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_48e018;
  if (x[28] == 0) goto L_48e0a0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[28] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e0a0;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (8))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (6))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); v[6] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[2] = (u128)t; }
  x[9] = (uint32_t)(0x47800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  v[7] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[3])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 4); v[4] = (u128)t; }
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[6] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[7] = lift_fbits((lift_f32(v[7]) / lift_f32(v[4])));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[7] = lift_fbits((lift_f32(v[2]) + lift_f32(v[7])));
  v[6] = lift_fbits((fz) ? lift_f32(v[10]) : lift_f32(v[6]));
  v[0] = lift_fbits((lift_f32(v[7]) * lift_f32(v[0])));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[6])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (56))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (6))), 2); v[7] = (u128)t; }
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (12))), 2); v[5] = (u128)t; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[7] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[6])));
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  goto L_48e0fc;
L_48e018:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[2] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[8] = (uint64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[3] = (u128)t; }
  x[8] = (uint32_t)(0x47800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); v[5] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[5])));
  v[0] = lift_fbits((lift_f32(v[3]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (56))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[2] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (104))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (88))), &t, 4); }
  if (!fn) goto L_48e144;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  x[26] = x[26] + (4);
  goto L_48dc3c;
L_48e0a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0d20UL)), 8); x[8] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  x[8] = (uint32_t)(0x47800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[3])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); v[4] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) / lift_f32(v[4])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (56))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[5] = (u128)t; }
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) / lift_f32(v[4])));
  v[1] = lift_fbits((lift_f32(v[2]) + lift_f32(v[1])));
L_48e0fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (104))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (88))), &t, 4); }
  x[26] = x[26] + (4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((fn) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  v[9] = lift_fbits((!fz) ? lift_f32(v[9]) : lift_f32(v[1]));
  v[12] = lift_fbits((!fz) ? lift_f32(v[12]) : lift_f32(v[0]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  goto L_48dc3c;
L_48e144:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_48e174;
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (28))), &t, 4); }
  v[9] = v[1];
  v[12] = v[0];
  x[26] = x[26] + (4);
  goto L_48dc3c;
L_48e174:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  x[26] = x[26] + (4);
  goto L_48dc3c;
L_48e180:;
  x[8] = (uint32_t)((uint32_t)x[20] + ((uint32_t)x[20] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] + (2));
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (28))), &t, 4); }
  x[26] = x[26] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 1);
  goto L_48dc3c;
L_48e194:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[24];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
L_48e1b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-144))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e1f0;
  sp = sp + (2208);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); v[9] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); v[8] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[13] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[12] = (u128)t; }
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_48e1f0:;
  abort();
  { uint64_t t = (uint64_t)((uint64_t)(v[15] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[14] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (-160)) + 8), &t, 8); }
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
  sp = sp + (-2224);
  x[25] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[2];
  x[19] = x[1];
  x[26] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-160))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ebbf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8xpLibgpu11FrameIsDrawEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_48fb48;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (6))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[21] = x[9] & 0x7fffULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[24] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xbdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc4a610UL);
  if (fz) goto L_48e27c;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xcaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e280;
L_48e27c:;
  if ((uint32_t)x[21] == 0) goto L_48e2f4;
L_48e280:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_48e2fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (8))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[22] + (8))) + 4), 4); v[3] = (u128)t; }
  x[8] = x[8] + (8);
  goto L_48e2a0;
L_48e298:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if (x[9] == 0) goto L_48e2fc;
L_48e2a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48e298;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48e298;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48e298;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48e298;
  goto L_48fb48;
L_48e2f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if (x[9] != 0) goto L_48e2f4;
L_48e2fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x15ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[24] + (-507));
  x[15] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (16))), &t, 8); }
  if (fc) goto L_48e634;
L_48e314:;
  x[8] = (uint32_t)(0x54ULL);
L_48e318:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xf5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)(0ULL);
  if ((fz || fn != fv)) goto L_48e340;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xf6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e660;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x11dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e350;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x10dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e350;
  goto L_48e66c;
L_48e340:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e350;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e66c;
L_48e350:;
  x[25] = (uint32_t)(0ULL);
  x[28] = (uint32_t)(0x4eULL);
L_48e358:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a5d8UL)), 1); x[9] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)(0xa08ULL);
  x[13] = (uint32_t)(0xa00ULL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc491c8UL) + x[12] * x[10];
  x[11] = x[14] + x[12] * x[13];
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[27] = (!fz) ? (uint64_t)x[10] : (uint64_t)(x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e410;
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc491c4UL)), 4); x[20] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc49000UL);
L_48e3a4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3388UL)), 8); x[9] = (uint64_t)t; }
  x[23] = x[27] + ((uint64_t)(uint32_t)(uint32_t)x[21] << 3);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e4e0;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e438;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_48fb48;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((sp + (12))), &t, 4); }
  x[1] = x[8] + x[9];
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)((sp + (24))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48fb98UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48fb98
  x[25] = x[0];
  x[0] = sp + (160);
  x[2] = (uint32_t)(0x800ULL);
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)(memset((void *)x[0], (int)x[1], (size_t)x[2]));  // libc
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_48e6c0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  goto L_48e6c4;
L_48e410:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x15cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e674;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e688;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e698;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x77ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x11ULL);
  x[20] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  goto L_48e3a4;
L_48e438:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (57))), 1); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0xffULL);
  x[20] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (3))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 1); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[8]);
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[8] >> 7);
  x[10] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[9] >> 7);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((uint32_t)x[10] >> 7);
  x[8] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[12]));
  x[8] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[9] << 8));
  x[0] = (uint32_t)((uint32_t)x[8] | (uint64_t)(uint32_t)((uint32_t)x[10] << 16));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x490498UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_490498
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[8] & 0x1ULL) << 25);
  x[9] = (uint32_t)((uint32_t)x[28] + (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[25] + (uint32_t)x[10]);
  x[2] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[0]);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[10]));
  x[3] = (uint32_t)(0xffULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb5ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z15xpSetPrimTileFPPmRPhjffffi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_48e610;
  goto L_48fb48;
L_48e4e0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22]) + 4), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[10] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[19]), 4); x[11] = (uint64_t)(int64_t)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); v[3] = (u128)t; }
  x[19] = x[10] + x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (58))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (3))), 1); x[14] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (59))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (4))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (57))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[12] << 1);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (6))), 1); x[16] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 1); x[1] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (14))), 1); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[13] << 9);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[17] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (11))), 1); x[2] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[15] * (uint32_t)x[13]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (15))), 1); x[15] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (12))), 1); x[3] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[1] * (uint32_t)x[9]);
  x[9] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[9]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 1); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[17]);
  x[2] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[2]);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[15]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[15] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[0]);
  x[3] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[3]);
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[14]);
  x[14] = (uint32_t)((uint32_t)x[17] & 0xff00ULL);
  x[17] = (uint32_t)((uint32_t)x[2] & 0xff00ULL);
  x[11] = (uint32_t)((uint32_t)((((uint64_t)(uint32_t)(uint32_t)x[15] << 32) | (uint32_t)(uint32_t)x[11]) >> 7));
  x[15] = (uint32_t)(0xffULL);
  x[17] = (uint32_t)(((uint32_t)x[17] & ~0xffULL) | (((uint32_t)x[1] >> 7) & 0xffULL));
  x[15] = (uint32_t)(((uint32_t)x[15] & ~0xffff0000ULL) | 0x2000000ULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  x[12] = (uint32_t)((uint32_t)x[12] >> 7);
  x[8] = (uint32_t)((uint32_t)x[8] & 0xff00ULL);
  x[2] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[15]);
  x[14] = (uint32_t)(((uint32_t)x[14] & ~0xffULL) | (((uint32_t)x[16] >> 7) & 0xffULL));
  v[5] = lift_fbits((lift_f32(v[1]) + lift_f32(v[3])));
  x[13] = (uint32_t)((uint32_t)x[13] >> 7);
  x[16] = (uint32_t)((uint32_t)x[0] & 0xff0000ULL);
  x[0] = (uint32_t)((uint32_t)x[3] & 0xff0000ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & 0xff0000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffULL) | (((uint32_t)x[9] >> 7) & 0xffULL));
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xff00ULL) | (((uint32_t)x[12] << 8) & 0xff00ULL));
  x[3] = (uint32_t)((uint32_t)x[14] | (uint32_t)x[16]);
  x[4] = (uint32_t)((uint32_t)x[17] | (uint32_t)x[0]);
  x[5] = (uint32_t)((uint32_t)x[8] | (uint32_t)x[10]);
  x[2] = (uint32_t)(((uint32_t)x[2] & ~0xff0000ULL) | (((uint32_t)x[13] << 16) & 0xff0000ULL));
  x[6] = (uint32_t)(0xffULL);
  v[3] = v[1];
  v[4] = v[0];
  v[6] = v[2];
  v[7] = v[5];
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb64cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3]), lift_f32(v[4]), lift_f32(v[5]), lift_f32(v[6]), lift_f32(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _Z17xpSetPrimPolyG4FPPmRPhjjjjffffffffi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_48fb48;
L_48e610:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 4);
  x[4] = (uint32_t)((uint32_t)x[8] & 0x60ULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  goto L_48fb48;
L_48e634:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x18bULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[25] = (uint32_t)(0ULL);
  if ((fz || fn != fv)) goto L_48e6a0;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2f7ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48f8a4;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x18cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e314;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2f6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[25]);
  if (fz) goto L_48e314;
  goto L_48e318;
L_48e660:;
  x[28] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0x14ULL);
  goto L_48e358;
L_48e66c:;
  x[28] = (uint32_t)((uint32_t)x[25]);
  goto L_48e358;
L_48e674:;
  x[9] = (uint32_t)((uint32_t)x[21] + (-100));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x11ULL);
  x[20] = (uint32_t)((!fc) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  goto L_48e3a4;
L_48e688:;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x77ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x121ULL);
  x[20] = (uint32_t)(((fc && !fz)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)(0ULL));
  goto L_48e3a4;
L_48e698:;
  x[20] = (uint32_t)(0ULL);
  goto L_48e3a4;
L_48e6a0:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x1dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e314;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0xf4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e314;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x177ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[25]);
  if (fz) goto L_48e314;
  goto L_48e318;
L_48e6c0:;
  x[9] = (uint32_t)(0ULL);
L_48e6c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a610UL)), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((uint32_t)x[10]));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[12] + (2))), 1); x[8] = (uint64_t)t; }
  x[28] = x[12] + (4);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if ((((uint32_t)x[8] >> 4) & 1) != 0) goto L_48e700;
  if ((uint32_t)x[9] == 0) goto L_48e72c;
  x[9] = (uint32_t)((uint32_t)x[9]);
  x[10] = sp + (160);
L_48e6ec:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  x[10] = x[10] + (4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  if (!fz) goto L_48e6ec;
  goto L_48e72c;
L_48e700:;
  if ((uint32_t)x[9] == 0) goto L_48e72c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 2); v[2] = (u128)t; }
  x[9] = (uint32_t)((uint32_t)x[9]);
  x[10] = sp + (160);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
L_48e71c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(x[10]), &t, 4); }
  x[10] = x[10] + (4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  if (!fz) goto L_48e71c;
L_48e72c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x30ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48eb40;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (57))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (58))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (59))), 1); x[10] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[11] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff00ULL) | (((uint32_t)x[8] << 8) & 0xff00ULL));
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xff0000ULL) | (((uint32_t)x[10] << 16) & 0xff0000ULL));
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (48))), &t, 8); }
  x[11] = (uint32_t)(0xff00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((sp + (60))), &t, 2); }
  x[11] = (uint32_t)(0x68ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (144))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (148))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (112))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (112))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((sp + (80))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (132))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (140))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (59))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[9] = (uint64_t)t; }
  x[23] = x[27] + (x[21] << 3);
  x[8] = (uint32_t)(0x1ULL);
  x[12] = (uint32_t)((uint32_t)x[12] << 12);
  v[9] = (u128)(uint64_t)(0ULL);
  x[13] = sp + (160);
  v[8] = (u128)(uint64_t)(0xbf800000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x2ULL) | (((uint32_t)x[9] << 1) & 0x2ULL));
  x[14] = (uint32_t)(0x6ULL);
  x[24] = (uint32_t)(0xffffULL);
  v[10] = (u128)(uint64_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (59))), &t, 1); }
L_48e7cc:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[9] = (uint64_t)t; }
L_48e7d0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48e7e8;
  if ((uint32_t)x[9] == 0) goto L_48e9fc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e7d0;
  goto L_48ea74;
L_48e7e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e7fc;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[24]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48e7d0;
  goto L_48eb24;
L_48e7fc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[27] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_48ea88;
  x[28] = x[28] + (4);
  x[8] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[27] == 0) goto L_48e7cc;
  x[26] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_48e854;
L_48e81c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (62))), &t, 2); }
  if ((uint32_t)x[20] == 0) goto L_48e9a4;
  x[2] = sp + (48);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x48fea4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_48fea4
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  x[13] = sp + (160);
L_48e844:;
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[27]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + (6);
  if (fz) goto L_48eadc;
L_48e854:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (x[8] << 2))), 4); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x10ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  v[1] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[3] = lift_fbits((fz) ? lift_f32(v[0]) : lift_f32(v[1]));
  v[0] = lift_fbits((fz) ? lift_f32(v[0]) : lift_f32(v[2]));
  v[1] = lift_fbits((fz) ? lift_f32(v[2]) : lift_f32(v[1]));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((sp + (84))), &t, 4); }
  if (fn) goto L_48e844;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); v[4] = (u128)t; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_48e844;
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((sp + (116))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (100))), &t, 4); }
  if (x[25] == 0) goto L_48e930;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48e930;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_48e930;
  x[8] = x[8] + (8);
  goto L_48e8dc;
L_48e8d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if (x[9] == 0) goto L_48e930;
L_48e8dc:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48e8d4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48e8d4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[10]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48e8d4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[9]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48e8d4;
  goto L_48e844;
L_48e930:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 1); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1))), 1); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); x[8] = (uint64_t)t; }
  v[2] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (76))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (3))), 1); v[0] = (u128)t; }
  v[3] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { double a = lift_f32(v[1]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (92))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (80))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (108))), &t, 4); }
  if (!fn) goto L_48e978;
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (92))), &t, 4); }
L_48e978:;
  v[1] = lift_fbits((float)((uint32_t)x[8]));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (96))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[1]) + lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (128))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (112))), &t, 4); }
  if (!fn) goto L_48e81c;
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (128))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (112))), &t, 4); }
  goto L_48e81c;
L_48e9a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (64))) + 16), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (48))), 16); v[1] = (u128)t; }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(x[8]), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (96))) + 16), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (144))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (128))), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (48))), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (96))), &t, 8); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[8] + (64))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (64))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
  goto L_48e844;
L_48e9fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[0] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[9] = (uint64_t)t; }
  v[1] = lift_fbits((float)((uint32_t)x[8]));
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if ((((uint32_t)x[9] >> 5) & 1) != 0) goto L_48ea98;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[2] = (u128)t; }
  x[28] = x[28] + (4);
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((float)((uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[8] = (uint32_t)(((fn == fv)) ? 1ULL : 0ULL);
  { double a = lift_f32(v[1]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[9] = (uint32_t)((fn) ? 1ULL : 0ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (120))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (104))), &t, 4); }
  v[9] = lift_fbits((!fz) ? lift_f32(v[9]) : lift_f32(v[1]));
  v[10] = lift_fbits((!fz) ? lift_f32(v[10]) : lift_f32(v[0]));
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x1ULL);
  goto L_48e7cc;
L_48ea74:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[9] = (uint64_t)t; }
  x[28] = x[28] + (4);
  x[9] = (uint32_t)((uint32_t)x[12] | (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (64))), &t, 4); }
  goto L_48e7cc;
L_48ea88:;
  x[9] = x[28] + x[27] * x[14];
  x[8] = (uint32_t)(0ULL);
  x[28] = x[9] + (4);
  goto L_48e7cc;
L_48ea98:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (88))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[1] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (120))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (104))), &t, 4); }
  if (!fn) goto L_48eaec;
  x[8] = (uint32_t)(0ULL);
  x[28] = x[28] + (4);
  goto L_48e7cc;
L_48eadc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  x[8] = (uint32_t)(0x1ULL);
  x[14] = (uint32_t)(0x6ULL);
  goto L_48e7cc;
L_48eaec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_48eb18;
  x[8] = (uint32_t)(0x1ULL);
  v[9] = v[0];
  v[10] = v[1];
  x[28] = x[28] + (4);
  goto L_48e7cc;
L_48eb18:;
  x[8] = (uint32_t)(0ULL);
  x[28] = x[28] + (4);
  goto L_48e7cc;
L_48eb24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[23];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  goto L_48fb40;
L_48eb40:;
  x[8] = (uint32_t)((uint32_t)x[24] + (-58));
  v[1] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((sp + (48))) + 16), &t, 16); }
  if ((fc && !fz)) goto L_48ebd4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904e68UL) + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[8] << 3))), 8); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)(0xcULL);
  x[8] = x[11] * x[8];
  { int16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904e3eUL) + (x[8] << 0))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[21]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904e68UL);
  x[12] = (uint64_t)&LIFT_DATA_AT(0x904e3eUL);
  if (!fz) goto L_48ebd4;
  x[13] = (uint32_t)(0xcULL);
  x[15] = x[12] + x[11] * x[13];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[11] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[12] = (uint64_t)t; }
  x[10] = 0ULL;
  x[13] = x[15] + (4);
  x[14] = x[15] + (6);
  x[15] = x[15] + (8);
  goto L_48ebbc;
L_48ebb0:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_48ebdc;
L_48ebbc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (x[10] << 1))), 2); x[16] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48ebb0;
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[8] = (uint32_t)(int32_t)t; }
  goto L_48ebb0;
L_48ebd4:;
  x[8] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0ULL);
L_48ebdc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (57))), 1); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (58))), 1); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (59))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x3ULL);
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (48))), &t, 8); }
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff00ULL) | (((uint32_t)x[11] << 8) & 0xff00ULL));
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xff0000ULL) | (((uint32_t)x[12] << 16) & 0xff0000ULL));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((sp + (56))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[10] = (uint64_t)t; }
  x[13] = (uint32_t)(0xff00ULL);
  x[11] = (uint32_t)(0x6cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((sp + (60))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (59))), &t, 1); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (84))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0x2ULL) | (((uint32_t)x[10] << 1) & 0x2ULL));
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((sp + (59))), &t, 1); }
  if (x[25] == 0) goto L_48f8cc;
  v[9] = lift_fbits((float)((int32_t)(uint32_t)x[8]));
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047d8UL)), 8); v[10] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047d0UL)), 8); v[11] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047c8UL)), 8); v[12] = (u128)t; }
  v[8] = lift_fbits((float)((int32_t)(uint32_t)x[9]));
  x[9] = sp + (48);
  x[9] = x[9] + (24);
  x[12] = (uint32_t)(0ULL);
  x[27] = (uint32_t)(0ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = sp + (160);
  v[13] = (u128)(uint64_t)(0x3f800000ULL);
  x[3] = (uint32_t)(0x14ULL);
  v[14] = ((u128)0x0ULL << 64) | 0x3f8000003f800000ULL;
  v[15] = ((u128)0x0ULL << 64) | 0xbf800000bf800000ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(sp), &t, 8); }
  x[9] = (uint32_t)(0xffffULL);
  x[8] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0x904000UL);
L_48ec74:;
  x[24] = (uint32_t)(0x1ULL);
  goto L_48ec88;
L_48ec7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[27] = (uint64_t)t; }
  x[28] = x[28] + (4);
  x[12] = (uint32_t)(0x1ULL);
L_48ec88:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48ecd8;
  if ((uint32_t)x[8] == 0) goto L_48ecec;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48ec88;
  if ((((uint32_t)x[12] >> 0) & 1) == 0) goto L_48ec7c;
  x[4] = (uint32_t)((uint32_t)x[27] & 0xffffULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[1] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  x[3] = (uint32_t)(0x14ULL);
  x[2] = sp + (160);
  x[1] = (uint32_t)(0x1ULL);
  goto L_48ec7c;
L_48ecd8:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48ed44;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48ec88;
  goto L_48f8bc;
L_48ecec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  x[28] = x[28] + (4);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[9])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if ((fn == fv)) goto L_48ec88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[1] = (u128)t; }
  x[24] = (uint32_t)(0ULL);
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48ec74;
  goto L_48ec88;
L_48ed44:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[26] = (uint64_t)t; }
  if ((((uint32_t)x[24] >> 0) & 1) == 0) goto L_48ed64;
  x[28] = x[28] + (4);
  x[24] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[26] == 0) goto L_48ec88;
  x[24] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((sp + (12))), &t, 4); }
  goto L_48edc4;
L_48ed64:;
  x[8] = (uint32_t)(0x6ULL);
  x[8] = x[28] + x[26] * x[8];
  x[24] = (uint32_t)(0ULL);
  x[28] = x[8] + (4);
  goto L_48ec88;
L_48ed78:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
L_48edb4:;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)((uint32_t)x[26]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + (6);
  if (fz) goto L_48f894;
L_48edc4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (x[8] << 2))), 4); v[0] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[8])));
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((sp + (64))), &t, 4); }
  if ((fn == fv)) goto L_48edb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { double a = lift_f32(v[3]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_48edb4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48ee88;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_48ee88;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[1] = (u128)t; }
  x[8] = x[8] + (8);
  goto L_48ee28;
L_48ee20:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if (x[9] == 0) goto L_48ee88;
L_48ee28:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48ee20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48ee20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48ee20;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[1]) + lift_f32(v[5])));
  { double a = lift_f32(v[5]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48ee20;
  goto L_48edb4;
L_48ee88:;
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (80))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 1); v[1] = (u128)t; }
  v[6] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (3))), 1); v[1] = (u128)t; }
  v[7] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((sp + (76))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (62))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[25] + (14))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48f0bc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1284))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5aULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL));
  if (!fz) goto L_48efdc;
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0xeeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48efdc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[11]), 2); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0xe4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48efdc;
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[0] = (u128)t; }
  v[3] = (u128)(uint64_t)(0x41700000ULL);
  { u128 t = 0; memcpy(&t, (const void *)(x[15]), 16); v[1] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[3])));
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (48))), 16); v[3] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[1]); memcpy((void *)((sp + (32))), &t, 16); }
  v[1] = (u128)(uint64_t)(0ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = x[9];
  { int32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)(int64_t)t; }
  { u128 t = (u128)(v[3]); memcpy((void *)(x[8]), &t, 16); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[8] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[8] + (16))) + 4), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (32))), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[10] = (uint64_t)t; }
  x[14] = (uint32_t)(0xa00ULL);
  v[1] = (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8] + (24))), &t, 16); }
  x[9] = x[10] + x[9] * x[14];
  x[13] = x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1904))), 8); x[11] = (uint64_t)t; }
  x[11] = (x[11] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1904))), 8); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[11] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (48))), 16); v[0] = (u128)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  v[1] = lift_vf(2, v[2], v[1], 2);
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (1904))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (40))), &t, 16); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[11] + (56))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)(x[15]), 16); v[0] = (u128)t; }
  x[12] = x[13] + x[12] * x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[11] + (40))), 8); x[8] = (uint64_t)t; }
  x[13] = x[11] + (40);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (64))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1904))), 8); x[9] = (uint64_t)t; }
  x[10] = x[11] + (80);
  x[9] = (x[9] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[11] + (40))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (1904))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 4), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (80))), 4); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[22]), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (62))), 2); x[10] = (uint64_t)t; }
  x[13] = (x[13] & ~0x3ULL) | ((x[11] >> 0) & 0x3ULL);
  v[6] = (u128)(uint64_t)((uint32_t)x[8]);
  v[7] = (u128)(uint64_t)((uint32_t)x[9]);
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[2])));
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[12] + (1904))), &t, 8); }
L_48efdc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (2))), 2); v[4] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (4))), 2); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (6))), 2); v[5] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (8))), 2); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (84))), 4); v[16] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (10))), 2); v[17] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[19] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[25] + (12))), 2); v[18] = (u128)t; }
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[14]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[5] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[5] = r; }
  v[20] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[15]);
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (56))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (57))), 1); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (58))), 1); x[11] = (uint64_t)t; }
  v[1] = lift_fbits((lift_f32(v[16]) + lift_f32(v[1])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[17] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[17] = r; }
  v[16] = lift_fbits((lift_f32(v[16]) + lift_f32(v[19])));
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[21] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[20] = lift_fbits((fz) ? lift_f32(v[13]) : lift_f32(v[20]));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[4])));
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[18] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[18] = r; }
  v[17] = lift_fbits((float)((int32_t)(uint64_t)(v[17] & 0xffffffffULL)));
  v[19] = lift_fbits((lift_f32(v[19]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[16]) * lift_f32(v[5])));
  v[16] = lift_fbits((fz) ? lift_f32(v[13]) : lift_f32(v[21]));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[20])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[20])));
  v[18] = lift_fbits((float)((int32_t)(uint64_t)(v[18] & 0xffffffffULL)));
  v[4] = lift_fbits((lift_f32(v[2]) + lift_f32(v[17])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[17])));
  v[3] = lift_fbits((lift_f32(v[19]) / lift_f32(v[16])));
  v[16] = lift_fbits((lift_f32(v[5]) / lift_f32(v[16])));
  v[5] = lift_fbits((lift_f32(v[3]) + lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[16]) + lift_f32(v[18])));
  if ((uint32_t)x[20] == 0) goto L_48f0e8;
  if ((((uint32_t)x[20] >> 0) & 1) != 0) goto L_48f168;
  if ((((uint32_t)x[20] >> 2) & 1) != 0) goto L_48f220;
L_48f098:;
  if ((((uint32_t)x[20] >> 4) & 1) != 0) goto L_48f2dc;
L_48f09c:;
  if ((((uint32_t)x[20] >> 1) & 1) != 0) goto L_48f398;
L_48f0a0:;
  if ((((uint32_t)x[20] >> 3) & 1) != 0) goto L_48f454;
L_48f0a4:;
  if ((((uint32_t)x[20] >> 5) & 1) != 0) goto L_48f510;
L_48f0a8:;
  if ((((uint32_t)x[20] >> 6) & 1) != 0) goto L_48f5c4;
L_48f0ac:;
  if ((((uint32_t)x[20] >> 7) & 1) != 0) goto L_48f678;
L_48f0b0:;
  if ((((uint32_t)x[20] >> 8) & 1) != 0) goto L_48f72c;
L_48f0b4:;
  if ((((uint32_t)x[20] >> 9) & 1) == 0) goto L_48edb4;
  goto L_48f7e0;
L_48f0bc:;
  if ((uint32_t)x[20] == 0) goto L_48ed78;
  x[2] = sp + (48);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4905fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4905fc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  x[3] = (uint32_t)(0x14ULL);
  x[2] = sp + (160);
  x[1] = (uint32_t)(0x1ULL);
  goto L_48edb4;
L_48f0e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[9] + (96);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  goto L_48edb4;
L_48f168:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  v[17] = (u128)0x0ULL;
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[16] = (u128)t; }
  v[6] = lift_vf(2, v[6], v[17], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[6] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[17], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  v[7] = lift_vf(2, v[16], v[17], 2);
  v[6] = lift_vf(2, v[6], v[17], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 2) & 1) == 0) goto L_48f098;
L_48f220:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047b8UL)), 8); v[6] = (u128)t; }
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[16] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[17] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[18] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[6], 2);
  v[16] = lift_vf(2, v[16], v[6], 2);
  v[17] = lift_vf(2, v[17], v[6], 2);
  v[6] = lift_vf(2, v[18], v[6], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[16] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[17] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 4) & 1) == 0) goto L_48f09c;
L_48f2dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c93c0UL)), 8); v[6] = (u128)t; }
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[16] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[17] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[18] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[6], 2);
  v[16] = lift_vf(2, v[16], v[6], 2);
  v[17] = lift_vf(2, v[17], v[6], 2);
  v[6] = lift_vf(2, v[18], v[6], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[16] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[17] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 1) & 1) == 0) goto L_48f0a0;
L_48f398:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9047c0UL)), 8); v[6] = (u128)t; }
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[16] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[17] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[18] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[6], 2);
  v[16] = lift_vf(2, v[16], v[6], 2);
  v[17] = lift_vf(2, v[17], v[6], 2);
  v[6] = lift_vf(2, v[18], v[6], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[16] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[17] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 3) & 1) == 0) goto L_48f0a4;
L_48f454:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e36c0UL)), 8); v[6] = (u128)t; }
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[16] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[17] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[18] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[6], 2);
  v[16] = lift_vf(2, v[16], v[6], 2);
  v[17] = lift_vf(2, v[17], v[6], 2);
  v[6] = lift_vf(2, v[18], v[6], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[16] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[17] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 5) & 1) == 0) goto L_48f0a8;
L_48f510:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[16] = (u128)t; }
  v[6] = lift_vf(2, v[6], v[15], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[6] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[15], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  v[7] = lift_vf(2, v[16], v[15], 2);
  v[6] = lift_vf(2, v[6], v[15], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 6) & 1) == 0) goto L_48f0ac;
L_48f5c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[16] = (u128)t; }
  v[6] = lift_vf(2, v[6], v[12], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[6] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[12], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  v[7] = lift_vf(2, v[16], v[12], 2);
  v[6] = lift_vf(2, v[6], v[12], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 7) & 1) == 0) goto L_48f0b0;
L_48f678:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[16] = (u128)t; }
  v[6] = lift_vf(2, v[6], v[11], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[6] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[11], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  v[7] = lift_vf(2, v[16], v[11], 2);
  v[6] = lift_vf(2, v[6], v[11], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 8) & 1) == 0) goto L_48f0b4;
L_48f72c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  x[17] = x[14];
  x[15] = x[15] & 0xfffffffffffffffcULL;
  x[15] = x[15] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[16] = (uint64_t)t; }
  x[17] = (x[17] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (96);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[6] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[7] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[16] = (u128)t; }
  v[6] = lift_vf(2, v[6], v[14], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[6] = (u128)t; }
  v[7] = lift_vf(2, v[7], v[14], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  v[7] = lift_vf(2, v[16], v[14], 2);
  v[6] = lift_vf(2, v[6], v[14], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[7] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[6] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  if ((((uint32_t)x[20] >> 9) & 1) == 0) goto L_48edb4;
L_48f7e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[1]); memcpy((void *)(x[14]), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[14] + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[14] + (10))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[3]); memcpy((void *)((x[14] + (11))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[14] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[14] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (16))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[14] + (16))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (24))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[14] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)(((x[14] + (44))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[14] + (52))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[14] + (52))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)(((x[14] + (60))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[14] + (68))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (72))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)(((x[14] + (76))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)(((x[14] + (84))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[14] + (92))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = x[14];
  x[8] = x[8] & 0xfffffffffffffffcULL;
  x[8] = x[8] | 0x1ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[9] = (uint64_t)t; }
  x[10] = (x[10] & ~0x3ULL) | ((x[8] >> 0) & 0x3ULL);
  x[8] = x[9] + (96);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (24))), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (44))), 8); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (64))), 8); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (84))), 8); v[3] = (u128)t; }
  v[0] = lift_vf(2, v[0], v[10], 2);
  v[1] = lift_vf(2, v[1], v[10], 2);
  v[2] = lift_vf(2, v[2], v[10], 2);
  v[3] = lift_vf(2, v[3], v[10], 2);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (24))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[1] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (44))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (64))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[14] + (84))), &t, 8); }
  goto L_48edb4;
L_48f894:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[12] = (uint64_t)t; }
  x[24] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)(0xffffULL);
  goto L_48ec88;
L_48f8a4:;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x3ddULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fb88;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x2f8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint32_t)x[25]);
  if (fz) goto L_48e314;
  goto L_48e318;
L_48f8bc:;
  { uint32_t r = (uint32_t)((uint32_t)x[27]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48fb44;
  x[4] = (uint32_t)((uint32_t)x[27] & 0xffffULL);
  goto L_48fb2c;
L_48f8cc:;
  x[27] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[26] = (uint32_t)(0x1ULL);
  x[24] = sp + (160);
  goto L_48f8e4;
L_48f8e0:;
  x[26] = (uint32_t)(0x1ULL);
L_48f8e4:;
  x[9] = (uint32_t)(0xffffULL);
  goto L_48f8f8;
L_48f8ec:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[21] = (uint64_t)t; }
  x[28] = x[28] + (4);
  x[27] = (uint32_t)(0x1ULL);
L_48f8f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48f93c;
  if ((uint32_t)x[8] == 0) goto L_48f950;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48f8f8;
  if ((((uint32_t)x[27] >> 0) & 1) == 0) goto L_48f8ec;
  x[4] = (uint32_t)((uint32_t)x[21] & 0xffffULL);
  x[3] = (uint32_t)(0x1ULL);
  x[0] = x[23];
  x[1] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  goto L_48f8ec;
L_48f93c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48f9a8;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48f8f8;
  goto L_48fb20;
L_48f950:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0ULL);
  x[28] = x[28] + (4);
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a614UL)), 4); v[2] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (68))), &t, 4); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0xc4a000UL);
  if ((fn == fv)) goto L_48f8f8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[1] = (u128)t; }
  x[26] = (uint32_t)(0ULL);
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_48f8f8;
  x[26] = (uint32_t)(0x1ULL);
  goto L_48f8f8;
L_48f9a8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 2); x[25] = (uint64_t)t; }
  if ((((uint32_t)x[26] >> 0) & 1) == 0) goto L_48f9c0;
  x[28] = x[28] + (4);
  x[26] = (uint32_t)(0x1ULL);
  if ((uint32_t)x[25] == 0) goto L_48f8f8;
  goto L_48f9d4;
L_48f9c0:;
  x[8] = (uint32_t)(0x6ULL);
  x[8] = x[28] + x[25] * x[8];
  x[26] = (uint32_t)(0ULL);
  x[28] = x[8] + (4);
  goto L_48f8f8;
L_48f9d4:;
  x[26] = (uint32_t)(0ULL);
  goto L_48fa28;
L_48f9dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((sp + (48))) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (32))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[8]) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[8]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[10] = (uint64_t)t; }
  x[9] = (x[9] & ~0x3ULL) | ((x[10] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[10] = (uint64_t)t; }
  x[8] = (x[8] & ~0x3ULL) | ((x[9] >> 0) & 0x3ULL);
  x[9] = x[10] + (40);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[23]), &t, 8); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[22]), &t, 8); }
L_48fa18:;
  x[26] = (uint32_t)((uint32_t)x[26] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[26]), b = (uint32_t)((uint32_t)x[25]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[28] = x[28] + (6);
  if (fz) goto L_48f8e0;
L_48fa28:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[28]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[0]), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 2))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (64))), &t, 4); }
  if ((fn == fv)) goto L_48fa18;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (1))), 1); v[1] = (u128)t; }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[2]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_48fa18;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc4a608UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_48fadc;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (68))), 4); v[3] = (u128)t; }
  x[8] = x[8] + (8);
  goto L_48fa7c;
L_48fa74:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if (x[9] == 0) goto L_48fadc;
L_48fa7c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48fa74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48fa74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); v[4] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_48fa74;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); v[4] = (u128)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (7))), 1); v[5] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[4] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[4] = r; }
  v[5] = lift_fbits((float)((uint64_t)(v[5] & 0xffffffffULL)));
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[3]) + lift_f32(v[5])));
  { double a = lift_f32(v[5]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_48fa74;
  goto L_48fa18;
L_48fadc:;
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((sp + (80))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (2))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (72))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (3))), 1); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((uint64_t)(v[0] & 0xffffffffULL)));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((sp + (76))), &t, 4); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[28] + (4))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (62))), &t, 2); }
  if ((uint32_t)x[20] == 0) goto L_48f9dc;
  x[2] = sp + (48);
  x[0] = x[23];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x4905fcUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_4905fc
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[0] = (uint64_t)t; }
  goto L_48fa18;
L_48fb20:;
  { uint32_t r = (uint32_t)((uint32_t)x[21]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48fb44;
  x[4] = (uint32_t)((uint32_t)x[21] & 0xffffULL);
L_48fb2c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[1] = (uint64_t)t; }
  x[0] = x[23];
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)(0ULL);
L_48fb40:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3eb8d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18xpSetPrimDrawTPagePmRPhiij
L_48fb44:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[25] = (uint64_t)t; }
L_48fb48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-160))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fb94;
  sp = sp + (2224);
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
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); v[15] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); v[14] = (u128)t; }
  sp = sp + (160);
  return lift_x01{x[0], x[1]};
L_48fb88:;
  x[8] = (uint32_t)(0xaULL);
  x[28] = (uint32_t)((uint32_t)x[25]);
  goto L_48e358;
L_48fb94:;
  abort();
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[0] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (1284))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x278ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_48fbe8;
  x[10] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xc9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fce4;
  x[11] = 0x48fbe0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x90495cUL) + (x[10] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = 0ULL;
  switch (x[11]) { case 0x48fbe0ULL: goto L_48fbe0; case 0x48fcfcULL: goto L_48fcfc; case 0x48fd20ULL: goto L_48fd20; case 0x48fd48ULL: goto L_48fd48; case 0x48fd50ULL: goto L_48fd50; case 0x48fd58ULL: goto L_48fd58; case 0x48fd88ULL: goto L_48fd88; case 0x48fda0ULL: goto L_48fda0; case 0x48fda8ULL: goto L_48fda8; case 0x48fdb0ULL: goto L_48fdb0; case 0x48fdb8ULL: goto L_48fdb8; case 0x48fdc0ULL: goto L_48fdc0; case 0x48fdd4ULL: goto L_48fdd4; case 0x48fddcULL: goto L_48fddc; case 0x48fde4ULL: goto L_48fde4; case 0x48fdecULL: goto L_48fdec; case 0x48fe00ULL: goto L_48fe00; case 0x48fe08ULL: goto L_48fe08; case 0x48fe10ULL: goto L_48fe10; case 0x48fe18ULL: goto L_48fe18; case 0x48fe34ULL: goto L_48fe34; case 0x48fe90ULL: goto L_48fe90; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fbe0:;
  x[9] = (uint32_t)(0x16ULL);
  goto L_48fe90;
L_48fbe8:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x308ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_48fc2c;
  x[10] = (uint32_t)((uint32_t)x[9] + (-777));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x42ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fc58;
  x[11] = 0x48fc14ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904a65UL) + (x[10] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x904a65UL);
  switch (x[11]) { case 0x48fc14ULL: goto L_48fc14; case 0x48fc84ULL: goto L_48fc84; case 0x48fcf4ULL: goto L_48fcf4; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fc14:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fcc4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1cULL);
  goto L_48fe90;
L_48fc2c:;
  x[9] = (uint32_t)((uint32_t)x[9] + (-633));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fea0;
  x[11] = 0x48fc50ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904a26UL) + (x[9] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904a26UL);
  switch (x[11]) { case 0x48fc50ULL: goto L_48fc50; case 0x48fc9cULL: goto L_48fc9c; case 0x48fcb4ULL: goto L_48fcb4; case 0x48fcbcULL: goto L_48fcbc; case 0x48fea0ULL: goto L_48fea0; default: abort(); }  // jump table
L_48fc50:;
  x[9] = (uint32_t)(0x17ULL);
  goto L_48fe90;
L_48fc58:;
  x[8] = (uint32_t)((uint32_t)x[9] + (-1052));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x17ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_48fcd4;
  x[10] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[8] & 31));
  x[10] = (uint32_t)(0x101ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_48fcd4;
  x[9] = (uint32_t)(0x15ULL);
  goto L_48fe90;
L_48fc84:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fccc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1aULL);
  goto L_48fe90;
L_48fc9c:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe3c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1eULL);
  goto L_48fe90;
L_48fcb4:;
  x[9] = (uint32_t)(0x9ULL);
  goto L_48fe90;
L_48fcbc:;
  x[9] = (uint32_t)(0xaULL);
  goto L_48fe90;
L_48fcc4:;
  x[9] = (uint32_t)(0x1bULL);
  goto L_48fe90;
L_48fccc:;
  x[9] = (uint32_t)(0x19ULL);
  goto L_48fe90;
L_48fcd4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3dfULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fea0;
  x[9] = (uint32_t)(0x7ULL);
  goto L_48fe90;
L_48fce4:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x172ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fea0;
  x[9] = (uint32_t)(0x11ULL);
  goto L_48fe90;
L_48fcf4:;
  x[9] = (uint32_t)(0x18ULL);
  goto L_48fe90;
L_48fcfc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe44;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x110ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x24ULL);
  goto L_48fe90;
L_48fd20:;
  if ((uint32_t)x[8] == 0) goto L_48fe6c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe74;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[1]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x108ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x25ULL);
  goto L_48fe90;
L_48fd48:;
  x[9] = (uint32_t)(0xfULL);
  goto L_48fe90;
L_48fd50:;
  x[9] = (uint32_t)(0xeULL);
  goto L_48fe90;
L_48fd58:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = 0ULL;
  if ((fc && !fz)) goto L_48fe90;
  x[8] = (uint32_t)((uint32_t)x[8]);
  x[11] = 0x48fd80ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x904aa8UL) + (x[8] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904aa8UL);
  switch (x[11]) { case 0x48fd80ULL: goto L_48fd80; case 0x48fe7cULL: goto L_48fe7c; case 0x48fe84ULL: goto L_48fe84; case 0x48fe8cULL: goto L_48fe8c; case 0x48fe90ULL: goto L_48fe90; default: abort(); }  // jump table
L_48fd80:;
  x[9] = (uint32_t)(0x2bULL);
  goto L_48fe90;
L_48fd88:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x11ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_48fe4c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x16ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x29ULL);
  goto L_48fe90;
L_48fda0:;
  x[9] = (uint32_t)(0x2ULL);
  goto L_48fe90;
L_48fda8:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_48fe90;
L_48fdb0:;
  x[9] = (uint32_t)(0x10ULL);
  goto L_48fe90;
L_48fdb8:;
  x[9] = (uint32_t)(0xdULL);
  goto L_48fe90;
L_48fdc0:;
  if ((uint32_t)x[8] == 0) goto L_48fe54;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xeeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x1fULL);
  goto L_48fe90;
L_48fdd4:;
  x[9] = (uint32_t)(0x5ULL);
  goto L_48fe90;
L_48fddc:;
  x[9] = (uint32_t)(0xcULL);
  goto L_48fe90;
L_48fde4:;
  x[9] = (uint32_t)(0x2cULL);
  goto L_48fe90;
L_48fdec:;
  if ((uint32_t)x[8] == 0) goto L_48fe5c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0xbULL);
  goto L_48fe90;
L_48fe00:;
  x[9] = (uint32_t)(0x27ULL);
  goto L_48fe90;
L_48fe08:;
  x[9] = (uint32_t)(0x1ULL);
  goto L_48fe90;
L_48fe10:;
  x[9] = (uint32_t)(0x3ULL);
  goto L_48fe90;
L_48fe18:;
  if ((uint32_t)x[8] == 0) goto L_48fe64;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_48fe2c;
  x[9] = (uint32_t)(0x13ULL);
  goto L_48fe90;
L_48fe2c:;
  x[0] = 0ULL;
  return lift_x01{x[0], x[1]};
L_48fe34:;
  x[9] = (uint32_t)(0x14ULL);
  goto L_48fe90;
L_48fe3c:;
  x[9] = (uint32_t)(0x1dULL);
  goto L_48fe90;
L_48fe44:;
  x[9] = (uint32_t)(0x22ULL);
  goto L_48fe90;
L_48fe4c:;
  x[9] = (uint32_t)(0x21ULL);
  goto L_48fe90;
L_48fe54:;
  x[9] = (uint32_t)(0x12ULL);
  goto L_48fe90;
L_48fe5c:;
  x[9] = (uint32_t)(0x6ULL);
  goto L_48fe90;
L_48fe64:;
  x[9] = (uint32_t)(0x8ULL);
  goto L_48fe90;
L_48fe6c:;
  x[9] = (uint32_t)(0x26ULL);
  goto L_48fe90;
L_48fe74:;
  x[9] = (uint32_t)(0x23ULL);
  goto L_48fe90;
L_48fe7c:;
  x[9] = (uint32_t)(0x20ULL);
  goto L_48fe90;
L_48fe84:;
  x[9] = (uint32_t)(0x28ULL);
  goto L_48fe90;
L_48fe8c:;
  x[9] = (uint32_t)(0x2aULL);
L_48fe90:;
  x[8] = (uint32_t)(0x14ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x904abaUL) + x[9] * x[8];
  x[10] = (uint64_t)&LIFT_DATA_AT(0x904abaUL);
L_48fea0:;
  return lift_x01{x[0], x[1]};
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_48d304(0x48d304UL, (void *)&asm_48d304);
