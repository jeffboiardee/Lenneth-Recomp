#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
extern "C" void lift_delete(void *);
void lift_ostringstream_reset(uint64_t); void lift_ostringstream_put_int(uint64_t, int); void lift_ostringstream_str(uint64_t, void *);
// _Z12Set_AutoItemiPs @ 0x530c88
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

static lift_x01 asm_530c88(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7, lift_x8_pass};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000 + 0x80];  // the top 0x80 bytes: the caller's stack arguments
  uint64_t sp = (uint64_t)(stack + 0x4000); int fn = 0, fz = 0, fc = 0, fv = 0;
  if (lift_sp_pass) { memcpy(stack + 0x4000, (const void *)lift_sp_pass, 0x80); lift_sp_pass = 0; }
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  sp = sp + (-272);
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)((sp + (160))), &t, 8); }
  { uint64_t t = (uint64_t)(x[28]); memcpy((void *)(((sp + (176))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[27]); memcpy((void *)(((sp + (176))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[26]); memcpy((void *)(((sp + (192))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[25]); memcpy((void *)(((sp + (192))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)(((sp + (208))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)(((sp + (208))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (224))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (224))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (240))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (240))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (256))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (256))) + 8), &t, 8); }
  x[29] = sp + (256);
  x[21] = (uint64_t)lift_tls;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[29] + (-112))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[1]), &t, 2); }
  if ((uint32_t)x[0] == 0) goto L_530cf8;
L_530cc4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[21] + (40))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[29] + (-112))), 8); x[9] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_531d80;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (256))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (240))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (224))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (208))) + 8), 8); x[23] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 0), 8); x[26] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (192))) + 8), 8); x[25] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 0), 8); x[28] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (176))) + 8), 8); x[27] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (160))), 8); v[8] = (u128)t; }
  sp = sp + (272);
  return lift_x01{x[0], x[1]};
L_530cf8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[20] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[8] + (2296))), 4); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (88))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x549600UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z8ItemSortv
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc526ceUL)), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc526c8UL)), &t, 8); }
  { int16_t t = 0; memcpy(&t, (const void *)((x[8] + (2524))), 2); x[10] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc526c8UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc526d6UL);
  if ((fn != fv)) goto L_530da4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1b98UL)), 8); x[9] = (uint64_t)t; }
  x[11] = 0ULL;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[9]), 8); x[9] = (uint64_t)t; }
  goto L_530d5c;
L_530d50:;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_530da4;
L_530d5c:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (2536))), 8); x[12] = (uint64_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (x[11] << 1))), 2); x[12] = (uint64_t)(int64_t)t; }
  x[13] = x[9] + (x[12] << 1);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (1522))), 2); x[13] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[13] + (-1));
  x[14] = (uint32_t)((uint32_t)x[14] & 0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_530d50;
  x[10] = x[9] + x[12];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2746))), 1); x[10] = (uint64_t)t; }
  x[12] = x[13] << 1;
  x[12] = x[12] + (-2);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc526c8UL) + (x[12] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[15] + (x[12] << 0))), &t, 2); }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (2524))), 2); x[10] = (uint64_t)t; }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526c8UL);
  goto L_530d50;
L_530da4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[4] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_530cc4;
  x[9] = (uint32_t)(0x6c0ULL);
  x[10] = sp + (96);
  x[11] = (uint32_t)(0xffffULL);
  x[12] = x[4];
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52678UL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc526b0UL);
  x[28] = (uint64_t)&LIFT_DATA_AT(0xc526b0UL);
  x[19] = (uint64_t)&LIFT_DATA_AT(0xc52678UL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0xc52668UL);
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc526c0UL);
L_530de8:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[13] + (6))), &t, 8); }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[13]), &t, 8); }
  x[13] = x[13] + (14);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[17] = (uint64_t)t; }
  x[0] = x[10] + x[9];
  x[0] = x[0] + (-1728);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[16]), &t, 2); }
  x[16] = x[16] + (2);
  { uint64_t t = (uint64_t)(x[17]); memcpy((void *)(x[0]), &t, 8); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[17] + (2016))), 4); x[17] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[17]); memcpy((void *)(x[15]), &t, 4); }
  x[15] = x[15] + (4);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (x[9] << 0))), 8); x[17] = (uint64_t)t; }
  x[9] = x[9] + (8);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[17] + (2058))), 2); x[17] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[17]); memcpy((void *)(x[14]), &t, 2); }
  x[14] = x[14] + (2);
  if (!fz) goto L_530de8;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_530cc4;
  x[9] = (uint32_t)((uint32_t)x[4] + (-1));
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((sp + (36))), &t, 4); }
  x[9] = x[4] & 0xfffffff8ULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (48))), &t, 8); }
  x[9] = x[4] & 0xfffffffeULL;
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (64))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8f1d68UL)), 8); v[8] = (u128)t; }
  x[10] = sp + (128);
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)((sp) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp) + 8), &t, 8); }
  x[9] = x[10] + (16);
  x[27] = 0ULL;
  x[15] = (uint32_t)(0x6cULL);
  x[26] = (uint32_t)(0xeULL);
  x[23] = sp + (96);
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)((sp + (24))), &t, 8); }
  x[25] = sp + (128);
  x[10] = x[10] + (4);
  { uint32_t t = (uint32_t)(0ULL); memcpy((void *)((sp + (20))), &t, 4); }
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)((sp + (56))), &t, 8); }
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914400UL);
  x[20] = (uint64_t)&LIFT_DATA_AT(0xc526f8UL);
  x[22] = (uint64_t)&LIFT_DATA_AT(0xc526e8UL);
  x[9] = (uint64_t)&LIFT_DATA_AT(0x914408UL);
