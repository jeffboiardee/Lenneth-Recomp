#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z14Act_AttackMainPv @ 0x525334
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

static lift_x01 asm_525334(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-176);
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (80))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (80))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (96))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (96))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (112))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (112))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (128))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (128))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (144))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (144))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (160))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (160))) + 8), &t, 8); }
  x[29] = sp + (160);
  x[24] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x15ULL);
  x[19] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (72))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (40))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (238))), &t, 1); }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)((x[8] + (48))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((sp + (64))), &t, 8); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[0] + (2271))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_5257c8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (2271))), &t, 1); }
  x[8] = (uint32_t)((uint32_t)x[9] + (-1));
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5253cc;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (2020))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[10] = (uint32_t)(0x6667ULL);
  x[10] = (uint32_t)(((uint32_t)x[10] & ~0xffff0000ULL) | 0x66660000ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (2016))), 4); x[11] = (uint64_t)t; }
  x[9] = x[9] * x[10];
  x[10] = x[9] >> 63;
  x[9] = (uint64_t)((int64_t)x[9] >> 35);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[10]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[9] = (uint64_t)r; }
  x[9] = (uint32_t)x[9];
  if ((fz || fn != fv)) goto L_525408;
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2016))), &t, 4); }
L_5253cc:;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5257c8;
  x[10] = 0x5253ecULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x913c9bUL) + (x[8] << 0))), 1); x[11] = (uint64_t)t; }
  x[10] = x[10] + (x[11] << 2);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x913c9bUL);
  switch (x[10]) { case 0x5253ecULL: goto L_5253ec; case 0x525410ULL: goto L_525410; case 0x52542cULL: goto L_52542c; case 0x525628ULL: goto L_525628; case 0x5257c8ULL: goto L_5257c8; default: abort(); }  // jump table
L_5253ec:;
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2271))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5148e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_SkillSparkeP11CHAR_ACTION
  x[20] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0x1ULL);
  goto L_5255f0;
L_525408:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2261))), &t, 1); }
  goto L_5257c8;
L_525410:;
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2271))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5148e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_SkillSparkeP11CHAR_ACTION
  x[20] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  x[22] = (uint32_t)(0x3ULL);
  goto L_5255f0;
L_52542c:;
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2271))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5148e4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_SkillSparkeP11CHAR_ACTION
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1996))), 1); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[20] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[21] = (uint32_t)(int32_t)t; }
  x[22] = (uint32_t)((uint32_t)x[9] + ((uint32_t)x[10] >> 1));
  x[8] = (uint32_t)(0x1eULL);
  x[26] = (uint32_t)(0x1cULL);
  x[27] = (uint32_t)(0xffffffffffffffffULL);
  x[28] = (uint32_t)(0x320ULL);
  x[25] = (uint32_t)(0xc80ULL);
  x[2] = sp + (64);
  x[6] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = (uint64_t)&LIFT_DATA_AT(0x9140d2UL);
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (234))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2196))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (16))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 4); }
  x[23] = (uint64_t)&LIFT_DATA_AT(0x9140d2UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[8] = (uint32_t)(0xcULL);
  x[2] = sp + (64);
  x[6] = (uint32_t)(0x14ULL);
  x[7] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[1] = x[23];
  x[3] = (uint32_t)((uint32_t)x[20]);
  x[4] = (uint32_t)((uint32_t)x[22]);
  x[5] = (uint32_t)((uint32_t)x[21]);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[26]); memcpy((void *)((sp + (32))), &t, 2); }
  { uint32_t t = (uint32_t)((uint32_t)x[27]); memcpy((void *)((sp + (24))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[28]); memcpy((void *)((sp + (8))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((sp + (16))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[25]); memcpy((void *)(sp), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x505ce4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40)); x[0] = r_.a; x[1] = r_.b; }  // _Z12Set_3DHitTexP11CHAR_ACTIONPK8tagRibonPKN8xpLibgte7SVECTOREiiiiiiiiiss
  x[25] = (uint32_t)(0x40ULL);
  x[23] = (uint32_t)(0x80ULL);
  x[4] = (uint32_t)(0x23ULL);
  x[5] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x4ULL);
  x[7] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  x[4] = (uint32_t)(0x37ULL);
  x[5] = (uint32_t)(0x14ULL);
  x[6] = (uint32_t)(0x4ULL);
  x[7] = (uint32_t)(0x14ULL);
  x[0] = x[19];
  x[1] = (uint32_t)((uint32_t)x[20]);
  x[2] = (uint32_t)((uint32_t)x[22]);
  x[3] = (uint32_t)((uint32_t)x[21]);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((sp + (24))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51a914UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24)); x[0] = r_.a; x[1] = r_.b; }  // _Z17Set_MildCircleObjP11CHAR_ACTIONiiiissshhhh
  x[3] = (uint32_t)(0x20ULL);
  x[4] = (uint32_t)(0x18ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (56))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (48))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (40))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (32))), &t, 2); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((sp + (24))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[25]); memcpy((void *)((sp + (16))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[25] = (uint64_t)t; }
  x[3] = (uint32_t)(0x20ULL);
  x[4] = (uint32_t)(0x28ULL);
  x[5] = (uint32_t)(0x7cULL);
  x[6] = (uint32_t)(0x1eULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[22]);
  x[2] = (uint32_t)((uint32_t)x[21]);
  x[7] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)((sp + (8))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[23]); memcpy((void *)(sp), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51398cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], *(int32_t *)(sp + 0), *(int32_t *)(sp + 8), *(int32_t *)(sp + 16), *(int32_t *)(sp + 24), *(int32_t *)(sp + 32), *(int32_t *)(sp + 40), *(int32_t *)(sp + 48), *(int32_t *)(sp + 56)); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_GeneRipplessshhhhhhhhsssss
  x[22] = (uint32_t)(0x2ULL);
