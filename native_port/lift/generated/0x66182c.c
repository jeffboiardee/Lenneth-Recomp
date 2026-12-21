#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z16Act_EimyAttackSpP11CHAR_ACTION @ 0x56182c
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

static lift_x01 asm_56182c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-240);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  x[29] = sp + (224);
  x[23] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[19] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  x[0] = x[20];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (410))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3cb0UL)), 8); x[27] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x19ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5621a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac42f8UL)), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4c60UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0870UL)), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4268UL)), 8); x[28] = (uint64_t)t; }
  x[10] = 0x5618ccULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x915330UL) + (x[8] << 1))), 2); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f08UL)), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3770UL)), 8); x[24] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0x915330UL);
  switch (x[10]) { case 0x5618ccULL: goto L_5618cc; case 0x5619c0ULL: goto L_5619c0; case 0x561a38ULL: goto L_561a38; case 0x561c5cULL: goto L_561c5c; case 0x561ea4ULL: goto L_561ea4; case 0x561fb8ULL: goto L_561fb8; case 0x56210cULL: goto L_56210c; case 0x5621a8ULL: goto L_5621a8; default: abort(); }  // jump table
L_5618cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[27] + (88))), 8); x[8] = (uint64_t)t; }
  if (x[8] != 0) goto L_5621a8;
  x[22] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x78ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (410))), &t, 1); }
  x[28] = x[14];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  x[8] = (uint32_t)(0xb4ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x12cULL);
  x[10] = (uint32_t)(0x1cULL);
  x[11] = (uint32_t)(0x1a28ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (-80));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27]) + 4), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (256))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[26]), &t, 4); }
  x[10] = (uint32_t)(0xffffffffffffff50ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[28]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x4b00ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[24]), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4268UL)), 8); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  x[21] = (uint32_t)(0x400ULL);
  x[1] = (uint32_t)(0x78ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[10]), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (6688))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((x[9] + (x[11] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1a20ULL);
  x[10] = x[9] + x[10];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[10] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (10))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[10] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[9] + (6704))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[0] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[20] + (2154))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524078UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Search_MotionIdPK17MOTION_FILEHEADERi
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (192))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[0]);
  x[3] = x[27] + (12);
  x[4] = x[29] + (-92);
  x[0] = x[8];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x540c04UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19GetTextureRectAdresPKviiPiS1_
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[27] + (16))), &t, 8); }
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915364UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[8] = (uint32_t)(0x19ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)((x[27] + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  goto L_5621a8;
L_5619c0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  if (!fz) goto L_5621a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1648UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5619f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
L_5619f0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a28ULL);
  x[2] = (uint32_t)(0x3cULL);
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508154UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_BgBlackOutP11CHAR_ACTIONbi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2195))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x63ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (410))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549814UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z21Free_DyanamicDataCashi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (2192))), 1); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (1998))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b108UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MagicEndStatei
  goto L_5621a8;
L_561a38:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x31ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_561a74;
  x[9] = (uint32_t)((uint32_t)x[8] << 7);
  x[10] = (uint32_t)(0xffffffffffffe830ULL);
  x[11] = (uint32_t)(0x83e1ULL);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x3e0f0000ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 37);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  x[1] = (uint32_t)((uint32_t)x[1] - (uint32_t)x[8]);
L_561a74:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fn != fv)) goto L_561a88;
  x[8] = (uint32_t)((uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[25]), &t, 4); }
L_561a88:;
  if ((uint32_t)x[8] != 0) goto L_561ae4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  x[11] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[24]), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[11] = (uint32_t)(0xffffffffffffffebULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x15ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27]) + 4), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 4); }
