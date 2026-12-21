#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <cctype>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// ? @ 0x52e5a0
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

static lift_x01 asm_52e5a0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (-80)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)((sp + (-80)) + 8), &t, 8); }
  sp = sp + (-80);
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (64))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (64))) + 8), &t, 8); }
  x[29] = sp + (64);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (410))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x50ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (238))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52e9a0;
  x[19] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5455a0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Release_CamAttackerPK11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52e5e4;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
L_52e5e4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[20] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_52e600;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52e6dc;
  goto L_52e7a8;
L_52e600:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52e6b0;
  x[10] = (uint32_t)((uint32_t)x[10]);
  x[22] = 0ULL;
  x[21] = (uint32_t)(0ULL);
  x[23] = (uint32_t)(0x6c0ULL);
  x[24] = x[10] + (-1);
  x[25] = (uint32_t)(0x3cULL);
L_52e630:;
  x[11] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[9]);
  x[10] = x[8] + x[23];
  x[8] = x[8] + ((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 3);
  x[8] = x[8] + (1760);
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = ((fn != fv)) ? (uint64_t)x[10] : (uint64_t)(x[8]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[26] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (2267))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e67c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (2189))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((x[26] + (411))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e688;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[26] + (2195))), 1); x[1] = (uint64_t)t; }
  x[0] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (2267))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[26] + (2189))), &t, 1); }
L_52e67c:;
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e694;
  goto L_52e6a8;
L_52e688:;
  x[21] = (uint32_t)((uint32_t)x[21] + (1));
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52e6a8;
L_52e694:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[22] = x[22] + (1);
  x[23] = x[23] + (8);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)t; }
  goto L_52e630;
L_52e6a8:;
  if ((uint32_t)x[21] != 0) goto L_52e6d0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
L_52e6b0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2576))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_52e6d0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2577))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac0670UL)), 8); x[9] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)(x[9]), 1); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  if ((uint32_t)x[8] == 0) goto L_52e758;
L_52e6d0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e7a8;
L_52e6dc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2189))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e7a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2096))), 1); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e708UL) + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xd202ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (410))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  x[1] = (uint32_t)(0x50ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x517cc8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_EffectSpellerP11CHAR_ACTIONi
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xabfe30UL)), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  if (x[9] == 0) goto L_52e7a8;
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52e7a8;
  x[10] = 0ULL;
  x[11] = (uint32_t)(0x2aULL);
L_52e738:;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[9] + (x[11] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  x[10] = x[10] + (1);
  x[11] = x[11] + (20);
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (10))), 2); x[12] = (uint64_t)(int64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[12]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52e738;
  goto L_52e7a8;
L_52e758:;
  x[0] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2192))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_MagicEnableStatei
  x[0] = (uint32_t)(0x1ULL);
  x[21] = (uint32_t)(0x1ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b0bcUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z20Set_MagicEnableStatei
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[1] = 0ULL;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (2560))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2096))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[2] = (uint64_t)t; }
  x[3] = x[19];
  x[4] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914170UL) + (x[8] << 1))), 2); x[0] = (uint64_t)t; }
  x[5] = (uint32_t)(0ULL);
  x[6] = (uint32_t)(0ULL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914170UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513644UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_CdLoadObjectiPvS_P11CHAR_ACTIONiii
  { uint8_t t = (uint8_t)((uint32_t)x[21]); memcpy((void *)((x[19] + (410))), &t, 1); }
L_52e7a8:;
  x[0] = x[19];
  x[1] = 0ULL;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x521e44UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14AnimeCounterUpP11CHAR_ACTIONPb
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac5180UL)), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3620UL)), 8); x[22] = (uint64_t)t; }
  x[21] = (uint64_t)&LIFT_DATA_AT(0xc52000UL);
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_52e88c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e88c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_52e88c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1632))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_52e88c;
  if (fz) goto L_52e84c;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52e874;
  if ((uint32_t)x[8] != 0) goto L_52e9a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6584))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2096))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xa8e770UL) + (x[8] << 3))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xa8e770UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2096))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3f98UL)), 8); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x91418aUL) + (x[8] << 1))), 2); x[0] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)((uint32_t)x[8] >> 31);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x91418aUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a258UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie6createEib
  x[8] = (uint32_t)(0x1ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (1632))), &t, 4); }
  goto L_52e9a0;
L_52e84c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1ULL);
  x[10] = (uint32_t)(0x1f39ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[22]), &t, 4); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a50cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie5startEv
  x[8] = (uint32_t)(0x3ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (1632))), &t, 4); }
  goto L_52e88c;
L_52e874:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a4b4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie9isPrepareEv
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_52e9b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1632))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52e9a0;
L_52e88c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (1632))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e8b4;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[22]), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52e8b4;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a4e0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie6isPlayEv
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_52e8b4;
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[22]), &t, 4); }
L_52e8b4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (410))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_52e9a0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a16ULL);
  x[10] = x[19] + (2193);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)(x[10]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_52e8ec;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (6576))), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (1712))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[8] + (1704))), &t, 8); }
  goto L_52e978;
L_52e8ec:;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512500UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Judge_BreakWeponP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2096))), 1); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x2dULL);
  x[8] = x[8] + (uint64_t)&LIFT_DATA_AT(0x913d6cUL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (24))), 1); x[23] = (uint64_t)t; }
  x[0] = x[19];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913d6cUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x2eULL);
  x[0] = x[19];
  x[24] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  x[8] = (uint32_t)((uint32_t)x[24] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x1e8ULL);
  x[0] = x[19];
  x[24] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[24] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2330))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[23] - (uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 14) & 0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[24]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2054))), &t, 2); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x535458UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_ConcentrationP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) != 0) goto L_52e980;
L_52e978:;
  x[8] = (uint32_t)(0x4ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (1998))), &t, 1); }
L_52e980:;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50a34cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN6Battle6CMovie7releaseEv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1f39ULL);
  x[10] = (uint32_t)(0x6ULL);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(x[22]), &t, 4); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (410))), &t, 1); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[21] + (1632))), &t, 4); }
L_52e9a0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (64))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[25] = (uint64_t)t; }
  sp = sp + (80);
  return lift_x01{x[0], x[1]};
L_52e9b8:;
  x[8] = (uint32_t)(0x2ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[21] + (1632))), &t, 4); }
  goto L_52e9a0;
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_52e5a0(0x52e5a0UL, (void *)&asm_52e5a0);