L_5255f0:;
  x[1] = (uint32_t)(0x4ULL);
  x[2] = (uint32_t)(0x4ULL);
  x[3] = (uint32_t)(0x10ULL);
  x[0] = x[19];
  x[4] = (uint32_t)((uint32_t)x[22]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x50219cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_RecoverZanzoP11CHAR_ACTIONiiii
  x[2] = (uint32_t)(0x1ULL);
  x[0] = (uint32_t)((uint32_t)x[20]);
  x[1] = (uint32_t)((uint32_t)x[21]);
  x[4] = (uint32_t)(0ULL);
  x[3] = (uint64_t)&LIFT_DATA_AT(0x9140beUL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x518934UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Set_PlayMultiSeiiiPK7SeStylei
  goto L_5257c8;
L_525628:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[9] = (uint64_t)(int64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_525650;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (421))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525658;
  x[11] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  goto L_525704;
L_525650:;
  x[12] = (uint32_t)(0ULL);
  goto L_52574c;
L_525658:;
  x[14] = 0ULL;
  x[12] = (uint32_t)(0ULL);
  x[13] = (uint32_t)(0ULL);
  x[11] = x[9] & 0xfffffffffffffffeULL;
  x[15] = x[8] + (1736);
  x[16] = x[10];
  x[17] = x[14] | 0x1ULL;
  if (x[16] != 0) goto L_5256d0;
  goto L_5256d4;
L_52567c:;
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((uint32_t)x[2] & 0xfffeULL);
  x[1] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint64_t a = (uint64_t)(x[16]), b = (uint64_t)(0x0ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((uint32_t)x[0] & 0xfffeULL);
  x[2] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[0] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[17] = (uint32_t)((uint32_t)x[17] | (uint32_t)x[2]);
  x[14] = x[14] + (2);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[17]);
  x[17] = (uint32_t)((uint32_t)x[0] | (uint32_t)x[1]);
  x[15] = x[15] + (16);
  { uint64_t a = (uint64_t)(x[14]), b = (uint64_t)(x[11]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[17]);
  x[16] = x[16] + (-2);
  if (fz) goto L_5256f8;
  x[17] = x[14] | 0x1ULL;
  if (x[16] == 0) goto L_5256d4;
L_5256d0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (-8))), 8); x[0] = (uint64_t)t; }
L_5256d4:;
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5256e0;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[1] = (uint64_t)t; }
L_5256e0:;
  if (x[16] == 0) goto L_5256e8;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[0] + (6))), 2); x[2] = (uint64_t)t; }
L_5256e8:;
  { uint64_t a = (uint64_t)(x[17]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_52567c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[1] + (6))), 2); x[0] = (uint64_t)t; }
  goto L_52567c;
L_5256f8:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  if (fz) goto L_52574c;
L_525704:;
  x[14] = x[8] + (x[11] << 3);
  x[13] = x[9] - x[11];
  x[14] = x[14] + (1728);
  x[10] = x[10] - x[11];
  if (x[10] == 0) goto L_525744;