L_561ae4:;
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55fdb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Draw_DragonP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  if (!fz) goto L_5621a8;
  x[8] = (uint32_t)(0x2ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff90UL)), 8); x[10] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (410))), &t, 1); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0xfaULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[10]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[24]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[25] = x[23];
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0x78ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x560740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_LightP11CHAR_ACTIONiiiii
  x[4] = (uint32_t)(0x3cULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x915374UL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x915374UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x5aULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x78ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x96ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x46ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x91538eUL);
  x[24] = (uint64_t)&LIFT_DATA_AT(0x91538eUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f4b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_MoveTex2P11CHAR_ACTIONiiiiPK8tagRibon
  x[1] = (uint32_t)((uint32_t)x[21]);
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f08UL)), 8); x[21] = (uint64_t)t; }
  x[4] = (uint32_t)(0x64ULL);
  x[0] = x[20];
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = x[24];
  x[23] = x[25];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f4b0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_MoveTex2P11CHAR_ACTIONiiiiPK8tagRibon
  x[8] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0x23ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9153a8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0x5aULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9153d0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5621a8;
L_561c5c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_561cfc;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  if (!fz) goto L_561cb8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x10ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0xcULL);
  x[19] = x[25];
  x[25] = x[27];
  x[27] = x[24];
  x[24] = x[28];
  x[28] = x[14];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  x[14] = x[28];
  x[28] = x[24];
  x[24] = x[27];
  x[27] = x[25];
  x[25] = x[19];
L_561cb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[8] + (63));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  x[10] = (uint32_t)((uint32_t)x[9] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[24]), &t, 4); }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 6));
  x[9] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 6));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[27]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[27]) + 4), &t, 4); }
L_561cfc:;
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  x[19] = x[25];
  x[25] = x[27];
  x[27] = x[24];
  x[24] = x[28];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55fdb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Draw_DragonP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[24] = x[26];
  x[26] = x[27];
  x[27] = x[25];
  x[25] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[19] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  if (!fz) goto L_5621a8;
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x87ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (410))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[22] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (80))), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x915374UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x1eULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x915374UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Set_MoveTexP11CHAR_ACTIONiiiiPK8tagRibon
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9153f8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[1] = (uint32_t)(0x1eULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915408UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint64_t)&LIFT_DATA_AT(0x915418UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55f8b8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_MoveTex3P11CHAR_ACTIONiiiiPK8tagRibon
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0x10ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x560740UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_LightP11CHAR_ACTIONiiiii
  x[2] = (uint32_t)((uint32_t)x[23]);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[8] = (uint32_t)(0x400ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  x[9] = (uint32_t)(0xa0ULL);
  x[10] = (uint32_t)(0xc0ULL);
  x[3] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x5aULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)((uint32_t)x[21]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (40))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[8] = (uint32_t)(0x3cULL);
  x[9] = (uint32_t)(0x140ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[24]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[11] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5f08UL)), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x100ULL);
  x[9] = (uint32_t)((uint32_t)x[12] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = (uint32_t)((uint32_t)x[11] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[26]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x4ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x915432UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5621a8;
L_561ea4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabff90UL)), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  { uint32_t t = 0; memcpy(&t, (const void *)(x[8]), 4); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[10] = (uint64_t)t; }
  x[22] = x[25];
  x[25] = x[27];
  x[9] = (uint32_t)((uint32_t)x[9] + (24));
  x[11] = (uint32_t)((uint32_t)x[9] & 0xfffULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + ((uint64_t)(uint32_t)(uint32_t)x[11] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[9] = (uint32_t)((uint32_t)x[9] << 1);
  x[10] = (uint32_t)((uint32_t)x[9] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[10] = (uint32_t)(0x2d3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2d3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[9] = (uint32_t)((uint32_t)x[11] + (uint64_t)((int32_t)(uint32_t)x[9] >> 12));
  x[8] = (uint32_t)((uint32_t)x[8] + (-3));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(((x[27] + (4))) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(((x[27] + (4))) + 4), &t, 4); }
  x[27] = x[24];
  x[24] = x[28];
  x[28] = x[14];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55fdb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Draw_DragonP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[13] = x[27];
  x[27] = x[25];
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  if (!fz) goto L_5621a8;
  x[8] = (uint32_t)(0x19ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (410))), &t, 1); }
  x[8] = (uint32_t)(0x3cULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  x[8] = (uint32_t)(0x10ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[26]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[28]), &t, 4); }
  x[9] = (uint32_t)(0x1eULL);
  x[10] = (uint32_t)((uint32_t)x[8] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[24]), &t, 4); }
  x[10] = (uint32_t)((uint32_t)x[2] << 6);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] + (10));
  x[8] = (uint32_t)(0x37ULL);
  x[9] = (uint32_t)(0xaULL);
  x[10] = (uint32_t)(0x14ULL);
  x[11] = (uint32_t)(0x50ULL);
  x[4] = (uint32_t)(0x46ULL);
  x[5] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x80ULL);
  x[7] = (uint32_t)(0x70ULL);
  x[0] = x[20];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  goto L_5621a8;
