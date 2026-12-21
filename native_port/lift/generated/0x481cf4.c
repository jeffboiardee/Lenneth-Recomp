#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN28CMenuCampCharaStateEquChangeC2EP13CMenuCampMainP19CampDataBaseManager @ 0x381cf4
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

static lift_x01 asm_381cf4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-448);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (336))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (352))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (352))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (368))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (368))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (384))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (384))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (400))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (400))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (416))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (416))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (432))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (432))) + 8), &t, 8); }
  x[29] = sp + (432);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[23] = x[1];
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3918ecUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampBaseC2EP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac45a8UL)), 8); x[8] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[10] = x[19];
  x[9] = x[19] + (240);
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[19]), &t, 8); }
  x[8] = x[19] + (320);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (216)), &t, 16); }
  x[10] = x[10] + (216);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (32))), &t, 8); }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (276))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (288))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[8] = (uint32_t)(0x38ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[10] + (48))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (292))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (232))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (248))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[19] + (352))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (8))), &t, 4); }
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8e4740UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326e4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11setNameMenuEPKc
  x[0] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[24] = x[0];
  x[11] = (uint32_t)(0x4000ULL);
  x[8] = (uint32_t)(0x43aa0000ULL);
  x[9] = (uint32_t)(0x43d60000ULL);
  x[10] = (uint32_t)(0x44160000ULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x44030000ULL);
  x[1] = (uint32_t)(0x2788ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[2] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3d40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModuleC1EffiffPN7cocos2d4NodeE
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((x[19] + (312))), &t, 8); }
  v[0] = (u128)(uint64_t)(0x41800000ULL);
  x[1] = (uint32_t)(0x2788ULL);
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3e28UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule12addScrollBarEjf
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[24] = (uint64_t)t; }
  if (x[24] != 0) goto L_381e0c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[24] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(x[20]), &t, 8); }
L_381e0c:;
  x[0] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3db4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager11CreateGroupEv
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[2] = x[19];
  { u128 t = (u128)(v[0]); memcpy((void *)(x[2] + (120)), &t, 16); }
  x[2] = x[2] + (120);
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[2] + (-24))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[2] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[2] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[2] + (48))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (232))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1718UL)), 8); x[1] = (uint64_t)t; }
  x[3] = (uint32_t)(0x8ULL);
  x[4] = 0ULL;
  x[5] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e56bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP24AutoBindAnimationFromTblEPK9StSSAETblPPNS_10StInfoSSAEEiPvPKNS_16StAutoBindOptionE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381e64;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381e64:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381e80;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381e80:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381e9c;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381e9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381eb8;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381eb8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381ed4;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381ed4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381ef0;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381ef0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381f0c;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381f0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_381f28;
  x[1] = (uint32_t)(0x2711ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_381f28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2779ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((x[19] + (184))), &t, 8); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x326ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]));  // _ZN9CMenuBase17getBackButtonXPosEv (float result)
  x[8] = (uint32_t)(0x42200000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2788ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2788ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (420))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)((x[19] + (280))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[23] + (436))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x9ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 4); }
  if ((fc && !fz)) goto L_382010;
  x[10] = 0x381fe4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8e46ecUL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8e46ecUL);
  switch (x[10]) { case 0x381fe4ULL: goto L_381fe4; case 0x381ffcULL: goto L_381ffc; case 0x382018ULL: goto L_382018; case 0x382030ULL: goto L_382030; case 0x38268cULL: goto L_38268c; case 0x3826a4ULL: goto L_3826a4; case 0x3826bcULL: goto L_3826bc; case 0x3826d4ULL: goto L_3826d4; case 0x3826ecULL: goto L_3826ec; case 0x382704ULL: goto L_382704; default: abort(); }  // jump table
L_381fe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (84))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_381ffc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
L_382010:;
  x[8] = (uint32_t)(0ULL);
  goto L_382048;
