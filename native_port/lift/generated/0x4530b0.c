#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *); void lift_ndk_ios_base_init(uint64_t, uint64_t);
// _ZN19CMenuBattleItemProp11SetItemCodeEii @ 0x3530b0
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

static lift_x01 asm_3530b0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  sp = sp + (-464);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[1]);
  x[19] = x[0];
  { uint32_t a = (uint32_t)((uint32_t)x[2]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[29] + (-104))), &t, 8); }
  if (fz) goto L_3530f0;
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (112))), &t, 4); }
L_3530f0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[19] + (104))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[19] + (104))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f00UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35311c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[8] = (uint64_t)t; }
L_35311c:;
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[1] = x[0];
  x[0] = sp + (136);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  x[0] = sp + (136);
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x94e707UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_353164;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353164:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dca8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getItemNameEngEi
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (136);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  x[0] = sp + (136);
  x[2] = (uint32_t)(0x1ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x902432UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[20] = (uint64_t)t; }
  if (x[21] != 0) goto L_3531bc;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_3531bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[3] = x[0];
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_354c54;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a50UL)), 8); x[26] = (uint64_t)t; }
  x[10] = 0x35321cULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e3a44UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[28] = (uint64_t)t; }
  x[24] = sp + (160);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e3a44UL);
  switch (x[10]) { case 0x35321cULL: goto L_35321c; case 0x353300ULL: goto L_353300; case 0x353524ULL: goto L_353524; case 0x3535f0ULL: goto L_3535f0; case 0x3537ccULL: goto L_3537cc; default: abort(); }  // jump table
L_35321c:;
  x[20] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (112))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[23] = (uint64_t)t; }
  x[21] = (uint64_t)&LIFT_DATA_AT(0x8e3a81UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x8e3a85UL);
  if (x[23] != 0) goto L_35328c;
  goto L_353278;
L_353244:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (160))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (168))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (168))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
L_353264:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_353a00;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[23] = (uint64_t)t; }
  if (x[23] != 0) goto L_35328c;
L_353278:;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[25]), &t, 8); }
L_35328c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f29cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager25getWpnAttackZoneAbleCheckEii
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_3532c8;
  x[0] = sp + (160);
  x[1] = x[21];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_353244;
  x[0] = sp + (112);
  x[1] = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  goto L_3532ec;
L_3532c8:;
  x[0] = sp + (160);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_353244;
  x[0] = sp + (112);
  x[1] = sp + (160);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
L_3532ec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (160))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_353264;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (176))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_353264;
L_353300:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (88))) + 8), &t, 8); }
  if (x[20] != 0) goto L_353328;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353328:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager19getMagicExplanationEi
  x[1] = x[0];
  x[0] = sp + (64);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  x[21] = sp + (160);
  x[9] = x[26] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[27] + (64);
  x[8] = x[26] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (160))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  v[0] = (u128)(uint64_t)(x[23]);
  x[11] = x[28] + (16);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[27] + (24);
  x[10] = x[27] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (424))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (176))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (280))), &t, 4); }
  x[1] = sp + (64);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_353404;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353404:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[22] = (uint64_t)t; }
  if (x[23] != 0) goto L_353424;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[23] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(x[25]), &t, 8); }
L_353424:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d6dcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getMagicNameEi
  x[3] = x[0];
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[27] = x[28];
  x[28] = (uint32_t)(0x5ULL);
  goto L_353460;
L_353454:;
  x[0] = sp + (112);
  x[1] = sp + (88);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_353460:;
  x[0] = sp + (160);
  x[1] = sp + (88);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_353954;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_353454;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_3534b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (88))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_353518;
L_3534b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354c94;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3534e4;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_353504;
  goto L_353514;
L_3534e4:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_353504:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_353514:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_353518:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  goto L_353460;
L_353524:;
  x[0] = sp + (112);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_353550;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353550:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_353dc4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_353584;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_353584:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (112);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_3535c4;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_3535c4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager26getEquElementInfoElseWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (112);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_353dd8;
