#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z22RevivalFeather_ControlP13tagRevFeather @ 0x59cd1c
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

static lift_x01 asm_59cd1c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-208);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  x[29] = sp + (192);
  x[26] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[27] = (uint64_t)t; }
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-88))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (32))), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[3] = x[29] + (-92);
  x[4] = sp + (96);
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[23] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[22] = (uint64_t)t; }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[29] + (-92))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (96))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (92))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 2); x[0] = (uint64_t)t; }
  x[5] = sp + (92);
  x[1] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e5acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15AdjustGroundPossssPsS_S_
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[1] = sp + (88);
  x[2] = sp + (84);
  x[3] = sp + (80);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (2195))), 1); x[21] = (uint64_t)t; }
  x[4] = sp + (76);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (88))), &t, 4); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (80))), &t, 8); }
  x[0] = (uint32_t)((uint32_t)x[21]);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (76))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549014UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9Get_DDCIdiPiS_S_S_
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_59d9a4;
  x[8] = x[22] + (x[23] << 3);
  x[11] = 0x59cde4ULL;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x9182b0UL) + (x[9] << 1))), 2); x[12] = (uint64_t)t; }
  x[11] = x[11] + (x[12] << 2);
  x[22] = x[8] + (168);
  x[10] = (uint64_t)&LIFT_DATA_AT(0x9182b0UL);
  switch (x[11]) { case 0x59cde4ULL: goto L_59cde4; case 0x59cec4ULL: goto L_59cec4; case 0x59d06cULL: goto L_59d06c; case 0x59d1acULL: goto L_59d1ac; case 0x59d39cULL: goto L_59d39c; case 0x59d480ULL: goto L_59d480; case 0x59d5f4ULL: goto L_59d5f4; default: abort(); }  // jump table
L_59cde4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = x[8] + (uint64_t)((uint64_t)(uint32_t)(uint32_t)x[21] * (uint64_t)(uint32_t)(uint32_t)x[11]);
  { int32_t t = 0; memcpy(&t, (const void *)((x[11] + (2320))), 4); x[11] = (uint64_t)(int64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 7);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[1] = (uint32_t)(0ULL);
  x[8] = x[8] + (x[11] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffULL);
  x[9] = (uint32_t)(0x101ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x10000ULL);
  x[2] = (uint32_t)(0ULL);
  x[23] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x3cULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[6] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[3] * (uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[9] + (1023));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[10] : (uint64_t)((uint32_t)x[9]));
  x[5] = x[0];
  x[2] = (uint32_t)((uint32_t)x[8] - (uint64_t)((int32_t)(uint32_t)x[9] >> 10));
  x[4] = (uint32_t)(0x80ULL);
  x[0] = x[22];
  x[7] = (uint32_t)((uint32_t)x[23]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d9a4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (256))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[3] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[4] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (60));
  x[5] = (uint32_t)(0x80ULL);
  x[6] = (uint32_t)(0x5ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[21]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5430acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z16EffectAction_SetP11CHAR_ACTIONssssiiiii
  if (x[0] == 0) goto L_59d8cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (66))), &t, 1); }
  goto L_59d8d0;
