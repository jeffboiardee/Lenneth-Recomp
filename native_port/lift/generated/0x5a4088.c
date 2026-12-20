#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN5Field13CharacterDrawEv @ 0x4a4088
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

static lift_x01 asm_4a4088(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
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
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3dc0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[23] = (uint64_t)t; }
  x[24] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[19] = (uint64_t)t; }
  x[25] = (uint32_t)(0x48ULL);
  v[10] = (u128)(uint64_t)(0x3f800000ULL);
  v[11] = (u128)(uint64_t)(0x3ff0000000000000ULL);
  v[12] = (u128)(uint64_t)(0x40800000ULL);
  v[13] = (u128)(uint64_t)(0xc0c00000ULL);
  v[14] = (u128)(uint64_t)(0xc1800000ULL);
  v[15] = (u128)(uint64_t)(0x40000000ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_4a4118;
  goto L_4a4100;
L_4a40f8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x49b738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field12FieldPolygonEPK8CHARDATA
L_4a4100:;
  x[24] = (uint32_t)((uint32_t)x[24] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x60ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[19] = x[19] + (280);
  if (fz) goto L_4a56c4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4a4100;
L_4a4118:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (199))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a40f8;
  x[8] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (208)), 8); x[6] = (uint64_t)t; }
  x[8] = x[8] + (208);
  if (x[6] == 0) goto L_4a4100;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (51))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_4a54f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 1); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a4164;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3b800000ULL);
  x[5] = x[8] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[20] * (uint64_t)(uint32_t)(uint32_t)x[25]);
  goto L_4a4198;
L_4a4164:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x3b800000ULL);
  if (!fc) goto L_4a4180;
  x[9] = (uint32_t)((uint32_t)x[20] + (-9));
  x[5] = x[8] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[25]);
  goto L_4a4198;
L_4a4180:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05e8UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[25];
  x[5] = x[8] + (432);
L_4a4198:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (24))), 4); v[0] = (u128)t; }
  x[8] = (uint32_t)(0xffffffffc3800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[0]) + lift_f32(v[4])));
  { double a = lift_f32(v[1]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a54f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[4] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (172))), 4); v[5] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[2] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[5])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[6] = (u128)t; }
  x[8] = (uint32_t)(0x43800000ULL);
  v[3] = lift_fbits((lift_f32(v[4]) * lift_f32(v[3])));
  v[4] = (u128)(uint64_t)((uint32_t)x[8]);
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[6] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  { double a = lift_f32(v[3]), b = lift_f32(v[5]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4a54f0;
  x[8] = (uint32_t)(0xffffffffc3800000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[8]);
  v[5] = lift_fbits((lift_f32(v[2]) + lift_f32(v[5])));
  { double a = lift_f32(v[3]), b = lift_f32(v[5]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a54f0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[5] = (u128)t; }
  v[5] = lift_fbits((float)((int32_t)(uint64_t)(v[5] & 0xffffffffULL)));
  v[5] = lift_fbits((lift_f32(v[0]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn == fv)) goto L_4a54f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (197))), 1); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[23] = (uint64_t)t; }
  v[8] = lift_fbits((lift_f32(v[1]) - lift_f32(v[0])));
  v[9] = lift_fbits((lift_f32(v[3]) - lift_f32(v[2])));
  { uint64_t t = (uint64_t)(x[5]); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[6]); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  if ((uint32_t)x[24] != 0) goto L_4a4290;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_4a427c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[8]), &t, 8); }
L_4a427c:;
  x[0] = x[22];
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322520UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase9setValPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
L_4a4290:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x47800000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  if (fz) goto L_4a42c8;
  x[9] = (uint32_t)((uint32_t)x[10] >> 12);
  x[9] = (uint32_t)((uint32_t)x[9] & 0x8ULL);
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] ^ 0x8ULL);
L_4a42c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (188))), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] | 0x10ULL);
  x[9] = x[20] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 4);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((0x10ULL << 12)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_4a42ec;
  x[26] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0ULL);
  goto L_4a430c;
L_4a42ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[10] = (uint64_t)t; }
  x[20] = (uint32_t)(0x7fffULL);
  x[26] = (uint32_t)(0x8000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2180UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (72))), &t, 4); }
L_4a430c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (2))), 1); x[25] = (uint64_t)t; }
  x[9] = x[9] + x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (8))), &t, 8); }
  if ((uint32_t)x[25] == 0) goto L_4a45b0;
  x[23] = x[6] + (16);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[8] = (uint32_t)((uint32_t)x[8] & 0x1cULL);
  x[27] = (uint32_t)((uint32_t)x[20]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((sp + (32))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((sp + (32))) + 4), &t, 4); }
  goto L_4a4358;