L_525718:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[14]), 8); x[11] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (6))), 2); x[11] = (uint64_t)t; }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xfffeULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((!fz) ? 1ULL : 0ULL);
L_52572c:;
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[11]);
  x[13] = x[13] + (-1);
  x[14] = x[14] + (8);
  x[10] = x[10] + (-1);
  if (x[13] == 0) goto L_52574c;
  if (x[10] != 0) goto L_525718;
L_525744:;
  x[11] = (uint32_t)(0x1ULL);
  goto L_52572c;
L_52574c:;
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5257b4;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5257bc;
  x[20] = (uint32_t)(0ULL);
  x[21] = 0ULL;
  x[22] = (uint32_t)(0ULL);
L_52576c:;
  x[8] = x[8] + (x[21] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1760))), 8); x[1] = (uint64_t)t; }
  x[0] = x[19];
  x[2] = (uint32_t)((uint32_t)x[20]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x53553cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Set_ArrowSkillP11CHAR_ACTIONS0_i
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[21] + (1);
  x[22] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[22] : (uint64_t)((uint32_t)x[0]));
  { int32_t t = 0; memcpy(&t, (const void *)((x[8] + (2300))), 4); x[9] = (uint64_t)(int64_t)t; }
  x[20] = (uint32_t)((uint32_t)x[20] + (10));
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_52576c;
  if ((uint32_t)x[22] == 0) goto L_5257bc;
  x[20] = (uint32_t)(0ULL);
  x[21] = (uint32_t)(0ULL);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2271))), &t, 1); }
  goto L_5255f0;
L_5257b4:;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2261))), &t, 1); }
L_5257bc:;
  x[8] = (uint32_t)(0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2261))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2271))), &t, 1); }
L_5257c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (200))), 8); x[21] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 6) & 1) == 0) goto L_525818;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3e28UL)), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[22]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5257f8;
  x[0] = (uint32_t)(0x58ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  x[20] = x[0];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327218UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManagerC1Ev
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[22]), &t, 8); }
L_5257f8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (422))), 1); x[1] = (uint64_t)t; }
  x[0] = x[20];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x327c3cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _ZN12CMenuManager15IsAttackCommandEi
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_525818;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_525818;
  x[8] = (uint32_t)(0x1ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (425))), &t, 1); }
L_525818:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2339))), 1); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((fz) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 2) & 1) != 0) goto L_5258cc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2004))), 1); x[11] = (uint64_t)t; }
  if ((uint32_t)x[11] == 0) goto L_5258cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[11] = (uint64_t)t; }
  if (x[11] == 0) goto L_5258b0;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[12] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[11] + (254))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[12] = (uint32_t)((uint32_t)x[11] & (uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[11] >> 31));
  x[13] = (uint32_t)((uint32_t)x[11] & ~(uint64_t)(uint32_t)(uint64_t)((int32_t)(uint32_t)x[11] >> 31));
  if ((uint32_t)x[8] == 0) goto L_525878;
  if (!fz) goto L_52588c;
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5258b0;
  x[11] = (uint32_t)((0 - (uint32_t)x[12] * (uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5258b8;
  goto L_5258cc;
L_525878:;
  if (!fz) goto L_5258a4;
  x[11] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5258b0;
  x[11] = (uint32_t)((0 - (uint32_t)x[13] * (uint32_t)x[10]));
  goto L_5258b8;
L_52588c:;
  x[11] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5258b0;
  x[11] = (uint32_t)((0 - (uint32_t)x[13] * (uint32_t)x[10]));
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fz || fn != fv)) goto L_5258b8;
  goto L_5258cc;
L_5258a4:;
  x[11] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[10]);
  if ((((uint32_t)x[11] >> 31) & 1) == 0) goto L_5258b0;
  x[11] = (uint32_t)((0 - (uint32_t)x[12] * (uint32_t)x[10]));
L_5258b0:;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1fULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5258cc;
L_5258b8:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[10] = (uint64_t)t; }
  x[12] = (uint32_t)(0x20ULL);
  x[11] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[11]);
  x[9] = (uint32_t)((uint32_t)x[10] - (uint32_t)x[11] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (254))), &t, 2); }
L_5258cc:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5258f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5258f0;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2191))), 1); x[20] = (uint64_t)t; }
  x[21] = x[19] + (2191);
  goto L_5259b8;
