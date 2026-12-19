#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN16Lib_SceneManager4initEv @ 0x2df8e0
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

static lift_x01 asm_2df8e0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)((sp + (-48)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp + (-48)) + 8), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6facc4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d5Layer4initEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_2dfab0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac03a0UL)), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x300fe4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib11Lib_Display14setDisplaySizeEi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (312))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0660UL)), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x701634UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d4Node14scheduleUpdateEv
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2df304UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN15Lib_GameManager6createEPN7cocos2d5LayerE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfac4;
L_2df944:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x30254cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInput14initMultiTouchEPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2578UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfb0c;
L_2df964:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4868UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (24))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a30UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a62fcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Debugs9initLabelEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a90UL)), 8); x[20] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfb54;
L_2df990:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[22] = (uint64_t)t; }
  x[0] = (uint32_t)(0x2ULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[22] + (4800))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x6ed1a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7cocos2d8DrawNode6createEi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[22] + (4800))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[22] + (3208))), &t, 8); }
  x[1] = x[0];
  x[2] = (uint32_t)(0x100ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[0] = x[8];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (512))), 8); x[9] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[9]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfb9c;
L_2df9d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cf7ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManager4initEv
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3af550UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13WindowManager11getInstanceEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3af95cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13WindowManager8setLayerEPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3a60UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_2dfa0c;
  x[0] = (uint32_t)(0x30ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b0c20UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19SpriteNumberManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_2dfa0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b0d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN19SpriteNumberManager8setLayerEPN7cocos2d4NodeE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfbe4;
L_2dfa28:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c90UL)), 8); x[0] = (uint64_t)t; }
  x[1] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2f81f0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib23Lib_GameControllerInput26registerControllerListenerEPN7cocos2d4NodeE
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x304d18UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss10SS5Manager11getInstanceEv
  x[1] = (uint32_t)(0x400ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x305048UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN2ss10SS5Manager18createEffectBufferEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[8]), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 0) & 1) == 0) goto L_2dfc10;
L_2dfa54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3d0da0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN10VirtualPad4initEv
  x[20] = x[19] + (744);
  x[0] = (uint32_t)(0x88ULL);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (744))), &t, 8); }
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x31f200UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN13DownloadSceneC1Ev
  x[0] = x[20];
  x[1] = (uint32_t)(0ULL);
  x[2] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2dfd58UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib15Lib_TaskManager8addSceneEiPNS0_10TaskObjectE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xb1d698UL)), 8); x[8] = (uint64_t)t; }
  x[19] = (uint64_t)&LIFT_DATA_AT(0xb1d000UL);
  if (x[8] != 0) goto L_2dfaa8;
  x[0] = (uint32_t)(0x8ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1128UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN18BackKeyAnimManagerC2Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (1688))), &t, 8); }
L_2dfaa8:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_2dfab4;
L_2dfab0:;
  x[0] = (uint32_t)(0ULL);
L_2dfab4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return lift_x01{x[0], x[1]};
L_2dfac4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2df944;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2e1400UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN8fine_lib14Lib_MultiInputC2Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4b18UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2628UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac38c0UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2df944;
L_2dfb0c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2578UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2df964;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a30UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3a5ae8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6DebugsC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4ec8UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1a30UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2578UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2df964;
L_2dfb54:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a90UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2df990;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cf5d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac19d8UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a90UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2df990;
L_2dfb9c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a90UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2df9d0;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3cf5d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11FontManagerC1Ev
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac19d8UL)), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1d30UL)), 8); x[1] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2a90UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2df9d0;
L_2dfbe4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2dfa28;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2c90UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1548UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2dfa28;
L_2dfc10:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  x[0] = (*(volatile uint8_t *)x[0] == 0) ? 1 : 0;  // __cxa_guard_acquire (single-threaded)
  if ((uint32_t)x[0] == 0) goto L_2dfa54;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac21c0UL)), 8); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4a28UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x43f00000ULL);
  x[9] = (uint32_t)(0xffffffff80808080ULL);
  v[0] = ((u128)0x0ULL << 64) | (u128)0x0ULL;
  x[8] = x[8] + (16);
  { uint64_t e = (uint32_t)((uint32_t)x[10]); v[1] = lift_vsplat(e, 4); }
  x[10] = x[1];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[1] + (26))), &t, 4); }
  x[9] = (uint32_t)(0xcULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (8))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((x[1] + (8))) + 8), &t, 8); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[1] + (24))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (30))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (46))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (62))), &t, 16); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (77))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (88))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (104))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (120))), &t, 16); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (136))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[1] + (144))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (168))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (184))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (200))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (216))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[1] + (227))), &t, 16); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[1]), &t, 8); }
  { u128 t = (u128)(v[1]); memcpy((void *)((x[1] + (148))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[10] + (248)), &t, 16); }
  x[10] = x[10] + (248);
  x[8] = x[1] + (340);
  { u128 t = (u128)(v[0]); memcpy((void *)((x[10] + (76))), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (48))) + 16), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 0), &t, 16); }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[10] + (16))) + 16), &t, 16); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[8]), &t, 8); }
  x[8] = (uint32_t)(0x101ULL);
  x[9] = x[1] + (349);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[1] + (348))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[9]), &t, 4); }
  x[8] = x[1] + (356);
  x[9] = x[1] + (364);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2cc0UL)), 8); x[0] = (uint64_t)t; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xa784e0UL);
  x[0] = 0;  // __cxa_atexit: static destructors are not run at exit
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2ca8UL)), 8); x[0] = (uint64_t)t; }
  *(volatile uint8_t *)x[0] = 1;  // __cxa_guard_release
  goto L_2dfa54;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_2df8e0(0x2df8e0UL, (void *)&asm_2df8e0);