L_4a4334:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
L_4a4338:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (13))), 1); x[9] = (uint64_t)t; }
  x[10] = x[23] + (16);
  x[25] = (uint32_t)((uint32_t)x[25] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x40ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (fz) ? (uint64_t)x[23] : (uint64_t)(x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[9] + (14);
  if ((fz || fn != fv)) goto L_4a45b8;
L_4a4358:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (13))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (262))), 1); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[22] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[26]);
  x[10] = (uint32_t)(((uint32_t)x[8] >> 4) & 0x3ULL);
  x[9] = (uint32_t)((uint32_t)x[10] ^ (uint32_t)x[9]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (32))), 4); x[10] = (uint64_t)t; }
  x[28] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[10]);
  if ((uint32_t)x[4] != 0) goto L_4a4460;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (4))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a4460;
  if ((((uint32_t)x[8] >> 6) & 1) != 0) goto L_4a4460;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (3))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (5))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a4460;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[3] = (uint64_t)t; }
  x[4] = sp + (60);
  x[0] = x[19];
  x[2] = x[23];
  v[0] = v[8];
  v[1] = v[9];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (60))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6374UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field15SetCharPrimSprtEP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAffiRt
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  if (x[0] == 0) goto L_4a4334;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4a4338;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (265))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a4338;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (266))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a4338;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (267))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a4338;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[19] + (152))) + 4), 4); v[1] = (u128)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (6))), 2); v[3] = (u128)t; }
  x[9] = (uint32_t)(0x3b800000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[9]);
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[1] = lift_fbits((lift_f32(v[1]) * lift_f32(v[2])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[23] + (8))), 2); v[2] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[3] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[3] = r; }
  v[3] = lift_fbits((float)((int32_t)(uint64_t)(v[3] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (2))), 1); v[3] = (u128)t; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[2] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[2] = r; }
  v[2] = lift_fbits((float)((int32_t)(uint64_t)(v[2] & 0xffffffffULL)));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  v[3] = lift_fbits((float)((uint64_t)(v[3] & 0xffffffffULL)));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  v[3] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  x[27] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[27]));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[26] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[26]));
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[20] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[20]));
  goto L_4a4338;
L_4a4460:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[3] = (uint64_t)t; }
  x[0] = x[19];
  x[1] = x[6];
  x[2] = x[23];
  v[0] = v[8];
  v[1] = v[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a5764UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field18SetCharPrimPolyFT4EP8CHARDATAP20MOTIONANIME_HEADDATAP14MOTION_TEXDATAffiiP11MAPINFODATA
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  if (x[0] == 0) goto L_4a4334;
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4a4334;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (265))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4a44a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (266))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_4a44a4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (267))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a4338;
L_4a44a4:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[5] + (24))) + 0), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[5] + (24))) + 4), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (20))) + 0), 4); v[3] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (20))) + 4), 4); v[5] = (u128)t; }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[21]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[28]));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[0])));
  x[9] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[10] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[27]));
  { double a = lift_f32(v[3]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (40))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (40))) + 4), 4); v[3] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[5]) + lift_f32(v[1])));
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[26]));
  { double a = lift_f32(v[4]), b = lift_f32(v[6]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[4])));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[20]));
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (60))) + 0), 4); v[5] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (60))) + 4), 4); v[6] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[1])));
  x[10] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { double a = lift_f32(v[2]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[9]));
  { double a = lift_f32(v[3]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (80))) + 0), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[0] + (80))) + 4), 4); v[4] = (u128)t; }
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[3])));
  x[14] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[0])));
  x[15] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[5])));
  { double a = lift_f32(v[5]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  { double a = lift_f32(v[5]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((lift_f32(v[2]) + lift_f32(v[0])));
  v[2] = lift_fbits((lift_f32(v[6]) + lift_f32(v[1])));
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[2])));
  x[16] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[9]));
  { double a = lift_f32(v[2]), b = lift_f32(v[3]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[13] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[11] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[11]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[14] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[12] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  v[1] = lift_fbits((lift_f32(v[4]) + lift_f32(v[1])));
  x[27] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[10]));
  { double a = lift_f32(v[0]), b = lift_f32(v[2]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  x[26] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[9]));
  { double a = lift_f32(v[1]), b = lift_f32(v[0]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  x[20] = (uint32_t)((fn) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[11]));
  goto L_4a4338;
L_4a45b0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  x[27] = (uint32_t)((uint32_t)x[20]);
L_4a45b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1cb0UL)), 8); x[23] = (uint64_t)t; }
  x[25] = (uint32_t)(0x48ULL);
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_4a54f0;
  x[8] = (uint32_t)(0x7fffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[27] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a54f0;
  x[8] = (uint32_t)(0x7fffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[20] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a54f0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (172))), 4); v[1] = (u128)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[6] + (14))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[27]);
  x[9] = (uint32_t)(0x3b800000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = x[6] + x[10];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[27] = (uint64_t)t; }
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[1])));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 2); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[15] = (uint32_t)(0x7fffffffULL);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  v[1] = lift_fbits((float)((int32_t)(uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0768UL)), 8); x[14] = (uint64_t)t; }
  x[10] = x[9] + (116);
  x[11] = x[9] + (160);
  x[12] = x[9] + (204);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[14]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[14]) + 8), &t, 8); }
  x[10] = x[9] + (248);
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[9] + (124))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[9] + (168))), &t, 4); }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(((x[14] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[14] + (16))) + 8), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[9] + (212))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[9] + (256))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (275))), 1); x[12] = (uint64_t)t; }
  v[1] = lift_fbits((float)((uint64_t)(v[1] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 1); x[14] = (uint64_t)t; }
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  x[11] = (uint32_t)((uint32_t)x[10] - ((uint64_t)(int64_t)(int16_t)(uint32_t)x[20] << 0));
  x[12] = (uint32_t)((uint32_t)x[11] * (uint32_t)x[12]);
  x[2] = (uint32_t)(0x7fffffffULL);
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 7));
  x[12] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[26] << 48)) >> 48) << 8);
  if ((((uint32_t)x[14] >> 0) & 1) != 0) goto L_4a469c;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0x6ULL);
  x[22] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[14]));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[9]), &t, 4); }
  goto L_4a46ec;