L_382018:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (88))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_382030:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (102))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_382010;
L_382044:;
  x[8] = (uint32_t)(0x1ULL);
L_382048:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 1); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (208))), &t, 8); }
  x[1] = (uint32_t)(0x2788ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[8] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_382084;
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  goto L_382098;
L_382084:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (5))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
L_382098:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35d808UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaNameEi
  x[2] = x[0];
  x[0] = x[23];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x277bULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2264))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xc1600000ULL);
  v[1] = (u128)(uint64_t)(0x40400000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac538UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel11addPositionEff
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5750UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1bULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (220))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) != 0) goto L_38211c;
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  goto L_382128;
L_38211c:;
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
L_382128:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (-1));
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e74d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE4PlayEb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (296))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x361f30UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager20getSelectableEquListEiiiPNSt6__ndk16vectorIiNS0_9allocatorIiEEEE
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3821c4;
  x[9] = 0ULL;
  x[20] = (uint32_t)(0x1ULL);
  goto L_3821a0;
L_382180:;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  x[9] = x[9] + (4);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (224))), &t, 8); }
L_382188:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 8), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[20]);
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
  x[10] = x[10] - x[8];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)((uint64_t)((int64_t)x[10] >> 2)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3821c4;
L_3821a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (64))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (224))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (224))) + 8), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_382180;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x383b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIN28CMenuCampCharaStateEquChange10EQU_BUTTONENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
  goto L_382188;
L_3821c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (264))), &t, 4); }
  x[8] = (uint32_t)(0x42f00000ULL);
  v[1] = (u128)(uint64_t)(0x41800000ULL);
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x7ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4f2cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule26createLoopScrollAttachmentEiiff
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (8))), &t, 8); }
  x[21] = (uint32_t)(0x8000ULL);
  x[23] = (uint32_t)(0ULL);
  x[20] = (uint32_t)(0xe8ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffff0000ULL) | 0x43a50000ULL);
  v[8] = (u128)(uint64_t)(0xbf800000ULL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x8e40ceUL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x8c7641UL);
  x[26] = (uint64_t)&LIFT_DATA_AT(0x8c7649UL);
  x[27] = (uint64_t)&LIFT_DATA_AT(0x8dd530UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x8dd537UL);
  goto L_382248;
L_382228:;
  { u128 t = 0; memcpy(&t, (const void *)((sp + (64))), 16); v[0] = (u128)t; }
  x[9] = x[8] + (16);
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (248))), &t, 8); }
L_382238:;
  x[20] = (uint32_t)((uint32_t)x[20] + (120));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x430ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  if (fz) goto L_382320;
L_382248:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (232))), 8); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4308UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule11getClipNodeEv
  x[3] = x[0];
  x[2] = (uint32_t)(0x2788ULL);
  x[0] = x[22];
  x[1] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10CreateSSAEEPKciPN7cocos2d4NodeE
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((sp + (64))), &t, 8); }
  x[1] = x[25];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  x[1] = x[26];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  x[1] = x[27];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  x[1] = x[28];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5940UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8AddAnimeEPKci
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  v[1] = lift_fbits((float)((int32_t)(uint32_t)x[20]));
  v[0] = (u128)(uint64_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0xfffffffffffffedbULL);
  x[2] = (uint32_t)(0xffffffffffffffc9ULL);
  x[3] = (uint32_t)(0x125ULL);
  x[4] = (uint32_t)(0x37ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9BindTouchEiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4fe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule23getLoopScrollAttachmentEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b6104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20LoopScrollAttachment9addButtonEPN8CSprSSBP10StInfoSSAEEi
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2344))), 8); x[0] = (uint64_t)t; }
  v[0] = v[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel12addPositionYEf
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (248))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (248))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_382228;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[0] = (uint64_t)t; }
  x[1] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x383c80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNSt6__ndk16vectorIN28CMenuCampCharaStateEquChange12ITEM_BUTTONSENS_9allocatorIS2_EEE21__push_back_slow_pathIRKS2_EEvOT_
  goto L_382238;