L_530e98:;
  x[8] = x[8] + (x[27] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (1728))), 8); x[21] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[21] + (2016))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_531afc;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2058))), 1); x[8] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[8]) & (uint32_t)((uint32_t)x[15]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (!fz) goto L_531afc;
  x[1] = (uint32_t)(0x1ULL);
  x[0] = x[21];
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(((sp + (72))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)(((sp + (72))) + 8), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x52f598UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z14Get_SkillLevelP11CHAR_ACTIONi
  if ((uint32_t)x[0] == 0) goto L_531288;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2063))), 1); x[9] = (uint64_t)t; }
  x[12] = (uint32_t)(0x4ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[4] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[20]), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2064))), 1); x[10] = (uint64_t)t; }
  x[8] = 0ULL;
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[20] + (2))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2065))), 1); x[11] = (uint64_t)t; }
  { uint64_t t = (uint64_t)((uint64_t)(v[8] & 0xffffffffffffffffULL)); memcpy((void *)(x[22]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (4))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2066))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (8))), &t, 2); }
  x[12] = (uint32_t)(0x5ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (6))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2067))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (10))), &t, 2); }
  x[12] = (uint32_t)(0x6ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (8))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2068))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)((x[22] + (12))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (10))), &t, 2); }
  { uint8_t t = 0; memcpy(&t, (const void *)((x[21] + (2069))), 1); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[20] + (12))), &t, 2); }
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc526faUL);
  x[16] = (uint64_t)&LIFT_DATA_AT(0xc526eaUL);
L_530f34:;
  x[11] = (uint32_t)((uint64_t)(int64_t)(int16_t)(uint32_t)x[9]);
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(((uint64_t)(int64_t)(int16_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_530f60;
  x[11] = x[22] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[11] + (2))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[22]), 2); x[13] = (uint64_t)t; }
  x[14] = x[20] + x[8];
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[20]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[12]); memcpy((void *)(x[22]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)((x[11] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (2))), &t, 2); }
L_530f60:;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0xaULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_530f7c;
  x[10] = x[20] + x[8];
  { uint16_t t = 0; memcpy(&t, (const void *)(x[20]), 2); x[9] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[10] + (4))), 2); x[10] = (uint64_t)t; }
  x[8] = x[8] + (2);
  goto L_530f34;
L_530f7c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_530fa4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (2))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[16]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (2))), &t, 2); }
L_530fa4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_530fcc;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (4))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[16]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (4))), &t, 2); }
L_530fcc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_530ff4;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (6))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[16]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (6))), &t, 2); }
L_530ff4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53101c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (8))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[16]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (8))), &t, 2); }
L_53101c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (10))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531044;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (10))), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[16]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (10))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[16]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[16] + (10))), &t, 2); }
L_531044:;
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526fcUL)), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526feUL)), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526fcUL);
  if ((fn == fv)) goto L_531080;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526ecUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526eeUL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (2))), &t, 2); }
L_531080:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc526feUL);
  x[15] = (uint64_t)&LIFT_DATA_AT(0xc52700UL);
  if ((fn == fv)) goto L_5310c4;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526ecUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f0UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (4))), &t, 2); }