L_4a469c:;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[15] : (uint64_t)(0ULL + 1));
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[22] << 8);
  if (fz) goto L_4a46d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0768UL)), 8); x[26] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a46fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[13] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[9]), &t, 4); }
  goto L_4a46f4;
L_4a46d8:;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[9]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[0] = (u128)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[12] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
L_4a46ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0768UL)), 8); x[26] = (uint64_t)t; }
L_4a46f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (8))), &t, 4); }
L_4a46fc:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[10] - ((uint32_t)x[11] >> 1));
  x[11] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[11] << 48)) >> 48) << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[10] << 8);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (12))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) == 0) goto L_4a4758;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (172))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[10] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (172))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (12))), 4); v[0] = (u128)t; }
  v[0] = lift_fbits((float)((int32_t)(uint64_t)(v[0] & 0xffffffffULL)));
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[1])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (12))), &t, 4); }
L_4a4758:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (4))), 8); v[0] = (u128)t; }
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 8));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (60))), &t, 4); }
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 8));
  v[0] = lift_vshift(v[0], 2, 32, 2, 8);  // sshr
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[9] + (48))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[9] + (52))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 4); v[1] = (u128)t; }
  x[11] = (uint32_t)((uint32_t)x[11] << 8);
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  x[11] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[1])));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[9] + (32))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] << 8));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (40))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x6ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a47c0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (198))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_4a4804;
L_4a47c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (20))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (36))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (40))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[9] + (8))) + 4), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (16))), &t, 4); }
  goto L_4a4e58;
L_4a4804:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c70UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a492c;
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
L_4a4820:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (2))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2198UL)), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[11] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a490c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (60))), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a490c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (48))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] << 1));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a490c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (56))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a490c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ae8UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[20] + (8);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a48e8;
  goto L_4a490c;
L_4a489c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 4); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[8]) + 16), 16); v[1] = (u128)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (112))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (80))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17ShadowAttribCheckEP8CHARDATA
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ae8UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_4a48c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ae8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[8] + (36);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = x[9];
  if (fz) goto L_4a490c;
L_4a48e8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a489c;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(0x170ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a48c8;
  goto L_4a489c;
L_4a490c:;
  { int32_t t = 0; memcpy(&t, (const void *)((x[20] + (4))), 4); x[8] = (uint64_t)(int64_t)t; }
  x[20] = x[20] + x[8];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[20]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a492c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (52))), 4); x[8] = (uint64_t)t; }
  goto L_4a4820;
L_4a492c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_4a49dc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5650UL)), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  x[21] = x[9] + (40);
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-34))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_4a498c;
  goto L_4a49a8;
L_4a4960:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[21]), 4); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (-32))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[21] + (-32))) + 16), 16); v[1] = (u128)t; }
  x[0] = x[19];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (112))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[8] + (80))) + 16), &t, 16); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4a6740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN5Field17ShadowAttribCheckEP8CHARDATA
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 0), 8); x[5] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (40))) + 8), 8); x[6] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
L_4a498c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (1282))), 2); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[21] = x[21] + (48);
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4a49dc;
  { int16_t t = 0; memcpy(&t, (const void *)((x[21] + (-34))), 2); x[9] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[9] >> 31) & 1) == 0) goto L_4a498c;
L_4a49a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ae8UL)), 8); x[10] = (uint64_t)t; }
  x[9] = x[21] + (-32);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[10]), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a4960;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(0x170ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4a498c;
  goto L_4a4960;
L_4a49dc:;
  x[7] = (uint32_t)(0x7fffffffULL);
  goto L_4a49e8;
L_4a49e4:;
  if ((uint32_t)x[9] == 0) goto L_4a4a7c;
L_4a49e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (8))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a4a7c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4a1c;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[26]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[26]) + 8), &t, 8); }
  x[9] = (uint32_t)(0x1ULL);
  x[8] = x[10];
  goto L_4a4a20;
L_4a4a1c:;
  x[9] = (uint32_t)(0ULL);
L_4a4a20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (16))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a49e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4a4c;
  x[9] = (uint32_t)(0x1ULL);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[26] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[26] + (8))) + 8), &t, 8); }
  goto L_4a4a50;
L_4a4a4c:;
  x[8] = x[10];
L_4a4a50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a49e4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a49e4;
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((x[26] + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((x[26] + (16))) + 8), &t, 8); }
  x[9] = (uint32_t)(0x1ULL);
  goto L_4a49e4;
L_4a4a7c:;
  x[8] = 0ULL;
  x[9] = 0ULL;
  goto L_4a4aa0;
L_4a4a88:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[10] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[10] + (8))), &t, 4); }
L_4a4a90:;
  x[9] = x[9] + (1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[8] + (8);
  if (fz) goto L_4a4bcc;
L_4a4aa0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a4a90;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (24))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (64))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4b98;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (20))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4a4b98;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[13] = (uint64_t)t; }
  x[11] = x[9] << 3;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (64))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4b08;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
L_4a4b08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a4b20;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[12] = (uint64_t)t; }
L_4a4b20:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (20))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (24))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 0))), 8); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (64))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (28))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4b50;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[11] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
L_4a4b50:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a4b68;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (32))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
L_4a4b68:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (28))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4a4b80;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (28))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[11] = (uint64_t)t; }
L_4a4b80:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (4))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4a90;
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (32))), &t, 4); }
  goto L_4a4a90;
L_4a4b98:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = x[8];
  if ((fc && !fz)) goto L_4a4a88;