L_59cec4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[8] << 1));
  x[13] = (uint32_t)((uint32_t)x[8] << 8);
  x[8] = (uint32_t)((uint32_t)x[13] - (uint32_t)x[8]);
  x[13] = (uint32_t)((uint32_t)x[12] << 4);
  x[12] = (uint32_t)((uint32_t)x[12] << 5);
  x[10] = (uint32_t)(0x30ULL);
  x[11] = (uint32_t)(0x60ULL);
  x[13] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[13] / (int32_t)(uint32_t)x[9]) : 0);
  x[12] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[9]) : 0);
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[23] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[13]);
  x[24] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[12]);
  x[25] = (uint32_t)(~(uint32_t)x[8]);
  x[28] = (uint32_t)(((uint32_t)x[23] >> 1) & 0x7fULL);
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)((sp + (64))), &t, 8); }
  x[26] = (uint32_t)(((uint32_t)x[24] >> 1) & 0x7fULL);
  x[27] = (uint32_t)(((uint32_t)x[25] >> 1) & 0x7fULL);
  x[8] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x3cULL);
  x[4] = (uint32_t)(0xfULL);
  x[0] = x[22];
  x[5] = (uint32_t)((uint32_t)x[23]);
  x[6] = (uint32_t)((uint32_t)x[24]);
  x[7] = (uint32_t)((uint32_t)x[25]);
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[26]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[26] = (uint64_t)t; }
  x[8] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x32ULL);
  x[4] = (uint32_t)(0xaULL);
  x[0] = x[22];
  x[5] = (uint32_t)((uint32_t)x[23]);
  x[6] = (uint32_t)((uint32_t)x[24]);
  x[7] = (uint32_t)((uint32_t)x[25]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[27]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[23] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[22] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[0] = x[8] + (344);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59d9d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59d9d8
  { uint64_t t = 0; memcpy(&t, (const void *)(x[23]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[24] = x[23];
  x[3] = (uint32_t)(0x80ULL);
  x[4] = (uint32_t)(0ULL);
  x[23] = x[8] + (x[9] << 3);
  x[20] = x[23] + (128);
  x[0] = x[20];
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59db8cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59db8c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b26ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59dde0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59dde0
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = x[23] + (168);
  x[3] = (uint32_t)(0x32ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (-10));
  x[8] = (uint32_t)(0x3ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  x[8] = (uint32_t)(0x20ULL);
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x400ULL);
  x[7] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51c294UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_MildBoxPmiiiiiihhhhs
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d9a4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xa0ULL);
  goto L_59d5e4;
L_59d06c:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d108;
  x[8] = (uint32_t)((uint32_t)x[9] & 0xffffULL);
  x[9] = (uint32_t)(0x46ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(0x37ULL);
  x[9] = (uint32_t)(0x10ULL);
  x[10] = (uint32_t)(0xffULL);
  x[4] = (uint32_t)(0x14ULL);
  x[5] = (uint32_t)(0x47ULL);
  x[6] = (uint32_t)(0x80ULL);
  x[7] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  x[2] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0xb0ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  x[8] = x[8] + x[9] * x[10];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (50))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (38))), 2); x[10] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (52))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[10] = (uint64_t)t; }
