#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _ZN6WldMap14SeqPointDecideEPNS_8MAINWORKE @ 0x4d82cc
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

static lift_x01 asm_4d82cc(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  x[8] = (uint32_t)(0x3fd0ULL);
  x[20] = x[0] + x[8];
  { int8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_4d8674;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[9] = (uint64_t)t; }
  x[11] = 0x4d831cULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x911768UL) + (x[8] << 0))), 1); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[19] = x[0];
  x[21] = x[9] + (-1);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x911768UL);
  switch (x[11]) { case 0x4d831cULL: goto L_4d831c; case 0x4d8324ULL: goto L_4d8324; case 0x4d837cULL: goto L_4d837c; case 0x4d8408ULL: goto L_4d8408; case 0x4d845cULL: goto L_4d845c; case 0x4d847cULL: goto L_4d847c; case 0x4d84a0ULL: goto L_4d84a0; case 0x4d84fcULL: goto L_4d84fc; case 0x4d852cULL: goto L_4d852c; default: abort(); }  // jump table
L_4d831c:;
  x[0] = (uint32_t)(0x1ULL);
  goto L_4d8678;
L_4d8324:;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0198UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SoundEffectEii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0940UL)), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[1] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4ddb34UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12TownNameDisp5SetupEi
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x3ULL);
  x[2] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8CharMakeENS_5WM_CDENS_5WM_CMEi
  if (x[0] == 0) goto L_4d8368;
  x[8] = (uint32_t)(0x18ULL);
  x[9] = (uint32_t)(0x90ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (56))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (68))), &t, 4); }
L_4d8368:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (224))), &t, 1); }
  x[9] = (uint32_t)(0x8ULL);
  goto L_4d84f4;
L_4d837c:;
  x[0] = (uint32_t)(0xbULL);
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8CharMakeENS_5WM_CDENS_5WM_CMEi
  if (x[0] == 0) goto L_4d83a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911758UL)), 8); v[0] = (u128)t; }
  x[8] = (uint32_t)(0x707ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (132))), &t, 2); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (135))), &t, 1); }
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (64))), &t, 8); }
L_4d83a8:;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x5ULL);
  x[2] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8CharMakeENS_5WM_CDENS_5WM_CMEi
  if (x[0] == 0) goto L_4d83d4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x911760UL)), 8); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x118ULL);
  { uint64_t t = (uint64_t)((uint64_t)(v[0] & 0xffffffffffffffffULL)); memcpy((void *)((x[0] + (52))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[0] + (84))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[0] + (84))) + 4), &t, 4); }
L_4d83d4:;
  x[0] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x6ULL);
  x[2] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap8CharMakeENS_5WM_CDENS_5WM_CMEi
  if (x[0] == 0) goto L_4d83f8;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (84))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (88))), &t, 4); }
L_4d83f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  x[9] = (uint32_t)(0x10ULL);
  goto L_4d84f4;
L_4d8408:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1868UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac05c0UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[9]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_4d8430;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x2ee868UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN7CCursor12IsBackButtonEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d8560;
L_4d8430:;
  x[0] = (uint32_t)(0x3ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0198UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SoundEffectEii
  x[8] = (uint32_t)(0x2ULL);
  x[9] = (uint32_t)(0x8ULL);
  x[10] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (224))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (210))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (221))), &t, 1); }
  goto L_4d8678;
L_4d845c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (899))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d8674;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d3840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqCameraMoveEv
  x[8] = (uint32_t)(0xa0ULL);
  x[9] = (uint32_t)(0x40ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (870))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (882))), &t, 2); }
  goto L_4d8518;
L_4d847c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (899))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d8674;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1f80UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap9ChkFadeOKEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d8674;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0a98UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12ChkAllReadOKEv
  if ((uint32_t)x[0] == 0) goto L_4d8678;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e1a04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap7PointInEv
  x[0] = (uint32_t)(0ULL);
  goto L_4d8678;
L_4d84a0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (864))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ffULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_4d84b4;
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (224))), &t, 1); }
L_4d84b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (899))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_4d8674;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d3840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqCameraMoveEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4028UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[0] = (uint32_t)(0ULL);
  x[8] = x[9] + x[21] * x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x18000ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (860))), &t, 4); }
  x[9] = (uint32_t)(0x20ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  x[8] = (uint32_t)((uint32_t)x[8] + (-2097152));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (852))), &t, 4); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint64_t)t; }