L_5258f0:;
  { int8_t t = 0; memcpy(&t, (const void *)((x[21] + (15))), 1); x[10] = (uint32_t)(int32_t)t; }
  if ((((uint32_t)x[10] >> 31) & 1) == 0) goto L_5259a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (425))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5259a8;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 1); x[10] = (uint64_t)t; }
  x[11] = (uint32_t)(0x18ULL);
  x[10] = x[19] + x[10] * x[11];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (453))), 1); x[10] = (uint64_t)t; }
  if ((((uint32_t)x[10] >> 1) & 1) == 0) goto L_525950;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[10] = (uint64_t)t; }
  if (x[10] == 0) goto L_52593c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[10] + (254))), 2); x[10] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((uint32_t)x[8] == 0) goto L_525944;
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
  goto L_52594c;
L_52593c:;
  x[8] = (uint32_t)(0x1ULL);
  goto L_52594c;
L_525944:;
  x[8] = (uint32_t)(0x1ULL);
  x[8] = (uint32_t)(((fn == fv)) ? (uint64_t)(-(uint32_t)x[8]) : (uint64_t)(uint32_t)x[8]);
L_52594c:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (316))), &t, 2); }
L_525950:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (423))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5259a4;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 4); x[11] = (uint64_t)t; }
  x[10] = (uint32_t)(0xffffffffffffffffULL);
  x[12] = x[19] + (282);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[8] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2261))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (268))), &t, 4); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[12]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[12] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524150UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AttackMotionP11CHAR_ACTIONi
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[9] = (uint64_t)t; }
L_5259a4:;
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (425))), &t, 1); }
L_5259a8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2191))), 1); x[20] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[21] = x[19] + (2191);
  if (!fz) goto L_5259c4;
L_5259b8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5259d4;
L_5259c4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (16))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5259d4;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(x[8]), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7], lift_f32(v[0]), lift_f32(v[1]), lift_f32(v[2]), lift_f32(v[3])); x[0] = r_.a; x[1] = r_.b; }  // indirect
L_5259d4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (1998))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525b78;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5259f4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (423))), &t, 1); }
L_5259f4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1704))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[19]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525ab8;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (1712))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525ab8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_525b78;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (52))), 4); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525b78;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (48))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525b78;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5186acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Play_FinishVoiceP11CHAR_ACTION
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2094))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525ab8;
  { int16_t t = 0; memcpy(&t, (const void *)(x[19]), 2); x[8] = (uint64_t)(int64_t)t; }
  x[1] = (uint32_t)(0x2dULL);
  x[8] = x[8] + (uint64_t)&LIFT_DATA_AT(0x9140a4UL);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (-1))), 1); x[22] = (uint64_t)t; }
  x[0] = x[19];
  x[9] = (uint64_t)&LIFT_DATA_AT(0x9140a4UL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x2eULL);
  x[0] = x[19];
  x[23] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  x[8] = (uint32_t)((uint32_t)x[23] | 0x2ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)(0x1e8ULL);
  x[0] = x[19];
  x[23] = (uint32_t)((fz) ? (uint64_t)(uint32_t)x[23] : (uint64_t)((uint32_t)x[8]));
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x512114UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z15Check_EquipItemP11CHAR_ACTIONi
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (2330))), 2); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[9] = (uint32_t)((uint32_t)x[22] - (uint32_t)x[9]);
  x[8] = (uint32_t)(((uint32_t)x[8] >> 14) & 0x1ULL);
  x[9] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[23]);
  x[8] = (uint32_t)((uint32_t)x[9] - (uint32_t)x[8]);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[8] : (uint64_t)(0ULL + 1));
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2054))), &t, 2); }
L_525ab8:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (16))), &t, 8); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525ae0;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525aec;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525aec;
  goto L_525b8c;
L_525ae0:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x63ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525c08;
L_525aec:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (417))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 5) & 1) != 0) goto L_525b3c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (428))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  x[8] = x[19] + x[8] * x[9];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (453))), 1); x[8] = (uint64_t)t; }
  if ((((uint32_t)x[8] >> 1) & 1) == 0) goto L_525b3c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (40))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_525b28;
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((uint32_t)x[10] == 0) goto L_525b30;
  if ((fz || fn != fv)) goto L_525b34;
L_525b28:;
  x[8] = (uint32_t)(0x1ULL);
  goto L_525b38;
L_525b30:;
  if ((fn != fv)) goto L_525b28;
L_525b34:;
  x[8] = (uint32_t)(0xffffULL);
