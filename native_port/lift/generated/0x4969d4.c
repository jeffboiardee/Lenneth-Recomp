#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN22CMenuCampCharaStateAbi6ActionEv @ 0x3969d4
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

static lift_x01 asm_3969d4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-336);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (272))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (272))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (288))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (288))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (304))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (304))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (320))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (320))) + 8), &t, 8); }
  x[29] = sp + (320);
  x[22] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-72))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326be0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11basicActionEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_397028;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_397028;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (320))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_396a58;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (400))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_396ea8;
L_396a24:;
  if ((uint32_t)x[8] == 0) goto L_396ab0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (464))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_397028;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_396edc;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  goto L_396ed8;
L_396a58:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (328))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_396a6c;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager14IsButtonCancelEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396b24;
L_396a6c:;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_396a8c;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_396a8c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain17getBackSceneStateEv
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[20];
L_396aa4:;
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39b8d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain11changeSceneENS_11SCENE_STATEES0_
  goto L_397028;
L_396ab0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 8), 8); x[9] = (uint64_t)t; }
  x[20] = x[19] + (408);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_397290;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396ae8;
  if (x[9] == 0) goto L_397290;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_396ae8;
  x[23] = 0ULL;
  goto L_396bdc;
L_396ae8:;
  x[9] = (uint64_t)((int64_t)x[9] >> 4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_397290;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (16))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 4);
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396ba8;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_397290;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (28))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_396ba8;
  x[23] = (uint32_t)(0x1ULL);
  goto L_396bdc;
L_396b24:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (336))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_396b40;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (336))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396ce8;
L_396b40:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (352))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (352))), &t, 4); }
  if ((fz || fn != fv)) goto L_396c8c;
L_396b54:;
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (356))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (352))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (376))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (376))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (fz) goto L_396d74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[9] = (uint64_t)t; }
  x[11] = 0ULL;
  x[0] = x[19] + (376);
  x[10] = (uint64_t)((int64_t)x[10] >> 2);
  x[12] = (uint32_t)(0x1ULL);
L_396b88:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[11] << 2))), 4); x[13] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_396d7c;
  x[11] = (uint32_t)((uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[12] + (1));
  if ((fc && !fz)) goto L_396b88;
  goto L_396da0;
L_396ba8:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_397290;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396c68;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 4);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_397290;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (44))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_396c68;
  x[23] = (uint32_t)(0x2ULL);
L_396bdc:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_396c08;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[24]), &t, 8); }
L_396c08:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)(0x90ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (113))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (408))) + 8), 8); x[9] = (uint64_t)t; }
  x[21] = x[0];
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[23]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_39729c;
  x[8] = x[8] + (x[23] << 4);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3647c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampAbiExplainC1EiP13CMenuCampMainP19CampDataBaseManager
L_396c60:;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (464))), &t, 8); }
  goto L_396ff0;
L_396c68:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396ca4;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x363d5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager14changeAbiOrderEi
  goto L_396de8;
L_396c8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (356))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_397028;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (336))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_396b54;
  goto L_397028;
L_396ca4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (440))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396df4;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_396cdc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (164))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_397154;
L_396cdc:;
  x[8] = (uint32_t)((uint32_t)x[1] + ((uint32_t)x[1] << 2));
  x[21] = (uint32_t)((uint32_t)x[8] << 1);
  goto L_397158;
L_396ce8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 8); x[0] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (356))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (352))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE7IsTouchEPNS_8StSprVecE
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_396d0c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396e94;
L_396d0c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (360))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (360))), &t, 4); }
  if ((fz || fn != fv)) goto L_396e30;
L_396d20:;
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (364))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (360))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (376))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (376))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  if (fz) goto L_396d74;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[9] = (uint64_t)t; }
  x[12] = 0ULL;
  x[0] = x[19] + (376);
  x[10] = (uint64_t)((int64_t)x[10] >> 2);
  x[11] = (uint32_t)(0x1ULL);
L_396d54:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[12] << 2))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_397144;
  x[12] = (uint32_t)((uint32_t)x[11]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (1));
  if ((fc && !fz)) goto L_396d54;
  goto L_396da0;
L_396d74:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[9] = (uint64_t)t; }
  goto L_396da0;
L_396d7c:;
  x[9] = x[10] + (-1);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_396d98;
  x[9] = (uint32_t)((uint32_t)x[12]);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3972ac;
  x[8] = x[8] + (x[9] << 2);
