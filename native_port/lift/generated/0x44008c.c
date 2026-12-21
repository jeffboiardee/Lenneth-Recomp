#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN10CMenuTitle6ActionEv @ 0x34008c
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

static lift_x01 asm_34008c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (96))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3400e4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3400e4:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x32309cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase19getOpeningMovieFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_34014c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_340184;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_340204;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_340770;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7eb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRIMovieManager_isPreparingMovie
  if ((uint32_t)x[0] != 0) goto L_340770;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7d04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRIMovieManager_playMovie
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_34013c;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_34013c:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322b60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18setBackGroundOrderEj
  goto L_340770;
L_34014c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326be0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11basicActionEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3403a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340320;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34032c;
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_340338;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ef894UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14AndroidManager12appTerminateEv
  goto L_340338;
L_340184:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df480UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_GameManager15setGameViewModeE12GameViewMode
  x[20] = (uint32_t)(0x1ULL);
  x[2] = x[19] + (376);
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (360))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f775cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CPKManager_loadFileID
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (368))), &t, 4); }
  x[1] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (376))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2450UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0da8UL)), 8); x[9] = (uint64_t)t; }
  v[2] = (u128)(uint64_t)(0xbf800000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); v[0] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[9]), 4); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x44340000ULL);
  x[3] = (uint32_t)(0x11ULL);
  v[1] = lift_fbits((lift_f32(v[1]) + lift_f32(v[2])));
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[2] = (uint64_t)t; }
  x[8] = (uint32_t)(0x44a00000ULL);
  x[3] = (uint32_t)(((uint32_t)x[3] & ~0xffff0000ULL) | 0x20000ULL);
  v[2] = (u128)(uint64_t)((uint32_t)x[8]);
  v[3] = (u128)(uint64_t)((uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7b54UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _Z24Lib_CRIMovieManager_initPKviffffPvi
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7c98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRIMovieManager_prepareMovie
  { uint32_t t = (uint32_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (364))), &t, 4); }
  goto L_340770;
L_340204:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7e48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRIMovieManager_isplayMovie
  if ((uint32_t)x[0] == 0) goto L_340260;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f68UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_340254;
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
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[20]), &t, 8); }
L_340254:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee9a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor9IsReleaseEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_340770;
L_340260:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_340770;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (376))), 8); x[0] = (uint64_t)t; }
  free((void *)x[0]);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (376))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (368))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f7c2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // Lib_CRIMovieManager_release
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (364))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3402a0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3402a0:;
  x[1] = (uint32_t)(0xffULL);
  x[2] = (uint32_t)(0xffULL);
  x[3] = (uint32_t)(0xffULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322b28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase18setBackGroundColorEiii
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df480UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_GameManager15setGameViewModeE12GameViewMode
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (328))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0x3f800000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7548UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetAlphaEf
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33fb7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10CMenuTitle13enableControlEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3402f0;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_3402f0:;
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323090UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase19setOpeningMovieFlagEb
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cab6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13FrameWallNode11getInstanceEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cbb88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13FrameWallNode13getIsSideFuncEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_340770;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cab6cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13FrameWallNode11getInstanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (352))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_340770;
L_340320:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3407e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10CMenuTitle7controlEv
  goto L_3403a0;
L_34032c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
L_340338:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3403a0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_34035c;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_34035c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_34037c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_34037c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
L_3403a0:;
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (104))), 16); v[0] = (u128)t; }
  x[24] = 0ULL;
  x[25] = sp;
  { u128 t = (u128)(v[0]); memcpy((void *)(sp), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[8] = (uint64_t)t; }
  x[26] = (uint32_t)(0x1ULL);
  x[27] = (uint32_t)(0x100ULL);
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (16))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (144))), 16); v[0] = (u128)t; }
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[0] = t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (24))), &t, 16); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (160))), 16); v[0] = (u128)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (56))), &t, 8); }
  { u128 t = 0; memcpy(&t, (const void *)((x[19] + (120))), 16); v[0] = (u128)t; }
  { u128 t = (v[0] >> 64) | (v[0] << 64); v[0] = t; }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (64))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[24] << 3))), 8); x[20] = (uint64_t)t; }
  x[28] = (uint64_t)&LIFT_DATA_AT(0x8e2bb0UL);
  if (x[20] != 0) goto L_340430;
  goto L_34041c;