L_561fb8:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[25]), 4); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[26]), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[28]), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[24]), 4); x[11] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[14]), 4); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  x[13] = (uint32_t)((uint32_t)x[10] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[8]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)(x[28]), &t, 4); }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[10]));
  x[13] = (uint32_t)((uint32_t)x[11] + (63));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[24]), &t, 4); }
  x[11] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[13] : (uint64_t)((uint32_t)x[11]));
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27] + (8))), 4); x[13] = (uint64_t)t; }
  x[12] = (uint32_t)(0x16ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x16ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[12]));
  x[12] = (uint32_t)(0x12ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x12ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[12]));
  x[13] = (uint32_t)((uint32_t)x[13] + (-1));
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 6));
  x[11] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[11] >> 6));
  x[9] = (uint32_t)((uint32_t)x[9] + (-10));
  x[8] = (uint32_t)((uint32_t)x[8] + (-8));
  x[1] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[27]) + 0), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[27]) + 4), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[26]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(x[14]), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((x[27] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55fdb0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z11Draw_DragonP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  if (!fz) goto L_5620b4;
  x[8] = (uint32_t)(0x12cULL);
  x[9] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x1ULL);
  x[3] = (uint32_t)(0x3cULL);
  x[0] = x[19];
  x[1] = (uint32_t)(0ULL);
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[21]), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[20] + (410))), &t, 1); }
  x[22] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5085f4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_CharFadeP11CHAR_ACTIONbiii
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f08UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1eULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3580UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4970UL)), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)(x[9]), &t, 2); }
L_5620b4:;
  x[9] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x32ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5620d4;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x915482UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
L_5620d4:;
  x[8] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5621a8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x400ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6698))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (6700))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[8] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (6704))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (6702))), &t, 2); }
  goto L_5621a8;
L_56210c:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[21]), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3dULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 2); }
  if (fz) goto L_562154;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5621a8;
  x[8] = (uint32_t)(0xeULL);
  x[9] = (uint32_t)(0x1eULL);
  x[10] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (410))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[21]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[20] + (2154))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4970UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  goto L_5621a8;