L_3535f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (120))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (104))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (88))) + 8), &t, 8); }
  if (x[20] != 0) goto L_353618;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353618:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (64);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  x[21] = sp + (160);
  x[9] = x[26] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[25] + (64);
  x[8] = x[26] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (160))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  v[0] = (u128)(uint64_t)(x[23]);
  x[11] = x[28] + (16);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[25] + (24);
  x[10] = x[25] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (424))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (176))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (280))), &t, 4); }
  x[1] = sp + (64);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3536f4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3536f4:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_353708;
L_3536fc:;
  x[0] = sp + (112);
  x[1] = sp + (88);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_353708:;
  x[0] = sp + (160);
  x[1] = sp + (88);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_353898;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3536fc;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_353760;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (88))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_3537c0;
L_353760:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354c9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35378c;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_3537ac;
  goto L_3537bc;
L_35378c:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_3537ac:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3537bc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_3537c0:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (120))), &t, 8); }
  goto L_353708;
L_3537cc:;
  x[0] = sp + (112);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3537f8;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_3537f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3540ec;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_35382c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_35382c:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (112);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_35386c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_35386c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f340UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager26getEquElementInfoElseWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (112);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_354100;
L_353898:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[10] = x[9] - x[8];
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  x[10] = x[10] * x[11];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_353acc;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  x[23] = x[10] + (-3);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_353904;
L_3538dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
L_3538fc:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_353940;
L_353904:;
  x[0] = sp + (64);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_3538dc;
  x[0] = sp + (112);
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3538fc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_353904;
L_353940:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_353ae8;
L_35394c:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_353954:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[10] = x[9] - x[8];
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  x[10] = x[10] * x[11];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_353afc;
  x[23] = x[10] + (-3);
  x[28] = x[27];
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_3539b0;
L_353988:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (120))), &t, 8); }
L_3539a8:;
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (fc) goto L_3539ec;
L_3539b0:;
  x[0] = sp + (64);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (120))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_353988;
  x[0] = sp + (112);
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3539a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[23] = (uint64_t)r; }
  if (!fc) goto L_3539b0;
L_3539ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_353b08;
L_3539f8:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_353a00:;
  x[0] = sp + (88);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_353a2c;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353a2c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f424UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager15getEquElementIDEi
  x[20] = (uint32_t)((uint32_t)x[0]);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3545d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_353a60;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_353a60:;
  x[0] = x[21];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f3c0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager17getEquElementNameEi
  x[21] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (88);
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_353aa0;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_353aa0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f2c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager22getEquElementInfoWeponEii
  x[20] = x[0];
  x[0] = (uint64_t)(strlen((const char *)x[0]));  // libc
  x[2] = x[0];
  x[0] = sp + (88);
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
  goto L_3545e8;
L_353acc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35394c;
L_353ae8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_353b1c;
  x[3] = x[8] + (1);
  goto L_353b20;
L_353afc:;
  x[28] = x[27];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3539f8;
L_353b08:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_353c68;
  x[3] = x[8] + (1);
  goto L_353c6c;
L_353b1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_353b20:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cc0;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_353b68;
  x[3] = x[9] + (1);
  goto L_353b6c;
L_353b68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_353b6c:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cc8;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_353bb4;
  x[3] = x[9] + (1);
  goto L_353bb8;
L_353bb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
L_353bb8:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[8] = x[25] + (24);
  x[9] = x[25] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_353c00;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353c00:;
  x[8] = x[24] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_353c28;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353c28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_354c54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354c48;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_353c5c;
L_353c48:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354c40;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_353c48;
L_353c5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_353c48;
L_353c68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_353c6c:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cd0;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_353cb4;
  x[3] = x[9] + (1);
  goto L_353cb8;
L_353cb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_353cb8:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cd8;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_353d00;
  x[3] = x[9] + (1);
  goto L_353d04;