L_5310c4:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5310f8;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526ecUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f2UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (6))), &t, 2); }
L_5310f8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_53112c;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526ecUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f4UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[12] + (8))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (8))), &t, 2); }
L_53112c:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531160;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526eeUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f0UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[14]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (2))), &t, 2); }
L_531160:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531194;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526eeUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f2UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[14]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (4))), &t, 2); }
L_531194:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[14]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5311c8;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526eeUL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f4UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[14]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[14] + (6))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (6))), &t, 2); }
L_5311c8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5311fc;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526f0UL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f2UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (2))), &t, 2); }
L_5311fc:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[15] + (4))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531230;
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc526f0UL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f4UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(x[15]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((x[15] + (4))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[12] + (4))), &t, 2); }
L_531230:;
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52702UL);
  { int16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc52702UL)), 2); x[8] = (uint32_t)(int32_t)t; }
  { int16_t t = 0; memcpy(&t, (const void *)((x[9] + (2))), 2); x[9] = (uint32_t)(int32_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531278;
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc526f2UL);
  { uint16_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xc526f4UL)), 2); x[10] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)(x[13]), 2); x[11] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52702UL)), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[13]), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[13] + (2))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[8]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52704UL)), &t, 2); }
  x[12] = (uint64_t)&LIFT_DATA_AT(0xc52702UL);
L_531278:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_531290;
  x[10] = 0ULL;
  goto L_5312c8;
L_531288:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[4] = (uint64_t)t; }
  goto L_531af0;
L_531290:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[8] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (24))), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[10] = (uint64_t)t; }
L_53129c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[10] + (-8))) + 8), 8); v[1] = (u128)t; }
  x[10] = x[10] + (16);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)(int64_t)(int16_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (-16))) + 16), &t, 16); }
  x[9] = x[9] + (32);
  if (!fz) goto L_53129c;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (48))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5312e8;
L_5312c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[9] = (uint64_t)t; }
  x[8] = x[25] + (x[10] << 2);
  x[9] = x[9] + (x[10] << 1);
  x[10] = x[4] - x[10];
L_5312d8:;
  { int16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[11] = (uint32_t)(int32_t)t; }
  x[9] = x[9] + (2);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[10] = (uint64_t)r; }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)(x[8]), &t, 4); }
  x[8] = x[8] + (4);
  if (!fz) goto L_5312d8;
L_5312e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5314b8;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (36))), 4); x[25] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[24] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[24] << 32)) >> 32) << 2;
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  x[24] = sp + (128);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[0] = (uint32_t)((uint32_t)x[25]);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((sp + (40))), &t, 8); }
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (40))), 8); x[9] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[0] + (1));
  x[8] = (uint64_t)(((int64_t)((uint64_t)x[8] << 32)) >> 32) << 2;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[4] = (uint64_t)t; }
  x[9] = (uint64_t)(((int64_t)((uint64_t)x[9] << 32)) >> 32) << 2;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[9] << 0))), 4); x[10] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[24] + (x[8] << 0))), 4); x[11] = (uint64_t)t; }
  x[25] = sp + (128);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[24] + (x[8] << 0))), &t, 4); }
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[24] + (x[9] << 0))), &t, 4); }
L_5314b8:;
  x[24] = 0ULL;
  goto L_5314d4;
L_5314c0:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x1ULL), r = a + b; fn = (int32_t)r < 0; fz = r == 0; fc = r < a; fv = (int32_t)(~(a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_531be4;
L_5314c8:;
  x[24] = x[24] + (1);
  { uint64_t a = (uint64_t)(x[24]), b = (uint64_t)(0x7ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_531ae8;
L_5314d4:;
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[24] << 1))), 2); x[8] = (uint64_t)(int64_t)t; }
  x[9] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2063))), 1); x[9] = (uint64_t)t; }
  if ((uint32_t)x[9] == 0) goto L_5314c8;
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc526c8UL) + (x[8] << 1))), 2); x[8] = (uint64_t)t; }
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc526c8UL);
  if ((uint32_t)x[8] == 0) goto L_5314c8;
  x[0] = (uint32_t)(0x64ULL);
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x4009acUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z6Randomj
  { int16_t t = 0; memcpy(&t, (const void *)((x[22] + (x[24] << 1))), 2); x[8] = (uint32_t)(int32_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[4] = (uint64_t)t; }
  x[5] = (uint32_t)(0x851fULL);
  x[5] = (uint32_t)(((uint32_t)x[5] & ~0xffff0000ULL) | 0x51eb0000ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x6ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint64_t)&LIFT_DATA_AT(0xc526c0UL);
  if ((fc && !fz)) goto L_5314c8;
  x[9] = 0x531538ULL;
  { uint8_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0x914388UL) + (x[8] << 0))), 1); x[10] = (uint64_t)t; }
  x[9] = x[9] + (x[10] << 2);
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
  x[11] = (uint64_t)&LIFT_DATA_AT(0x914388UL);
  switch (x[9]) { case 0x531538ULL: goto L_531538; case 0x531600ULL: goto L_531600; case 0x531674ULL: goto L_531674; case 0x5316ecULL: goto L_5316ec; case 0x531768ULL: goto L_531768; case 0x5317dcULL: goto L_5317dc; case 0x5317f0ULL: goto L_5317f0; default: abort(); }  // jump table
