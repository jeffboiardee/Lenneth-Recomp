#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x51f55c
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

static lift_x01 asm_51f55c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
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
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (2007))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (423))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (2054))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (2187))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (6584))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (793))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520d60UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17CompSet_NewMotionP11CHAR_ACTIONi
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x913f4cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = (uint32_t)(0x17ULL);
  x[2] = (uint32_t)(0x7f40ULL);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x3fe820UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6PlaySEjst
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5c48UL)), 8); x[20] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[2] = (uint32_t)(0x7fULL);
  x[3] = (uint32_t)(0x40ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0x2080ULL);
  x[5] = (uint32_t)(0ULL);
  x[0] = x[8];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c8994UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver13ChangeParamSEEjhhsh
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0098UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_51f614;
  x[9] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (48))), &t, 4); }
L_51f614:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1704))), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_51f658;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (32))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_51f658;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 4); x[1] = (uint64_t)t; }
  if ((uint32_t)x[1] == 0) goto L_51f644;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4c75a8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CSoundDriver6StopSEEj
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1704))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (32))), 8); x[0] = (uint64_t)t; }
L_51f644:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54391cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Delete_ObjectBufferPv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1704))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (32))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (1704))), &t, 8); }
L_51f658:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_51f6c4;
  if ((uint32_t)x[9] != 0) goto L_51f6c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (2008))), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (20))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-281));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_51f7ac;
L_51f680:;
  x[9] = (uint32_t)((uint32_t)x[8] + (-600));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_51f6a0;
  x[10] = (uint32_t)(0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[10] << ((uint32_t)x[9] & 31));
  x[10] = (uint32_t)(0x43ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[9]) & (uint32_t)((uint32_t)x[10]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_51f7b4;
L_51f6a0:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x170ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51f7b4;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2329))), &t, 1); }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0xaULL);
  x[0] = x[19];
  goto L_51f7cc;
L_51f6c4:;
  if ((uint32_t)x[9] == 0) goto L_51f6e0;
L_51f6c8:;
  x[9] = (uint32_t)(0x1a1aULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (2329))), &t, 1); }
  goto L_51f7bc;
L_51f6e0:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5454d0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_CloseUpChrP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[20] = (uint32_t)(0x1a1aULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[5] = (uint32_t)(0x3cULL);
  x[6] = (uint32_t)(0x1eULL);
  x[4] = (uint32_t)((uint32_t)x[8] + (-1));
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52c9e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z23Set_ChargeEffectControlP11CHAR_ACTIONiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[8] = (uint64_t)&LIFT_DATA_AT(0x913f1aUL) + (x[8] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (-2))), 2); x[1] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2189))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3d58UL)), 8); x[3] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913f1aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51816cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_PlayVoiceP11CHAR_ACTIONiiPv
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[19] + (32))), &t, 8); }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0xaULL);
  x[0] = x[19];
  x[4] = (uint32_t)(0ULL);
  { uint64_t t = (uint64_t)(0x52db28ULL); memcpy((void *)((x[19] + (8))), &t, 8); }
  x[8] = 0x52db28ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5085f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_CharFadeP11CHAR_ACTIONbiii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[20] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_51fa38;
  x[10] = 0x51f794ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913c0fUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913c0fUL);
  switch (x[10]) { case 0x51f794ULL: goto L_51f794; case 0x51f9d0ULL: goto L_51f9d0; case 0x51f9e4ULL: goto L_51f9e4; case 0x51f9f8ULL: goto L_51f9f8; default: abort(); }  // jump table
L_51f794:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x913f5cUL);
  goto L_51fa24;
L_51f7ac:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_51f680;
L_51f7b4:;
  x[8] = (uint32_t)(0x2ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2329))), &t, 1); }
L_51f7bc:;
  x[1] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x3cULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
L_51f7cc:;
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5085f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_CharFadeP11CHAR_ACTIONbiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[20] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[21] = (uint32_t)(int32_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_51f948;
  x[8] = (uint32_t)((uint32_t)x[20] & 0xffffULL);
  x[9] = (uint32_t)((uint32_t)x[21] & 0xffffULL);
  x[11] = (uint32_t)(0x32ULL);
  x[12] = (uint32_t)(0x5aULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (26))), &t, 2); }
  { uint64_t t = (uint64_t)(0x52de80ULL); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (28))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (78))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (82))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a1aULL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[8] = (uint64_t)t; }
  x[8] = x[8] + (x[8] << 1);
  x[8] = x[8] + (-3);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914098UL) + x[8];
  x[8] = (uint64_t)&LIFT_DATA_AT(0x91408cUL) + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 1); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[11] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2))), 1); x[8] = (uint64_t)t; }
  x[22] = x[0];
  x[26] = (uint32_t)(0x8ULL);
  x[27] = (uint32_t)(0x14ULL);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x32ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[6] = (uint64_t)&LIFT_DATA_AT(0xb0fd64UL);
  x[7] = (uint64_t)&LIFT_DATA_AT(0x914074UL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd72UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd74UL)), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd75UL)), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xb0fd77UL)), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x914084UL)); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)((uint64_t)&LIFT_DATA_AT(0x91407cUL)); memcpy((void *)((sp) + 8), &t, 8); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0xb0fd64UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x914074UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0x91407cUL);
  x[25] = (uint64_t)&LIFT_DATA_AT(0x914084UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (30))), &t, 2); }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x4bULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[6] = x[23];
  x[7] = x[24];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (32))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[26]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)((sp) + 8), &t, 8); }
  x[7] = x[24];
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x64ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)(0ULL);
  x[3] = (uint32_t)((uint32_t)x[21]);
  x[6] = x[23];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  { uint16_t t = (uint16_t)((uint32_t)x[0]); memcpy((void *)((x[22] + (34))), &t, 2); }
L_51f948:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x4b0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[8] + (6704))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6688))), &t, 8); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a20ULL);
  x[8] = x[8] + x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[8] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (14))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2189))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (413))), &t, 1); }
  if ((uint32_t)x[9] == 0) goto L_51f9c4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e00UL)), 8); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  x[11] = (uint32_t)(0x2ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2002))), &t, 1); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((x[19] + (8))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (6))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x528b74UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_528b74
  goto L_51fa38;
L_51f9c4:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51eda0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Start_AttackMotionP11CHAR_ACTION
  goto L_51fa38;
L_51f9d0:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[3] = (uint64_t)&LIFT_DATA_AT(0x913f84UL);
  goto L_51fa20;
L_51f9e4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[3] = (uint64_t)&LIFT_DATA_AT(0x914024UL);
  goto L_51fa20;
L_51f9f8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x81ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[3] = (uint64_t)&LIFT_DATA_AT(0x913fd4UL);
L_51fa20:;
  x[2] = (uint32_t)(0x4ULL);
L_51fa24:;
  x[4] = (uint32_t)(0xaULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe30UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[8]), &t, 8); }
L_51fa38:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (1712))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[8] + (48))), &t, 8); }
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
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_51f55c(0x51f55cUL, (void *)&asm_51f55c);