L_525b38:;
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (316))), &t, 2); }
L_525b3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (423))), 1); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 1); x[9] = (uint64_t)t; }
  x[10] = (uint32_t)(0x5ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (1998))), &t, 1); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_525b6c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525b6c;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51eda0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Start_AttackMotionP11CHAR_ACTION
  goto L_525b78;
L_525b6c:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52811cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_StanbyMotionP11CHAR_ACTION
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (24))), &t, 8); }
L_525b78:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2261))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525c08;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525e88;
L_525b8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525e88;
  x[0] = x[19];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (2004))), &t, 1); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  if ((((uint32_t)x[0] >> 0) & 1) == 0) goto L_525e88;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (272))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 4); x[10] = (uint64_t)t; }
  x[0] = x[19];
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (266))), &t, 2); }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffffffffffffffULL);
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[9]) : (uint64_t)(uint32_t)x[9]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (268))), &t, 4); }
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (316))), &t, 2); }
  x[8] = x[19] + (282);
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (430))), &t, 1); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (436))), &t, 2); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[8]), &t, 8); }
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((x[8] + (8))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x524150UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Set_AttackMotionP11CHAR_ACTIONi
  x[8] = (uint32_t)(0xaULL);
  x[9] = (uint32_t)(0x63ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (234))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if ((uint32_t)x[20] != 0) goto L_525eb4;
  goto L_525e8c;
L_525c08:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x4ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525d24;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x3ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525ce4;
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525e88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_525c3c;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
  if (!fz) goto L_525e88;
L_525c3c:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (420))), 1); x[8] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (316))), 2); x[10] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (254))), 2); x[11] = (uint32_t)(int32_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (432))), 2); x[14] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (uint32_t)((!fz) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint32_t)x[11] + ((uint32_t)x[8] << 5));
  x[9] = (uint32_t)(0x2ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (272))), &t, 2); }
  x[10] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[10]);
  x[12] = (uint32_t)(0xffffffffffffffffULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (430))), &t, 1); }
  x[9] = (uint32_t)(0xffffffffffec0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (256))), 2); x[13] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (288))), &t, 4); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (258))), 2); x[9] = (uint32_t)(int32_t)t; }
  x[12] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  x[10] = (uint32_t)x[10];
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (266))), &t, 2); }
  x[10] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[10]) : (uint64_t)(uint32_t)x[10]);
  x[11] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[12]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((uint32_t)x[11] << 6);
  x[10] = (uint32_t)((!fz) ? (uint64_t)(uint32_t)x[10] : (uint64_t)(0ULL + 1));
  { uint32_t r = (uint32_t)((uint32_t)x[11]) & (uint32_t)(0xffc0ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[19] + (282))), &t, 2); }
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[11]);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[19] + (268))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (270))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (436))), &t, 2); }
  if (fz) goto L_525d40;
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[11] + 1) : (uint64_t)(uint32_t)x[11]);
  x[12] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[12] >> 1));
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[10] << 6));
  x[12] = (uint32_t)(((uint32_t)x[11]) ? (uint64_t)((int32_t)(uint32_t)x[12] / (int32_t)(uint32_t)x[11]) : 0);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[12]) : (uint64_t)(uint32_t)x[12]);
  x[12] = (uint32_t)((uint32_t)x[12] + ((uint32_t)x[12] << 2));
  x[12] = (uint32_t)((uint32_t)x[12] << 1);
  goto L_525d48;
L_525ce4:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x520ec0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13MoveTo_TargetP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (411))), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_525cfc;
  x[8] = (uint32_t)((uint32_t)x[8] + (-1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (411))), &t, 1); }
L_525cfc:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (282))), 2); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] != 0) goto L_525e88;
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)(0xffULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_525e08;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[19];
  x[2] = (uint32_t)(0ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x522fb4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_NewMotionP11CHAR_ACTIONii
  if ((uint32_t)x[20] != 0) goto L_525eb4;
  goto L_525e8c;
L_525d24:;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (282))), 2); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_525e88;
  x[8] = (uint32_t)(0x63ULL);
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (216))), &t, 8); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if ((uint32_t)x[20] != 0) goto L_525eb4;
  goto L_525e8c;