L_531538:;
  x[10] = sp + (128);
  x[11] = x[4];
  goto L_531550;
L_531544:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_5314c8;
L_531550:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[15] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[15]), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_531544;
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[13] << 2))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_531544;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 3))), 8); x[14] = (uint64_t)t; }
  x[17] = (uint32_t)(0x3cULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2020))), 4); x[16] = (uint64_t)t; }
  x[16] = (uint32_t)((uint32_t)x[16] * (uint32_t)x[17]);
  x[16] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[16] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[17] = x[16] >> 63;
  x[16] = (uint64_t)((int64_t)x[16] >> 37);
  x[16] = (uint32_t)((uint32_t)x[16] + (uint32_t)x[17]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[16]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_531544;
  x[10] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2063))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[15]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2020))), 4); x[10] = (uint64_t)t; }
  x[15] = (uint32_t)(0x3cULL);
  x[11] = x[13] << 2;
  x[10] = (uint32_t)((uint32_t)x[10] * (uint32_t)x[15]);
  x[10] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[10] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[13] = x[10] >> 63;
  x[10] = (uint64_t)((int64_t)x[10] >> 37);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[12]);
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (x[11] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2020))), 4); x[12] = (uint64_t)t; }
  x[12] = (uint32_t)((uint32_t)x[12] * (uint32_t)x[15]);
  x[12] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[12] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[13] = x[12] >> 63;
  x[12] = (uint64_t)((int64_t)x[12] >> 37);
  x[12] = (uint32_t)((uint32_t)x[12] + (uint32_t)x[13]);
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[12]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[12] : (uint64_t)((uint32_t)x[10]));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (x[11] << 0))), &t, 4); }
  goto L_5314c0;
L_531600:;
  x[10] = sp + (128);
  x[11] = x[4];
  goto L_531618;
L_53160c:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_5314c8;
L_531618:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[12] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (8)), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (8);
  if ((uint32_t)x[13] != 0) goto L_53160c;
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 3))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2016))), 4); x[15] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_53160c;
  { uint8_t t = 0; memcpy(&t, (const void *)((x[14] + (2058))), 1); x[14] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0x18ULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_53160c;
  x[10] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2063))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = x[13] << 1;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (x[10] << 0))), 2); x[11] = (uint64_t)t; }
  x[13] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[12]), &t, 2); }
  x[11] = (uint32_t)((uint32_t)x[11] & 0xffffffe7ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)((x[2] + (x[10] << 0))), &t, 2); }
  goto L_5314c0;
L_531674:;
  x[10] = sp + (128);
  x[11] = x[4];
  goto L_53168c;
L_531680:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_5314c8;
L_53168c:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[12] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (4)), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (4);
  if ((uint32_t)x[13] != 0) goto L_531680;
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[13] << 2))), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] != 0) goto L_531680;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 3))), 8); x[14] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (6))), 2); x[15] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x5ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_531680;
  x[10] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2063))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2020))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[10] = (uint32_t)(((fn != fv)) ? (uint64_t)((uint32_t)x[10] + 1) : (uint64_t)(uint32_t)x[10]);
  x[10] = (uint32_t)((uint64_t)((int32_t)(uint32_t)x[10] >> 1));
  { uint32_t t = (uint32_t)((uint32_t)x[10]); memcpy((void *)((x[28] + (x[13] << 2))), &t, 4); }
  goto L_5314c0;
L_5316ec:;
  x[10] = sp + (128);
  x[11] = x[4];
  goto L_531704;
L_5316f8:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_5314c8;
L_531704:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[12] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (6)), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (6);
  if ((uint32_t)x[13] != 0) goto L_5316f8;
  x[14] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[14] << 2))), 4); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_5316f8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[14] << 3))), 8); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x1eULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2020))), 4); x[14] = (uint64_t)t; }
  x[14] = (uint32_t)((uint32_t)x[14] * (uint32_t)x[15]);
  x[14] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[14] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[15] = x[14] >> 63;
  x[14] = (uint64_t)((int64_t)x[14] >> 37);
  x[14] = (uint32_t)((uint32_t)x[14] + (uint32_t)x[15]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[14]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fz && fn == fv)) goto L_5316f8;
  x[10] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2063))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  goto L_5314c0;
L_531768:;
  x[10] = sp + (128);
  x[11] = x[4];
  goto L_531780;