L_562154:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[2] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[0] = x[20];
  x[1] = x[19];
  x[5] = (uint32_t)(0ULL);
  x[4] = (uint64_t)&LIFT_DATA_AT(0x915492UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a8e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Magic_HitJudgeP11CHAR_ACTIONS0_iiPK14MagHitJugParami
  x[1] = (uint32_t)(0x2ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0x6ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5157a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_CharZanzoP11CHAR_ACTIONiii
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5621a8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1648UL)), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0xc0ffULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[9]), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (72))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (69))), &t, 2); }
L_5621a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5fa8UL)), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  if ((fn != fv)) goto L_5621c4;
  x[8] = (uint32_t)((uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
L_5621c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac2710UL)), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b0UL)), 8); x[28] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_562398;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1f08UL)), 8); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_562398;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 0), 4); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[27]) + 4), 4); x[1] = (uint64_t)t; }
  x[3] = x[29] + (-96);
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(0x80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (4));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[10]));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 2); }
  x[8] = (uint32_t)(0x200ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  x[4] = x[29] + (-100);
  x[5] = x[29] + (-104);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[26] = x[23];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[23] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0x8cULL);
  x[22] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0x60ULL);
  x[25] = (uint32_t)((uint32_t)x[22] + (511));
  x[8] = x[8] + (x[9] << 3);
  x[21] = x[8] + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (160));
  x[8] = (uint32_t)((uint32_t)x[23] * (uint32_t)x[8]);
  x[7] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  x[8] = (uint32_t)((uint32_t)x[7] << 8);
  x[10] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[7]);
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[22] + (1023));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[25] : (uint64_t)((uint32_t)x[22]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[22]));
  x[10] = (uint32_t)(((uint32_t)x[5] >> 1) & 0x7fULL);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 9));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[8] = (uint32_t)(((uint32_t)x[6] >> 1) & 0x7fULL);
  x[9] = (uint32_t)(((uint32_t)x[7] >> 1) & 0x7fULL);
  x[23] = (uint32_t)(0x3ULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[25] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (192));
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[25] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[22] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[7] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  x[8] = (uint64_t)((int64_t)x[9] >> 40);
  x[10] = x[9] >> 63;
  x[11] = (uint32_t)((uint32_t)x[7] << 8);
  x[9] = (uint64_t)((int64_t)x[9] >> 41);
  x[12] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[7]);
  x[4] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[12] << 6);
  x[10] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((uint32_t)x[5] >> 1) & 0x7fULL);
  x[9] = (uint32_t)(((uint32_t)x[6] >> 1) & 0x7fULL);
  x[10] = (uint32_t)(((uint32_t)x[7] >> 1) & 0x7fULL);
  x[0] = x[21];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  x[23] = x[26];
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_562398:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3580UL)), 8); x[14] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac54e8UL)), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0a98UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9154aaUL)), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9154b0UL)), 8); x[13] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5dc8UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)((sp + (104))), &t, 8); }
  { uint64_t t = (uint64_t)(x[13]); memcpy((void *)((sp + (110))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ba8UL)), 8); x[22] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[11] = (uint32_t)x[11];
  if ((fn != fv)) goto L_562404;
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[14]), &t, 2); }
  if (!fz) goto L_56283c;
  x[10] = (uint32_t)(0ULL);
  x[11] = (uint32_t)(0xaULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[22]), &t, 2); }
L_562404:;
  if ((uint32_t)x[10] != 0) goto L_56283c;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4970UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_56283c;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (80))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_56263c;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5624bc;
  if ((uint32_t)x[10] != 0) goto L_5626e4;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0xaaabULL);
  x[11] = (uint32_t)(((uint32_t)x[11] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[12] = (uint32_t)((uint32_t)x[10] << 7);
  x[11] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[11]);
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  x[12] = x[11] >> 63;
  x[11] = (uint64_t)((int64_t)x[11] >> 35);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x30ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[11] + (uint32_t)x[12]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  if (!fz) goto L_562474;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
L_562474:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[8] = (uint32_t)x[8];
  if ((fn != fv)) goto L_5626f8;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[22]), &t, 2); }
  if (!fz) goto L_5626fc;
  x[1] = (uint32_t)(0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9154b8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[0] = (uint32_t)(0xaULL);
  x[1] = (uint32_t)(0x5aULL);
  x[2] = (uint32_t)(0x1ULL);
  x[20] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[8] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[20]); memcpy((void *)(x[25]), &t, 2); }
  goto L_5626fc;
L_5624bc:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x14ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[8]), &t, 2); }
  if (!fz) goto L_56262c;
  x[10] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[9]), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[21] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[22] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[23] = (uint32_t)(int32_t)t; }
  x[1] = (uint32_t)(0x1eULL);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x55fc5cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_MoveRockP11CHAR_ACTIONi
  x[8] = (uint32_t)(0xb4ULL);
  x[1] = (uint32_t)(0x3cULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(((sp + (88))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(((sp + (88))) + 8), &t, 8); }
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9154c8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  x[1] = (uint32_t)(0xa0ULL);
  x[0] = (uint64_t)&LIFT_DATA_AT(0x9154d8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x508f9cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_FlashObjectPK10FlashParami
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0ff0UL)), 8); x[28] = (uint64_t)t; }
  x[25] = sp + (88);
  x[7] = sp + (96);
  x[4] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[5] = (uint32_t)(0ULL);
  x[6] = x[28];
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[7] = sp + (96);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x1eULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[6] = x[28];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[7] = sp + (96);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x3cULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[6] = x[28];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[7] = sp + (96);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x5aULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[6] = x[28];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
  x[7] = sp + (96);
  x[4] = (uint32_t)(0x1ULL);
  x[5] = (uint32_t)(0x78ULL);
  x[0] = x[20];
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[23]);
  x[6] = x[28];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (32))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5074d4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(uint64_t *)(sp + 0), *(uint64_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AnimeRingTexP11CHAR_ACTIONiiiiiP17tagAnimeRingParamPKN8xpLibgte7SVECTORES6_S6_iii
L_56262c:;
  x[22] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0x80ULL);
  goto L_562704;