L_59d108:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint32_t)x[9] + ((uint64_t)(int64_t)(int16_t)(uint32_t)x[8] << 2));
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[9] = (uint32_t)((uint32_t)x[8] << 1);
  x[8] = (uint32_t)((uint32_t)x[8] << 2);
  x[4] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[3] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[10]) : 0);
  x[8] = (uint32_t)(0x3ULL);
  x[9] = (uint32_t)(0x7fULL);
  x[10] = (uint32_t)(0x30ULL);
  x[19] = (uint32_t)(0x18ULL);
  x[5] = (uint32_t)(0x30ULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0xffULL);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[19]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[9] = x[8] + x[21] * x[19];
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[3] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[5] = x[0];
  x[4] = (uint32_t)(0x80ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  goto L_59d9a4;
L_59d1ac:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[23] = (uint32_t)(0x3ULL);
  x[28] = (uint32_t)(0x7fULL);
  x[24] = (uint32_t)(0x30ULL);
  x[25] = (uint32_t)(0x18ULL);
  x[3] = (uint32_t)(0x3cULL);
  x[4] = (uint32_t)(0xfULL);
  x[5] = (uint32_t)(0x30ULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0xffULL);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x32ULL);
  x[4] = (uint32_t)(0xaULL);
  x[5] = (uint32_t)(0x30ULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0xffULL);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_59d260;
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x46ULL);
  x[4] = (uint32_t)(0x8ULL);
  x[5] = (uint32_t)(0x30ULL);
  x[6] = (uint32_t)(0x60ULL);
  x[7] = (uint32_t)(0xffULL);
  x[0] = x[22];
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[28]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x500fccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Draw_MildCircle2Pmiiiihhhhhhh
L_59d260:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[9] = x[8] + x[21] * x[9];
  { int32_t t = 0; memcpy(&t, (const void *)((x[9] + (2320))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[8] = x[8] + (x[9] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1552))), 8); x[0] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x513854UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z19Get_DynamicTexPartsPvii
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (76))), 4); x[6] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[3] = (uint64_t)t; }
  x[7] = (uint32_t)(0x8080ULL);
  x[5] = x[0];
  x[4] = (uint32_t)(0x80ULL);
  x[7] = (uint32_t)(((uint32_t)x[7] & ~0xffff0000ULL) | 0x800000ULL);
  x[0] = x[22];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53e750UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14DrawPoly_MultiPmiissPK9STAND_TEXii
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] << 7);
  x[24] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  x[22] = (uint32_t)((uint32_t)x[24] & 0xffULL);
  x[0] = x[8] + (344);
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59d9d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59d9d8
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[4] = (uint32_t)(0ULL);
  x[5] = (uint32_t)((uint32_t)x[21]);
  x[25] = x[8] + (x[9] << 3);
  x[20] = x[25] + (128);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59db8cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59db8c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b26ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[4] = (uint64_t)t; }
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59dde0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59dde0
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x32ULL);
  x[9] = (uint32_t)((uint32_t)x[22] * (uint32_t)x[9]);
  x[0] = x[25] + (168);
  x[7] = (uint32_t)(((uint32_t)x[24] >> 3) & 0x1fULL);
  x[3] = (uint32_t)((uint32_t)x[9] >> 7);
  x[2] = (uint32_t)((uint32_t)x[8] + (-10));
  x[8] = (uint32_t)(((uint32_t)x[24] >> 2) & 0x3fULL);
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[24]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51c294UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_MildBoxPmiiiiiihhhhs
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d9a4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  goto L_59d5e4;
L_59d39c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b28ULL);
  x[10] = (uint32_t)(0x1ULL);
  x[11] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[9] = (uint64_t)(int64_t)t; }
  x[10] = x[8] + x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (x[11] << 0))), 1); x[10] = (uint64_t)t; }
  if ((uint32_t)x[10] == 0) goto L_59d9a4;
  x[10] = (uint32_t)(0x1b26ULL);
  x[10] = x[8] + x[10];
  { uint8_t t = 0; memcpy(&t, (const void *)(x[10]), 1); x[10] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1480))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac4148UL)), 8); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] << 6);
  x[10] = x[10] & 0xfc0ULL;
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (x[10] << 1))), 2); x[10] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0xb0ULL);
  x[9] = x[8] + x[9] * x[11];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 2); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + ((uint32_t)x[10] << 1));
  x[11] = (uint32_t)((uint32_t)x[10] + (4095));
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[10]));
  x[8] = (uint32_t)((uint32_t)x[8] + ((uint32_t)x[10] >> 12));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (48))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (74))), 2); x[10] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[10] + (-42));
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[11] = (uint32_t)(((uint32_t)x[11] >> 25) & 0x3fULL);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (74))), &t, 2); }
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[11]);
  x[8] = (uint32_t)((uint64_t)(((int64_t)((uint64_t)(uint32_t)x[8] << 48)) >> 54));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (50))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (21));
  x[10] = (uint32_t)((uint32_t)x[10] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x7eULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_59d8b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (76))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x1b48ULL);
  x[8] = x[9] + x[8];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[10] << 0))), &t, 1); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x14ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 4); }
  x[2] = (uint32_t)(0x3ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x918306UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_59d9a4;
L_59d480:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[22] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[9] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x4ULL);
  x[8] = (uint32_t)((uint32_t)x[22] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2154))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a9ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_CharPartsP11CHAR_ACTIONiiiiiiiii
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_59d50c;
  x[8] = (uint32_t)((uint32_t)x[22] & 0xfULL);
  if ((uint32_t)x[8] != 0) goto L_59d50c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[0] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[22]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[22] + 1) : (uint64_t)(uint32_t)x[22]);
  x[8] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[8] >> 1));
  x[1] = (uint32_t)((uint32_t)x[8] + (14));
  x[5] = (uint32_t)(0x8ULL);
  x[6] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x2cULL);
  x[3] = x[20];
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)(sp), &t, 4); }
  x[4] = (uint64_t)&LIFT_DATA_AT(0x9182e0UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505890UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0)); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_TornadoPartsiiiP11CHAR_ACTIONPK16tagToruPartsInfoiiii
L_59d50c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[3] = (uint32_t)(0x80ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)((uint32_t)x[21]);
  x[23] = (uint32_t)(0x80ULL);
  x[0] = x[8] + (344);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59d9d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59d9d8
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[3] = (uint32_t)(0x80ULL);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  x[24] = x[8] + (x[9] << 3);
  x[20] = x[24] + (128);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59db8cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59db8c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b26ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[4] = (uint64_t)t; }
  x[3] = (uint32_t)(0x80ULL);
  x[0] = x[20];
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59dde0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59dde0
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[0] = x[24] + (168);
  x[9] = (uint32_t)(0x20ULL);
  x[2] = (uint32_t)((uint32_t)x[8] + (-10));
  x[8] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x32ULL);
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x400ULL);
  x[7] = (uint32_t)(0x10ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51c294UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_MildBoxPmiiiiiihhhhs
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[8] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d9a4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x3cULL);
L_59d5e4:;
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (80))), &t, 4); }
  goto L_59d9a4;