L_4a4ba4:;
  x[11] = x[26] + x[10];
  { const uint64_t pa_ = (uint64_t)(x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((pa_) + 0), 8); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((pa_) + 8), 8); x[12] = (uint64_t)t; }
  }
  x[10] = x[10] + (8);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x18ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12] + (28))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[12]) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[11] + (28))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[11]) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[11]) + 16), &t, 16); }
  if (!fz) goto L_4a4ba4;
  goto L_4a4a88;
L_4a4bcc:;
  x[8] = 0ULL;
  goto L_4a4bdc;
L_4a4bd4:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a4e50;
L_4a4bdc:;
  x[9] = x[8];
  x[8] = x[8] + (1);
  x[10] = (uint32_t)((uint32_t)x[8]);
  goto L_4a4c04;
L_4a4bec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (24))), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[7]); memcpy((void *)((x[11] + (8))), &t, 4); }
L_4a4bf8:;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4a4bd4;
L_4a4c04:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[9] << 3))), 8); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (8))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a4bd4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 3))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 4); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[7]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a4bd4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (36))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (36))) + 0), 4); x[2] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (36))) + 4), 4); x[3] = (uint64_t)t; }
  x[11] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[10];
  x[14] = x[9] << 3;
  x[13] = x[11] << 3;
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  if ((fz || fn != fv)) goto L_4a4c90;
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  x[0] = (uint32_t)x[0];
  if ((fz || fn != fv)) goto L_4a4c90;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[4]), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4a4c90;
  x[17] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
  v[1] = lift_fbits(__builtin_fabs(lift_f32(v[0])));
  { double a = lift_f32(v[1]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a4c7c;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)(0xffffffffffffffffULL);
  x[17] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[17]) : (uint64_t)(uint32_t)x[17]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[17]));
L_4a4c7c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (12))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if ((fn == fv)) goto L_4a4d08;
  x[17] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[15]);
  goto L_4a4d14;
L_4a4c90:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (40))), 4); x[0] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[3]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[17] = (uint64_t)r; }
  x[17] = (uint32_t)x[17];
  if ((fz || fn != fv)) goto L_4a4cec;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[16] = (uint64_t)r; }
  x[16] = (uint32_t)x[16];
  if ((fz || fn != fv)) goto L_4a4cec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[4] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[4] + (8))), 4); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4cec;
  x[0] = (uint32_t)((uint32_t)x[3] - (uint32_t)x[2]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
  v[1] = lift_fbits(__builtin_fabs(lift_f32(v[0])));
  { double a = lift_f32(v[1]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a4cd8;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[0]) : (uint64_t)(uint32_t)x[0]);
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[0]));
L_4a4cd8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (12))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[0] = (uint64_t)r; }
  x[0] = (uint32_t)x[0];
  if ((fn == fv)) goto L_4a4d84;
  x[0] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[15]);
  goto L_4a4d90;
L_4a4cec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (28))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_4a4bf8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (32))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[0]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4bf8;
  goto L_4a4e20;
L_4a4d08:;
  if ((fz || fn != fv)) goto L_4a4d48;
  x[16] = (uint32_t)((uint32_t)x[0]);
  x[15] = (uint32_t)((uint32_t)x[1]);
L_4a4d14:;
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[15] = (uint32_t)((uint32_t)x[17] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[16] << 8);
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[17]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (12))), &t, 4); }
L_4a4d48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[14] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (40))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[14] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[14] + (4))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (32))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a4e00;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (32))), &t, 4); }
  goto L_4a4dfc;
L_4a4d84:;
  if ((fz || fn != fv)) goto L_4a4dc4;
  x[16] = (uint32_t)((uint32_t)x[17]);
  x[15] = (uint32_t)((uint32_t)x[1]);
L_4a4d90:;
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[15] = (uint32_t)((uint32_t)x[0] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((uint32_t)x[16] << 8);
  x[15] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[15] : (uint64_t)((uint32_t)x[0]));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[15] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[15] >> 8));
  v[0] = lift_fbits((lift_f32(v[2]) / lift_f32(v[0])));
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[0] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  x[15] = (uint32_t)((uint64_t)(int32_t)__builtin_trunc(lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint32_t)x[15]); memcpy((void *)((x[12] + (8))), &t, 4); }
L_4a4dc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[14] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[15] + (36))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[14] << 0))), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)(x[14]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[13] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (28))), 4); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_4a4e04;
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[12] + (28))), &t, 4); }
L_4a4dfc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (x[11] << 3))), 8); x[12] = (uint64_t)t; }
L_4a4e00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[13] = (uint64_t)t; }
L_4a4e04:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (24))), 4); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4e20;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (20))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4bf8;
L_4a4e20:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4a4bec;
L_4a4e28:;
  x[12] = x[26] + (x[11] << 3);
  { const uint64_t pa_ = (uint64_t)(x[12]);
  { uint64_t t = 0; memcpy(&t, (const void *)((pa_) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((pa_) + 8), 8); x[13] = (uint64_t)t; }
  }
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  { u128 t = 0; memcpy(&t, (const void *)((x[13] + (28))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[13]) + 0), 16); v[1] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[13]) + 16), 16); v[2] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[12] + (28))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[12]) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)((x[12]) + 16), &t, 16); }
  if (!fz) goto L_4a4e28;
  goto L_4a4bec;