L_56263c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[8]), 2); x[9] = (uint32_t)(int32_t)t; }
  x[10] = (uint32_t)(0x6667ULL);
  x[11] = (uint32_t)(0xffffffffffffffecULL);
  x[12] = (uint32_t)(0ULL | 0x400ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  x[23] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[9] * (uint32_t)x[11]);
  x[11] = (uint32_t)((uint32_t)x[9] << 7);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[11] * (int64_t)(int32_t)(uint32_t)x[10]);
  x[11] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 36);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[11]);
  x[11] = (uint32_t)(0xffffffffffffff80ULL);
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x28ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[8]), &t, 2); }
  if (!fz) goto L_5626d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4970UL)), 8); x[8] = (uint64_t)t; }
  x[0] = (uint32_t)(0xeULL);
  x[1] = (uint32_t)(0x78ULL);
  x[2] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[8]), &t, 2); }
  x[8] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[25]), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x545420UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Set_Quakeiii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0xb1ULL);
  x[3] = (uint32_t)(0x7fULL);
  x[4] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[2] = (uint32_t)(0x2ULL);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9154e8UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
L_5626d8:;
  x[22] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  goto L_562708;
L_5626e4:;
  x[23] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0ULL);
  x[25] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  goto L_562708;
L_5626f8:;
  x[8] = (uint32_t)((uint32_t)x[9]);
L_5626fc:;
  x[22] = (uint32_t)((uint32_t)x[8] << 4);
  x[25] = (uint32_t)(-(uint32_t)x[22]);
L_562704:;
  x[23] = (uint32_t)(0x400ULL);
L_562708:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5490UL)), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5ed8UL)), 8); x[28] = (uint64_t)t; }
  x[10] = (uint32_t)(0xe00ULL);
  x[11] = (uint32_t)(0x800ULL);
  x[8] = (uint32_t)((uint32_t)x[21] & 0xffULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[9]), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[9] + (4))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[28]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[28] + (14))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (16))), &t, 4); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[28] + (20))), &t, 2); }
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[21] << 2));
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[8] << 8);
  x[10] = (uint32_t)((uint32_t)x[12] << 6);
  x[27] = (uint32_t)((uint32_t)x[8] + ((uint64_t)(uint8_t)(uint32_t)x[21] << 1));
  x[9] = (uint32_t)((uint32_t)x[20] - (uint32_t)x[8]);
  x[21] = (uint32_t)((uint32_t)x[10] & 0xff00ULL);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xffULL) | (((uint32_t)x[9] >> 7) & 0xffULL));
  x[9] = (uint32_t)((uint32_t)x[27] >> 2);
  x[3] = x[29] + (-96);
  x[4] = x[29] + (-100);
  x[5] = x[29] + (-104);
  x[21] = (uint32_t)(((uint32_t)x[21] & ~0xff0000ULL) | (((uint32_t)x[9] << 16) & 0xff0000ULL));
  x[26] = (uint32_t)((uint32_t)x[8] >> 1);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[10] = (uint64_t)t; }
  x[5] = sp + (104);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[22]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[25]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[10]), 8); x[10] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[29] + (-96))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[29] + (-100))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[11] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  x[1] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[2] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[3] = (uint32_t)(0x400ULL);
  x[8] = x[10] + (x[11] << 3);
  x[22] = x[8] + (168);
  x[4] = (uint32_t)(0x600ULL);
  x[0] = x[22];
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  x[8] = (uint32_t)((uint32_t)x[27] << 6);
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0x7f0000ULL) | (((uint32_t)x[26] << 16) & 0x7f0000ULL));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[23]);
  x[20] = (uint32_t)(((uint32_t)x[20] & ~0xffULL) | (((uint32_t)x[8] >> 7) & 0xffULL));
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[23] << 2));
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] << 6);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[8] + (255));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[8]));
  x[8] = (uint32_t)((uint32_t)x[8] >> 8);
  x[5] = sp + (104);
  x[3] = (uint32_t)(0x400ULL);
  x[4] = (uint32_t)(0x600ULL);
  x[0] = x[22];
  x[6] = (uint32_t)(0ULL);
  x[7] = (uint32_t)((uint32_t)x[20]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[28] + (14))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac06b0UL)), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac54e8UL)), 8); x[25] = (uint64_t)t; }
