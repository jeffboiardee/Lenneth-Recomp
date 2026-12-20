#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN15CMenuCampItemMp6ActionEv @ 0x36aecc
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

static lift_x01 asm_36aecc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x326be0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN9CMenuBase11basicActionEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b2b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b2b0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (252))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36af40;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_36afc8;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc3acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog6updateEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_36b00c;
  x[1] = (uint32_t)(0xaULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc36cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialog5closeEi
  x[8] = (uint32_t)(0xffffffffffffffffULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (248))), &t, 4); }
  goto L_36b2b0;
L_36af40:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b5280UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule6updateEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4fe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule23getLoopScrollAttachmentEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b616cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20LoopScrollAttachment16checkChangeEventEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36af70;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4fe0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule23getLoopScrollAttachmentEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b617cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20LoopScrollAttachment14getChangeCountEv
  { uint32_t t = (uint32_t)((uint32_t)x[0]); memcpy((void *)((x[19] + (304))), &t, 4); }
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36a734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15CMenuCampItemMp12buttonUpdateEv
L_36af70:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_36af84;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager14IsButtonCancelEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b110;
L_36af84:;
  x[0] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 4); v[0] = (u128)t; }
  { double a = lift_f32(v[0]), b = 0.0; if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_36afa4;
  x[8] = (uint32_t)(0xcccdULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3dcc0000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (80))), &t, 4); }
L_36afa4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[20] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (76))), &t, 1); }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain17getBackSceneStateEv
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39b8d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain11changeSceneENS_11SCENE_STATEES0_
  goto L_36b2b0;
L_36afc8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b098;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (132))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b098;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (192))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule22resetScrollAutoMoveValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b0dc;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  goto L_36b0d8;
L_36b00c:;
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b9668UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZNK22CommonDialogWindowBase11IsFullCloseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b2b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (240))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_36b030;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3bc104UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CommonDialogD1Ev
  x[0] = x[20];
  lift_delete((void *)x[0]);
L_36b030:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (248))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (240))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_36b2b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule22resetScrollAutoMoveValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b06c;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_36b06c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (252))), &t, 1); }
  goto L_36b2b0;
L_36b098:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (208))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b1cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (144))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b1cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (208))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule22resetScrollAutoMoveValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b0dc;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
L_36b0d8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_36b0dc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (252))), &t, 1); }
L_36b104:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36a734UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15CMenuCampItemMp12buttonUpdateEv
  goto L_36b2b0;
L_36b110:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b254;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x98ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (224))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (472))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39f550UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN18CMenuCampMPConvertC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_36b168;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_36b168:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b1a0;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
L_36b19c:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[23]), &t, 8); }
L_36b1a0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  x[10] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[10]);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (252))), &t, 1); }
  goto L_36b2b0;
L_36b1cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b2b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (148))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b2b0;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (224))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule22resetScrollAutoMoveValEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b210;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[21]), &t, 8); }
L_36b210:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (96))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (31));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[9] = (uint32_t)((uint32_t)x[9] & 0xffffffe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  x[9] = (uint32_t)(0x14ULL);
  x[8] = x[20] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (113))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (216))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (252))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (149))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_36b104;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (416))), 4); x[1] = (uint64_t)t; }
  x[2] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  goto L_36b2ac;
L_36b254:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b270;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[1] = (uint32_t)(0x1ULL);
  goto L_36b2a4;
L_36b270:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (440))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b28c;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[1] = (uint32_t)(0x2ULL);
  goto L_36b2a4;
L_36b28c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b2dc;
  x[0] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[1] = (uint32_t)(0x3ULL);
L_36b2a4:;
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
L_36b2ac:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36a03cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15CMenuCampItemMp12ChangeScreenENS_11SCREEN_MODEEb
L_36b2b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_36b8f8;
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
L_36b2dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (232))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b4f10UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12ScrollModule8isScrollEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_36b2b0;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (416))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_36b42c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_36b398;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_36b2b0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_36b2b0;
  x[25] = 0xaaaaaaaaaaaaaaaaULL;
  x[21] = 0ULL;
  x[20] = x[19] + (280);
  x[23] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0x18ULL);
  x[25] = (x[25] & ~0xffffULL) | 0xaaabULL;
L_36b328:;
  x[9] = x[21] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b35c;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[10] = x[8] + x[21] * x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_36b820;
L_36b35c:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[9] = x[21] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_36b63c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_36b328;
  goto L_36b2b0;
L_36b398:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_36b2b0;
  x[25] = 0xaaaaaaaaaaaaaaaaULL;
  x[20] = 0ULL;
  x[21] = x[19] + (280);
  x[23] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0x18ULL);
  x[25] = (x[25] & ~0xffffULL) | 0xaaabULL;
L_36b3bc:;
  x[9] = x[20] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b3f0;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b904;
  x[10] = x[8] + x[20] * x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_36b6f0;
L_36b3f0:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b904;
  x[9] = x[20] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_36b4c0;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_36b3bc;
  goto L_36b2b0;
L_36b42c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_36b2b0;
  x[25] = 0xaaaaaaaaaaaaaaaaULL;
  x[21] = 0ULL;
  x[20] = x[19] + (280);
  x[23] = (uint32_t)(0x1ULL);
  x[24] = (uint32_t)(0x18ULL);
  x[25] = (x[25] & ~0xffffULL) | 0xaaabULL;