L_525d40:;
  x[12] = (uint32_t)(0ULL);
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (282))), &t, 2); }
L_525d48:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0xbULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[19] + (284))), &t, 2); }
  if (!fc) goto L_525d7c;
  { int16_t t = 0; memcpy(&t, (const void *)((x[19] + (276))), 2); x[12] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)((fn) ? (uint64_t)(-(uint32_t)x[11]) : (uint64_t)(uint32_t)x[11]);
  x[13] = (uint32_t)(0x40ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x40ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)((uint32_t)x[12] - (uint32_t)x[9]);
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[13]));
  x[9] = (uint32_t)((uint32_t)x[9] * (uint32_t)x[11]);
  x[9] = (uint32_t)(((uint32_t)x[10]) ? (uint64_t)((int32_t)(uint32_t)x[9] / (int32_t)(uint32_t)x[10]) : 0);
  goto L_525d80;
L_525d7c:;
  x[9] = (uint32_t)(0ULL);
L_525d80:;
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (286))), &t, 2); }
  x[9] = (uint32_t)(0x100ULL);
  x[10] = x[19] + (290);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (284))), &t, 2); }
  x[9] = (uint32_t)(0xffecULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)(x[10]), &t, 4); }
  x[9] = (uint32_t)(0xe0ULL);
  x[8] = (uint32_t)((uint32_t)x[8] * (uint32_t)x[9]);
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (282))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[19] + (224))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x18ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (411))), &t, 1); }
  x[9] = (uint32_t)(0x3ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if (fz) goto L_525e74;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xaULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (224))), &t, 2); }
  x[10] = (uint32_t)(0ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 2); x[9] = (uint64_t)t; }
  x[8] = x[8] + (8);
  x[11] = x[8];
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (226))), &t, 1); }
  if ((uint32_t)x[9] == 0) goto L_525e44;
L_525de4:;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[11] + (7))), 1); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0xaULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_525e40;
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = x[11] + (8);
  if (!fz) goto L_525de4;
  x[10] = (uint32_t)((uint32_t)x[9]);
  goto L_525e44;
L_525e08:;
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x51eda0UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z18Start_AttackMotionP11CHAR_ACTION
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2260))), 1); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (72))), 8); x[8] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (793))), &t, 1); }
  x[9] = (uint32_t)((uint32_t)x[9] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (2260))), &t, 1); }
  if (x[8] == 0) goto L_525e88;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (11))), 1); x[9] = (uint64_t)t; }
  if ((((uint32_t)x[9] >> 4) & 1) != 0) goto L_525e88;
  x[9] = (uint32_t)((uint32_t)x[9] | 0x80ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (11))), &t, 1); }
  if ((uint32_t)x[20] != 0) goto L_525eb4;
  goto L_525e8c;
L_525e40:;
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[19] + (226))), &t, 1); }
L_525e44:;
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = (fz) ? (uint64_t)x[8] : (uint64_t)(x[11]);
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (6))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (232))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (5))), 1); x[9] = (uint64_t)t; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[19] + (229))), &t, 1); }
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (235))), &t, 1); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (4))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xc8ULL);
  { uint8_t t = (uint8_t)((uint32_t)x[9]); memcpy((void *)((x[19] + (231))), &t, 1); }
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[19] + (312))), &t, 2); }
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (228))), &t, 1); }
L_525e74:;
  x[1] = (uint32_t)(0xaULL);
  x[2] = (uint32_t)(0x3ULL);
  x[3] = (uint32_t)(0x6ULL);
  x[0] = x[19];
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x5157a4UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z13Set_CharZanzoP11CHAR_ACTIONiii
L_525e88:;
  if ((uint32_t)x[20] != 0) goto L_525eb4;
L_525e8c:;
  { uint8_t t = 0; memcpy(&t, (const void *)(x[21]), 1); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_525eb4;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[19] + (2190))), 1); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0x1a0aULL);
  x[8] = (uint32_t)((uint32_t)x[8] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (2190))), &t, 1); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[25]), 8); x[8] = (uint64_t)t; }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 1); x[10] = (uint64_t)t; }
  x[10] = (uint32_t)((uint32_t)x[10] + (1));
  { uint8_t t = (uint8_t)((uint32_t)x[10]); memcpy((void *)((x[8] + (x[9] << 0))), &t, 1); }
L_525eb4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[24] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_525ee4;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (160))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (144))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (128))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (112))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (96))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (80))) + 8), 8); x[27] = (uint64_t)t; }
  sp = sp + (176);
  return lift_x01{x[0], x[1]};
L_525ee4:;
  abort();
  x[19] = x[0];
  x[0] = x[20];
  lift_delete((void *)x[0]);
  x[0] = x[19];
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_525334(0x525334UL, (void *)&asm_525334);