L_4a4e50:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[2] = (uint32_t)(0x7fffffffULL);
L_4a4e58:;
  x[11] = 0x8080ULL;
  x[11] = (x[11] & ~0xffff0000ULL) | 0x7e800000ULL;
  x[10] = x[8] + (292);
  x[11] = (x[11] & ~0xffff000000000000ULL) | 0x7fc9000000000000ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[10] + (8))), &t, 8); }
  x[11] = (uint32_t)(0x8080ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0xff800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (328))), &t, 4); }
  x[11] = (uint32_t)(0x8080ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (368))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[10] + (96))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[10] + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[10] + (104))) + 8), &t, 8); }
  x[11] = x[11] | 0x3ULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(x[10]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2e00UL)), 8); x[11] = (uint64_t)t; }
  x[9] = 0ULL;
  v[0] = lift_fbits((float)((int32_t)(uint32_t)x[22]));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[11]), 4); x[11] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0360UL)), 8); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] >> 4);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0x10ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xfULL) | (((uint32_t)x[12] >> 6) & 0xfULL));
  x[11] = (uint32_t)((uint32_t)x[11] | 0x40ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (16))), &t, 4); }
  x[11] = (uint32_t)(0x41c80000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (344))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (32))), &t, 4); }
  x[11] = (uint32_t)(0x42640000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (384))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[10] + (72))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 4); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[13] = (uint32_t)((uint32_t)x[12] + (3));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[11] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[12] >> 2));
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[11]));
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[11] = (uint64_t)t; }
  x[11] = x[11] + (-3);
  goto L_4a4fa4;
L_4a4f14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b8UL)), 8); x[12] = (uint64_t)t; }
  x[16] = (uint32_t)(0xa00ULL);
  { int32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac00f0UL)), 8); x[14] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (80))) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (80))) + 16), 16); v[2] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (112))), 8); x[15] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (64))), 16); v[3] = (u128)t; }
  x[0] = x[14];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c68UL)), 8); x[17] = (uint64_t)t; }
  x[13] = x[11] << 3;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)((x[14] + (112))), &t, 8); }
  { u128 t = (u128)(v[4]); memcpy((void *)(((x[14] + (80))) + 0), &t, 16); }
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (80))) + 16), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)((x[14] + (64))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (32))) + 0), 16); v[2] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (32))) + 16), 16); v[3] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 0), 16); v[4] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 16), 16); v[5] = (u128)t; }
  x[12] = x[17] + x[12] * x[16];
  { u128 t = (u128)(v[2]); memcpy((void *)(((x[14] + (32))) + 0), &t, 16); }
  { u128 t = (u128)(v[3]); memcpy((void *)(((x[14] + (32))) + 16), &t, 16); }
  { u128 t = (u128)(v[4]); memcpy((void *)((x[14]) + 0), &t, 16); }
  { u128 t = (u128)(v[5]); memcpy((void *)((x[14]) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 0))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[16] = (uint64_t)t; }
  x[15] = (x[15] & ~0x3ULL) | ((x[16] >> 0) & 0x3ULL);
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[13] << 0))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[16] = (uint64_t)t; }
  x[14] = (x[14] & ~0x3ULL) | ((x[15] >> 0) & 0x3ULL);
  x[15] = x[16] + (120);
  { uint64_t t = (uint64_t)(x[14]); memcpy((void *)((x[12] + (x[13] << 0))), &t, 8); }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[0]), &t, 8); }
L_4a4f98:;
  x[9] = x[9] + (8);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x20ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a54f0;
L_4a4fa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0768UL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (x[9] << 0))), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[2]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_4a54f0;
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (20))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (20))) + 4), 4); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[13]);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[2] = lift_fbits(__builtin_fabs(lift_f32(v[3])));
  { double a = lift_f32(v[2]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a4fe4;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(0xffffffffffffffffULL);
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[15]) : (uint64_t)(uint32_t)x[15]);
  v[3] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
L_4a4fe4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (36))), 4); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfde0UL)), 8); x[16] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0768UL)), 8); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[15] = (uint32_t)x[15];
  v[2] = (u128)(uint64_t)(0ULL);
  x[0] = (uint32_t)(0x3b800000ULL);
  if ((fz || fn != fv)) goto L_4a501c;
  v[2] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[15] = (uint32_t)(0x43800000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[15]);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
L_4a501c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (40))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_4a5034;
  x[12] = (uint32_t)(0x43800000ULL);
  v[3] = (u128)(uint64_t)((uint32_t)x[12]);
  goto L_4a504c;