L_531774:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_5314c8;
L_531780:;
  { uint32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[9] = (uint64_t)t; }
  x[12] = x[19] + (uint64_t)((int64_t)(int32_t)(uint32_t)x[9] * (int64_t)(int32_t)(uint32_t)x[26]);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[12] + (2)), 2); x[13] = (uint64_t)t; }
  x[12] = x[12] + (2);
  if ((uint32_t)x[13] != 0) goto L_531774;
  x[13] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[9];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 3))), 8); x[14] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[14] + (2016))), 4); x[14] = (uint64_t)t; }
  if ((uint32_t)x[14] == 0) goto L_531774;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (x[13] << 1))), 2); x[14] = (uint64_t)t; }
  x[15] = (uint32_t)(0x66ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)((uint32_t)x[15]); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_531774;
  x[10] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[10] + (2063))), 1); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[10]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)(x[12]), &t, 2); }
  x[10] = (uint32_t)(0xff99ULL);
  x[10] = (uint32_t)((uint32_t)x[14] & (uint32_t)x[10]);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[2] + (x[13] << 1))), &t, 2); }
  goto L_5314c0;
L_5317dc:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_531804;
  x[11] = 0ULL;
  x[9] = (uint32_t)(0ULL);
  goto L_531910;
L_5317f0:;
  { uint32_t a = (uint32_t)((uint32_t)x[4]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_53198c;
  x[11] = 0ULL;
  x[9] = (uint32_t)(0ULL);
  goto L_531a48;
L_531804:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  goto L_531870;
L_531814:;
  x[17] = (uint32_t)((uint32_t)x[17] + ((uint32_t)x[17] << 2));
  x[1] = (uint32_t)((uint32_t)x[2] + ((uint32_t)x[2] << 2));
  x[17] = (uint32_t)((uint32_t)x[17] << 3);
  x[1] = (uint32_t)((uint32_t)x[1] << 3);
  x[17] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[17] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[1] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[1] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[2] = x[17] >> 63;
  x[17] = (uint64_t)((int64_t)x[17] >> 37);
  x[17] = (uint32_t)((uint32_t)x[17] + (uint32_t)x[2]);
  x[2] = x[1] >> 63;
  x[1] = (uint64_t)((int64_t)x[1] >> 37);
  x[1] = (uint32_t)((uint32_t)x[1] + (uint32_t)x[2]);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[13] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)((uint32_t)x[1]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[14] = (uint32_t)(((fz || fn != fv)) ? 1ULL : 0ULL);
  x[13] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[12] = x[12] + (8);
  if (fz) goto L_531900;
L_531870:;
  { int32_t t = 0; memcpy(&t, (const void *)(((x[12] + (-4))) + 0), 4); x[1] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[12] + (-4))) + 4), 4); x[17] = (uint64_t)(int64_t)t; }
  x[13] = x[19] + x[1] * x[26];
  x[14] = x[19] + x[17] * x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (10))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[14] + (10))), 2); x[16] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_5318f0;
  if ((uint32_t)x[16] == 0) goto L_5318f8;
L_531890:;
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[2] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[13]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[3] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[16] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[2] & (uint32_t)x[3]);
  if (!fz) goto L_5318d8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[1] << 3))), 8); x[2] = (uint64_t)t; }
  if ((uint32_t)x[15] != 0) goto L_5318dc;
L_5318c8:;
  if ((uint32_t)x[16] == 0) goto L_5318e4;
L_5318cc:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[2] + (2020))), 4); x[17] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_531814;
  goto L_5318e8;
L_5318d8:;
  if ((uint32_t)x[15] == 0) goto L_5318c8;
L_5318dc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[17] << 3))), 8); x[1] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_5318cc;
L_5318e4:;
  if ((uint32_t)x[15] == 0) goto L_531814;
L_5318e8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[1] + (2020))), 4); x[2] = (uint64_t)t; }
  goto L_531814;
L_5318f0:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[1] << 2))), 4); x[13] = (uint64_t)t; }
  if ((uint32_t)x[16] != 0) goto L_531890;
L_5318f8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[17] << 2))), 4); x[14] = (uint64_t)t; }
  goto L_531890;
L_531900:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_531970;
L_531910:;
  x[10] = x[25] + (x[11] << 2);
  x[11] = x[4] - x[11];
  goto L_531928;
L_53191c:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_531970;
L_531928:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[13] = (uint64_t)(int64_t)t; }
  x[12] = x[19] + x[13] * x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[12] + (10))), 2); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_53191c;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[13] << 2))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_53191c;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[13] << 3))), 8); x[13] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[13] + (2020))), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] + ((uint32_t)x[13] << 2));
  x[13] = (uint32_t)((uint32_t)x[13] << 3);
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[14] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 37);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[13]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[9] = (uint32_t)(((fz || fn != fv)) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  goto L_53191c;
L_531970:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5314c8;
  x[9] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2063))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  goto L_531b3c;