L_340400:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (136))), &t, 8); }
L_340404:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33fb7cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10CMenuTitle13enableControlEb
L_340410:;
  x[1] = (uint32_t)(0xffffffffffffffffULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326de4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase15SetActiveWindowEi
L_34041c:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_340598;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[25] + (x[24] << 3))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_34041c;
L_340430:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_34046c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (352))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_340468;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33fc40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10CMenuTitle11reCheckModeEv
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (354))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[27]); memcpy((void *)((x[19] + (352))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_34046c;
L_340468:;
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((x[19] + (384))), &t, 1); }
L_34046c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if ((fn != fv)) goto L_34041c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (92))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_34041c;
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_340410;
  x[8] = x[24] & 0xffffffffULL;
  x[9] = 0x340410ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[28] + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  switch (x[9]) { case 0x340410ULL: goto L_340410; case 0x3404a0ULL: goto L_3404a0; case 0x3404bcULL: goto L_3404bc; case 0x3404d4ULL: goto L_3404d4; case 0x3404f0ULL: goto L_3404f0; case 0x34050cULL: goto L_34050c; case 0x340528ULL: goto L_340528; case 0x340544ULL: goto L_340544; case 0x340560ULL: goto L_340560; case 0x34057cULL: goto L_34057c; default: abort(); }  // jump table
L_3404a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3404b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3404b4:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 8); }
  goto L_340404;
L_3404bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340400;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  goto L_340400;
L_3404d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3404e8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_3404e8:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (160))), &t, 8); }
  goto L_340404;
L_3404f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340504;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_340504:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (112))), &t, 8); }
  goto L_340404;
L_34050c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340520;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_340520:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (168))), &t, 8); }
  goto L_340404;
L_340528:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_34053c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_34053c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (128))), &t, 8); }
  goto L_340404;
L_340544:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340558;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_340558:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (152))), &t, 8); }
  goto L_340404;
L_340560:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340574;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_340574:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (144))), &t, 8); }
  goto L_340404;
L_34057c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_340590;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_340590:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (120))), &t, 8); }
  goto L_340404;
L_340598:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x41f00000ULL);
  if ((uint32_t)x[8] == 0) goto L_3405c8;
  v[2] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  x[8] = (uint32_t)(0xd70aULL);
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c230000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  goto L_3405ec;
L_3405c8:;
  v[2] = (u128)(uint64_t)(0ULL);
  x[8] = (uint32_t)(0xd70aULL);
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[0])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0xbc230000ULL);
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  v[3] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[3])));
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
L_3405ec:;
  { double a = lift_f32(v[0]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (276))), &t, 4); }
  if ((!fz && fn == fv)) goto L_340608;
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  v[8] = (u128)(uint64_t)(0ULL);
  if (fn) goto L_340608;
  v[8] = v[0];
L_340608:;
  { uint32_t t = (uint32_t)((uint64_t)(v[8] & 0xffffffffULL)); memcpy((void *)((x[19] + (276))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_340628;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_340628:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase20getIsEndTitleEndFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_3406fc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (353))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3406b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (356))), 4); v[0] = (u128)t; }
  v[8] = (u128)(uint64_t)(0x3f800000ULL);
  v[1] = (u128)(uint64_t)(0x41200000ULL);
  x[8] = (uint32_t)(0xd70aULL);
  v[2] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  v[1] = lift_fbits((lift_f32(v[2]) / lift_f32(v[1])));
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3c230000ULL);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  v[0] = lift_fbits((lift_f32(v[0]) + lift_f32(v[1])));
  { double a = lift_f32(v[0]), b = lift_f32(v[8]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (356))), &t, 4); }
  if ((fz || fn != fv)) goto L_340680;
  x[8] = (uint32_t)(0x3f800000ULL);
  v[0] = v[8];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (356))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (353))), &t, 1); }
L_340680:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (354))), 1); x[24] = (uint64_t)t; }
  if (x[20] != 0) goto L_3406a4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (356))), 4); v[0] = (u128)t; }
L_3406a4:;
  v[1] = lift_fbits((lift_f32(v[8]) - lift_f32(v[0])));
  { uint32_t a = (uint32_t)((uint32_t)x[24]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  v[0] = lift_fbits((fz) ? lift_f32(v[1]) : lift_f32(v[0]));
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x322914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase27changeCommonBackScreenAlphaEf
L_3406b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 4); x[24] = (uint64_t)t; }
  if (x[20] != 0) goto L_3406d8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_3406d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[24]); memcpy((void *)((x[8] + (108))), &t, 4); }
L_3406fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_340718;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_340718:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3230d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK11CVPDataBase13getPrologFlagEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_340770;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3aa100UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN18LiteDrawScreenFill4drawEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_340748;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_340748:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (108))), &t, 4); }
L_340770:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3407a4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); v[8] = (u128)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_3407a4:;
  abort();
  goto L_3407cc;
L_3407cc:;
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CMenuTitle_Action(CMenuTitle *self)
{
  asm_34008c((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_34008c(0x34008cUL, (void *)&asm_34008c);