L_396d98:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
L_396d9c:;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (368))), &t, 4); }
L_396da0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (420))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (164))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)((uint32_t)x[9] & ~(uint64_t)(uint32_t)((uint32_t)x[8] >> 1));
  x[1] = (uint32_t)((uint32_t)x[10] + (-1));
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (400))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (160))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e74d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE4PlayEb
L_396de8:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x395f20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN22CMenuCampCharaStateAbi12UpDateScreenEv
  goto L_397028;
L_396df4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396e48;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_396e20;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_396e20:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  x[1] = (uint32_t)(0x1eULL);
  goto L_396aa4;
L_396e30:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (364))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_397028;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_396d20;
  goto L_397028;
L_396e48:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_397028;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_396e84;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (8);
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (164))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 2) & 1) != 0) goto L_397224;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[8] = (uint64_t)t; }
L_396e84:;
  x[9] = (uint32_t)(0xaULL);
  x[10] = (uint32_t)(0ULL | 0x6ULL);
  x[20] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[8] * (uint32_t)x[9]);
  goto L_397228;
L_396e94:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (320))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (364))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[19] + (360))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (400))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_396a24;
L_396ea8:;
  if ((uint32_t)x[8] == 0) goto L_396f10;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (504))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (136))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_397028;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_396edc;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
L_396ed8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_396edc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[0] = x[19];
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x395f20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN22CMenuCampCharaStateAbi12UpDateScreenEv
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (320))), &t, 1); }
  goto L_397028;
L_396f10:;
  x[23] = 0ULL;
  x[24] = 0ULL;
  x[20] = x[19] + (472);
  goto L_396f30;
L_396f20:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[23] = x[23] + (16);
  if (fz) goto L_397054;
L_396f30:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_397290;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[23] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_396f20;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_397290;
  x[8] = x[8] + x[23];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (12))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_396f20;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_396f94;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[25]), &t, 8); }
L_396f94:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)(0x90ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (113))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (472))) + 8), 8); x[9] = (uint64_t)t; }
  x[21] = x[0];
  x[9] = x[9] - x[8];
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)((uint64_t)((int64_t)x[9] >> 4)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_3972a4;
  x[8] = x[8] + x[23];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4328UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN21CMenuCampSpellExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (504))), &t, 8); }
L_396ff0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_397010;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (80))), &t, 4); }
L_397010:;
  x[20] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[21] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  x[1] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint8_t t = (uint8_t)((uint32_t)x[20]); memcpy((void *)((x[19] + (320))), &t, 1); }
L_397028:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_397298;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (320))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (304))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (288))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (272))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (336);
  return lift_x01{x[0], x[1]};
L_397054:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (496))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_397090;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_397080;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_397080:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  x[1] = (uint32_t)(0x1fULL);
  goto L_396aa4;
L_397090:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (496))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_397028;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_3970c8;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_3970c8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[11]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  x[8] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (224))), 1); x[21] = (uint64_t)t; }
  x[0] = (uint32_t)(0x90ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (368))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[9] = (uint64_t)t; }
  x[20] = x[0];
  x[8] = sp + (8);
  x[0] = x[9];
  x[23] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  x[8] = x[23] + x[21];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (160))), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a4328UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN21CMenuCampSpellExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (504))), &t, 8); }
  goto L_3971d4;
L_397144:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_397210;
  x[9] = x[10] + (-1);
  goto L_39721c;
L_397154:;
  x[21] = (uint32_t)(0x104ULL);
L_397158:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[8] = sp + (8);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x362160UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager12getCharaInfoEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[24] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((sp + (163))), 1); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_39718c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[24]), &t, 8); }
L_39718c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)(0x90ULL);
  x[21] = (uint32_t)((uint32_t)x[21] + ((uint32_t)x[23] << 1));
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (113))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3647c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampAbiExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (464))), &t, 8); }
L_3971d4:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_3971f4;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_3971f4:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (320))), &t, 1); }
  goto L_397028;
L_397210:;
  x[9] = (uint32_t)((uint32_t)x[11] + (-2));
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_3972ac;
L_39721c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 2))), 4); x[9] = (uint64_t)t; }
  goto L_396d9c;
L_397224:;
  x[20] = (uint32_t)(0x10aULL);
L_397228:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[21] = (uint64_t)t; }
  if (x[21] != 0) goto L_39724c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[21] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(x[23]), &t, 8); }
L_39724c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[0] = (uint32_t)(0x90ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[21] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (113))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[21] = x[0];
  x[1] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3647c4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampAbiExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  goto L_396c60;
L_397290:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_397298:;
  abort();
L_39729c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3972a4:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_3972ac:;
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
  goto L_3972e4;
L_3972e4:;
  x[19] = x[0];
  x[0] = x[21];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_3969d4(0x3969d4UL, (void *)&asm_3969d4);