L_353d00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
L_353d04:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_353d58;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353d58:;
  x[8] = x[28] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_353d80;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353d80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  if (x[19] == 0) goto L_354c54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354c48;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_353db8;
L_353da4:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354c40;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_353da4;
L_353db8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_353da4;
L_353dc4:;
  x[0] = sp + (112);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_353dd8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  if (x[20] != 0) goto L_353e00;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_353e00:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  x[21] = sp + (160);
  x[9] = x[26] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[25] + (64);
  x[8] = x[26] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (160))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  v[0] = (u128)(uint64_t)(x[23]);
  x[11] = x[28] + (16);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[25] + (24);
  x[10] = x[25] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (424))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (176))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (280))), &t, 4); }
  x[1] = sp + (40);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_353edc;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_353edc:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_353ef0;
L_353ee4:;
  x[0] = sp + (88);
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_353ef0:;
  x[0] = sp + (160);
  x[1] = sp + (64);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_353fb4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_353ee4;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_353f48;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_353fa8;
L_353f48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354ca4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_353f74;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_353f94;
  goto L_353fa4;
L_353f74:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_353f94:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_353fa4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_353fa8:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  goto L_353ef0;
L_353fb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[9] = 0xaaaaaaaaaaaaaaaaULL;
  x[8] = (uint64_t)((int64_t)x[8] >> 3);
  x[9] = (x[9] & ~0xffffULL) | 0xaaabULL;
  x[23] = x[8] * x[9];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_3540b8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35401c;
L_353ff4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (40))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (96))), &t, 8); }
L_354014:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_354058;
L_35401c:;
  x[0] = sp + (40);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_353ff4;
  x[0] = sp + (88);
  x[1] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354014;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (!fc) goto L_35401c;
L_354058:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3540d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[9] = (uint64_t)t; }
  x[10] = sp + (112);
  x[10] = x[10] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[3] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94e73aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94e73aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_35451c;
L_3540b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
L_3540d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354ce0;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3543d8;
  x[3] = x[8] + (1);
  goto L_3543dc;
L_3540ec:;
  x[0] = sp + (112);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ec954UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6assignEPKcm
L_354100:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  if (x[20] != 0) goto L_354128;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_354128:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  x[21] = sp + (160);
  x[9] = x[26] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[25] + (64);
  x[8] = x[26] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (160))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  v[0] = (u128)(uint64_t)(x[23]);
  x[11] = x[28] + (16);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[25] + (24);
  x[10] = x[25] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (424))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (176))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (280))), &t, 4); }
  x[1] = sp + (40);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354204;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354204:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_354218;
L_35420c:;
  x[0] = sp + (88);
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_354218:;
  x[0] = sp + (160);
  x[1] = sp + (64);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_3542dc;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35420c;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_354270;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_3542d0;
L_354270:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354cac;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_35429c;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_3542bc;
  goto L_3542cc;
L_35429c:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_3542bc:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3542cc:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_3542d0:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (96))), &t, 8); }
  goto L_354218;
L_3542dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[10] = x[9] - x[8];
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  x[23] = x[10] * x[11];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_3543a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_354344;
L_35431c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (40))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (40))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (96))), &t, 8); }
L_35433c:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_354380;
L_354344:;
  x[0] = sp + (40);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_35431c;
  x[0] = sp + (88);
  x[1] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35433c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (!fc) goto L_354344;
L_354380:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354970;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354d18;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354990;
  x[3] = x[8] + (1);
  goto L_354994;
L_3543a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354978;
L_3543c8:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354424;
  x[3] = x[8] + (1);
  goto L_354428;
L_3543d8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_3543dc:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354ce8;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_354470;
  x[3] = x[9] + (1);
  goto L_354474;
L_354424:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_354428:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cf0;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3544bc;
  x[3] = x[9] + (1);
  goto L_3544c0;
L_354470:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_354474:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354cf8;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_354508;
  x[3] = x[9] + (1);
  goto L_35450c;