L_56283c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[25]), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_562a1c;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[8] = (uint64_t)t; }
  if (!fz) goto L_562884;
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(0x80ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x80ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[10] + (4));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x200ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x200ULL);
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
  goto L_5628ac;
L_562884:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[8] = (uint32_t)((uint32_t)x[8] & ~(uint64_t)(uint32_t)((uint32_t)x[10] >> 15));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[24]), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(0x40ULL);
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)((uint32_t)x[9]));
L_5628ac:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)(x[28]), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[1] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[0] = (uint64_t)t; }
  x[3] = x[29] + (-96);
  x[4] = x[29] + (-100);
  x[5] = x[29] + (-104);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[28]), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[21] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x8cULL);
  x[20] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[11]);
  x[0] = (uint32_t)(0x60ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[22] = (uint32_t)((uint32_t)x[20] + (511));
  x[8] = x[8] + (x[9] << 3);
  x[19] = x[8] + (168);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (160));
  x[8] = (uint32_t)((uint32_t)x[21] * (uint32_t)x[8]);
  x[7] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  x[8] = (uint32_t)((uint32_t)x[7] << 8);
  x[10] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[8] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[7]);
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[11] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[10] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[20] + (1023));
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[20]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[20]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 7));
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[9] : (uint64_t)((uint32_t)x[20]));
  x[10] = (uint32_t)(((uint32_t)x[5] >> 1) & 0x7fULL);
  x[3] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 9));
  x[4] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[8] = (uint32_t)(((uint32_t)x[6] >> 1) & 0x7fULL);
  x[9] = (uint32_t)(((uint32_t)x[7] >> 1) & 0x7fULL);
  x[21] = (uint32_t)(0x3ULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { int16_t t = 0; memcpy(&t, (const void *)(x[24]), 2); x[22] = (uint32_t)(int32_t)t; }
  x[0] = (uint32_t)(0x40ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (192));
  x[9] = (uint32_t)(0xaaabULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x2aaa0000ULL);
  x[8] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[8]);
  x[9] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[20] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[7] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 40)) >> 48));
  x[8] = (uint64_t)((int64_t)x[9] >> 40);
  x[10] = x[9] >> 63;
  x[11] = (uint32_t)((uint32_t)x[7] << 8);
  x[9] = (uint64_t)((int64_t)x[9] >> 41);
  x[12] = (uint32_t)((uint32_t)x[7] + ((uint32_t)x[7] << 1));
  x[3] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[10]);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[7]);
  x[4] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[12] << 6);
  x[10] = (uint32_t)((uint32_t)x[8] + (127));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-96))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-100))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)((uint32_t)x[9] + (127));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[8]));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[5] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[9]));
  x[6] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 7));
  x[8] = (uint32_t)(((uint32_t)x[5] >> 1) & 0x7fULL);
  x[9] = (uint32_t)(((uint32_t)x[6] >> 1) & 0x7fULL);
  x[10] = (uint32_t)(((uint32_t)x[7] >> 1) & 0x7fULL);
  x[0] = x[19];
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_562a1c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_562a4c;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (240);
  return lift_x01{x[0], x[1]};
L_562a4c:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_56182c(0x56182cUL, (void *)&asm_56182c);