L_4a5034:;
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[12] = (uint32_t)(0x43800000ULL);
  v[5] = (u128)(uint64_t)((uint32_t)x[12]);
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[4]) / lift_f32(v[3])));
L_4a504c:;
  x[12] = (uint32_t)(0x42000000ULL);
  v[4] = (u128)(uint64_t)((uint32_t)x[12]);
  v[5] = lift_fbits((lift_f32(v[2]) * lift_f32(v[4])));
  v[6] = (u128)(uint64_t)((uint32_t)x[0]);
  x[12] = (uint32_t)(0x43200000ULL);
  v[4] = lift_fbits((lift_f32(v[3]) * lift_f32(v[4])));
  v[7] = (u128)(uint64_t)((uint32_t)x[12]);
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[6])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[7])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (320))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (340))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (360))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (380))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_4a5110;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[16]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[9] << 0))), 8); x[15] = (uint64_t)t; }
  v[5] = (u128)(uint64_t)((uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (48))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (56))), 4); x[17] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[15] + (8))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[15] + (8))) + 4), 4); x[14] = (uint64_t)t; }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[17] - (uint32_t)x[16]);
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[16]));
  x[16] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[14]);
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[6] = lift_dbits((double)((int32_t)(uint32_t)x[16]));
  v[6] = lift_dbits(__builtin_fabs(lift_f64(v[6])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  { double a = lift_f64(v[6]), b = lift_f64(v[11]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[3] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[2] = lift_fbits((lift_f32(v[5]) + lift_f32(v[4])));
  if (!fn) goto L_4a5228;
  x[14] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[4] = (u128)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[14] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[4] = lift_fbits((lift_f32(v[5]) - lift_f32(v[4])));
  if ((uint32_t)x[13] == 0) goto L_4a5370;
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[13])));
  v[6] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  goto L_4a537c;
L_4a5110:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[9] << 0))), 8); x[14] = (uint64_t)t; }
  v[5] = (u128)(uint64_t)((uint32_t)x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (20))) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (20))) + 4), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (8))) + 0), 4); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[14] + (8))) + 4), 4); x[13] = (uint64_t)t; }
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  x[15] = (uint32_t)((uint32_t)x[16] - (uint32_t)x[15]);
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[15] = (uint64_t)r; }
  x[15] = (uint32_t)x[15];
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[5])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  x[15] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[15]) : (uint64_t)(uint32_t)x[15]);
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[4])));
  v[4] = lift_fbits((lift_f32(v[3]) + lift_f32(v[4])));
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[3] = lift_fbits((lift_f32(v[2]) * lift_f32(v[5])));
  v[2] = lift_fbits((lift_f32(v[4]) * lift_f32(v[5])));
  if ((fz || fn != fv)) goto L_4a5324;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14]) + 0), 4); x[15] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14]) + 4), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[15]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
  v[5] = lift_fbits(__builtin_fabs(lift_f32(v[4])));
  { double a = lift_f32(v[5]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a5184;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(0xffffffffffffffffULL);
  x[14] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[14]) : (uint64_t)(uint32_t)x[14]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[14]));
L_4a5184:;
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  x[14] = (uint32_t)(0x43800000ULL);
  x[12] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[12]);
  v[5] = (u128)(uint64_t)((uint32_t)x[14]);
  x[13] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[7] = lift_fbits((lift_f32(v[3]) * lift_f32(v[5])));
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[17] = (u128)(uint64_t)((uint32_t)x[0]);
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[2]) * lift_f32(v[5])));
  v[7] = lift_fbits((lift_f32(v[7]) - lift_f32(v[16])));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[16])));
  v[7] = lift_fbits((lift_f32(v[7]) / lift_f32(v[4])));
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[4] = lift_fbits((lift_f32(v[5]) / lift_f32(v[4])));
  v[5] = lift_fbits((lift_f32(v[7]) * lift_f32(v[16])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[16])));
  { double a = lift_f32(v[5]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[6])));
  if (!fn) goto L_4a51ec;
  { double a = lift_f32(v[4]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fn) goto L_4a4f98;
L_4a51ec:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[7] = (u128)t; }
  v[6] = (u128)(uint64_t)((uint32_t)x[0]);
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[6])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[15])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[7])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[6])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[6] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[15])));
  v[7] = lift_fbits((lift_f32(v[5]) + lift_f32(v[13])));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[6])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  v[6] = lift_fbits((lift_f32(v[4]) + lift_f32(v[13])));
  goto L_4a53b0;
L_4a5228:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15]) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15]) + 4), 4); x[15] = (uint64_t)t; }
  x[15] = (uint32_t)((uint32_t)x[15] - (uint32_t)x[13]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
  v[5] = lift_fbits(__builtin_fabs(lift_f32(v[4])));
  { double a = lift_f32(v[5]), b = lift_f32(v[10]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_4a5250;
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)(0xffffffffffffffffULL);
  x[15] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[15]) : (uint64_t)(uint32_t)x[15]);
  v[4] = lift_fbits((float)((int32_t)(uint32_t)x[15]));