L_3544bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_3544c0:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354d00;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3545bc;
  x[3] = x[9] + (1);
  goto L_3545c0;
L_354508:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
L_35450c:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_35451c:;
  x[8] = x[27] + (24);
  x[9] = x[27] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[27] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_354554;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354554:;
  x[8] = x[25] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_35457c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_35457c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_354ab8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354aac;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3545b0;
L_35459c:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354aa4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_35459c;
L_3545b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_35459c;
L_3545bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
L_3545c0:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_354a04;
L_3545d4:;
  x[0] = sp + (88);
  x[2] = (uint32_t)(0x5ULL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e85a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm
L_3545e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (56))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (40))) + 8), &t, 8); }
  if (x[20] != 0) goto L_354610;
  x[0] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d544UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[25]), &t, 8); }
L_354610:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (108))), 4); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dd14UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getItemNameExplainEi
  x[1] = x[0];
  x[0] = sp + (16);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[25] = (uint64_t)t; }
  x[21] = sp + (160);
  x[9] = x[26] + (24);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[23] = x[25] + (64);
  x[8] = x[26] + (64);
  x[20] = x[21] + (128);
  x[22] = x[21] + (24);
  v[0] = (v[0] & ~(u128)0xffffffffffffffffULL) | (u128)x[9];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (176))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (160))), &t, 16); }
  x[0] = x[20];
  x[1] = x[22];
  lift_ostringstream_reset(x[0] - 0x70);  // ios_base::init of an ostringstream (ios_base at +0x70)
  lift_ndk_ios_base_init(x[0], x[1]);  // and the real init, for streams that are read (getline)
  v[0] = (u128)(uint64_t)(x[23]);
  x[11] = x[28] + (16);
  x[21] = x[21] + (32);
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = x[25] + (24);
  x[10] = x[25] + (104);
  v[0] = (v[0] & (u128)0xffffffffffffffffULL) | ((u128)x[11] << 64);
  x[0] = x[21];
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (432))), &t, 4); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (424))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (288))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (176))), &t, 16); }
  (void)0;  // _ZNSt6__ndk16localeC1Ev: no state on the host
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (72))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (56))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[24] + (104))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (280))), &t, 4); }
  x[1] = sp + (16);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x356458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk115basic_stringbufIcNS_11char_traitsIcEENS_9allocatorIcEEE3strERKNS_12basic_stringIcS2_S4_EE
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3546ec;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3546ec:;
  x[28] = (uint32_t)(0x5ULL);
  goto L_354700;
L_3546f4:;
  x[0] = sp + (64);
  x[1] = sp + (40);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2eca1cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIRKS6_EEvOT_
L_354700:;
  x[0] = sp + (160);
  x[1] = sp + (40);
  x[2] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3555f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk17getlineIcNS_11char_traitsIcEENS_9allocatorIcEEEERNS_13basic_istreamIT_T0_EES9_RNS_12basic_stringIS6_S7_T1_EES6_
  { uint64_t t = 0; memcpy(&t, (const void *)(x[0]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-24))), 8); x[8] = (uint64_t)t; }
  x[8] = x[0] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[28]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_3547c4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3546f4;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22]) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[22] + (16))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) != 0) goto L_354758;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (40))), 16); v[0] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[22]), &t, 16); }
  goto L_3547b8;
L_354758:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[23] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x10ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354cb4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[24] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x17ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354784;
  x[8] = (uint32_t)((uint32_t)x[23] << 1);
  x[25] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 1); }
  x[25] = x[25] + (1);
  if (x[23] != 0) goto L_3547a4;
  goto L_3547b4;