L_59d5f4:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[8] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  x[10] = (uint32_t)((uint32_t)x[8] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(((uint64_t)(uint16_t)(uint32_t)x[9] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (82))), &t, 2); }
  if (!fz) goto L_59d668;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 1); x[9] = (uint64_t)t; }
  x[0] = x[20];
  x[8] = x[8] + x[9];
  x[9] = (uint32_t)(0x1b48ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4e3dccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Recovery_LifeP11CHAR_ACTION
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (2020))), 4); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x6667ULL);
  x[9] = (uint32_t)(((uint32_t)x[9] & ~0xffff0000ULL) | 0x66660000ULL);
  x[0] = x[20];
  x[8] = (uint32_t)((uint32_t)x[8] << 3);
  x[8] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[8] * (int64_t)(int32_t)(uint32_t)x[9]);
  x[9] = x[8] >> 63;
  x[8] = (uint64_t)((int64_t)x[8] >> 34);
  x[8] = (uint32_t)((uint32_t)x[8] + (uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2016))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5224c8UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Set_FootWorkMotionP11CHAR_ACTION
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[0] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2195))), 1); x[1] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50b13cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9End_MagicP11CHAR_ACTIONi
  goto L_59d9a4;
L_59d668:;
  x[9] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  x[10] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xeULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59d6d4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 2); x[0] = (uint64_t)t; }
  x[8] = (uint32_t)(0xc4eULL);
  x[9] = (uint32_t)(0xffULL);
  x[10] = (uint32_t)(0x40ULL);
  x[11] = (uint32_t)(0x20ULL);
  x[1] = (uint32_t)(0x53ULL);
  x[3] = (uint32_t)(0x14ULL);
  x[4] = (uint32_t)(0xfULL);
  x[5] = (uint32_t)(0x18ULL);
  x[6] = (uint32_t)(0x28ULL);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[9] = (uint32_t)(int32_t)t; }
L_59d6d4:;
  x[10] = (uint32_t)((uint32_t)x[8] - (uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1cULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59d784;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x10ULL);
  x[2] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)(0x37ULL);
  x[22] = (uint32_t)(0xc0ULL);
  x[4] = (uint32_t)(0x14ULL);
  x[5] = (uint32_t)(0x3cULL);
  x[6] = (uint32_t)(0x40ULL);
  x[7] = (uint32_t)(0x40ULL);
  x[0] = x[20];
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x506738UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_Rot3DLineP11CHAR_ACTIONiiiiihhhsss
  { uint8_t t = 0; memcpy(&t, (const void *)((x[20] + (1996))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (248))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (252))), 2); x[3] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x80ULL);
  x[2] = (uint32_t)((uint32_t)x[8] >> 1);
  x[8] = (uint32_t)(0x1ULL);
  x[4] = (uint32_t)(0x2dULL);
  x[5] = (uint32_t)(0x28ULL);
  x[6] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x28ULL);
  x[0] = x[20];
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[2] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[1] = (uint64_t)t; }
  x[0] = (uint32_t)(0x92ULL);
  x[3] = (uint32_t)(0x64ULL);
  x[4] = (uint32_t)(0x7ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51b22cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z9PlaySEBtlsssss
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[9] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[8] = (uint32_t)(int32_t)t; }
L_59d784:;
  x[10] = (uint32_t)((uint32_t)x[9] << 7);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[9]);
  x[11] = (uint32_t)(0xffULL);
  x[8] = (uint32_t)(((uint32_t)x[8]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[8]) : 0);
  x[8] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[20] + (2154))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (59))), 1); x[2] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[3] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[4] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (92))), 2); x[5] = (uint32_t)(int32_t)t; }
  x[6] = (uint32_t)(0x8080ULL);
  x[8] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[8]);
  x[9] = (uint32_t)(0x5ULL);
  x[1] = (uint32_t)(0x4ULL);
  x[6] = (uint32_t)(((uint32_t)x[6] & ~0xffff0000ULL) | 0x800000ULL);
  x[7] = (uint32_t)(0x1ULL);
  x[0] = x[20];
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a9ccUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Draw_CharPartsP11CHAR_ACTIONiiiiiiiii
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (82))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (80))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[11] = (uint32_t)(0xffffffffffffff80ULL);
  x[8] = (uint32_t)((uint32_t)x[8] << 7);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[10] + (5416))), 8); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  x[8] = (uint32_t)(((uint32_t)x[9]) ? (uint64_t)((int32_t)(uint32_t)x[8] / (int32_t)(uint32_t)x[9]) : 0);
  x[22] = (uint32_t)((uint32_t)x[11] - (uint32_t)x[8]);
  x[19] = (uint32_t)((uint32_t)x[22] & 0xffULL);
  x[0] = x[10] + (344);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[4] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59d9d8UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59d9d8
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[20] + (798))), 2); x[9] = (uint64_t)(int64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (5416))), 8); x[8] = (uint64_t)t; }
  x[4] = (uint32_t)(0xffULL);
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  x[23] = x[8] + (x[9] << 3);
  x[20] = x[23] + (128);
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59db8cUL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59db8c
  { uint64_t t = 0; memcpy(&t, (const void *)(x[27]), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1b26ULL);
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[2] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[4] = (uint64_t)t; }
  x[0] = x[20];
  x[3] = (uint32_t)((uint32_t)x[19]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = ((lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double, double, double, double, double, double, double, double))lift_resolve((unsigned long)(0x59dde0UL)))(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f64(v[0]), lift_f64(v[1]), lift_f64(v[2]), lift_f64(v[3]), lift_f64(v[4]), lift_f64(v[5]), lift_f64(v[6]), lift_f64(v[7])); x[0] = r_.a; x[1] = r_.b; }  // FUN_59dde0
  { int16_t t = 0; memcpy(&t, (const void *)((sp + (96))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[29] + (-92))), 2); x[1] = (uint32_t)(int32_t)t; }
  x[9] = (uint32_t)(0x32ULL);
  x[9] = (uint32_t)((uint32_t)x[19] * (uint32_t)x[9]);
  x[0] = x[23] + (168);
  x[7] = (uint32_t)(((uint32_t)x[22] >> 3) & 0x1fULL);
  x[3] = (uint32_t)((uint32_t)x[9] >> 7);
  x[2] = (uint32_t)((uint32_t)x[8] + (-10));
  x[8] = (uint32_t)(((uint32_t)x[22] >> 2) & 0x3fULL);
  x[9] = (uint32_t)(0x3ULL);
  x[4] = (uint32_t)(0x1eULL);
  x[5] = (uint32_t)(0xc8ULL);
  x[6] = (uint32_t)(0x400ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51c294UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Draw_MildBoxPmiiiiiihhhhs
  goto L_59d9a4;
L_59d8b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (1480))), 8); x[9] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (78))), 2); x[10] = (uint64_t)(int64_t)t; }
  x[11] = (uint32_t)(0xb0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (5));
  x[9] = x[9] + x[10] * x[11];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[9] + (44))), &t, 2); }
  goto L_59d9a4;
