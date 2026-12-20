#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN14CBattleMenuTac17magicianSelectOneEiPP13CTeamSelecteri @ 0x345cf0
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

static lift_x01 asm_345cf0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(sp + (-64)), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[2]), 8); x[20] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[3]);
  x[19] = x[0];
  if (x[20] == 0) goto L_345dc4;
L_345d14:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34b7bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CBackButton7IsClickEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_345d78;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_345d40;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_345d40:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  if (!fz) goto L_345fc8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_345d6c;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_345d6c:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_345fd4;
L_345d78:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter11GetSelectedEv
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_345fd0;
  x[0] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[19] + (132))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(((x[19] + (132))) + 4), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter11GetSelectedEv
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (108))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_345db0;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_345db0:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (4))), &t, 2); }
  goto L_345fd4;
L_345dc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (108))), &t, 4); }
  if (x[8] != 0) goto L_345fd4;
  x[0] = (uint32_t)(0x130ULL);
  x[22] = x[2];
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34a2b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecterC1Eib
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (156))), &t, 4); }
  x[23] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (196))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1320UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[21]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_345fe8;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (136))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0690UL)), 8); x[23] = (uint64_t)t; }
  if (x[9] == 0) goto L_345e80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2058))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_346034;
L_345e80:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1736))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_345e9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2058))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_346058;
L_345e9c:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (176))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1744))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_345eb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2058))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_34607c;
L_345eb8:;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (196))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1752))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_345ed4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2058))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_3460a0;
L_345ed4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (36))), 1); x[2] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_345f10;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_345f10;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (136))), &t, 4); }
L_345f10:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (37))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1736))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_345f4c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_345f4c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (136))), &t, 4); }
L_345f4c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (38))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1744))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_345f88;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_345f88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (136))), &t, 4); }
L_345f88:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[23] + (39))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1752))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_34623c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2016))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_34623c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + x[8] * x[9];
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (136))), &t, 4); }
  goto L_34623c;
L_345fc8:;
  x[0] = (uint32_t)(0xffffffffffffffffULL);
  goto L_345fd4;
L_345fd0:;
  x[0] = (uint32_t)(0ULL);
L_345fd4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_345fe8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1010101ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (12))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[23]); memcpy((void *)((x[20] + (136))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_3460e0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3460c4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2058))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[10]);
  goto L_3460c8;
L_346034:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_345e80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (423))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_345e80;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[23] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (36))), &t, 1); }
  goto L_345e80;
L_346058:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_345e9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (423))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_345e9c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[23] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (36))), &t, 1); }
  goto L_345e9c;
L_34607c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_345eb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (423))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_345eb8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1ULL);
  x[9] = x[23] + x[9];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (36))), &t, 1); }
  goto L_345eb8;
L_3460a0:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_345ed4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (423))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_345ed4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (422))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[8] = x[23] + x[8];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (36))), &t, 1); }
  goto L_345ed4;
L_3460c4:;
  x[10] = (uint32_t)(0x1ULL);
L_3460c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (116))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[11]);
  x[11] = sp + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 0))), &t, 1); }
L_3460e0:;
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (156))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1736))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_346140;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2016))), 4); x[12] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (422))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_346124;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (2058))), 1); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)((uint32_t)x[13]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[12] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)((uint32_t)x[12] & (uint32_t)x[11]);
  goto L_346128;
L_346124:;
  x[11] = (uint32_t)(0x1ULL);
L_346128:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (116))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[11] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[12]);
  x[12] = sp + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[12] + ((uint64_t)(uint32_t)(uint32_t)x[10] << 0))), &t, 1); }
L_346140:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (176))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1744))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_34619c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[10] + (2016))), 4); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (422))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_346180;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2058))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (6))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)((uint32_t)x[12]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[11] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[11] & (uint32_t)x[10]);
  goto L_346184;
L_346180:;
  x[10] = (uint32_t)(0x1ULL);
L_346184:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (116))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[10] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[11]);
  x[11] = sp + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[11] + ((uint64_t)(uint32_t)(uint32_t)x[9] << 0))), &t, 1); }
L_34619c:;
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (196))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1752))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_3461fc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2016))), 4); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (422))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_3461e0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2058))), 1); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[9] + (6))), 2); x[9] = (uint64_t)t; }
  x[11] = (uint32_t)(0x6cULL);
  { uint32_t r = (uint32_t)((uint32_t)x[10]) & (uint32_t)((uint32_t)x[11]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[10] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[10] & (uint32_t)x[9]);
  goto L_3461e4;
L_3461e0:;
  x[9] = (uint32_t)(0x1ULL);
L_3461e4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (116))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[8]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[9] & (uint32_t)x[10]);
  x[10] = sp + (12);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[8] << 0))), &t, 1); }
L_3461fc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (12))), 1); x[2] = (uint64_t)t; }
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (13))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (14))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (15))), 1); x[2] = (uint64_t)t; }
  x[1] = (uint32_t)(0x3ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x34ab38UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CTeamSelecter12SetChrEnableEib
L_34623c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_34625c;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_34625c:;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (176))), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (4))), &t, 2); }
  goto L_345d14;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_345cf0(0x345cf0UL, (void *)&asm_345cf0);