L_354784:;
  x[8] = x[23] + (16);
  x[26] = x[8] & 0xfffffffffffffff0ULL;
  x[0] = x[26];
  x[0] = (uint64_t)lift_new(x[0]);
  x[8] = x[26] | 0x1ULL;
  x[25] = x[0];
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((x[22] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(((x[22] + (8))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[22]), &t, 8); }
L_3547a4:;
  x[0] = x[25];
  x[1] = x[24];
  x[2] = x[23];
  x[0] = (uint64_t)(memcpy((void *)x[0], (const void *)x[1], (size_t)x[2]));  // libc
L_3547b4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[25] + (x[23] << 0))), &t, 1); }
L_3547b8:;
  x[8] = x[22] + (24);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  goto L_354700;
L_3547c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[11] = 0xaaaaaaaaaaaaaaaaULL;
  x[11] = (x[11] & ~0xffffULL) | 0xaaabULL;
  x[10] = x[9] - x[8];
  x[10] = (uint64_t)((int64_t)x[10] >> 3);
  x[23] = x[10] * x[11];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_354890;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  x[22] = (uint64_t)&LIFT_DATA_AT(0x93a3e5UL);
  goto L_35482c;
L_354804:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[0] = (u128)t; }
  x[10] = x[8] + (24);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[8] + (16))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (24))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (16))), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (72))), &t, 8); }
L_354824:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (fc) goto L_354868;
L_35482c:;
  x[0] = sp + (16);
  x[1] = x[22];
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (72))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_354804;
  x[0] = sp + (64);
  x[1] = sp + (16);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f3d48UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorINS_12basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEEENS4_IS6_EEE21__push_back_slow_pathIS6_EEvOT_
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (16))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354824;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x1ULL), r = a + b; fn = (int64_t)r < 0; fz = r == 0; fc = r < a; fv = (int64_t)(~(a ^ b) & (a ^ r)) < 0; x[24] = (uint64_t)r; }
  if (!fc) goto L_35482c;
L_354868:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_354980;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354d28;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354ac8;
  x[3] = x[8] + (1);
  goto L_354acc;
L_354890:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19] + (144)), 8); x[0] = (uint64_t)t; }
  x[19] = x[19] + (144);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[27] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354988;
L_3548b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3548c0;
  x[3] = x[8] + (1);
  goto L_3548c4;
L_3548c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_3548c4:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354d08;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_35490c;
  x[3] = x[9] + (1);
  goto L_354910;
L_35490c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_354910:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354d10;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (48)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (48);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_354958;
  x[3] = x[9] + (1);
  goto L_35495c;
L_354958:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (64))), 8); x[3] = (uint64_t)t; }
L_35495c:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_354b3c;
L_354970:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3543c8;
L_354978:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354980:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3548b0;
L_354988:;
  x[0] = sp + (64);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354990:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_354994:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (88))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354d20;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_3549dc;
  x[3] = x[9] + (1);
  goto L_3549e0;
L_3549dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_3549e0:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94e73aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_354a04:;
  x[8] = x[27] + (24);
  x[9] = x[27] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[27] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_354a3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354a3c:;
  x[8] = x[25] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (64))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354a64;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354a64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_354ab8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (96))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354aac;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354a98;
L_354a84:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354aa4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_354a84;
L_354a98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_354a84;
L_354aa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[0] = (uint64_t)t; }
  goto L_354ab0;
L_354aac:;
  x[0] = x[19];
L_354ab0:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (96))), &t, 8); }
  lift_delete((void *)x[0]);
L_354ab8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (112))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354c54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (128))), 8); x[0] = (uint64_t)t; }
  goto L_354c50;
L_354ac8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[3] = (uint64_t)t; }
L_354acc:;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_354d30;
  x[9] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9] + (24)), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (24);
  if ((((uint32_t)x[10] >> 0) & 1) != 0) goto L_354b14;
  x[3] = x[9] + (1);
  goto L_354b18;
L_354b14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (40))), 8); x[3] = (uint64_t)t; }
L_354b18:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x94e73aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_354b3c:;
  x[8] = x[27] + (24);
  x[9] = x[27] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[27] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_354b74;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354b74:;
  x[8] = x[25] + (16);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354b9c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354b9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_354bf0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354be4;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354bd0;