L_4d84f4:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (210))), &t, 2); }
  goto L_4d8520;
L_4d84fc:;
  x[0] = (uint32_t)(0xb4ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0158UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap12MusicFadeOutEi
  x[0] = (uint32_t)(0xffffffULL);
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x70aULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d1e68UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqFadeNormalEjiii
L_4d8518:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
L_4d8520:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (221))), &t, 1); }
  goto L_4d8678;
L_4d852c:;
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0xaULL);
  x[0] = x[19];
  x[21] = (uint32_t)(0x2ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d460cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13SeqWarningExpEPNS_8MAINWORKEii
  if ((uint32_t)x[0] == 0) goto L_4d8678;
  x[8] = (uint32_t)(0x8ULL);
  x[9] = (uint32_t)(0xffULL);
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[20] + (224))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (210))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (221))), &t, 1); }
  goto L_4d8678;
L_4d8560:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[22] + (2))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a48UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[9] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[8]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_4d8674;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[8] + (1));
  x[1] = (uint32_t)((uint32_t)x[0]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cf42cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap10PeriodPlusEii
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_4d868c;
  x[0] = (uint32_t)(0x2ULL);
  x[1] = (uint32_t)(0x40ULL);
  x[22] = (uint32_t)(0x2ULL);
  x[23] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0198UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SoundEffectEii
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11GControlPad8_setModeEi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4cfa60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap15SetForgetCaveNoEi
  { uint8_t t = 0; memcpy(&t, (const void *)(x[20]), 1); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e18a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap17PointFileDataMakeEi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac41b8UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06c8UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e07a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11ReqFileReadEiNS_11WM_READTYPEE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16520))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x15ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4df840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap7ReqMoveEPNS_8CHARWORKEs
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d3840UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap13ReqCameraMoveEv
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4028UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x18ULL);
  x[10] = (uint32_t)(0x600ULL);
  x[8] = x[9] + x[21] * x[8];
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)((uint32_t)x[9] << 12);
  { uint32_t t = (uint32_t)((uint32_t)x[2]); memcpy((void *)((x[19] + (844))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)((uint32_t)x[9] << 12);
  { uint32_t t = (uint32_t)((uint32_t)x[3]); memcpy((void *)((x[19] + (848))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0xffffffffffffff00ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (870))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (832))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x100ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (836))), 4); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 12);
  x[0] = (uint32_t)((uint32_t)x[10] & 0xfffff000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-8388608));
  x[1] = (uint32_t)((uint32_t)x[9] & 0xfffff000ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[19] + (882))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (852))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4d8bd8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap7GetHokoEiiii
  x[8] = (uint32_t)((uint32_t)x[0]);
  x[8] = (uint32_t)((uint32_t)x[8] + (1024));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (874))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (221))), 1); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (228))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (224))), &t, 1); }
  goto L_4d8520;
L_4d8674:;
  x[0] = (uint32_t)(0ULL);
L_4d8678:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return lift_x01{x[0], x[1]};
L_4d868c:;
  x[0] = (uint32_t)(0x4ULL);
  x[1] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e0198UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6WldMap11SoundEffectEii
  x[8] = (uint32_t)(0x7ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[20] + (224))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (221))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0c98UL)), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4d86c8;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[20]), &t, 8); }
L_4d86c8:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323418UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase32setIsWorldMapNotEnterDialogStartEbi
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[19] = (uint64_t)t; }
  if (x[19] != 0) goto L_4d86f4;
  x[0] = (uint32_t)(0xa68ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3215d8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBaseC1Ev
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(x[20]), &t, 8); }
L_4d86f4:;
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x323444UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11CVPDataBase32setIsWorldMapNotEnterDialogCloseEb
  x[0] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3b2008UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN11GControlPad8_setModeEi
  x[0] = (uint32_t)(0ULL);
  goto L_4d8678;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_4d82cc(0x4d82ccUL, (void *)&asm_4d82cc);
