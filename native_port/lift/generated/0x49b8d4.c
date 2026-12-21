#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13CMenuCampMain11changeSceneENS_11SCENE_STATEES0_ @ 0x39b8d4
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

static lift_x01 asm_39b8d4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[2]);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  { int32_t t = 0; memcpy(&t, (const void *)((x[0] + (288))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_39baa0;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (252))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_39bad8;
L_39b924:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_39b948;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_39b948:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322e3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase19setShowCampDotCharaEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3619f8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getNowPriodEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (24);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x39d9c8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_39d9c8
  x[0] = sp;
  x[1] = sp + (24);
  x[24] = sp;
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[24] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_39b9b4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_39b9b4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 8); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3619a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getPriodMaxEv
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = sp + (24);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x39d9c8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_39d9c8
  x[0] = sp;
  x[1] = sp + (24);
  x[24] = sp;
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[24] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_39ba14;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_39ba14:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 4); x[1] = (uint64_t)t; }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326de4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase15SetActiveWindowEi
  x[24] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[19] + (440))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_39ba4c;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_39ba4c:;
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((x[21] + (54))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_39ba6c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_39ba6c:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323074UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase20getGoTitleInCampFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_39bb1c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_39ba90;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_39ba90:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_39bb6c;
  goto L_39bfdc;
L_39baa0:;
  x[9] = x[19] + (x[8] << 2);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (240))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_39bac4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_39b924;
  goto L_39bad8;
L_39bac4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[9] + (248))), &t, 4); }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_39b924;
L_39bad8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[9] = (uint64_t)t; }
  x[8] = x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (8)), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (8);
  if ((uint32_t)x[10] == 0) goto L_39bb7c;
  x[8] = x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (24)), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (24);
  if ((uint32_t)x[10] == 0) goto L_39bb84;
  x[8] = x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (40)), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (40);
  if ((uint32_t)x[10] == 0) goto L_39bb8c;
  x[8] = x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8] + (56)), 1); x[10] = (uint64_t)t; }
  x[8] = x[8] + (56);
  if ((uint32_t)x[10] == 0) goto L_39bb94;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (72)), 1); x[8] = (uint64_t)t; }
  x[9] = x[9] + (72);
  if ((uint32_t)x[8] == 0) goto L_39bb9c;
  x[21] = (uint32_t)(0ULL);
  goto L_39bbac;
L_39bb1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_39bb40;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_39bb40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0xcULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_39bfdc;
L_39bb6c:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39c598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain19changeMainSceneShowEb
  goto L_39bfdc;
L_39bb7c:;
  x[21] = (uint32_t)(0ULL);
  goto L_39bba4;
L_39bb84:;
  x[21] = (uint32_t)(0x1ULL);
  goto L_39bba4;
L_39bb8c:;
  x[21] = (uint32_t)(0x2ULL);
  goto L_39bba4;
L_39bb94:;
  x[21] = (uint32_t)(0x3ULL);
  goto L_39bba4;
L_39bb9c:;
  x[21] = (uint32_t)(0x4ULL);
  x[8] = x[9];
L_39bba4:;
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 1); }
L_39bbac:;
  x[8] = (uint32_t)((uint32_t)x[1] + (-2));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x22ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_39bf30;
  x[10] = 0x39bbd0ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e4ec3UL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e4ec3UL);
  switch (x[10]) { case 0x39bbd0ULL: goto L_39bbd0; case 0x39bbf0ULL: goto L_39bbf0; case 0x39bc0cULL: goto L_39bc0c; case 0x39bc28ULL: goto L_39bc28; case 0x39bc44ULL: goto L_39bc44; case 0x39bc6cULL: goto L_39bc6c; case 0x39bc88ULL: goto L_39bc88; case 0x39bca4ULL: goto L_39bca4; case 0x39bcc0ULL: goto L_39bcc0; case 0x39bcdcULL: goto L_39bcdc; case 0x39bcf8ULL: goto L_39bcf8; case 0x39bd14ULL: goto L_39bd14; case 0x39bd30ULL: goto L_39bd30; case 0x39bd4cULL: goto L_39bd4c; case 0x39bd68ULL: goto L_39bd68; case 0x39bd84ULL: goto L_39bd84; case 0x39bda0ULL: goto L_39bda0; case 0x39bdbcULL: goto L_39bdbc; case 0x39bdd8ULL: goto L_39bdd8; case 0x39bdf4ULL: goto L_39bdf4; case 0x39be10ULL: goto L_39be10; case 0x39be2cULL: goto L_39be2c; case 0x39be48ULL: goto L_39be48; case 0x39be64ULL: goto L_39be64; case 0x39be80ULL: goto L_39be80; case 0x39be9cULL: goto L_39be9c; case 0x39beb8ULL: goto L_39beb8; case 0x39bed4ULL: goto L_39bed4; case 0x39bef0ULL: goto L_39bef0; case 0x39bf0cULL: goto L_39bf0c; case 0x39bf30ULL: goto L_39bf30; default: abort(); }  // jump table
