#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN8CMenuDLCC2Ev @ 0x3356b8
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

static lift_x01 asm_3356b8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-144);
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
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dd340UL)), 16); v[0] = (u128)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (78))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4460UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((sp + (16))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (84))), &t, 16); }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = (uint32_t)(0x9ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (8))), &t, 4); }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  x[1] = (uint64_t)&LIFT_DATA_AT(0x8ddd68UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326e4cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11setNameMenuEPKc
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (440))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac16e0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = x[19] + (444);
  x[9] = x[19] + (452);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (32))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10]) + 16), 16); v[1] = (u128)t; }
  x[9] = x[19] + (240);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (272))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (240))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (240))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (72))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (56))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (40))), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (72))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (56))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (40))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (112))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (80))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (80))) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (352))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (320))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (320))) + 16), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (152))), 8); x[8] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (136))), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)((x[10] + (120))), 16); v[1] = (u128)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (152))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[9] + (136))), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[9] + (120))), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (192))), 8); x[9] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (160))) + 0), 16); v[0] = (u128)t; }
  { u128 t = 0; memcpy(&t, (const void *)(((x[10] + (160))) + 16), 16); v[1] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8c73e8UL)), 8); v[2] = (u128)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((x[19] + (432))), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[19] + (400))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[19] + (400))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)((uint64_t)(v[2] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (232))), &t, 8); }
  x[0] = x[19];
  x[8] = ((uint64_t)&LIFT_DATA_AT(0x8c7120UL) - 0x120ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x335bd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CMenuDLC11getItemInfoEv
  x[0] = (uint32_t)(0x108ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  x[8] = (uint32_t)(0x43f70000ULL);
  x[9] = (uint32_t)(0x43c50000ULL);
  x[10] = (uint32_t)(0x44690000ULL);
  x[11] = (uint32_t)(0x440b0000ULL);
  x[1] = (uint32_t)(0x2788ULL);
  v[0] = (u128)(uint64_t)((uint32_t)x[8]);
  v[1] = (u128)(uint64_t)((uint32_t)x[9]);
  v[2] = (u128)(uint64_t)((uint32_t)x[10]);
  v[3] = (u128)(uint64_t)((uint32_t)x[11]);
  x[2] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b3d40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModuleC1EffiffPN7cocos2d4NodeE
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_33582c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[20]), &t, 8); }
L_33582c:;
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3db4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager11CreateGroupEv
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (96))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dd438UL)), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (32))), &t, 8); }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dd000UL);
  if (x[21] != 0) goto L_335860;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[20]), &t, 8); }
L_335860:;
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  x[21] = x[19] + (104);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac40b0UL)), 8); x[20] = (uint64_t)t; }
  x[5] = sp + (32);
  x[3] = (uint32_t)(0x9ULL);
  x[2] = x[21];
  x[1] = x[20];
  x[4] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e56bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP24AutoBindAnimationFromTblEPK9StSSAETblPPNS_10StInfoSSAEEiPvPKNS_16StAutoBindOptionE
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(sp), &t, 8); }
  if (x[0] == 0) goto L_3358a4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_3358a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_3358f4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  v[0] = lift_fbits(lift_call_args<float>((unsigned long)(0x326ca0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]));  // _ZN9CMenuBase17getBackButtonXPosEv (float result)
  x[8] = (uint32_t)(0x42200000ULL);
  v[1] = (u128)(uint64_t)((uint32_t)x[8]);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5d8cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE6SetPosEff
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  x[8] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (5))), &t, 2); }
  x[1] = (uint32_t)(0x271bULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
L_3358f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_335904;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_335904:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_335924;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_335924:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_335944;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_335944:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_335964;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[0] = x[21];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_335964:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (152))), 8); x[21] = (uint64_t)t; }
  if (x[21] == 0) goto L_33599c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  x[8] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (5))), &t, 2); }
  x[1] = (uint32_t)(0x271bULL);
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetPrioEi
L_33599c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3359ac;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_3359ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3359bc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5930UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE8SetGroupEi
L_3359bc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1496))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (1500))), 4); x[26] = (uint64_t)t; }
  x[24] = 0ULL;
  x[25] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac15a8UL)), 8); x[8] = (uint64_t)t; }
  x[27] = x[19] + (192);
  x[20] = x[19] + (240);
  x[28] = x[8] + (16);
  goto L_3359fc;
L_3359e8:;
  x[25] = (uint32_t)((uint32_t)x[25] + (1));
L_3359ec:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x5ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[20] + (40);
  if (fz) goto L_335ac0;
L_3359fc:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[27] + (x[24] << 3))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (24))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3359ec;
  x[0] = (uint32_t)(0x90ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { u128 t = 0; memcpy(&t, (const void *)((sp + (16))), 16); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
  x[8] = (uint32_t)(0x1ULL);
  x[23] = x[19] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[25] << 3);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (78))), &t, 1); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (84))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 4); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)((x[0] + (128))), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (132))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (136))), &t, 8); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[23] + (192)), &t, 8); }
  x[23] = x[23] + (192);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[1] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[4] = (uint64_t)t; }
  x[8] = (uint32_t)(0xbdULL);
  x[3] = (uint32_t)((uint32_t)x[26] + (uint32_t)x[25] * (uint32_t)x[8]);
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (12))), 4); x[2] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x335dd0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CDLCBoard4InitEPviii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_335a90;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[8]), &t, 8); }
L_335a90:;
  { uint32_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x8dded0UL) + (x[24] << 2))), 4); x[1] = (uint64_t)t; }
  x[0] = x[22];
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8dded0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321e84UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase13IsCheatEnableE11enCheatFlag
  x[8] = (uint32_t)((uint32_t)x[0] & 0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (132))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
  goto L_3359e8;
L_335ac0:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (77))), &t, 1); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x33622cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CMenuDLC14updateItemListEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE10SetKeyLockEbb
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e74d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE4PlayEb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[20] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (600))), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (592))), &t, 2); }
  if ((uint32_t)x[8] != 0) goto L_335b28;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_335b28;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_335b28;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_335b28;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_335b28;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (593))), &t, 1); }
L_335b28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (608))), &t, 4); }
  x[5] = (uint32_t)(0x101ULL);
  x[1] = (uint32_t)(0xfffffffffffffe00ULL);
  x[2] = (uint32_t)(0xfffffffffffffe00ULL);
  x[3] = (uint32_t)(0x900ULL);
  x[4] = (uint32_t)(0x6d0ULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0xff010000ULL);
  x[6] = (uint32_t)(0x2af8ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5e20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7BindBoxEiiiiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_335b84;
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
  sp = sp + (144);
  return lift_x01{x[0], x[1]};
L_335b84:;
  abort();
  goto L_335b94;
L_335b94:;
  x[20] = x[0];
  x[0] = x[21];
  lift_delete((void *)x[0]);
  goto L_335bc8;
L_335bc8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326b38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBaseD2Ev
  x[0] = x[20];
  abort();
  return lift_x01{x[0], x[1]};
}



// The generated name, kept for callers that link to it by name.
void __thiscall CMenuDLC_CMenuDLC(CMenuDLC *self)
{
  asm_3356b8((uint64_t)(uintptr_t)self, 0, 0, 0, 0, 0, 0, 0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0).a;
}

static lift_fn_register lift_reg_asm_3356b8(0x3356b8UL, (void *)&asm_3356b8);