L_4a5250:;
  x[15] = (uint32_t)(0x43800000ULL);
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[6] = (u128)(uint64_t)((uint32_t)x[15]);
  x[12] = (uint32_t)((uint32_t)x[14] - (uint32_t)x[12]);
  v[7] = lift_fbits((lift_f32(v[3]) * lift_f32(v[6])));
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[7] = lift_fbits((lift_f32(v[7]) - lift_f32(v[16])));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[6])));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[18] = (u128)t; }
  v[7] = lift_fbits((lift_f32(v[7]) / lift_f32(v[4])));
  v[16] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[16])));
  v[17] = (u128)(uint64_t)((uint32_t)x[0]);
  v[5] = lift_fbits((lift_f32(v[7]) + lift_f32(v[5])));
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[17])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[18])));
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[10])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[1] + (x[9] << 0))), 8); x[12] = (uint64_t)t; }
  v[16] = lift_fbits((lift_f32(v[2]) * lift_f32(v[6])));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); v[7] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (8))) + 0), 4); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(((x[12] + (8))) + 4), 4); x[12] = (uint64_t)t; }
  v[7] = lift_fbits((float)((int32_t)(uint64_t)(v[7] & 0xffffffffULL)));
  x[12] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[13]);
  v[18] = lift_fbits((float)((int32_t)(uint32_t)x[13]));
  x[13] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[7] = lift_fbits((lift_f32(v[16]) - lift_f32(v[7])));
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  v[6] = lift_fbits((lift_f32(v[7]) * lift_f32(v[6])));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  v[4] = lift_fbits((lift_f32(v[6]) / lift_f32(v[4])));
  v[6] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[7] = (u128)t; }
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[6])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[18])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[17])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[7])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[10])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (274))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_4a5394;
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[13])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[13])));
  v[7] = lift_fbits((lift_f32(v[5]) + lift_f32(v[0])));
  v[6] = lift_fbits((lift_f32(v[4]) + lift_f32(v[0])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  goto L_4a53ac;
L_4a5324:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (16))), 4); v[4] = (u128)t; }
  v[4] = lift_fbits((float)((int32_t)(uint64_t)(v[4] & 0xffffffffULL)));
  { double a = lift_f32(v[1]), b = lift_f32(v[4]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((!fz && fn == fv)) goto L_4a4f98;
  x[13] = (uint32_t)((uint32_t)x[12] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (28))), 4); v[4] = (u128)t; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 8));
  x[12] = (uint32_t)((uint32_t)x[12] + (-4));
  v[5] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[6] = lift_fbits((lift_f32(v[5]) - lift_f32(v[4])));
  v[4] = (u128)(uint64_t)(0x40c00000ULL);
  v[4] = lift_fbits((lift_f32(v[6]) + lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (336))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  goto L_4a5388;
L_4a5370:;
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  v[6] = lift_fbits((lift_f32(v[4]) - lift_f32(v[0])));
L_4a537c:;
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (336))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
L_4a5388:;
  v[5] = v[4];
  v[7] = v[6];
  goto L_4a53b4;
L_4a5394:;
  v[5] = lift_fbits((lift_f32(v[5]) + lift_f32(v[12])));
  v[4] = lift_fbits((lift_f32(v[4]) + lift_f32(v[12])));
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  v[7] = lift_fbits((lift_f32(v[5]) - lift_f32(v[0])));
  v[6] = lift_fbits((lift_f32(v[4]) - lift_f32(v[0])));
L_4a53ac:;
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
L_4a53b0:;
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (336))), &t, 4); }
L_4a53b4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (24))), 4); v[16] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[16])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[8] + (352))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[8] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (24))), 4); v[16] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[16])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (372))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (332))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 1) & 1) == 0) goto L_4a5408;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (172))), 4); v[16] = (u128)t; }
  v[17] = (u128)(uint64_t)((uint32_t)x[0]);
  v[16] = lift_fbits((lift_f32(v[16]) * lift_f32(v[17])));
  v[7] = lift_fbits((lift_f32(v[7]) + lift_f32(v[16])));
  v[6] = lift_fbits((lift_f32(v[16]) + lift_f32(v[6])));
  v[5] = lift_fbits((lift_f32(v[16]) + lift_f32(v[5])));
  v[4] = lift_fbits((lift_f32(v[16]) + lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[7] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[6] & 0xffffffffULL)); memcpy((void *)((x[8] + (336))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[5] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[4] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
L_4a5408:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[16] = (u128)t; }
  x[12] = (uint32_t)(0x47800000ULL);
  v[17] = (u128)(uint64_t)((uint32_t)x[12]);
  { double a = lift_f32(v[16]), b = lift_f32(v[17]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (fz) goto L_4a4f14;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (245))), 1); x[12] = (uint64_t)t; }
  if ((((uint32_t)x[12] >> 7) & 1) != 0) goto L_4a4f14;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5220UL)), 8); x[12] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[12]), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2518UL)), 8); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[12] + 1) : (uint64_t)(uint32_t)x[12]);
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 1));
  { uint32_t t = 0; memcpy(&t, (const void *)(x[13]), 4); v[17] = (u128)t; }
  x[13] = (uint32_t)(0x47800000ULL);
  v[19] = lift_fbits((float)((int32_t)(uint32_t)x[12]));
  v[18] = (u128)(uint64_t)((uint32_t)x[13]);
  v[3] = lift_fbits((lift_f32(v[3]) - lift_f32(v[19])));
  v[3] = lift_fbits((lift_f32(v[3]) * lift_f32(v[18])));
  v[3] = lift_fbits((lift_f32(v[3]) / lift_f32(v[16])));
  v[3] = lift_fbits((lift_f32(v[3]) + lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[8] + (352))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[3] & 0xffffffffULL)); memcpy((void *)((x[8] + (312))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[3] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[19])));
  v[2] = lift_fbits((lift_f32(v[2]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[2]) / lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) + lift_f32(v[19])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (372))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (332))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[2] = (u128)t; }
  v[3] = lift_fbits((lift_f32(v[17]) + lift_f32(v[14])));
  v[7] = lift_fbits((lift_f32(v[7]) - lift_f32(v[3])));
  v[7] = lift_fbits((lift_f32(v[7]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[7]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (316))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[2] = (u128)t; }
  v[6] = lift_fbits((lift_f32(v[6]) - lift_f32(v[3])));
  v[6] = lift_fbits((lift_f32(v[6]) * lift_f32(v[18])));
  v[5] = lift_fbits((lift_f32(v[5]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[6]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (336))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[2] = (u128)t; }
  v[5] = lift_fbits((lift_f32(v[5]) * lift_f32(v[18])));
  v[4] = lift_fbits((lift_f32(v[4]) - lift_f32(v[3])));
  v[4] = lift_fbits((lift_f32(v[4]) * lift_f32(v[18])));
  v[2] = lift_fbits((lift_f32(v[5]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (356))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[5] + (48))), 4); v[2] = (u128)t; }
  v[2] = lift_fbits((lift_f32(v[4]) / lift_f32(v[2])));
  v[2] = lift_fbits((lift_f32(v[3]) + lift_f32(v[2])));
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[8] + (376))), &t, 4); }
  goto L_4a4f14;