L_53198c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 0), 8); x[12] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (56))) + 8), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)(0ULL);
  x[10] = (uint32_t)(0ULL);
  goto L_5319c8;
L_53199c:;
  { uint32_t r = (uint32_t)((uint32_t)x[17]) & (uint32_t)(0x7eULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[13] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t r = (uint32_t)((uint32_t)x[14]) & (uint32_t)(0x7eULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[14] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[13] = (uint32_t)((uint32_t)x[16] & (uint32_t)x[13]);
  x[9] = (uint32_t)((uint32_t)x[9] + (uint32_t)x[13]);
  x[13] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[14]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[13]);
  x[12] = x[12] + (8);
  if (fz) goto L_531a38;
L_5319c8:;
  { int32_t t = 0; memcpy(&t, (const void *)(((x[12] + (-4))) + 0), 4); x[14] = (uint64_t)(int64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(((x[12] + (-4))) + 4), 4); x[13] = (uint64_t)(int64_t)t; }
  x[15] = x[19] + x[14] * x[26];
  x[16] = x[19] + x[13] * x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[15] + (12))), 2); x[15] = (uint64_t)t; }
  { uint16_t t = 0; memcpy(&t, (const void *)((x[16] + (12))), 2); x[17] = (uint64_t)t; }
  if ((uint32_t)x[15] == 0) goto L_531a28;
  if ((uint32_t)x[17] == 0) goto L_531a30;
L_5319e8:;
  { uint32_t a = (uint32_t)((uint32_t)x[17]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[17] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[15]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[16] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  { uint32_t a = (uint32_t)((uint32_t)x[1]), b = (uint32_t)(0x0ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  x[16] = (uint32_t)((uint32_t)x[15] & (uint32_t)x[16]);
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[15] = (uint32_t)((uint32_t)x[17] & (uint32_t)x[1]);
  if (!fz) goto L_531a1c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (x[14] << 1))), 2); x[17] = (uint64_t)t; }
L_531a1c:;
  if ((uint32_t)x[15] == 0) goto L_53199c;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (x[13] << 1))), 2); x[14] = (uint64_t)t; }
  goto L_53199c;
L_531a28:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[14] << 2))), 4); x[16] = (uint64_t)t; }
  if ((uint32_t)x[17] != 0) goto L_5319e8;
L_531a30:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[13] << 2))), 4); x[1] = (uint64_t)t; }
  goto L_5319e8;
L_531a38:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (64))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[10] + (uint32_t)x[9]);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_531a8c;
L_531a48:;
  x[10] = x[25] + (x[11] << 2);
  x[11] = x[4] - x[11];
  goto L_531a60;
L_531a54:;
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[11] = (uint64_t)r; }
  x[10] = x[10] + (4);
  if (fz) goto L_531a8c;
L_531a60:;
  { int32_t t = 0; memcpy(&t, (const void *)(x[10]), 4); x[12] = (uint64_t)(int64_t)t; }
  x[13] = x[19] + x[12] * x[26];
  { uint16_t t = 0; memcpy(&t, (const void *)((x[13] + (12))), 2); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] != 0) goto L_531a54;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[12] << 2))), 4); x[13] = (uint64_t)t; }
  if ((uint32_t)x[13] == 0) goto L_531a54;
  { uint16_t t = 0; memcpy(&t, (const void *)((x[2] + (x[12] << 1))), 2); x[12] = (uint64_t)t; }
  { uint32_t r = (uint32_t)((uint32_t)x[12]) & (uint32_t)(0x7eULL); fn = (int32_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[9] = (uint32_t)((!fz) ? (uint64_t)((uint32_t)x[9] + 1) : (uint64_t)(uint32_t)x[9]);
  goto L_531a54;
L_531a8c:;
  { uint32_t a = (uint32_t)((uint32_t)x[9]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_5314c8;
  x[9] = x[21] + x[8];
  { uint8_t t = 0; memcpy(&t, (const void *)((x[9] + (2063))), 1); x[9] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[0]), b = (uint32_t)((uint32_t)x[9]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_5314c8;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52684UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52684UL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (28))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (42))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_531bf0;
  x[11] = 0ULL;
  x[15] = (uint32_t)(0x6cULL);
  goto L_531b24;
L_531ae8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
L_531af0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[11] = (uint64_t)t; }
  x[15] = (uint32_t)(0x6cULL);
L_531af8:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (72))), 8); x[9] = (uint64_t)t; }
L_531afc:;
  x[27] = x[27] + (1);
  { uint64_t a = (uint64_t)(x[27]), b = (uint64_t)(x[4]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_531c50;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[9] = x[9] + (8);
  x[11] = x[11] + (8);
  goto L_530e98;
L_531b18:;
  x[11] = x[11] + (1);
  { uint64_t a = (uint64_t)(x[11]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[10] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531bdc;
L_531b24:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[11] << 2))), 4); x[12] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_531b18;
  { uint16_t t = (uint16_t)(0ULL); memcpy((void *)((x[2] + (x[11] << 1))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[10] = (uint64_t)t; }
  goto L_531b18;
L_531b3c:;
  x[10] = (uint32_t)(0x1ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((uint64_t)&LIFT_DATA_AT(0xc52682UL)), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52682UL);
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (14))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (28))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[9] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[11] + (42))), &t, 2); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[11]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn != fv)) goto L_531bf0;
  x[10] = 0ULL;
  x[15] = (uint32_t)(0x6cULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[10] << 2))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] != 0) goto L_531b98;
