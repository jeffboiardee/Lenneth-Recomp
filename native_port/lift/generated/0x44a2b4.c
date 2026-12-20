#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN13CTeamSelecterC1Eib @ 0x34a2b4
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

static lift_x01 asm_34a2b4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-128);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  x[29] = sp + (112);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[0] + (76))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[0] + (100))), &t, 4); }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dd340UL)), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ac0UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (80))), &t, 4); }
  x[9] = (uint32_t)(0x1ULL);
  x[8] = x[10] + (16);
  x[11] = x[0];
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (84))), &t, 16); }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  x[8] = x[0];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (140))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (78))), &t, 1); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[11] + (132)), &t, 8); }
  x[11] = x[11] + (132);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (148))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (168))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (188))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (208))), &t, 1); }
  x[21] = x[0];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (152))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (152))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (180))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0] + (172))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[0] + (192))) + 8), &t, 8); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8] + (248)), &t, 16); }
  x[8] = x[8] + (248);
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[8] + (16))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (164))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[11]), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (180))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (196))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[21] + (216)), &t, 16); }
  x[21] = x[21] + (216);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[21] + (16))), &t, 16); }
  v[0] = (u128)0xffffffffULL;
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((sp + (8))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[21] + (-92))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[21] + (-100))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[1]); memcpy((void *)(((x[21] + (-100))) + 4), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[20] = (uint64_t)t; }
  x[19] = x[0];
  x[23] = (uint32_t)((uint32_t)x[2]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_34a3a0;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[20]), &t, 8); }
L_34a3a0:;
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3db4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager11CreateGroupEv
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (96))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[22] = (uint64_t)t; }
  if (x[22] != 0) goto L_34a3c8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[22] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(x[20]), &t, 8); }
L_34a3c8:;
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3ee0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManager7GetSSBPEi
  x[3] = (uint32_t)(0x4ULL);
  x[2] = x[21];
  x[4] = 0ULL;
  x[5] = 0ULL;
  x[1] = (uint64_t)&LIFT_DATA_AT(0xadc178UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e56bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP24AutoBindAnimationFromTblEPK9StSSAETblPPNS_10StInfoSSAEEiPvPKNS_16StAutoBindOptionE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[22] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (296))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (104))), &t, 8); }
  if (x[22] == 0) goto L_34a448;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (72))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (5))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (248))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (252))), &t, 4); }
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_34a448:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_34a494;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (72))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (5))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (260))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (264))), &t, 4); }
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_34a494:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_34a4e0;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (72))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (5))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (272))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (276))), &t, 4); }
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_34a4e0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[22] = (uint64_t)t; }
  if (x[22] == 0) goto L_34a52c;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[22];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (72))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[22] + (5))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (284))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[22] + (76))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (288))), &t, 4); }
  x[0] = x[22];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
L_34a52c:;
  x[8] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (248)), 8); v[4] = (u128)t; }
  x[8] = x[8] + (248);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (24))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((sp + (20))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (36))), 4); v[2] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 4); v[1] = (u128)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 4); v[0] = (u128)t; }
  v[3] = v[4];
  v[5] = v[2];
  v[3] = (v[3] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[1] >> (32 * 0)) << 32);
  v[5] = (v[5] & ~((u128)0xffffffffULL << 32)) | ((u128)(uint32_t)(v[0] >> (32 * 0)) << 32);
  v[3] = lift_vf(2, v[3], v[5], 2);
  v[5] = ((u128)0x0ULL << 64) | 0x3f0000003f000000ULL;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-128))), 4); x[9] = (uint64_t)t; }
  v[3] = lift_vf(1, v[3], v[5], 2);
  v[3] = lift_vf1(2, v[3], 2);
  v[3] = lift_vf1(0, v[3], 2);
  v[4] = lift_vf(3, v[4], v[3], 2);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint64_t t = (uint64_t)((uint64_t)(v[3] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (-144))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[4] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  if (!fz) goto L_34a5a0;
  x[8] = x[21] + (44);
  v[0] = (u128)0x0ULL;
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (248))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (272))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[8] + (24))), &t, 8); }
  goto L_34a5e0;
L_34a5a0:;
  v[4] = (u128)(uint32_t)(v[3] >> (32 * 1));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[4])));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (260))), 4); v[5] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[19] + (284))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 4); v[2] = (u128)t; }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (264))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (288))), 4); v[1] = (u128)t; }
  v[0] = lift_fbits((lift_f32(v[0]) - lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (276))), &t, 4); }
  v[0] = lift_fbits((lift_f32(v[5]) - lift_f32(v[3])));
  v[2] = lift_fbits((lift_f32(v[2]) - lift_f32(v[3])));
  v[1] = lift_fbits((lift_f32(v[1]) - lift_f32(v[4])));
  { uint32_t t = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL)); memcpy((void *)((x[19] + (260))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[2] & 0xffffffffULL)); memcpy((void *)((x[19] + (272))), &t, 4); }
  { uint32_t t = (uint32_t)((uint64_t)(v[1] & 0xffffffffULL)); memcpy((void *)((x[19] + (288))), &t, 4); }
L_34a5e0:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (116))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[26] = (uint64_t)t; }
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  x[27] = (uint32_t)(0xd8ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (132))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (152))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (172))), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (192))), &t, 8); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (124))), &t, 4); }
  x[20] = (uint32_t)(0x14ULL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  goto L_34a630;
L_34a624:;
  x[27] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(0xdcULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_34a6b8;
L_34a630:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34a624;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[21] = x[8] & 0x3ULL;
  x[24] = x[19] + (x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24] + (216)), 8); x[0] = (uint64_t)t; }
  x[24] = x[24] + (216);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7670UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7SetDispEb
  { uint64_t t = 0; memcpy(&t, (const void *)(x[28]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[26]), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[27] << 3))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[23] = (uint32_t)(int32_t)t; }
  if (x[25] != 0) goto L_34a680;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[25] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(x[26]), &t, 8); }
L_34a680:;
  x[0] = x[25];
  x[1] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x321c3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase16GetCharacterNameEi
  x[3] = x[0];
  x[0] = x[24];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  x[8] = x[19] + x[21] * x[20];
  x[9] = (uint32_t)((uint32_t)x[27] + (-216));
  x[10] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(((x[8] + (136))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)(((x[8] + (136))) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (144))), &t, 4); }
  goto L_34a624;
L_34a6b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[20] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_34a6e8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x8c9000UL);
  if ((uint32_t)x[9] == 0) goto L_34a768;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_34a77c;
L_34a6d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_34a794;
L_34a6e0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_34a7ac;
L_34a6e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (120))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_34a740;
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8e36b0UL)), 16); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4f30UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (8))), 8); x[9] = (uint64_t)t; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[9]), &t, 16); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[3] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint64_t)&LIFT_DATA_AT(0x9320e9UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (156))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (176))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (196))), &t, 4); }
L_34a740:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (77))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (128);
  return lift_x01{x[0], x[1]};
L_34a768:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (968))), 8); v[0] = (u128)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (144))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (136))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (156))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_34a6d8;
L_34a77c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (968))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (164))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (156))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_34a6e0;
L_34a794:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (968))), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (184))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (176))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (196))), 4); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_34a6e8;
L_34a7ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (968))), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (204))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[19] + (196))), &t, 8); }
  goto L_34a6e8;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_34a2b4(0x34a2b4UL, (void *)&asm_34a2b4);