L_4a54f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac45c0UL)), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x4000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x80000ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2158UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] & 0x4ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)(0x8ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) {
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  } else { fn = 0; fz = 1; fc = 0; fv = 0; }
  x[8] = (uint32_t)(0x3aULL);
  x[8] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[11]);
  x[8] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL));
  if ((uint32_t)x[10] != 0) goto L_4a4100;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (244))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[10] = x[10] + (x[12] << 3);
  x[10] = x[10] + (8);
  if ((((uint32_t)x[11] >> 12) & 1) != 0) goto L_4a5554;
  goto L_4a5564;
L_4a5550:;
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[19] + (208))), &t, 8); }
L_4a5554:;
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4a4100;
  if ((((uint32_t)x[11] >> 12) & 1) != 0) goto L_4a5554;
L_4a5564:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[6] + (3))), 1); x[12] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_4a5578;
  x[12] = (uint32_t)((uint32_t)x[12] << 4);
  x[12] = (uint32_t)(((uint32_t)x[13]) ? ((uint32_t)x[12] / (uint32_t)x[13]) : 0);
L_4a5578:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (261))), 1); x[13] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[12] : (uint64_t)(0ULL + 1));
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  x[14] = (uint32_t)((uint32_t)x[13] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (261))), &t, 1); }
  if (!fc) goto L_4a5554;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 1); x[13] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (261))), &t, 1); }
  if ((((uint32_t)x[11] >> 29) & 1) != 0) goto L_4a55dc;
  x[12] = (uint32_t)((uint32_t)x[13] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (260))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(((uint64_t)(uint8_t)(uint32_t)x[12] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4a5664;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) != 0) goto L_4a55f4;
L_4a55c0:;
  if ((((uint32_t)x[13] >> 2) & 1) != 0) goto L_4a5618;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 1); x[12] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1000ULL);
  x[13] = (uint32_t)(((uint32_t)x[13] & ~0xffff0000ULL) | 0x8000000ULL);
  x[11] = (uint32_t)((uint32_t)x[11] | (uint32_t)x[13]);
  x[12] = (uint32_t)((uint32_t)x[12] + (-1));
  goto L_4a5610;
L_4a55dc:;
  x[12] = (uint32_t)((uint32_t)x[13] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (260))), &t, 1); }
  if ((uint32_t)x[13] != 0) goto L_4a5664;
  x[12] = (uint32_t)(0xffULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 1); x[13] = (uint64_t)t; }
  if ((((uint32_t)x[13] >> 0) & 1) == 0) goto L_4a55c0;
L_4a55f4:;
  if ((((uint32_t)x[13] >> 1) & 1) == 0) goto L_4a5654;
  if ((((uint32_t)x[11] >> 29) & 1) != 0) goto L_4a5650;
  x[12] = (uint32_t)((uint32_t)x[12] + (-2));
  x[13] = (uint32_t)((uint32_t)x[12] & 0xffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0xfdULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x20000000ULL);
  x[12] = (uint32_t)(((fc && !fz)) ? (uint64_t)0ULL : (uint64_t)((uint32_t)x[12]));
L_4a5610:;
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (260))), &t, 1); }
  goto L_4a5660;
L_4a5618:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 2); x[12] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 1); }
  if ((uint32_t)x[12] == 0) goto L_4a5664;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[13] = (uint64_t)t; }
  if (x[13] == 0) goto L_4a5648;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (7))), 1); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (6))), 2); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_4a5648;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_4a5698;
L_4a5648:;
  x[12] = (uint32_t)(0ULL);
  goto L_4a5664;
L_4a5650:;
  x[11] = (uint32_t)((uint32_t)x[11] & 0xdfffffffULL);
L_4a5654:;
  x[12] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 1); }
  x[11] = (uint32_t)((uint32_t)x[11] | 0x8000000ULL);
L_4a5660:;
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (244))), &t, 4); }
L_4a5664:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[13] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (259))), 1); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = x[13] + (x[14] << 3);
  { int32_t t = 0; memcpy(&t, (const void *)((x[14] + (8))), 4); x[14] = (uint64_t)(int64_t)t; }
  x[13] = x[13] + x[14];
  if (fz) goto L_4a5550;
  x[12] = (uint32_t)((uint32_t)x[12] & 0xffULL);
L_4a5684:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[14] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  x[12] = (uint32_t)x[12];
  x[13] = x[13] + x[14];
  if (!fz) goto L_4a5684;
  goto L_4a5550;
L_4a5698:;
  x[15] = x[13] + (x[14] << 3);
  { int32_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 4); x[15] = (uint64_t)(int64_t)t; }
  x[16] = (uint32_t)(0xefffULL);
  x[16] = (uint32_t)(((uint32_t)x[16] & ~0xffff0000ULL) | 0xd7ff0000ULL);
  x[12] = (uint32_t)(0ULL);
  x[13] = x[13] + x[15];
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[16]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (260))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[14]); memcpy((void *)((x[19] + (259))), &t, 1); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((x[19] + (208))), &t, 8); }
  goto L_4a5660;
L_4a56c4:;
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
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[27] = (uint64_t)t; }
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4a4088(0x4a4088UL, (void *)&asm_4a4088);