L_354bbc:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354bdc;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_354bbc;
L_354bd0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_354bbc;
L_354bdc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  goto L_354be8;
L_354be4:;
  x[0] = x[19];
L_354be8:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_delete((void *)x[0]);
L_354bf0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354c00;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354c00:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[19] = (uint64_t)t; }
  if (x[19] == 0) goto L_354c54;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_354c48;
  x[20] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_354c34;
L_354c20:;
  { uint64_t a = (uint64_t)(x[19]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[20];
  if (fz) goto L_354c40;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20] + (-24)), 1); x[9] = (uint64_t)t; }
  x[20] = x[20] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_354c20;
L_354c34:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_354c20;
L_354c40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
  goto L_354c4c;
L_354c48:;
  x[0] = x[19];
L_354c4c:;
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (120))), &t, 8); }
L_354c50:;
  lift_delete((void *)x[0]);
L_354c54:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354c64;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_354c64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-104))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_354cbc;
  sp = sp + (464);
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
L_354c94:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_354c9c:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_354ca4:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_354cac:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_354cb4:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df270UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNKSt6__ndk121__basic_string_commonILb1EE20__throw_length_errorEv
L_354cbc:;
  abort();
L_354cc0:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354cc8:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354cd0:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354cd8:;
  x[0] = sp + (112);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354ce0:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354ce8:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354cf0:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354cf8:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d00:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d08:;
  x[0] = sp + (64);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d10:;
  x[0] = sp + (64);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d18:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d20:;
  x[0] = sp + (88);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d28:;
  x[0] = sp + (64);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_354d30:;
  x[0] = sp + (64);
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
  goto L_355084;
L_354e20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35521c;
  goto L_355268;
L_355084:;
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (72))), &t, 8); }
  goto L_3551a0;
L_3551a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac55d8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (248))), 1); x[10] = (uint64_t)t; }
  x[11] = x[8];
  x[8] = x[8] + (24);
  x[9] = x[11] + (64);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (176))), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4480UL)), 8); x[9] = (uint64_t)t; }
  x[8] = x[11] + (104);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (288))), &t, 8); }
  x[9] = x[9] + (16);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (184))), &t, 8); }
  if ((((uint32_t)x[10] >> 0) & 1) == 0) goto L_3551e4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (264))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3551e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5d08UL)), 8); x[8] = (uint64_t)t; }
  x[0] = x[21];
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (184))), &t, 8); }
  (void)0;  // _ZNSt6__ndk16localeD1Ev: no state on the host
  x[0] = x[20];
  (void)0;  // _ZNSt6__ndk18ios_baseD2Ev: no state on the host
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_354e20;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_355268;
L_35521c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_35525c;
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_355248;
L_355234:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[21];
  if (fz) goto L_355254;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_355234;
L_355248:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_355234;
L_355254:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  goto L_355260;
L_35525c:;
  x[0] = x[20];
L_355260:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (72))), &t, 8); }
  lift_delete((void *)x[0]);
L_355268:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (88))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_355584;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (104))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_35558c;
  goto L_3555d0;
L_355584:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_3555d0;
L_35558c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (120))), 8); x[8] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3555e8;
  x[21] = x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) != 0) goto L_3555b8;
L_3555a4:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[21];
  if (fz) goto L_3555c4;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21] + (-24)), 1); x[9] = (uint64_t)t; }
  x[21] = x[21] + (-24);
  if ((((uint32_t)x[9] >> 0) & 1) == 0) goto L_3555a4;
L_3555b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (-8))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
  goto L_3555a4;
L_3555c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (112))), 8); x[0] = (uint64_t)t; }
L_3555c8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (120))), &t, 8); }
  lift_delete((void *)x[0]);
L_3555d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (136))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3555e0;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (152))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3555e0:;
  x[0] = x[19];
  abort();
L_3555e8:;
  x[0] = x[20];
  goto L_3555c8;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3530b0(0x3530b0UL, (void *)&asm_3530b0);