L_36b450:;
  x[9] = x[21] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e8094UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsReleaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_36b484;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[10] = x[8] + x[21] * x[24];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (16))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] != 0) goto L_36b788;
L_36b484:;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[9] = x[21] * x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e80bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9IsLongTapEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_36b588;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[21] = (uint32_t)((uint32_t)x[23]);
  x[23] = (uint32_t)((uint32_t)x[23] + (1));
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[9] = x[9] * x[25];
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_36b450;
  goto L_36b2b0;
L_36b4c0:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x98ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (208))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  x[9] = x[20];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[20] = x[0];
  if ((!fc || fz)) goto L_36b90c;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x35f714UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CampDataBaseManager18getEquTypeByItemIDEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[4] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[3] = (uint64_t)t; }
  x[2] = (uint32_t)((uint32_t)x[0]);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3872a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19CMenuCampEquExplainC1EiiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (200))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[20] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_36b550;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (80))), &t, 4); }
L_36b550:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  x[1] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b1a0;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  goto L_36b19c;
L_36b588:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x88ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (192))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  x[9] = x[21];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[0];
  if ((!fc || fz)) goto L_36b914;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37016cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20CMenuCampItemExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  x[1] = x[21];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_36b608;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (80))), &t, 4); }
L_36b608:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[1] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b1a0;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  goto L_36b19c;
L_36b63c:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  x[8] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)(0x88ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (192))), &t, 1); }
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  x[9] = x[21];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[0];
  if ((!fc || fz)) goto L_36b91c;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[9] * x[10];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 0), 8); x[3] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (104))) + 8), 8); x[2] = (uint64_t)t; }
  x[0] = x[21];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x37016cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN20CMenuCampItemExplainC1EiP13CMenuCampMainP19CampDataBaseManager
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((x[19] + (184))), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (80))), 4); v[0] = (u128)t; }
  v[1] = (u128)(uint64_t)(0x3f800000ULL);
  x[1] = x[21];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (84))), &t, 4); }
  { double a = lift_f32(v[0]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fz) goto L_36b6bc;
  x[8] = (uint32_t)(0x6666ULL);
  x[8] = (uint32_t)(((uint32_t)x[8] & ~0xffff0000ULL) | 0x3f660000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[1] + (80))), &t, 4); }
L_36b6bc:;
  x[21] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[1] + (76))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (112))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x39cd88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13CMenuCampMain8AddSceneEP13CMenuCampBase
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac35b8UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_36b1a0;
  x[0] = (uint32_t)(0x2e0ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e3b88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSSBPManagerC1Ev
  goto L_36b19c;
L_36b6f0:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b904;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[20] * x[10];
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[21] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[20] = (uint64_t)t; }
  x[8] = x[8] + (x[21] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36ba40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_36ba40
  x[0] = sp;
  x[1] = sp + (24);
  x[23] = sp;
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_36b8b4;
L_36b788:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[21] * x[10];
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[21] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[20] = (uint64_t)t; }
  x[8] = x[8] + (x[21] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36ba40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_36ba40
  x[0] = sp;
  x[1] = sp + (24);
  x[23] = sp;
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
  goto L_36b8b4;
L_36b820:;
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327878UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager9SoundPlayEi
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 0), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[19] + (280))) + 8), 8); x[9] = (uint64_t)t; }
  x[10] = 0xaaaaaaaaaaaaaaaaULL;
  x[10] = (x[10] & ~0xffffULL) | 0xaaabULL;
  x[9] = x[9] - x[8];
  x[9] = (uint64_t)((int64_t)x[9] >> 3);
  x[10] = x[9] * x[10];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_36b8fc;
  x[10] = (uint32_t)(0x18ULL);
  x[8] = x[8] + x[21] * x[10];
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 4); x[21] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3af0UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (168))), 8); x[20] = (uint64_t)t; }
  x[8] = x[8] + (x[21] << 5);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (-32))), 4); x[8] = (uint64_t)t; }
  x[0] = sp + (24);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[8] + 1) : (uint64_t)(uint32_t)x[8]);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[2] = (uint64_t)&LIFT_DATA_AT(0x91c658UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x36ba40UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // FUN_36ba40
  x[0] = sp;
  x[1] = sp + (24);
  x[23] = sp;
  lift_string_lift_string((void *)x[0], (const char *)x[1]);
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[9] = (uint64_t)t; }
  x[10] = x[23] | 0x1ULL;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0x1ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[2] = (fz) ? (uint64_t)x[10] : (uint64_t)(x[9]);
  x[1] = (uint32_t)(0x4ULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7a24UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE9SetStringEiPKcz
L_36b8b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)(sp), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_36b8c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (16))), 8); x[0] = (uint64_t)t; }
  lift_delete((void *)x[0]);
L_36b8c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (472))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e5dacUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE11ChangeAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e7fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8CSprSSBP10StInfoSSAE18SetAutoButtonAnimeEib
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x101ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (5))), &t, 2); }
  goto L_36b104;
L_36b8f8:;
  abort();
L_36b8fc:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_36b904:;
  x[0] = x[21];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_36b90c:;
  x[0] = x[21];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_36b914:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
L_36b91c:;
  x[0] = x[20];
  abort();  // _ZNKSt6__ndk120__vector_base_commonILb1EE20__throw_out_of_rangeEv
  goto L_36b974;
L_36b974:;
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_36aecc(0x36aeccUL, (void *)&asm_36aecc);