L_531b84:;
  x[10] = x[10] + (1);
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(((uint64_t)(int64_t)(int32_t)(uint32_t)x[11] << 0)), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fn == fv)) goto L_531bdc;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[28] + (x[10] << 2))), 4); x[12] = (uint64_t)t; }
  if ((uint32_t)x[12] == 0) goto L_531b84;
L_531b98:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[23] + (x[10] << 3))), 8); x[11] = (uint64_t)t; }
  x[14] = (uint32_t)(0x63ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2020))), 4); x[13] = (uint64_t)t; }
  x[13] = (uint32_t)((uint32_t)x[13] * (uint32_t)x[14]);
  x[13] = (uint64_t)((int64_t)(int32_t)(uint32_t)x[13] * (int64_t)(int32_t)(uint32_t)x[5]);
  x[14] = x[13] >> 63;
  x[13] = (uint64_t)((int64_t)x[13] >> 37);
  x[13] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[14]);
  x[12] = (uint32_t)((uint32_t)x[13] + (uint32_t)x[12]);
  x[13] = x[10] << 2;
  { uint32_t t = (uint32_t)((uint32_t)x[12]); memcpy((void *)((x[28] + (x[13] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[11] + (2020))), 4); x[11] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[12]), b = (uint32_t)((uint32_t)x[11]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  x[11] = (uint32_t)(((!fz && fn == fv)) ? (uint64_t)(uint32_t)x[11] : (uint64_t)((uint32_t)x[12]));
  { uint32_t t = (uint32_t)((uint32_t)x[11]); memcpy((void *)((x[28] + (x[13] << 0))), &t, 4); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[9] + (2296))), 4); x[11] = (uint64_t)t; }
  goto L_531b84;
L_531bdc:;
  x[9] = (uint32_t)(0x4ULL);
  goto L_531bf8;
L_531be4:;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac3850UL)), 8); x[24] = (uint64_t)t; }
  goto L_531bf4;
L_531bf0:;
  x[9] = (uint32_t)(0x4ULL);
L_531bf4:;
  x[15] = (uint32_t)(0x6cULL);
L_531bf8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[13] = (uint64_t)t; }
  x[8] = x[8] << 1;
  x[13] = (uint32_t)((uint32_t)x[13] + (1));
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc526d6UL) + (x[8] << 0))), 2); x[11] = (uint64_t)t; }
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)((sp + (20))), &t, 4); }
  x[10] = x[27] << 1;
  x[14] = (uint64_t)&LIFT_DATA_AT(0xc526c8UL);
  { uint16_t t = 0; memcpy(&t, (const void *)(((uint64_t)&LIFT_DATA_AT(0xc526c8UL) + (x[8] << 0))), 2); x[12] = (uint64_t)t; }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52668UL) + (x[10] << 0))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(((uint64_t)&LIFT_DATA_AT(0xc52670UL) + (x[10] << 0))), &t, 2); }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (80))), 8); x[11] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[12] + (-1));
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[14] + (x[8] << 0))), &t, 2); }
  x[13] = (uint64_t)&LIFT_DATA_AT(0xc52668UL);
  goto L_531af8;
