#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN23CMenuCampCharaStateCapa12UpdateStringEb @ 0x366614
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

static lift_x01 asm_366614(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-432);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (336))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (336))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  x[29] = sp + (416);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-96))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((sp + (28))), &t, 4); }
  if ((((uint32_t)x[1] >> 0) & 1) == 0) goto L_36666c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4a88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule14forceScrollTopEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule15resetButtonListEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b472cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule14resetScrollValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule22resetScrollAutoMoveValEv
L_36666c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_36682c;
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[9] << ((uint32_t)x[8] & 31));
  x[9] = (uint32_t)(0x6ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2000000ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_36682c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[20] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d808UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaNameEi
  x[2] = x[0];
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[20] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (272))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (40);
  x[1] = x[29] + (-112);
  x[21] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[21] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366720;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366720:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac07f8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac13d8UL)), 8); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x3ULL);
  x[8] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[23] = 0xaaaaaaaaaaaaaaaaULL;
  x[21] = 0ULL;
  x[22] = 0ULL;
  x[20] = x[19] + (176);
  x[23] = (x[23] & ~0xffffULL) | 0xaaabULL;
L_366760:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[23];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366eb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[23];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366eb8;
  x[8] = x[8] + x[21];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[23];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366eb8;
  x[8] = x[8] + x[21];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (20))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[23];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366eb8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[21] << 0))), 8); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[21] + (24);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  if (!fz) goto L_366760;
L_3667fc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_366ec8;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (336))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (432);
  return lift_x01{x[0], x[1]};
L_36682c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d808UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaNameEi
  x[2] = x[0];
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[21] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362510UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15GetHeroAptitudeEi
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (64);
  x[1] = x[29] + (-112);
  x[20] = sp + (64);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3668b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3668b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 8); x[21] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (272))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (40);
  x[1] = x[29] + (-112);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (16))), &t, 8); }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_36691c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_36691c:;
  x[8] = x[19] + (176);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (8))), &t, 8); }
  x[8] = sp + (40);
  x[9] = sp + (64);
  x[21] = 0xaaaaaaaaaaaaaaaaULL;
  x[22] = 0ULL;
  x[28] = (uint32_t)(0x14ULL);
  x[21] = (x[21] & ~0xffffULL) | 0xaaabULL;
  x[23] = x[8] | 0x1ULL;
  x[8] = x[9] | 0x1ULL;
  x[20] = x[9] + (40);
  x[27] = x[9] + (48);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (32))), &t, 8); }
  goto L_366964;
L_366954:;
  x[28] = x[28] + (24);
  { uint64_t a = (uint64_t)(x[28]), b = (uint64_t)(0xd4ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[22] = x[22] + (1);
  if (fz) goto L_366e9c;
L_366964:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (x[22] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x363e48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager22getHumanQualityDataNumEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  x[24] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[0] = (uint64_t)t; }
  if ((uint32_t)x[24] == 0) goto L_366cd4;
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[25] = (uint64_t)t; }
  x[8] = x[8] + x[28];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[26] = (uint64_t)t; }
  x[8] = sp + (64);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (x[22] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d7a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getCapaNameEi
  x[2] = x[0];
  x[0] = x[26];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[25] = (uint64_t)t; }
  x[8] = x[8] + x[28];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[26] = (uint64_t)t; }
  x[8] = sp + (64);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (x[22] << 0))), 1); x[1] = (uint64_t)t; }
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d7a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getCapaNameEi
  x[2] = x[0];
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[26];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[25] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[22] << 0))), 1); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (40);
  x[1] = x[29] + (-112);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[23] : (uint64_t)(x[9]);
  x[0] = x[25];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366af0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366af0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[25] = (uint64_t)t; }
  x[0] = x[29] + (-112);
  x[3] = (uint32_t)((uint32_t)x[24]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (64);
  x[1] = x[29] + (-112);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366b58;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366b58:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[25] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[22] << 0))), 1); x[8] = (uint64_t)t; }
  x[0] = x[29] + (-112);
  x[3] = (uint32_t)((uint32_t)x[24] * (uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (40);
  x[1] = x[29] + (-112);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[23] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366bd0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366bd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x363e5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager22getHumanQualityLankMaxEii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  x[25] = (uint32_t)((uint32_t)x[0]);
  x[8] = sp + (64);
  x[0] = x[9];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[27] + (x[22] << 0))), 1); x[9] = (uint64_t)t; }
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[24] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[25]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_366d48;
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[24];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94e6f9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[9] = (uint32_t)(0ULL);
  goto L_366e3c;
L_366cd4:;
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[28] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  goto L_366954;
L_366d48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x364004UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18GetHumanQualityExpEii
  x[3] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[29] + (-112);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3676a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_3676a8
  x[0] = sp + (64);
  x[1] = x[29] + (-112);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  x[2] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366da0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366da0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[9] = (uint32_t)(0x1ULL);
L_366e3c:;
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[28] << 0))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366954;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-20))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b48c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9addButtonEPN8CSprSSBP10StInfoSSAEE
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (176))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[21];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_366ec0;
  x[8] = x[8] + x[28];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-12))), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b48c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule9addButtonEPN8CSprSSBP10StInfoSSAEE
  goto L_366954;
L_366e9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[24] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (28))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3667fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x10ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule15addScrollMaxValEi
  goto L_3667fc;
L_366eb8:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_366ec0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[0] = (uint64_t)t; }
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_366ec8:;
  abort();
  goto L_366ef4;
L_366ef4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  x[19] = x[0];
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_366f08;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_366f08:;
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_366614(0x366614UL, (void *)&asm_366614);