L_382320:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 0), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (320))) + 8), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (312))), 8); x[0] = (uint64_t)t; }
  x[8] = x[8] - x[9];
  x[8] = x[8] >> 2;
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (268))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4fe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule23getLoopScrollAttachmentEv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (268))), 4); x[1] = (uint64_t)t; }
  x[8] = (uint32_t)(0x8000ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x43a50000ULL);
  x[9] = (uint32_t)(0x43680000ULL);
  x[10] = (uint32_t)(0x42f00000ULL);
  v[2] = (u128)(uint64_t)(0ULL);
  x[2] = (uint32_t)(0x1acULL);
  x[3] = (uint32_t)(0x20dULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[3] = (u128)(uint64_t)((uint32_t)x[10]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5fd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN20LoopScrollAttachment16calcMaxScrollValEiiiffff
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x382828UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateEquChange12buttonUpdateEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (252))), 4); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3823e8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3823e8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (256))), 4); x[3] = (uint64_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_382448;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_382448:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (262))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3824a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3824a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (264))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x5ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_382508;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_382508:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (260))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x6ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_382568;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_382568:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (266))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[29] + (-128);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x383ae4UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_383ae4
  x[0] = sp + (40);
  x[1] = x[29] + (-128);
  x[20] = sp + (40);
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[9] = (uint64_t)t; }
  x[10] = x[20] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x7ULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (40))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_3825c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (56))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_3825c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (280))), 4); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (284))), 4); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362264UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14getCharaEquWpnEii
  x[1] = (uint32_t)((uint32_t)x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[23] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_382600;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35dc00UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager11getItemNameEi
  x[2] = x[0];
  x[1] = (uint32_t)(0x1aULL);
  x[0] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_382614;
L_382600:;
  x[1] = (uint32_t)(0x1aULL);
  x[0] = x[23];
  x[2] = (uint64_t)&LIFT_DATA_AT(0x8e7b0eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_382614:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (4344))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xc0000000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel12addPositionYEf
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2344))), 8); x[0] = (uint64_t)t; }
  v[0] = (u128)(uint64_t)(0xc0800000ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3ac560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0])); x[0] = r_.a; x[1] = r_.b; }  // _ZN6FLabel12addPositionYEf
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (292))), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x382b80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateEquChange21UpdateEquButtonStringEv
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x382d64UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN28CMenuCampCharaStateEquChange17UpdateParamStringEv
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (300))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (77))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_38271c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (432))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (416))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (400))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (384))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (368))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (352))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (336))), 8); v[8] = (u128)t; }
  sp = sp + (448);
  return lift_x01{x[0], x[1]};
L_38268c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (90))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_3826a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (98))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_3826bc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (86))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_3826d4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (94))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_3826ec:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_382704:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (64);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (100))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_382044;
  goto L_382010;
L_38271c:;
  abort();
  goto L_3827b8;
L_3827b8:;
  x[23] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 8); x[0] = (uint64_t)t; }
  if (x[0] != 0) goto L_3827d4;
  goto L_3827dc;
L_3827d4:;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (352))), &t, 8); }
  lift_delete((void *)x[0]);
L_3827dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3827f0;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (328))), &t, 8); }
  lift_delete((void *)x[0]);
L_3827f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (32))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_382804;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (248))), &t, 8); }
  lift_delete((void *)x[0]);
L_382804:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_382818;
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (224))), &t, 8); }
  lift_delete((void *)x[0]);
L_382818:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326b38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBaseD2Ev
  x[0] = x[23];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CMenuCampCharaStateEquChange_CMenuCampCharaStateEquChange(CMenuCampCharaStateEquChange *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)
{
  asm_381cf4((uint64_t)(uintptr_t)self, (uint64_t)(uintptr_t)param_1, (uint64_t)(uintptr_t)param_2, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_381cf4(0x381cf4UL, (void *)&asm_381cf4);