L_531c50:;
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((sp + (20))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_530cc4;
  lift_x8_pass = x[8]; lift_sp_pass = sp;
  { lift_x01 r_ = lift_call_args<lift_x01>((unsigned long)(0x54327cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]); x[0] = r_.a; x[1] = r_.b; }  // _Z16Get_ObjectBufferv
  { uint64_t t = 0; memcpy(&t, (const void *)((sp + (88))), 8); x[14] = (uint64_t)t; }
  if (x[0] == 0) goto L_530cc4;
  { uint64_t t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0xac1e08UL)), 8); x[8] = (uint64_t)t; }
  x[9] = (uint32_t)(0xffffULL);
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (9))), &t, 1); }
  { uint8_t t = (uint8_t)(0ULL); memcpy((void *)((x[0] + (11))), &t, 1); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)(x[0]), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[0] + (44))), &t, 2); }
  if ((fn != fv)) goto L_531d08;
  { uint32_t a = (uint32_t)((uint32_t)x[14]), b = (uint32_t)(0x8ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_531cbc;
  x[8] = x[0] + (x[14] << 2);
  x[9] = x[0] + (28);
  x[8] = x[8] + (12);
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_531d30;
  x[8] = x[0] + (x[14] << 1);
  x[8] = x[8] + (28);
  x[10] = x[0] + (12);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[10]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_531d30;
L_531cbc:;
  x[8] = 0ULL;
L_531cc0:;
  x[11] = x[8] << 1;
  x[12] = x[0] + (x[8] << 2);
  x[13] = x[11] + x[0];
  x[9] = (uint64_t)&LIFT_DATA_AT(0xc52670UL) + x[11];
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52668UL) + x[11];
  x[11] = x[12] + (12);
  x[12] = x[13] + (28);
  x[8] = x[14] - x[8];
L_531cf0:;
  { uint16_t t = 0; memcpy(&t, (const void *)(x[10]), 2); x[13] = (uint64_t)t; }
  x[10] = x[10] + (2);
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  { uint16_t t = (uint16_t)((uint32_t)x[13]); memcpy((void *)(x[12]), &t, 2); }
  x[12] = x[12] + (2);
  { uint16_t t = 0; memcpy(&t, (const void *)(x[9]), 2); x[13] = (uint64_t)t; }
  x[9] = x[9] + (2);
  { uint32_t t = (uint32_t)((uint32_t)x[13]); memcpy((void *)(x[11]), &t, 4); }
  x[11] = x[11] + (4);
  if (!fz) goto L_531cf0;
L_531d08:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[24]), 8); x[8] = (uint64_t)t; }
  x[10] = (uint32_t)(0x1e04ULL);
  x[11] = (uint32_t)(0x1ULL);
  { uint16_t t = 0; memcpy(&t, (const void *)((x[8] + (6654))), 2); x[9] = (uint64_t)t; }
  x[9] = (uint32_t)((uint32_t)x[9] | 0x100ULL);
  { uint16_t t = (uint16_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (6654))), &t, 2); }
  { uint16_t t = (uint16_t)((uint32_t)x[10]); memcpy((void *)((x[0] + (56))), &t, 2); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((x[0] + (48))), &t, 8); }
  { uint16_t t = (uint16_t)((uint32_t)x[11]); memcpy((void *)(x[19]), &t, 2); }
  goto L_530cc4;
L_531d30:;
  x[8] = x[14] & 0xfffffff8ULL;
  x[12] = x[8];
  x[13] = x[9];
  x[10] = (uint64_t)&LIFT_DATA_AT(0xc52668UL);
  x[11] = (uint64_t)&LIFT_DATA_AT(0xc52678UL);
L_531d4c:;
  { u128 t = 0; memcpy(&t, (const void *)(x[10]), 16); v[0] = (u128)t; }
  x[10] = x[10] + (16);
  { uint64_t a = (uint64_t)(x[12]), b = (uint64_t)(0x8ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[12] = (uint64_t)r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[13]), &t, 16); }
  x[13] = x[13] + (16);
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[11] + (-8))) + 0), 8); v[0] = (u128)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((x[11] + (-8))) + 8), 8); v[1] = (u128)t; }
  x[11] = x[11] + (16);
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[0] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[0] = r; }
  { u128 r = 0; for (int i = 0; i < 4; ++i) { uint16_t e = (uint16_t)(v[1] >> (16 * (i + 0))); r |= ((u128)(((uint64_t)e << 0) & 0xffffffffULL)) << (32 * i); } v[1] = r; }
  { u128 t = (u128)(v[0]); memcpy((void *)(((x[9] + (-16))) + 0), &t, 16); }
  { u128 t = (u128)(v[1]); memcpy((void *)(((x[9] + (-16))) + 16), &t, 16); }
  x[9] = x[9] + (32);
  if (!fz) goto L_531d4c;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[14]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_531d08;
  goto L_531cc0;
L_531d80:;
  abort();
  return lift_x01{x[0], x[1]};
}


static lift_fn_register lift_reg_asm_530c88(0x530c88UL, (void *)&asm_530c88);