L_59d8cc:;
  x[8] = (uint32_t)(0ULL);
L_59d8d0:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (76))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[23] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (258))), 2); x[22] = (uint64_t)t; }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  if (x[0] == 0) goto L_59d980;
  { uint16_t t = (uint16_t)((uint32_t)x[23]); memcpy((void *)((x[0] + (42))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1e70UL)), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)(0x80ULL);
  x[10] = (uint32_t)(0x41ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[22]); memcpy((void *)((x[0] + (46))), &t, 2); }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (44))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (48))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x918304UL)), 2); x[10] = (uint64_t)t; }
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x9182f4UL)), 16); v[0] = (u128)t; }
  x[9] = (uint32_t)(0x6ULL);
  x[8] = (uint32_t)(0xa0ULL);
  x[21] = x[0];
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (40))), &t, 2); }
  { u128 t = (u128)(v[0]); memcpy((void *)((x[0] + (24))), &t, 16); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (50))), &t, 4); }
  x[0] = (uint32_t)(0x1ULL);
  x[1] = (uint32_t)(0x24ULL);
  x[22] = (uint32_t)(0x1ULL);
  x[0] = (uint64_t)(calloc((size_t)x[0], (size_t)x[1]));  // libc
  x[8] = (uint32_t)(0x9ULL);
  x[9] = (uint32_t)(0x11ULL);
  x[10] = (uint32_t)(0x19ULL);
  x[11] = (uint32_t)(0x21ULL);
  x[12] = (uint32_t)(0x29ULL);
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[21] + (16))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[22]); memcpy((void *)(x[0]), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[0] + (6))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (12))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (18))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[11]); memcpy((void *)((x[0] + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[12]); memcpy((void *)((x[0] + (30))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (8))), 1); x[8] = (uint64_t)t; }
  goto L_59d984;
L_59d980:;
  x[8] = (uint32_t)(0ULL);
L_59d984:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (78))), &t, 2); }
  x[8] = (uint32_t)(0xf00ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (10))), 2); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (74))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[20] + (254))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (72))), &t, 2); }
L_59d9a4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[26] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-88))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_59d9d4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (208);
  return lift_x01{x[0], x[1]};
L_59d9d4:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_59cd1c(0x59cd1cUL, (void *)&asm_59cd1c);