L_39bbd0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_39bbe8;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_39bbe8:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  goto L_39bfdc;
L_39bbf0:;
  x[0] = (uint32_t)(0xf8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x38e5f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN30CMenuCampCharaStateSkillChangeC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bc0c:;
  x[0] = (uint32_t)(0x148ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x370d64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampItemUseWhoC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bc28:;
  x[0] = (uint32_t)(0x1f0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39fd7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampItemAtomicC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bc44:;
  x[0] = (uint32_t)(0x88ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x38d75cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampRestC1EP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[8] = (uint64_t)t; }
  x[9] = x[21] << 4;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 8); }
  goto L_39bf48;
L_39bc6c:;
  x[0] = (uint32_t)(0xa8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x369018UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampDataC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bc88:;
  x[0] = (uint32_t)(0x80ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39194cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN17CMenuCampDataSaveC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bca4:;
  x[0] = (uint32_t)(0x80ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3708d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN17CMenuCampDataLoadC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bcc0:;
  x[0] = (uint32_t)(0xe8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x38f5d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN30CMenuCampCharaStateSkillSelectC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bcdc:;
  x[0] = (uint32_t)(0xf8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36774cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateSkillAutoC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bcf8:;
  x[0] = (uint32_t)(0x130ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x365e20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN23CMenuCampCharaStateCapaC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bd14:;
  x[0] = (uint32_t)(0x200ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3955f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN22CMenuCampCharaStateAbiC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bd30:;
  x[0] = (uint32_t)(0x120ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x38689cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN27CMenuCampCharaStateAbiMagicC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bd4c:;
  x[0] = (uint32_t)(0x208ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37dd30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN22CMenuCampCharaStateExpC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bd68:;
  x[0] = (uint32_t)(0xe0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x383d7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampItemC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bd84:;
  x[0] = (uint32_t)(0x1c0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x397480UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN16CMenuCampItemUseC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bda0:;
  x[0] = (uint32_t)(0x148ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36bae4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN25CMenuCampItemUseWhoChangeC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bdbc:;
  x[0] = (uint32_t)(0x1e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36979cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15CMenuCampItemMpC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bdd8:;
  x[0] = (uint32_t)(0x238ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3899dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampItemCreateC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bdf4:;
  x[0] = (uint32_t)(0x158ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x38fd74UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN14CMenuCampPartyC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be10:;
  x[0] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37b750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20CMenuCampPartyChangeC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be2c:;
  x[0] = (uint32_t)(0xf8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x379400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuCampGodC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be48:;
  x[0] = (uint32_t)(0x90ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39539cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15CMenuCampOptionC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be64:;
  x[0] = (uint32_t)(0xd0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x391b48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN18CMenuCampCharaListC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be80:;
  x[0] = (uint32_t)(0x1b0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36c680UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampCharaStateC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39be9c:;
  x[0] = (uint32_t)(0x1a8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3843f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN24CMenuCampCharaStateSkillC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39beb8:;
  x[0] = (uint32_t)(0xe8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4a8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateAbiAttackC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bed4:;
  x[0] = (uint32_t)(0x110ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39dc38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN27CMenuCampCharaStateSkillGetC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bef0:;
  x[0] = (uint32_t)(0x1a8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x393554UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN22CMenuCampCharaStateEquC1EP13CMenuCampMainP19CampDataBaseManager
  goto L_39bf24;
L_39bf0c:;
  x[0] = (uint32_t)(0x170ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x381cf4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateEquChangeC1EP13CMenuCampMainP19CampDataBaseManager
L_39bf24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[8] = (uint64_t)t; }
  x[9] = x[21] << 4;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 8); }
L_39bf30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (441))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_39bf48;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (441))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39c598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain19changeMainSceneShowEb
L_39bf48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (440))), &t, 1); }
  x[8] = x[21] << 4;
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (80))), 4); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[9] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_39bf78;
  x[10] = (uint32_t)(0x6666ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (80))), &t, 4); }
L_39bf78:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[9] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[8] << 0))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326de4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase15SetActiveWindowEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_39bfb8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_39bfb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (113))), &t, 1); }
L_39bfdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_39c008;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[25] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_39c008:;
  abort();
  goto L_39c084;
L_39c084:;
  x[19] = x[0];
  x[0] = x[20];
  goto L_39c0b8;
L_39c0b8:;
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CMenuCampMain_changeScene(CMenuCampMain *self,int param_2,int param_3)
{
  asm_39b8d4((uint64_t)(uintptr_t)self, (uint64_t)param_2, (uint64_t)param_3, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_39b8d4(0x39b8d4UL, (void *)&asm_39b8d4);
